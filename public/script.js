
const form = document.getElementById("studentForm");
const studentsList = document.getElementById("studentsList");

// GET - Load all students
async function loadStudents() {
    try {
        const response = await fetch("/api/students");

        if (!response.ok) {
            throw new Error("Could not load students");
        }

        const students = await response.json();

        studentsList.innerHTML = "";

        students.forEach(student => {
            const li = document.createElement("li");

            const info = document.createElement("span");
            info.textContent = `${student.id} - ${student.name}`;

            const editButton = document.createElement("button");
            editButton.textContent = "Edit";

            editButton.addEventListener("click", () => {
                editStudent(student.id, student.name);
            });

            const deleteButton = document.createElement("button");
            deleteButton.textContent = "Delete";

            deleteButton.addEventListener("click", () => {
                deleteStudent(student.id);
            });

            li.append(info, editButton, deleteButton);
            studentsList.appendChild(li);
        });

    } catch (error) {
        console.error("GET Error:", error);
        alert("Could not load students");
    }
}

// POST - Add new student
form.addEventListener("submit", async function(event) {
    event.preventDefault();

    const id = Number(document.getElementById("studentId").value);
    const name = document.getElementById("studentName").value.trim();

    if (!Number.isInteger(id) || !name) {
        alert("Enter valid student ID and name");
        return;
    }

    try {
        const response = await fetch("/api/students", {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ id, name })
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Could not add student");
        }

        form.reset();
        await loadStudents();

        alert("Student added!");

    } catch (error) {
        console.error("POST Error:", error);
        alert(error.message);
    }
});

// PUT - Edit student
async function editStudent(id, oldName) {
    const newName = prompt("Enter new student name:", oldName);

    if (newName === null || !newName.trim()) {
        return;
    }

    try {
        const response = await fetch(`/api/students/${id}`, {
            method: "PUT",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                name: newName.trim()
            })
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Could not update student");
        }

        await loadStudents();
        alert("Student updated!");

    } catch (error) {
        console.error("PUT Error:", error);
        alert(error.message);
    }
}

// DELETE - Delete student
async function deleteStudent(id) {
    if (!confirm("Are you sure you want to delete this student?")) {
        return;
    }

    try {
        const response = await fetch(`/api/students/${id}`, {
            method: "DELETE"
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Could not delete student");
        }

        await loadStudents();
        alert("Student deleted!");

    } catch (error) {
        console.error("DELETE Error:", error);
        alert(error.message);
    }
}

// Initial loading
loadStudents();
