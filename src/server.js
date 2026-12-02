
const express = require("express");
const path = require("path");

const studentRoutes = require("./routes/studentRoutes");
const pool = require("./config/database");

const app = express();

const PORT = 8080;

// Middleware
app.use(express.json());
app.use(express.urlencoded({ extended: true }));

// Frontend
app.use(express.static(path.join(__dirname, "../public")));

// Student API Routes
app.use("/api/students", studentRoutes);

// Database connection test
pool.query("SELECT NOW()", (err, result) => {
    if (err) {
        console.error("Database connection failed:", err.message);
    } else {
        console.log("Database connected successfully!");
        console.log("Database time:", result.rows[0].now);
    }
});

// Start server
app.listen(PORT, () => {
    console.log(`Server is running on port ${PORT}`);
});
