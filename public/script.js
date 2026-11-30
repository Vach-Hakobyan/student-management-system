
const form = document.getElementById("studentForm");
const studentsList = document.getElementById("studentsList");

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
        console.error(error);
        alert("Could not load students");
    }
}

form.addEventListener("submit", async function(event) {
    event.preventDefault();

    const id = document.getElementById("studentId").value;
    const name = document.getElementById("studentName").value.trim();

    if (!name) {
        alert("Enter student name");
        return;
    }

    const response = await fetch("/api/students", {
        method: "POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body: new URLSearchParams({ id, name })
    });

    if (response.ok) {
        form.reset();
        await loadStudents();
        alert("Student added!");
    } else {
        const error = await response.json();
        alert(error.error || "Could not add student");
    }
});

async function editStudent(id, oldName) {
    const newName = prompt("Enter new student name:", oldName);

    if (newName === null || !newName.trim()) {
        return;
    }

    const response = await fetch("/api/students", {
        method: "PUT",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body: new URLSearchParams({
            id,
            name: newName.trim()
        })
    });

    if (response.ok) {
        await loadStudents();
        alert("Student updated!");
    } else {
        alert("Could not update student");
    }
}

async function deleteStudent(id) {
    if (!confirm("Are you sure you want to delete this student?")) {
        return;
    }

    const response = await fetch(`/api/students?id=${id}`, {
        method: "DELETE"
    });

    if (response.ok) {
        await loadStudents();
        alert("Student deleted!");
    } else {
        alert("Could not delete student");
    }
}

loadStudents();
