# Digital Complaint Registration System

## Project Description
The Digital Complaint Registration System is a menu-driven application developed using C programming language. It allows users to register complaints, automatically generate unique complaint IDs, store complaint details, view all registered complaints, check complaint status, and update complaint status.

It helps manage complaints easily and reduces manual paperwork.

## Features
- **Register Complaint:** Enter the user's name and complaint description.
- **Generate Complaint ID:** Automatically generates a unique ID for every complaint.
- **View All Complaints:** Displays all registered complaints.
- **Check Complaint Status:** Checks complaint status using the complaint ID.
- **Update Complaint Status:** Changes the status to Pending, In Progress, or Resolved.
- **File Storage:** Saves complaint details permanently in `complaints.txt`.

## Technologies Used
- **Programming Language:** C
- **Software:** Visual Studio Code
- **Compiler:** GCC

## Concepts Used
- Structures
- Functions
- Arrays and Strings
- Loops
- Switch Case
- Conditional Statements
- File Handling

## How to Run the Project

**Step 1:** Open the project folder in Visual Studio Code.

**Step 2:** Open the terminal using `Ctrl + ``.

**Step 3:** Compile the program:

```bash
gcc registration.c -o registration
```

**Step 4:** Run the program:

```powershell
.\registration.exe
```

**Step 5:** Select an option from the menu (1–5).

## Project Structure

```text
Digital Complaint Registration System/
│
├── registration.c
├── complaints.txt
└── README.md
```

## Project Outcome
A simple and efficient complaint management system that allows users to register, view, track, and update complaints using C programming.
