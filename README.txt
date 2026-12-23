HOSPITAL PATIENT MANAGEMENT SYSTEM - DSA PROJECT (C)

Project files:
  patient.h  - Patient node structure and function declarations
  patient.c  - Linked-list operations, searching, sorting, reports, file handling
  main.c     - Menu-driven program
  patients.txt - Created automatically to store records

Compile in VS Code terminal from this folder:
  gcc -std=c11 -Wall -Wextra main.c patient.c -o HospitalSystem.exe

Run in Windows PowerShell:
  .\HospitalSystem.exe

Modules:
  1. Patient Registration: ID, name, age, disease, doctor, admission date
  2. Update and Discharge: edit details or delete a discharged patient's node
  3. Search: search by ID, name, or disease
  4. Sorting and Reports: sort by ID, name, age; doctor-wise report; admitted-patient report

DSA concepts:
  Singly linked list, structures, pointers, malloc/free, traversal,
  linear search, bubble sort, file handling.

Date format: YYYY-MM-DD (example: 2026-11-26).
Search by name and disease is exact match, case-insensitive.
Sorting is ascending (ID/age) or alphabetical (name).
Currently stored patient nodes are treated as admitted patients.
Discharge deletes the patient's node and removes it from the saved records.

Complexities:
  Search: O(n)
  Display/report traversal: O(n)
  Bubble sorting: O(n^2)
  Insert at end: O(n)
  Delete by ID: O(n)
