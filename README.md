# Student Management System (C Program)

A comprehensive command-line student management system built in C with persistent file storage.

## Features

- **Add Students**: Add new student records with roll number, name, email, phone, and GPA
- **View All Students**: Display all students in a formatted table
- **Search Students**: Search by roll number or name
- **Update Students**: Modify student information (name, email, phone, or GPA)
- **Delete Students**: Remove student records with confirmation
- **Persistent Storage**: Save and load data from file (students.dat)
- **Data Validation**: Roll number uniqueness and GPA range validation
- **User-Friendly Interface**: Menu-driven console interface

## Project Structure

```
student_management/
├── student_management.c     # Main program with all functions
├── Makefile                 # Build configuration
├── README.md               # This file
└── students.dat           # Data file (generated after first use)
```

## Data Structure

The system uses a `Student` structure with the following fields:

```c
typedef struct {
    int rollNo;          // Unique roll number
    char name[50];       // Student name
    char email[50];      // Email address
    char phone[15];      // Phone number
    float gpa;           // GPA (0.0 to 4.0)
} Student;
```

## Compilation & Execution

### Using Makefile

```bash
# Compile the program
make

# Compile and run
make run

# Clean compiled files
make clean
```

### Manual Compilation

```bash
# Compile
gcc -Wall -Wextra -std=c99 -o student_management student_management.c

# Run
./student_management
```

## Usage Guide

### 1. Add New Student
- Select option 1 from the menu
- Enter student details when prompted
- System validates roll number uniqueness and GPA range

### 2. View All Students
- Select option 2 to see all students in a table format
- Displays roll number, name, email, phone, and GPA

### 3. Search Student
- Select option 3
- Choose to search by:
  - **Roll Number**: Exact match search
  - **Name**: Partial name search (substring matching)

### 4. Update Student
- Select option 4
- Enter roll number of student to update
- Choose which field to update (name, email, phone, or GPA)

### 5. Delete Student
- Select option 5
- Enter roll number of student to delete
- Confirm deletion (y/n)

### 6. Save Data
- Select option 6 to explicitly save data
- Data is also auto-saved when exiting

### 7. Exit
- Select option 7 to exit the program
- Data is automatically saved before exit

## Data Persistence

- All student data is saved to `students.dat` file
- Data is automatically loaded when the program starts
- You can manually save with option 6 or auto-save happens on exit
- File format is binary for efficient storage and retrieval

## Key Functions

| Function | Purpose |
|----------|---------|
| `addStudent()` | Add a new student record |
| `viewAllStudents()` | Display all students |
| `searchStudent()` | Search by roll no or name |
| `updateStudent()` | Update existing student |
| `deleteStudent()` | Delete a student |
| `findStudentByRollNo()` | Helper to find student by ID |
| `saveToFile()` | Persist data to file |
| `loadFromFile()` | Load data from file |
| `displayStudentDetails()` | Format and display student info |

## Constraints

- **Maximum Students**: 100 (configurable via MAX_STUDENTS)
- **Name Length**: 50 characters
- **Email Length**: 50 characters
- **Phone Length**: 15 characters
- **GPA Range**: 0.0 to 4.0
- **Roll Number**: Must be unique

## Error Handling

The system handles various error conditions:
- Duplicate roll numbers
- Invalid GPA values (not in 0.0-4.0 range)
- File I/O errors
- Empty student database
- Invalid menu selections

## Testing

You can test the system with sample data:

```
Roll: 101, Name: Alice Johnson, Email: alice@email.com, Phone: 9876543210, GPA: 3.8
Roll: 102, Name: Bob Smith, Email: bob@email.com, Phone: 9876543211, GPA: 3.5
Roll: 103, Name: Carol White, Email: carol@email.com, Phone: 9876543212, GPA: 3.9
```

## Future Enhancements

Potential improvements:
- Add course enrollment tracking
- Implement sorting (by name, GPA, etc.)
- Add attendance records
- Generate grade reports
- Password protection
- Database backend instead of file storage
- Statistics (average GPA, top performers, etc.)

## Compilation Flags

The Makefile uses these gcc flags for better code quality:
- `-Wall`: Enable all warnings
- `-Wextra`: Enable extra warnings
- `-std=c99`: Use C99 standard

## Notes

- The program creates `students.dat` automatically in the current directory
- Always exit using option 7 to ensure data is saved
- The system prevents duplicate roll numbers automatically
- GPA validation ensures realistic values

## Author Notes

This project demonstrates:
- Struct usage in C
- File I/O (binary read/write)
- Dynamic memory concepts (fixed array)
- String manipulation
- User input validation
- Menu-driven program design
- Function modularization

## License

This project is provided as-is for educational purposes.
