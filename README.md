# Student Management System

A web-based Student Management System built with **Node.js, Express.js, PostgreSQL, HTML, CSS, and JavaScript**.

The application allows users to manage student records through a web interface and a REST API.

## Features

- View all students
- View a student by ID
- Add a new student
- Update an existing student
- Delete a student
- Store student data in PostgreSQL
- Handle invalid requests and database errors

## Technologies

- **Backend:** Node.js, Express.js
- **Database:** PostgreSQL
- **Frontend:** HTML, CSS, Vanilla JavaScript
- **Database driver:** node-postgres (`pg`)
- **Environment variables:** dotenv

## Project Structure

```text
student-management-system/
├── database/
│   └── schema.sql
├── public/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── src/
│   ├── config/
│   │   └── database.js
│   ├── models/
│   │   └── studentModel.js
│   ├── routes/
│   │   └── studentRoutes.js
│   └── server.js
├── .env.example
├── .gitignore
├── package.json
├── package-lock.json
└── README.md
```

## Requirements

Before running the project, make sure you have:

- Node.js and npm installed
- PostgreSQL installed and running
- A PostgreSQL database and user configured

## Installation

### 1. Clone the repository

```bash
git clone https://github.com/Vach-Hakobyan/student-management-system.git
cd student-management-system
```

### 2. Install dependencies

```bash
npm install
```

### 3. Configure environment variables

Create a `.env` file in the project root:

```bash
cp .env.example .env
```

Update the `.env` file with your PostgreSQL connection details:

```env
PGHOST=localhost
PGPORT=5432
PGDATABASE=student_db
PGUSER=crud_user
PGPASSWORD=your_password
```

Replace `your_password` with your actual PostgreSQL password.

**Important:** Never commit your `.env` file to GitHub.

### 4. Set up the database

Create the database and configure the PostgreSQL user if they do not already exist.

Run the SQL schema:

```bash
psql -U crud_user -d student_db -f database/schema.sql
```

### 5. Start the server

```bash
npm start
```

The server will run at:

http://localhost:8080

Open this address in your browser to use the application.

## REST API Endpoints

Base URL: `/api/students`

| Method | Endpoint | Description |
|---|---|---|
| GET | `/api/students` | Get all students |
| GET | `/api/students/:id` | Get a student by ID |
| POST | `/api/students` | Create a student |
| PUT | `/api/students/:id` | Update a student |
| DELETE | `/api/students/:id` | Delete a student |

### Example requests

**Create a student**

```json
{
  "id": 10,
  "name": "Armen"
}
```

**Update a student**

```json
{
  "name": "Armen Hakobyan"
}
```

## Error Handling

The API handles common errors, including:

- Invalid student IDs
- Missing or invalid input
- Student not found
- Duplicate student IDs
- Database errors

## License

This project is licensed under the ISC License.
