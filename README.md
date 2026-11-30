# Student Management System

A web-based Student Management System built using C, PostgreSQL, HTML, CSS, and JavaScript.

The application allows users to manage student records through a web interface.

## Features

- Add new students
- Display all students
- Update student information
- Delete students
- Store student data in PostgreSQL
- Communicate between frontend and backend using HTTP requests

## Technologies Used

- **C** – Backend HTTP server
- **Linux Sockets** – Network communication
- **PostgreSQL** – Database
- **libpq** – PostgreSQL C library
- **HTML** – Web page structure
- **CSS** – Web page styling
- **JavaScript** – Frontend logic and API requests

## Project Structure

```text
CRUD/
├── database/
│   └── schema.sql
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── .env.example
├── .gitignore
├── Makefile
├── README.md
├── server.c
└── server.h
```

## Requirements

The following software is required:

- Linux or WSL Ubuntu
- GCC compiler
- Make
- PostgreSQL
- PostgreSQL development library (libpq-dev)
- Git

Install dependencies on Ubuntu:

```bash
sudo apt update
sudo apt install build-essential libpq-dev postgresql git
```

## Installation and Setup

### 1. Clone the repository

```bash
git clone YOUR_REPOSITORY_URL
cd CRUD
```

Replace `YOUR_REPOSITORY_URL` with the actual GitHub repository URL.

### 2. Configure PostgreSQL

Start PostgreSQL:

```bash
sudo service postgresql start
```

Open PostgreSQL as the administrator:

```bash
sudo -u postgres psql
```

Create a database user:

```sql
CREATE USER crud_user WITH PASSWORD 'your_own_password';
```

Create the database:

```sql
CREATE DATABASE student_db OWNER crud_user;
```

Exit PostgreSQL:

```sql
\q
```

Replace `your_own_password` with your own secure password.

If the database or user already exists, do not create them again.

### 3. Configure environment variables

Create your local `.env` file:

```bash
cp .env.example .env
```

Open it:

```bash
nano .env
```

Configure your PostgreSQL credentials:

```env
PGHOST=localhost
PGPORT=5432
PGDATABASE=student_db
PGUSER=crud_user
PGPASSWORD=your_own_password
```

Replace the password with the one you created in PostgreSQL.

Protect your credentials:

```bash
chmod 600 .env
```

Load environment variables into the current terminal:

```bash
set -a
source .env
set +a
```

**Important:** The C application uses PostgreSQL environment variables through libpq. The `.env` file must be loaded before starting the server.

Never upload your `.env` file to GitHub.

### 4. Create the database table

Run the SQL schema:

```bash
psql -h "$PGHOST" -U "$PGUSER" -d "$PGDATABASE" -f database/schema.sql
```

This creates the `students` table.

### 5. Build the application

Compile the C server:

```bash
make
```

The Makefile builds the executable named `server`.

### 6. Run the application

Start the server:

```bash
./server
```

Open your browser:

http://localhost:8080

The application should now be available locally.

## API Endpoints

The backend provides the following endpoints:

| HTTP Method | Endpoint | Description |
|---|---|---|
| GET | `/api/students` | Retrieve all students |
| POST | `/api/students` | Add a new student |
| PUT | `/api/students` | Update an existing student |
| DELETE | `/api/students?id=1` | Delete a student by ID |

## Stopping the Server

To stop the server, press:

```text
Ctrl + C
```

To start it again, load the environment variables if necessary and run:

```bash
./server
```

## Troubleshooting

### PostgreSQL connection failed

Check that PostgreSQL is running:

```bash
sudo service postgresql status
```

Check your `.env` configuration and make sure the database credentials are correct.

If you opened a new terminal, load the environment variables again:

```bash
set -a
source .env
set +a
```

### Port 8080 is already in use

Check which process is using the port:

```bash
sudo lsof -i :8080
```

Stop the process if it belongs to an old instance of this application.

### Compilation errors

Make sure the required dependencies are installed:

```bash
sudo apt install build-essential libpq-dev
```

Then rebuild:

```bash
make clean
make
```

## Security

- Never commit `.env` to GitHub.
- Each developer must configure their own database credentials.
- `.env.example` contains placeholder values only.
- Use secure passwords for PostgreSQL.

## Cleaning Build Files

To remove the compiled server executable:

```bash
make clean
```

## Notes

This project is intended for educational purposes and local development. The HTTP server is a basic implementation and is not intended for production deployment without additional security, error handling, and concurrency improvements.
