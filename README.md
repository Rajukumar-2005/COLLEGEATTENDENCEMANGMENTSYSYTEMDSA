# College Attendance Management System (C)

A console-based attendance manager written in standard C (C99). It demonstrates **arrays**, a **singly linked list**, and **sorting algorithms** in one practical program.

## Features

| # | Option | What it does |
|---|--------|--------------|
| 1 | Add student | Adds a student (unique roll number) to the end of the linked list |
| 2 | Remove student | Deletes a student node by roll number |
| 3 | View student report | Subject-wise and overall attendance, plus how many classes to attend (or can be missed) to stay at 75% |
| 4 | Mark attendance | Pick a subject, then mark each student present / absent |
| 5 | Display all students | Table of every student with subject-wise and overall percentage |
| 6 | Sort and display | Choose a sort key and a sorting algorithm |
| 7 | Defaulters list | Students below 75% overall, lowest first |
| 8 | Save data | Writes records to `attendance.txt` |
| 0 | Save and exit | Saves automatically and quits |

Data is loaded from `attendance.txt` on startup, so records persist between runs.

## Data structures and algorithms used

**Linked list**
- Each student is a node (`Student`) holding roll number, name, attendance counts and a `next` pointer.
- Insertion at the tail, deletion from any position, and traversal for searching, display and saving.

**Arrays**
- `subjectNames[]` stores the subject list.
- `held[]` and `attended[]` inside every student store per-subject class counts.
- For sorting, the list is copied into a dynamic array of `Student *` so the original list order stays untouched.

**Sorting** (all work through a comparator function pointer)
- Algorithms: Bubble sort (with early exit), Insertion sort, Selection sort.
- Keys: Roll number, Name (case-insensitive), Overall percentage (high to low).
- The defaulters list uses insertion sort on percentage (low to high).

## Build and run

Requires `gcc` (or any C99 compiler).

```
gcc -Wall -Wextra -std=c99 -o attendance attendance.c
./attendance
```

On Windows (MinGW):

```
gcc -Wall -Wextra -std=c99 -o attendance.exe attendance.c
attendance.exe
```

## Sample session

```
=========================================
   COLLEGE ATTENDANCE MANAGEMENT SYSTEM
=========================================
 1. Add student
 ...
Enter choice: 5

Roll   Name                  Mathe  Physi  Progr  Elect  Engli  Overall Status
---------------------------------------------------------------------------------
3      Aman Sharma          100.0% 100.0% 100.0%      -      -   100.0% OK
1      Riya Verma           100.0%   0.0% 100.0%      -      -    66.7% Shortage
```

## Configuration

Edit the macros at the top of `attendance.c`:

- `SUBJECTS` and `subjectNames` for the number and names of subjects
- `THRESHOLD` for the minimum attendance percentage (default 75)
- `DATA_FILE` for the save file name

If you change `SUBJECTS`, delete the old `attendance.txt`, since its format depends on it.

## Data file format

One student per line, comma separated:

```
roll,name,held1,attended1,held2,attended2,...
```

Commas typed in a name are replaced by spaces when the student is added.

## Notes

- Input is validated; invalid numbers or choices are re-asked.
- All dynamically allocated memory is freed on exit.
- Time complexity: add is O(n) (tail walk), search and delete are O(n), and the sorts are O(n²).
