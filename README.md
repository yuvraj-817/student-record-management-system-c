# Student Record Management System

A simple menu-driven Student Record Management System developed using C. This project allows users to add, view and search student records. It uses structures and file handling to store records permanently, so the data remains available even after the program is closed.

## Features

- **Add a Student:** Enter a student's roll number, name and marks.
- **View All Students:** Display all the records stored in the file.
- **Search Student:** Find a student's details using their roll number.
- **Add Multiple Students:** Add multiple student records in one operation without deleting existing records.
- **Duplicate Roll Number Check:** Prevents adding records with an existing roll number.
- **Input Validation:** Checks roll numbers and marks to avoid invalid entries.
- **Permanent Storage:** Saves student records in a text file.

## Technologies Used

- C Programming Language
- Structures
- Functions
- File Handling
- Standard Input/Output Library (`stdio.h`)

## Project Structure

```text
Student_Record_Management_System/
│
├── data/
│   └── .gitkeep
│
├── src/
│   └── main.c
│
├── .gitignore
├── LICENSE
├── README.md
└── Improvements.txt
```

## Requirements

To run this project, you need:

- GCC compiler
- A code editor or IDE (VS Code recommended)
- Windows, Linux or another system that supports GCC

## How to Run

**1. Clone the repository**

```bash
git clone https://github.com/yuvraj-817/student-record-management-system-c.git
```

**2. Open the project folder**

```bash
cd Student_Record_Management_System
```

**3. Move into the source directory**

```bash
cd src
```

**4. Compile the program**

```bash
gcc -Wall -Wextra -std=c11 main.c -o main.exe
```

**5. Run the program**

On Windows:

```bash
.\main.exe
```

On Linux:

```bash
./main
```

## Data Storage

Student records are stored in a text file named `student_record.txt`.

Each record follows this format:

```text
Roll_Number|Name|Marks
```

For example:

```text
101|Yuvraj|98.00
102|Aman|95.00
```

The program uses append mode to preserve existing records when new students are added.

## Future Improvements

Some features I plan to add in future versions:

- Update existing student records.
- Delete student records.
- Search students using their names.
- Display records in a formatted table.
- Sort records by name, roll number or marks.
- Calculate average marks and grades.
- Export records to a CSV file.

## License

This project is licensed under the MIT License. You can find more details in the `LICENSE` file.

---

**Developed by Yuvraj**

A learning project built to practise C programming, structures, functions and file handling.