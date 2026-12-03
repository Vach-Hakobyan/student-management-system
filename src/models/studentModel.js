
const pool = require("../config/database");

class StudentModel {

    // GET - Get all students
    async getAllStudents() {
        const result = await pool.query(
            "SELECT id, name FROM students ORDER BY id"
        );

        return result.rows;
    }

    // GET - Get student by ID
    async getStudentById(id) {
        const result = await pool.query(
            "SELECT id, name FROM students WHERE id = $1",
            [id]
        );

        return result.rows[0];
    }

    // POST - Add new student
    async addStudent(id, name) {
        const result = await pool.query(
            "INSERT INTO students (id, name) VALUES ($1, $2) RETURNING *",
            [id, name]
        );

        return result.rows[0];
    }

    // PUT - Update student
    async updateStudent(id, name) {
        const result = await pool.query(
            "UPDATE students SET name = $1 WHERE id = $2 RETURNING *",
            [name, id]
        );

        return result.rows[0];
    }

    // DELETE - Delete student
    async deleteStudent(id) {
        const result = await pool.query(
            "DELETE FROM students WHERE id = $1 RETURNING *",
            [id]
        );

        return result.rows[0];
    }
}

module.exports = StudentModel;

