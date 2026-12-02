
const pool = require("../config/database");

// GET - Get all students
async function getAllStudents() {
    const result = await pool.query(
        "SELECT id, name FROM students ORDER BY id"
    );

    return result.rows;
}

// GET - Get student by ID
async function getStudentById(id) {
    const result = await pool.query(
        "SELECT id, name FROM students WHERE id = $1",
        [id]
    );

    return result.rows[0];
}

// POST - Add new student
async function addStudent(id, name) {
    const result = await pool.query(
        "INSERT INTO students (id, name) VALUES ($1, $2) RETURNING *",
        [id, name]
    );

    return result.rows[0];
}

// PUT - Update student
async function updateStudent(id, name) {
    const result = await pool.query(
        "UPDATE students SET name = $1 WHERE id = $2 RETURNING *",
        [name, id]
    );

    return result.rows[0];
}

// DELETE - Delete student
async function deleteStudent(id) {
    const result = await pool.query(
        "DELETE FROM students WHERE id = $1 RETURNING *",
        [id]
    );

    return result.rows[0];
}

module.exports = {
    getAllStudents,
    getStudentById,
    addStudent,
    updateStudent,
    deleteStudent
};
