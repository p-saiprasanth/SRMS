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

This version handles invalid and overlong input, requires valid roles and positive roll numbers, rejects duplicate roll numbers and marks outside 0–100, and checks file I/O before replacing a record file. If replacement fails, the original file or a backup is retained. The program is still a classroom prototype: credentials remain plaintext in a local test file, names are single words, and the program should not be used with real student data or exposed credentials.

Run the isolated regression tests (Python 3 and GCC):

```bash
python tests/test_cli.py -v
```

The test suite compiles the C11 source with warnings treated as errors, then exercises record creation, lookup, update, deletion, invalid input, role restrictions and duplicate/failed-update handling in fresh temporary directories. It does not use tracked credentials or student files.
