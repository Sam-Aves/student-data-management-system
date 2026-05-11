# Student Data Management System

A console-based student record management system written in C++, built as a DSA lab project. Uses a **singly linked list** per department to store and manage student data, with **file-based persistence** so records survive between sessions.

---

## Features

| Feature | Details |
|---|---|
| **Data Structure** | Separate singly linked list per major (CSE, EEE, CCE, Others) |
| **Persistence** | Records saved to `students.csv` on every write; loaded on startup |
| **CRUD Operations** | Add, display, search, update, delete students |
| **Course Catalog** | Pre-loaded course lists per department |
| **Auto-routing** | Major determined automatically from student roll number prefix |
| **Login** | Credential check before system access |

---

## Build & Run

**Requirements:** Any C++11-compatible compiler (g++, clang++)

```bash
g++ -std=c++11 -o sms student_management.cpp
./sms
```

Default credentials: `admin` / `admin123`

---

## Sample Session

```
ENTER USERNAME: admin
ENTER PASSWORD: admin123

WELCOME! LOGIN SUCCESSFUL.

[Database] Loaded 2 student record(s) from students.csv.

--- Student and Course Management System ---
1. Add Student
...

Enter your choice: 1
Enter Student Roll Number: C2201
Enter Student Name: Nusrat Jahan
Enter Student Age: 21
Enter Student CGPA: 3.75

Student added successfully to CSE major!
```

**students.csv** (auto-created, pipe-separated):
```
C2201|Nusrat Jahan|21|3.75|CSE
E1901|Samiha Akter|22|3.50|EEE
CE3001|Rafi Ahmed|20|3.90|CCE
```

---

## How Roll Number Routing Works

```
Roll Number contains "CE"  →  CCE  (checked first to avoid "C" overlap)
Roll Number contains "C"   →  CSE
Roll Number contains "E"   →  EEE
Otherwise                  →  Others
```

---

## Project Structure

```
student-data-management/
├── student_management.cpp   # All source code
├── students.csv             # Auto-generated database (gitignored)
└── README.md
```

> Add `students.csv` to your `.gitignore` — it's runtime data, not source.

---

## Data Structures Used

- **Singly Linked List** — dynamic node insertion/deletion per major
- **Vector** — course catalog storage per department
- **File stream** (`fstream`) — CSV read/write for persistence

---

## Known Limitations

- Credentials are hardcoded (`admin` / `admin123`) — not suitable for production use
- Major is inferred from roll number prefix only; no manual override
- No duplicate ID check on add
- Names containing the `|` character will corrupt the CSV (pipe is used as delimiter)
- All data held in memory; very large datasets would require a proper database

---

## Authors

**Asliraf Samaylan, Suraia Tabassoom Ruhi, Sumaia Tarannoom Mahi**  
IIUC — Data Structures & Algorithms Lab
