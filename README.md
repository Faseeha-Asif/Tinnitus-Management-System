# Tinnitus Management and Analysis System

## Overview

The Tinnitus Management and Analysis System is a C-based application designed to manage patient records and track tinnitus therapy progress. It provides functionality for patient management, therapy session tracking, appointment reminders, activity logging, and report generation.

The project demonstrates core C programming concepts, including dynamic memory allocation, linked lists, file handling, multithreading, mutex synchronization, and inter-process communication using named pipes (FIFO).

## Features

- **Patient Management:** Add, search, display, and filter patient records.
- **Therapy Management:** Track CBT, mindfulness, and sound therapy sessions.
- **Patient Data Storage:** Save and load patient records using file handling.
- **Report Generation:** Generate individual patient reports.
- **Appointment Reminders:** Add and display patient appointment reminders.
- **Activity Logging:** Maintain logs of system activities.
- **Multithreading:** Manage background tasks using POSIX threads.
- **Thread Synchronization:** Use mutex locks to protect shared therapy session counters.
- **FIFO Communication:** Exchange messages through a named pipe.
- **Authentication:** Basic administrator authentication.

## Technologies and Concepts

- C Programming
- GCC Compiler
- Linux / WSL
- Linked Lists
- Dynamic Memory Allocation
- File Handling
- POSIX Threads (`pthread`)
- Mutex Synchronization
- Named Pipes (FIFO)
- Linux System Calls

## Project Structure

```text
Tinnitus-Management-System/
│
├── README.md
├── .gitignore
│
├── include/
│   └── patient.h
│
├── src/
│   ├── main.c
│   └── patient.c
│
├── data/
│   └── .gitkeep
│
├── logs/
│   └── .gitkeep
│
└── reports/
    └── .gitkeep
```

## Compilation and Execution

### Prerequisites

- GCC compiler
- Linux environment or Windows Subsystem for Linux (WSL)
- POSIX threads support

### Compile

```bash
gcc src/main.c src/patient.c -Iinclude -pthread -o TMAA
```

### Run

```bash
./TMAA
```

## Authentication

The application includes basic hardcoded administrator authentication for demonstration purposes.

**Default credentials:**

- Username: `admin`
- Password: `12345`

These credentials are for academic demonstration only and are not suitable for production use.

## Learning Outcomes

This project provided practical experience with:

- Implementing linked lists and dynamic memory allocation.
- Managing persistent records through file operations.
- Implementing concurrent operations using POSIX threads.
- Synchronizing access to shared data using mutexes.
- Implementing FIFO-based communication in Linux.
- Organizing a multi-file C application using header and source files.

## Note

Patient records, activity logs, and generated reports are created at runtime and are not included in the repository.

## Author

Developed as an academic C programming project.
