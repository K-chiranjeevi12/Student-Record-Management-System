# Student Record Management System (Mini Project II)

A menu-driven C application implementing a student database with a **singly linked list**, dynamic memory allocation, modular source files, searching, sorting, reversal and file persistence.

## Requirements

- GCC or another C compiler supporting C11
- Terminal / command prompt

## Files

- `stud_main.c` — main menu and program flow
- `stud_add.c` — add a record and assign the smallest unused positive roll number
- `stud_del.c` — delete by roll number or name
- `stud_show.c` — tabular display
- `stud_mod.c` — modify by roll number, name or percentage
- `stud_save.c` — save/load `student.dat`
- `stud_ops.c` — search, sort, reverse and delete-all linked-list operations
- `stud_input.c` — safe input helper functions
- `student.h` — structure and function declarations

## Compile

Run this command from the project directory:

```bash
gcc -std=c11 -Wall -Wextra -pedantic stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c stud_ops.c stud_input.c -o student
```

On Linux/macOS, run:

```bash
./student
```

On Windows (MinGW), run:

```bash
student.exe
```

The assignment requests the executable name `student`. The compile command creates that name on Linux/macOS. MinGW normally appends `.exe`.

## Data file

Records are loaded automatically from `student.dat` at startup. Choose `v` to save at any time, or choose `e` then `s` to save and exit. Choosing `e` then `e` exits without saving the current in-memory changes.

`student.dat` is a binary data file created in the current working directory. Keep it with the executable when you want to retain records.

## Features

- Add: dynamically allocates each node; chooses the smallest unused positive roll number.
- Delete: by roll number or name; duplicate names are listed and deletion is confirmed by roll number.
- Display: prints all records in a table.
- Modify: search by roll number, name or percentage; roll number remains unchanged.
- Sort: alphabetically by name, or by percentage in descending order. Sorting relinks existing nodes.
- Delete all: frees all nodes but deliberately does not alter `student.dat`.
- Reverse: reverses the linked list by changing pointers.
- Exit: save-and-exit or exit-without-saving.
- Validation: checks non-empty names, percentage range and invalid menu/input choices.

## Notes

- Name matching is case-sensitive.
- Percentage search uses a small floating-point tolerance.
- `student.dat` uses a simple binary record format intended for this C project/compiler environment; it is not a portable interchange format across all platforms.
