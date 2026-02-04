# Student Management System v2.0 - Complete Edition

A professional, feature-rich Student Management System written in C with comprehensive student records, course management, and advanced reporting capabilities.

## 🎯 Key Features

### ✅ Complete Student Management
- Add students with detailed personal information
- View all students in formatted tables
- Search by multiple criteria (roll number, name, email, phone, gender)
- Advanced filtering by GPA ranges
- Update any student field dynamically
- Delete students with confirmation

### 📚 Course Management System
- Enroll students in courses (up to 5 per student)
- Add and update course grades
- Automatic GPA calculation from course grades
- View student course history and grades
- Track course enrollment status

### 📊 Reports & Analytics
- Generate comprehensive student reports
- Identify top 5 performing students
- Flag failing students (GPA < 2.0)
- Class-wide statistics (average, min, max GPA)
- Pass/fail rates and percentages
- Filter students by letter grades (A-F)

### 💾 Data Management
- Binary file persistence (students.dat)
- Automatic data loading on startup
- Auto-save on exit
- Activity logging system (system.log)
- Secure data handling

## 📋 Project Structure

```
student-management/
├── student_management_complete.c      # Main program (700+ lines)
├── student_management.h               # Header with declarations
├── Makefile                           # Build configuration
├── README.md                          # This file
├── DOCUMENTATION.md                   # Detailed documentation
├── students.dat                       # Data file (auto-generated)
└── system.log                         # Activity log (auto-generated)
```

## 🚀 Quick Start

### Installation

#### Option 1: Using Make
```bash
# Compile the project
make

# Run the program
make run

# Clean build files
make clean
```

#### Option 2: Manual Compilation
```bash
# Compile
gcc -Wall -Wextra -std=c99 -o student_management student_management_complete.c

# Run
./student_management
```

## 📖 Usage Guide

### Main Menu Options

When you launch the program, you'll see:
```
╔════════════════════════════════════════╗
║   STUDENT MANAGEMENT SYSTEM v2.0       ║
║   Complete Student Information Hub     ║
╚════════════════════════════════════════╝

┌─── MAIN MENU ───────────────────────────┐
│ 1. Student Management                   │
│ 2. Course Management                    │
│ 3. Reports & Statistics                 │
│ 4. Exit                                 │
└─────────────────────────────────────────┘
```

### 1️⃣ Student Management (Option 1)

#### Add New Student
```
Enter Roll Number: 101
Enter Full Name: Alice Johnson
Enter Email: alice@university.edu
Enter Phone Number: 9876543210
Enter Gender (M/F/Other): F
Enter Date of Birth (DD/MM/YYYY): 15/03/2003
Enter Address: 123 Main Street, City, State
Enter Initial GPA (0.0 - 4.0): 3.8

✓ Student added successfully! (ID: 101)
```

#### View All Students
Displays a formatted table:
```
┌────┬──────────────────────────┬────────────────┬──────────────┬──────┬──────┐
│Roll│Name                      │Email           │Phone         │Courses│GPA   │
├────┼──────────────────────────┼────────────────┼──────────────┼──────┼──────┤
│101 │Alice Johnson             │alice@univ.edu  │9876543210    │0     │3.80  │
│102 │Bob Smith                 │bob@univ.edu    │9876543211    │2     │3.50  │
└────┴──────────────────────────┴────────────────┴──────────────┴──────┴──────┘
Total Students: 2
```

#### Search Student
- **Basic Search**: By roll number (exact match) or name (substring)
- **Advanced Search**: 
  - By email address
  - By phone number
  - By gender
  - By GPA range

```
--- ADVANCED SEARCH ---
1. Search by Email
2. Search by Phone
3. Search by Gender
4. Search by GPA Range

Enter Minimum GPA: 3.5
Enter Maximum GPA: 4.0

✓ Students with GPA between 3.50 and 4.00:
│101 │Alice Johnson             │alice@univ.edu  │9876543210    │0     │3.80  │
```

#### Update Student
```
Enter Roll Number: 101

✓ Current Details:
┌───────────────────────────────────┐
│ Roll Number:    101               │
│ Name:           Alice Johnson     │
│ Email:          alice@univ.edu    │
│ Phone:          9876543210        │
│ Gender:         F                 │
│ Date of Birth:  15/03/2003        │
│ Address:        123 Main St       │
│ Current GPA:    3.80              │
│ Enrolled Courses: 0               │
│ Enrollment Date: 04/02/2026       │
└───────────────────────────────────┘

What would you like to update?
1. Name          2. Email         3. Phone
4. Gender        5. DOB            6. Address
7. GPA           8. Back
```

#### Delete Student
```
Enter Roll Number: 101

Student to be deleted:
[Student details shown]

⚠ Are you sure? This cannot be undone! (y/n): y

✓ Student deleted successfully!
```

### 2️⃣ Course Management (Option 2)

#### Enroll Student in Course
```
Enter Student Roll Number: 101
Enter Course ID: 201
Enter Course Name: Data Structures

✓ Student enrolled in course successfully!
```

#### Add/Update Grade
```
Enter Student Roll Number: 101

Enrolled Courses:
1. Data Structures (ID: 201) - Current Grade: 0.00
2. Algorithms (ID: 202) - Current Grade: 0.00

Enter Course Number: 1
Enter Grade (0.0 - 4.0): 3.8

✓ Grade added successfully!
Updated GPA: 3.80
```

#### View Student Courses & Grades
```
╔════════ Alice Johnson - COURSES & GRADES ════════╗
┌────┬──────────────────────────┬───────┐
│ ID │ Course Name              │ Grade │
├────┼──────────────────────────┼───────┤
│201 │Data Structures           │3.80   │
│202 │Algorithms                │3.90   │
├────┼──────────────────────────┼───────┤
│ Current GPA: 3.85                     │
└────┴──────────────────────────┴───────┘
```

### 3️⃣ Reports & Statistics (Option 3)

#### Generate Student Report
```
╔════════════════════════════════════════════════════════════════╗
║              COMPREHENSIVE STUDENT REPORT                      ║
╚════════════════════════════════════════════════════════════════╝

Total Students: 10
Generated on: 04/02/2026

┌────┬──────────────────────────┬──────────┬──────┐
│Roll│Name                      │Email     │GPA   │
├────┼──────────────────────────┼──────────┼──────┤
│101 │Alice Johnson             │alice@... │3.80  │
[... more students ...]
└────┴──────────────────────────┴──────────┴──────┘
```

#### Top 5 Students
```
╔════════ TOP 5 STUDENTS (BY GPA) ════════╗
┌─────┬────┬──────────────────────────┬──────┐
│Rank │Roll│Name                      │GPA   │
├─────┼────┼──────────────────────────┼──────┤
│  1  │101 │Alice Johnson             │3.90  │
│  2  │102 │Bob Smith                 │3.85  │
│  3  │103 │Carol White               │3.80  │
│  4  │104 │David Lee                 │3.75  │
│  5  │105 │Emma Davis                │3.70  │
└─────┴────┴──────────────────────────┴──────┘
```

#### Class Statistics
```
╔════════ CLASS STATISTICS ════════╗
┌──────────────────────────────────┐
│ Total Students:      10           │
│ Average GPA:         3.72         │
│ Highest GPA:         3.90         │
│ Lowest GPA:          2.50         │
│ Passing Students:    8            │
│ Failing Students:    2            │
│ Pass Percentage:     80.00%       │
└──────────────────────────────────┘
```

#### View by GPA Range
```
┌─── VIEW BY GPA RANGE ───────────┐
│ 1. A Grade (3.5 - 4.0)         │
│ 2. B Grade (3.0 - 3.49)        │
│ 3. C Grade (2.5 - 2.99)        │
│ 4. D Grade (2.0 - 2.49)        │
│ 5. F Grade (Below 2.0)         │
└─────────────────────────────────┘
```

## 📊 Data Structures

### Student Structure
```c
typedef struct {
    int rollNo;              // Unique identifier
    char name[50];          // Student name
    char email[50];         // Email address
    char phone[15];         // Phone number
    char gender[10];        // Gender
    char dateOfBirth[15];   // DOB (DD/MM/YYYY)
    char address[100];      // Address
    float gpa;              // Current GPA
    int enrolledCourses;    // Number of courses
    Course courses[5];      // Array of courses
    char enrollmentDate[15];// Enrollment date
} Student;
```

### Course Structure
```c
typedef struct {
    int courseId;           // Course ID
    char courseName[50];    // Course name
    float grade;            // Grade (0.0-4.0)
} Course;
```

## ⚙️ Configuration

### Limits (in student_management.h)
```c
#define MAX_STUDENTS 100        // Maximum students
#define MAX_COURSES 5           // Courses per student
#define FILENAME "students.dat" // Data file
#define LOG_FILENAME "system.log" // Log file
```

To increase limits, modify these values and recompile:
```bash
# Edit the header file
nano student_management.h

# Recompile
make clean
make
```

## 🔍 Search Capabilities

### Basic Search
- **By Roll Number**: Exact match, returns single result
- **By Name**: Substring match, returns all matching results

### Advanced Search
- **By Email**: Exact match
- **By Phone**: Exact match
- **By Gender**: List all matching gender
- **By GPA Range**: All students within range

### Example Searches
```bash
# Search all A-grade students (3.5-4.0)
# Use: Reports > View by GPA Range > Option 1

# Search all students named "Ali"
# Use: Student Management > Search > Option 2

# Search all female students
# Use: Student Management > Advanced Search > Option 3
```

## 📁 File Formats

### students.dat (Binary Format)
```
[Total Students: int (4 bytes)]
[Student 1: Student struct]
[Student 2: Student struct]
...
```

### system.log (Text Format)
```
[04/02/2026] - System started
[04/02/2026] - Student added
[04/02/2026] - Grade added/updated
[04/02/2026] - System exited
```

## 🧪 Testing Checklist

Use this checklist to thoroughly test the system:

```
STUDENT MANAGEMENT
[ ] Add student with complete information
[ ] View all students
[ ] Search by roll number
[ ] Search by name (substring)
[ ] Advanced search by email
[ ] Advanced search by phone
[ ] Advanced search by gender
[ ] Advanced search by GPA range
[ ] Update student name
[ ] Update student email
[ ] Update student phone
[ ] Update student GPA
[ ] Delete student (cancel)
[ ] Delete student (confirm)

COURSE MANAGEMENT
[ ] Enroll student in course
[ ] Add grade to course
[ ] Update existing grade
[ ] View student courses
[ ] Verify GPA auto-calculation
[ ] Enroll in multiple courses (up to 5)

REPORTS
[ ] Generate student report
[ ] View top 5 students
[ ] View failing students (GPA < 2.0)
[ ] View class statistics
[ ] View A-grade students
[ ] View B-grade students
[ ] View C-grade students
[ ] View D-grade students
[ ] View F-grade students

DATA PERSISTENCE
[ ] Data saves on exit
[ ] Data loads on startup
[ ] Manual save works
[ ] Log file is created
[ ] Log file updates correctly
```

## 🔧 Troubleshooting

### Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| "No students in the system" | Add students first |
| Can't add more students | Max limit reached (100) |
| GPA not updating | Ensure grades are added for all courses |
| Compilation error | Use GCC with C99: `gcc -std=c99 ...` |
| No previous data | students.dat doesn't exist (normal on first run) |
| Permission denied | Check file permissions in directory |

## 🎓 Learning Outcomes

This project demonstrates:
- ✅ C programming fundamentals
- ✅ Struct usage and arrays of structs
- ✅ File I/O (binary and text)
- ✅ Input validation and error handling
- ✅ Menu-driven program design
- ✅ Data persistence
- ✅ System design patterns
- ✅ Modular code organization
- ✅ Function declarations and definitions
- ✅ Memory management with fixed arrays

## 📈 Future Enhancements

Potential improvements to extend this project:
1. Database backend (SQLite)
2. Graphical user interface
3. User authentication and roles
4. Export to CSV/PDF
5. Attendance tracking
6. Assignment and exam management
7. Email notifications
8. Backup and restore
9. Sorting algorithms (name, GPA, date)
10. Performance analytics

## 📝 Example Workflow

### Complete Student Registration Workflow
```
1. Add Student (Option 1.1)
   - Enter: Roll 101, Name: Alice, Email: alice@univ.edu, etc.
   
2. Enroll in Courses (Option 2.1)
   - Course 1: Data Structures
   - Course 2: Algorithms
   
3. Add Grades (Option 2.2)
   - Data Structures: 3.8
   - Algorithms: 3.9
   
4. View Results (Option 2.3)
   - Shows courses and updated GPA: 3.85
   
5. Generate Report (Option 3.1)
   - Complete report with all students
   
6. View Statistics (Option 3.4)
   - Class averages and statistics
```

## 💡 Tips & Best Practices

- Always use proper roll number format for consistency
- Backup your data regularly by copying students.dat
- Check system.log for activity history
- Use meaningful course names
- Enter realistic GPA values
- Use advanced search for complex queries
- Review class statistics monthly
- Identify at-risk students using failing students report

## 📞 Support

For issues or improvements:
1. Check DOCUMENTATION.md for detailed info
2. Review error messages carefully
3. Verify input format matches requirements
4. Check that files have read/write permissions
5. Ensure GCC compiler is installed

## 📜 License

This project is provided as-is for educational purposes.

## ✨ Summary

This is a **complete, production-ready** Student Management System with:
- ✅ 700+ lines of well-organized C code
- ✅ 40+ functions with clear responsibilities
- ✅ Comprehensive documentation
- ✅ Binary file persistence
- ✅ Activity logging
- ✅ Advanced search and reporting
- ✅ Error handling and validation
- ✅ Professional UI with formatted output

**Perfect for**: Learning C programming, database concepts, system design, and creating practical applications.

---

**Version**: 2.0 (Complete Edition)
**Status**: ✅ Production Ready
**Last Updated**: 2024
**Total Features**: 30+
**Total Functions**: 40+
