
const express = require("express");
const router = express.Router();

const studentModel = require("../models/studentModel");

// GET Controller
async function getStudents(req, res) {
    try {
        const students = await studentModel.getAllStudents();

        res.json(students);

    } catch (error) {
        console.error(error);

        res.status(500).json({
            error: "Failed to get students"
        });
    }
}

// GET BY ID Controller
async function getStudent(req, res) {
    try {
        const id = Number(req.params.id);

        if (!Number.isInteger(id)) {
            return res.status(400).json({
                error: "Invalid student ID"
            });
        }

        const student = await studentModel.getStudentById(id);

        if (!student) {
            return res.status(404).json({
                error: "Student not found"
            });
        }

        res.json(student);

    } catch (error) {
        console.error(error);

        res.status(500).json({
            error: "Failed to get student"
        });
    }
}

// POST Controller
async function createStudent(req, res) {
    try {
        const { id, name } = req.body;

        if (!Number.isInteger(id) || !name || !name.trim()) {
            return res.status(400).json({
                error: "Valid ID and name are required"
            });
        }

        const student = await studentModel.addStudent(id, name.trim());

        res.status(201).json(student);

    } catch (error) {
        console.error(error);

        if (error.code === "23505") {
            return res.status(409).json({
                error: "Student ID already exists"
            });
        }

        res.status(500).json({
            error: "Failed to create student"
        });
    }
}

// PUT Controller
async function editStudent(req, res) {
    try {
        const id = Number(req.params.id);
        const { name } = req.body;

        if (!Number.isInteger(id) || !name || !name.trim()) {
            return res.status(400).json({
                error: "Valid ID and name are required"
            });
        }

        const student = await studentModel.updateStudent(id, name.trim());

        if (!student) {
            return res.status(404).json({
                error: "Student not found"
            });
        }

        res.json(student);

    } catch (error) {
        console.error(error);

        res.status(500).json({
            error: "Failed to update student"
        });
    }
}

// DELETE Controller
async function removeStudent(req, res) {
    try {
        const id = Number(req.params.id);

        if (!Number.isInteger(id)) {
            return res.status(400).json({
                error: "Invalid student ID"
            });
        }

        const student = await studentModel.deleteStudent(id);

        if (!student) {
            return res.status(404).json({
                error: "Student not found"
            });
        }

        res.json({
            message: "Student deleted successfully",
            student
        });

    } catch (error) {
        console.error(error);

        res.status(500).json({
            error: "Failed to delete student"
        });
    }
}

// ROUTES
router.get("/", getStudents);
router.get("/:id", getStudent);
router.post("/", createStudent);
router.put("/:id", editStudent);
router.delete("/:id", removeStudent);

module.exports = router;
