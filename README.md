# Student Management System (C++ OOP)

Project structure (multi-file):
- main.cpp
- Student.h / Student.cpp
- Course.h / Course.cpp
- FileManager.h / FileManager.cpp
- students_data.txt

## Build

```bash
g++ -std=c++17 -Wall -Wextra -O2 main.cpp Student.cpp Course.cpp FileManager.cpp -o studentms
```

## Features
- CRUD for students
- Course management per student
- Auto GPA calculation
- Search by ID or name
- Sort by ID, name, GPA, major
- Reports, top students, students by major, count
- Save/load using file
- Input validation
