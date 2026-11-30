
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <libpq-fe.h>

#define PORT 8080
#define BUFFER_SIZE 16384

int send_all(int fd, const char *data, size_t length)
{
    size_t sent = 0;

    while (sent < length)
    {
        ssize_t n = send(fd, data + sent, length - sent, 0);

        if (n <= 0)
            return -1;

        sent += n;
    }

    return 0;
}

void send_response(int fd, const char *status,
                   const char *type, const char *body)
{
    char header[512];

    int size = snprintf(
        header, sizeof(header),
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        status, type, strlen(body)
    );

    send_all(fd, header, size);
    send_all(fd, body, strlen(body));
}

void send_error(int fd, const char *status, const char *message)
{
    char body[512];

    snprintf(body, sizeof(body),
             "{\"error\":\"%s\"}", message);

    send_response(fd, status, "application/json", body);
}

int read_request(int fd, char *request, size_t capacity,
                 size_t *body_length)
{
    size_t received = 0;
    char *header_end = NULL;
    size_t content_length = 0;

    while (received < capacity - 1)
    {
        ssize_t n = recv(fd, request + received,
                         capacity - received - 1, 0);

        if (n <= 0)
            return -1;

        received += n;
        request[received] = '\0';

        header_end = strstr(request, "\r\n\r\n");

        if (header_end != NULL)
            break;
    }

    if (header_end == NULL)
        return -1;

    char *length_header = strstr(request, "Content-Length:");

    if (length_header != NULL)
        content_length = strtoul(length_header + 15, NULL, 10);

    size_t header_size = (header_end - request) + 4;

    if (header_size + content_length >= capacity)
        return -1;

    while (received < header_size + content_length)
    {
        ssize_t n = recv(fd, request + received,
                         capacity - received - 1, 0);

        if (n <= 0)
            return -1;

        received += n;
        request[received] = '\0';
    }

    *body_length = content_length;
    return 0;
}

int hex_value(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

void url_decode(char *text)
{
    char *src = text;
    char *dst = text;

    while (*src)
    {
        if (*src == '+')
        {
            *dst++ = ' ';
            src++;
        }
        else if (*src == '%' &&
                 hex_value(src[1]) >= 0 &&
                 hex_value(src[2]) >= 0)
        {
            *dst++ = (char)(
                hex_value(src[1]) * 16 + hex_value(src[2])
            );
            src += 3;
        }
        else
        {
            *dst++ = *src++;
        }
    }

    *dst = '\0';
}

int parse_form(char *body, char *id, size_t id_size,
               char *name, size_t name_size)
{
    char copy[2048];

    if (strlen(body) >= sizeof(copy))
        return -1;

    strcpy(copy, body);

    char *saveptr;
    char *part = strtok_r(copy, "&", &saveptr);

    while (part != NULL)
    {
        char *equal = strchr(part, '=');

        if (equal != NULL)
        {
            *equal = '\0';

            char *key = part;
            char *value = equal + 1;

            url_decode(key);
            url_decode(value);

            if (strcmp(key, "id") == 0)
                snprintf(id, id_size, "%s", value);

            if (strcmp(key, "name") == 0)
                snprintf(name, name_size, "%s", value);
        }

        part = strtok_r(NULL, "&", &saveptr);
    }

    return id[0] && name[0] ? 0 : -1;
}

int valid_id(const char *id)
{
    if (!id[0])
        return 0;

    char *end;
    errno = 0;

    long value = strtol(id, &end, 10);

    return errno == 0 && *end == '\0' &&
           value > 0 && value <= 2147483647;
}

void handle_get_students(int client_fd, PGconn *conn)
{
    PGresult *result = PQexec(
        conn,
        "SELECT id, name FROM students ORDER BY id"
    );

    if (PQresultStatus(result) != PGRES_TUPLES_OK)
    {
        PQclear(result);
        send_error(client_fd, "500 Internal Server Error",
                   "Database query failed");
        return;
    }

    char body[8192] = "[";
    size_t used = 1;

    int rows = PQntuples(result);

    for (int i = 0; i < rows; i++)
    {
        char item[512];
        char escaped_name[256];
        size_t j = 0;

        const char *name = PQgetvalue(result, i, 1);

        for (size_t k = 0; name[k] && j < sizeof(escaped_name) - 2; k++)
        {
            if (name[k] == '"' || name[k] == '\\')
                escaped_name[j++] = '\\';

            if ((unsigned char)name[k] >= 32)
                escaped_name[j++] = name[k];
        }

        escaped_name[j] = '\0';

        snprintf(item, sizeof(item),
                 "%s{\"id\":%s,\"name\":\"%s\"}",
                 i == 0 ? "" : ",",
                 PQgetvalue(result, i, 0),
                 escaped_name);

        size_t item_size = strlen(item);

        if (used + item_size + 2 >= sizeof(body))
            break;

        memcpy(body + used, item, item_size);
        used += item_size;
        body[used] = '\0';
    }

    strcat(body, "]");

    send_response(client_fd, "200 OK",
                  "application/json", body);

    PQclear(result);
}

void handle_add_student(int fd, PGconn *conn, char *body)
{
    char id[20] = {0};
    char name[100] = {0};

    if (parse_form(body, id, sizeof(id),
                   name, sizeof(name)) != 0 ||
        !valid_id(id))
    {
        send_error(fd, "400 Bad Request", "Invalid student data");
        return;
    }

    const char *params[] = {id, name};

    PGresult *result = PQexecParams(
        conn,
        "INSERT INTO students (id, name) VALUES ($1, $2)",
        2, NULL, params, NULL, NULL, 0
    );

    if (PQresultStatus(result) == PGRES_COMMAND_OK)
        send_response(fd, "201 Created",
                      "application/json",
                      "{\"message\":\"Student created\"}");
    else
        send_error(fd, "409 Conflict",
                   "Could not create student. ID may already exist.");

    PQclear(result);
}

void handle_update_student(int fd, PGconn *conn, char *body)
{
    char id[20] = {0};
    char name[100] = {0};

    if (parse_form(body, id, sizeof(id),
                   name, sizeof(name)) != 0 ||
        !valid_id(id))
    {
        send_error(fd, "400 Bad Request", "Invalid student data");
        return;
    }

    const char *params[] = {id, name};

    PGresult *result = PQexecParams(
        conn,
        "UPDATE students SET name = $2 WHERE id = $1",
        2, NULL, params, NULL, NULL, 0
    );

    if (PQresultStatus(result) == PGRES_COMMAND_OK)
    {
        if (atoi(PQcmdTuples(result)) > 0)
            send_response(fd, "200 OK", "application/json",
                          "{\"message\":\"Student updated\"}");
        else
            send_error(fd, "404 Not Found", "Student not found");
    }
    else
        send_error(fd, "500 Internal Server Error",
                   "Database update failed");

    PQclear(result);
}

void handle_delete_student(int fd, PGconn *conn, char *path)
{
    char *query = strchr(path, '?');
    char id[20] = {0};

    if (query != NULL)
    {
        char *id_param = strstr(query, "id=");

        if (id_param != NULL)
            snprintf(id, sizeof(id), "%s", id_param + 3);
    }

    if (!valid_id(id))
    {
        send_error(fd, "400 Bad Request", "Invalid student ID");
        return;
    }

    const char *params[] = {id};

    PGresult *result = PQexecParams(
        conn,
        "DELETE FROM students WHERE id = $1",
        1, NULL, params, NULL, NULL, 0
    );

    if (PQresultStatus(result) == PGRES_COMMAND_OK)
    {
        if (atoi(PQcmdTuples(result)) > 0)
            send_response(fd, "200 OK", "application/json",
                          "{\"message\":\"Student deleted\"}");
        else
            send_error(fd, "404 Not Found", "Student not found");
    }
    else
        send_error(fd, "500 Internal Server Error",
                   "Database delete failed");

    PQclear(result);
}

void serve_static(int fd, const char *path)
{
    const char *filename = NULL;
    const char *type = NULL;

    if (strcmp(path, "/") == 0 ||
        strcmp(path, "/index.html") == 0)
    {
        filename = "public/index.html";
        type = "text/html; charset=utf-8";
    }
    else if (strcmp(path, "/style.css") == 0)
    {
        filename = "public/style.css";
        type = "text/css";
    }
    else if (strcmp(path, "/script.js") == 0)
    {
        filename = "public/script.js";
        type = "application/javascript";
    }

    if (filename == NULL)
    {
        send_error(fd, "404 Not Found", "Page not found");
        return;
    }

    FILE *file = fopen(filename, "rb");

    if (!file)
    {
        send_error(fd, "404 Not Found", "File not found");
        return;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    if (size < 0 || size > 1000000)
    {
        fclose(file);
        send_error(fd, "500 Internal Server Error", "File error");
        return;
    }

    char *content = malloc((size_t)size + 1);

    if (!content)
    {
        fclose(file);
        send_error(fd, "500 Internal Server Error", "Memory error");
        return;
    }

    size_t read_size = fread(content, 1, size, file);
    fclose(file);
    content[read_size] = '\0';

    char header[512];

    int header_size = snprintf(
        header, sizeof(header),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n\r\n",
        type, read_size
    );

    send_all(fd, header, header_size);
    send_all(fd, content, read_size);

    free(content);
}

void handle_client(int fd, PGconn *conn)
{
    char request[BUFFER_SIZE] = {0};
    size_t body_length = 0;

    if (read_request(fd, request, sizeof(request),
                     &body_length) != 0)
    {
        send_error(fd, "400 Bad Request", "Invalid request");
        return;
    }

    char method[10] = {0};
    char path[256] = {0};

    if (sscanf(request, "%9s %255s", method, path) != 2)
    {
        send_error(fd, "400 Bad Request", "Invalid request line");
        return;
    }

    char *body = strstr(request, "\r\n\r\n");

    if (body != NULL)
        body += 4;
    else
        body = "";

    if (strcmp(path, "/api/students") == 0 &&
        strcmp(method, "GET") == 0)
    {
        handle_get_students(fd, conn);
    }
    else if (strcmp(path, "/api/students") == 0 &&
             strcmp(method, "POST") == 0)
    {
        handle_add_student(fd, conn, body);
    }
    else if (strcmp(path, "/api/students") == 0 &&
             strcmp(method, "PUT") == 0)
    {
        handle_update_student(fd, conn, body);
    }
    else if (strncmp(path, "/api/students?", 14) == 0 &&
             strcmp(method, "DELETE") == 0)
    {
        handle_delete_student(fd, conn, path);
    }
    else if (strcmp(method, "GET") == 0)
    {
        char *query = strchr(path, '?');

        if (query)
            *query = '\0';

        serve_static(fd, path);
    }
    else
    {
        send_error(fd, "404 Not Found", "Route not found");
    }
}

int main(void)
{
    /* PostgreSQL reads connection settings from PG* environment variables */
    PGconn *conn = PQconnectdb("");

    if (PQstatus(conn) != CONNECTION_OK)
    {
        fprintf(stderr, "Database connection failed: %s\n",
                PQerrorMessage(conn));
        PQfinish(conn);
        return 1;
    }

    printf("Database connected successfully!\n");

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd == -1)
    {
        perror("socket");
        PQfinish(conn);
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    struct sockaddr_in server_addr = {0};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == -1)
    {
        perror("bind");
        close(server_fd);
        PQfinish(conn);
        return 1;
    }

    if (listen(server_fd, 10) == -1)
    {
        perror("listen");
        close(server_fd);
        PQfinish(conn);
        return 1;
    }

    printf("Server running at http://localhost:%d\n", PORT);

    while (1)
    {
        int client_fd = accept(server_fd, NULL, NULL);

        if (client_fd == -1)
        {
            perror("accept");
            continue;
        }

        handle_client(client_fd, conn);
        close(client_fd);
    }

    close(server_fd);
    PQfinish(conn);

    return 0;
}

