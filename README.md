# Student Management System

A web-based Student Management System built using **Node.js, Express.js, PostgreSQL, HTML, CSS, and JavaScript**.

The application allows users to manage student records through a web interface and a REST API.

## Features

- View all students
- Search for a student by ID
- Add new students
- Update student information
- Delete students
- Store student records in PostgreSQL
- Handle invalid input and database errors
- Keep data persistent after server restarts

## Technologies

- **Backend:** Node.js, Express.js
- **Database:** PostgreSQL
- **Database driver:** node-postgres (`pg`)
- **Frontend:** HTML, CSS, JavaScript
- **Environment variables:** dotenv

## Project Structure

```text
student-management-system/
│
├── public/
│   ├── index.html
│   ├── script.js
│   └── style.css
│
├── src/
│   ├── config/
│   │   └── database.js
│   │
│   ├── database/
│   │   └── schema.sql
│   │
│   ├── models/
│   │   └── studentModel.js
│   │
│   ├── routes/
│   │   └── studentRoutes.js
│   │
│   └── server.js
│
├── .gitignore
├── package.json
└── README.md
```

The `.env` file is created locally and is not included in the repository.

## Architecture

The project follows a simple layered structure.

### 1. Configuration (`src/config/database.js`)

Creates and exports a PostgreSQL connection pool using the `pg` library.

Database credentials are loaded from environment variables.

### 2. Database Schema (`src/database/schema.sql`)

Contains the SQL commands required to create the `students` table.

### 3. Model (`src/models/studentModel.js`)

Handles communication with the database.

The `StudentModel` class contains methods for:

- `getAllStudents()` – retrieves all students.
- `getStudentById(id)` – retrieves a student by ID.
- `addStudent(id, name)` – inserts a new student.
- `updateStudent(id, name)` – updates a student's name.
- `deleteStudent(id)` – deletes a student.

### 4. Routes and Controllers (`src/routes/studentRoutes.js`)

Defines the REST API endpoints and handles incoming HTTP requests.

Controllers validate input, call the corresponding model methods, and return HTTP responses.

### 5. Server (`src/server.js`)

Initializes the Express application, configures middleware, serves the frontend, registers API routes, and starts the server.

### 6. Frontend (`public/`)

Contains the user interface:

- `index.html` – page structure.
- `style.css` – page styling.
- `script.js` – frontend logic and communication with the backend using `fetch()`.

## Requirements

Before running the project, make sure you have installed:

- [Node.js](https://nodejs.org/)
- npm (included with Node.js)
- [PostgreSQL](https://www.postgresql.org/)
- [Git](https://git-scm.com/)

## Installation and Setup

### 1. Clone the repository

```bash
git clone https://github.com/Vach-Hakobyan/student-management-system.git
```

Navigate to the project directory:

```bash
cd student-management-system
```

### 2. Install dependencies

```bash
npm install
```

### 3. Configure PostgreSQL

Create a database named `student_db`.

Make sure the PostgreSQL user you use has permission to access this database.

### 4. Create the database table

Run the following command:

```bash
psql -U crud_user -d student_db -f src/database/schema.sql
```

If you use a different PostgreSQL username or database name, adjust the command accordingly.

### 5. Configure environment variables

Create a `.env` file in the root directory of the project.

Add your PostgreSQL connection details:

```env
PGHOST=localhost
PGPORT=5432
PGDATABASE=student_db
PGUSER=crud_user
PGPASSWORD=your_password
```

Replace `your_password` with your PostgreSQL user's actual password.

**Important:** Never commit your `.env` file or expose database credentials publicly.

### 6. Start the application

```bash
npm start
```

The server will run at:

```text
http://localhost:8080
```

Open this address in your browser to use the application.

## API Endpoints

The API uses the base URL:

```text
/api/students
```

| Method | Endpoint | Description |
|---|---|---|
| GET | `/api/students` | Get all students |
| GET | `/api/students/:id` | Get a student by ID |
| POST | `/api/students` | Add a new student |
| PUT | `/api/students/:id` | Update a student |
| DELETE | `/api/students/:id` | Delete a student |

## Example Requests

### GET – Retrieve all students

```http
GET /api/students
```

### POST – Add a student

```http
POST /api/students
Content-Type: application/json
```

Request body:

```json
{
  "id": 1,
  "name": "John"
}
```

### PUT – Update a student

```http
PUT /api/students/1
Content-Type: application/json
```

Request body:

```json
{
  "name": "David"
}
```

### DELETE – Delete a student

```http
DELETE /api/students/1
```

## HTTP Status Codes

The API uses the following HTTP status codes:

| Status Code | Description |
|---|---|
| 200 | Request completed successfully |
| 201 | Student created successfully |
| 400 | Invalid request data |
| 404 | Student not found |
| 409 | Student ID already exists |
| 500 | Internal server error |

## Data Persistence

Student records are stored in PostgreSQL.

This means that data remains in the database even after the Node.js server is stopped or restarted.

## License

This project is licensed under the ISC License.
