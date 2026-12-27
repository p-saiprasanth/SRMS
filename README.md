# Student Record Management System

A C-based command-line application for managing student records, demonstrating file handling, CRUD operations and role-based access.

## Features

- Admin, staff and guest roles with distinct permissions.
- Add, search, display, update and delete records by roll number.
- Input validation, duplicate detection and safe file replacement.
- Local file-based record persistence.

## Tech Stack

C11 · GCC · Text-file storage

## Getting Started

```bash
gcc -std=c11 -Wall -Wextra main.c -o srms
./srms
```

Use a disposable local test directory with fictional `credentials.txt` (username, password, role) and `students.txt` (roll number, single-word name, marks). Windows users can run `srms.exe`.

## Testing

```bash
python tests/test_cli.py -v
```

Regression tests passed for CRUD operations, role permissions and invalid input. Credentials are plaintext in this academic prototype; use synthetic data only.
