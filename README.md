# Student Record Management System (C)

An educational command-line student record management prototype that demonstrates basic C programming, file handling and role-based menus.

## Features

- Login using a local text file with username, password and role.
- Admin: add, display, search, update and delete student records.
- Staff: add, display, search and update records.
- Guest: display and search records.
- Records stored in a local text file; search and updates use student roll numbers.

| File | Purpose |
| --- | --- |
| `main.c` | Login, menu logic, record operations and file I/O |
| `students.txt` | Local records in the format roll, single-word name, marks |
| `credentials.txt` | Local development credentials in the format username, password, role |

## Build and run

Use GCC or another C compiler. In a local test directory, create disposable fictional credentials and student records; never use real student data.

```bash
gcc -std=c11 -Wall -Wextra main.c -o srms
./srms
```

On Windows, run `srms.exe` after compiling. The program expects its data files in the working directory.

## Verification and limitations

Compiled successfully with GCC using C11. A smoke test using fictional records verified login, listing and roll-number lookup. This is a classroom prototype, not a secure production student database: credentials are stored as plaintext, input validation and file error handling need improvement, and names are single words. Replace plaintext credentials with properly hashed passwords and keep real student data outside source control before any production use.
