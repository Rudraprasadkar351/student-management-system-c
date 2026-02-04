#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_STUDENTS 100
#define MAX_COURSES 5
#define FILENAME "students.dat"
#define LOG_FILENAME "system.log"

// Structures
typedef struct {
    int courseId;
    char courseName[50];
    float grade;
} Course;

typedef struct {
    int rollNo;
    char name[50];
    char email[50];
    char phone[15];
    char gender[10];
    char dateOfBirth[15];
    char address[100];
    float gpa;
    int enrolledCourses;
    Course courses[MAX_COURSES];
    char enrollmentDate[15];
} Student;

// Global variables
Student students[MAX_STUDENTS];
int totalStudents = 0;

// Function declarations
void displayMainMenu();
void displayStudentMenu();
void displayReportsMenu();

// Student Management Functions
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void displayStudentDetails(Student s);

// Course Management Functions
void enrollCourse();
void addGrade();
void viewStudentCourses();

// Advanced Features
void generateReport();
void viewTopStudents();
void viewFailingStudents();
void calculateClassStatistics();
void searchAdvanced();
void viewStudentsByGPA();

// File Operations
void saveToFile();
void loadFromFile();
void logActivity(const char *activity);

// Utility Functions
int findStudentByRollNo(int rollNo);
int findCourseByStudentAndId(int rollNo, int courseId);
float calculateStudentGPA(int index);
void getSystemDate(char *date);
void clearInputBuffer();
void displayStudentHeader();
void displayStudentRow(Student s);

// Main function
int main() {
    int choice;
    
    // Load existing data from file
    loadFromFile();
    
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   STUDENT MANAGEMENT SYSTEM v2.0       ║\n");
    printf("║   Complete Student Information Hub     ║\n");
    printf("╚════════════════════════════════════════╝\n\n");
    
    logActivity("System started");
    
    while (1) {
        displayMainMenu();
        printf("\nEnter your choice (1-4): ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                studentManagementMenu();
                break;
            case 2:
                courseManagementMenu();
                break;
            case 3:
                reportsMenu();
                break;
            case 4:
                printf("\n╔════════════════════════════════════════╗\n");
                printf("║  Thank you for using SMS!              ║\n");
                printf("║  Data saved successfully!              ║\n");
                printf("╚════════════════════════════════════════╝\n\n");
                saveToFile();
                logActivity("System exited");
                exit(0);
            default:
                printf("\n✗ Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

// Main Menu
void displayMainMenu() {
    printf("\n┌─── MAIN MENU ───────────────────────────┐\n");
    printf("│ 1. Student Management                   │\n");
    printf("│ 2. Course Management                    │\n");
    printf("│ 3. Reports & Statistics                 │\n");
    printf("│ 4. Exit                                 │\n");
    printf("└─────────────────────────────────────────┘\n");
}

// Student Management Menu
void studentManagementMenu() {
    int choice;
    
    while (1) {
        displayStudentMenu();
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                searchAdvanced();
                break;
            case 5:
                updateStudent();
                break;
            case 6:
                deleteStudent();
                break;
            case 7:
                return;
            default:
                printf("✗ Invalid choice!\n");
        }
    }
}

void displayStudentMenu() {
    printf("\n┌─── STUDENT MANAGEMENT ──────────────────┐\n");
    printf("│ 1. Add New Student                      │\n");
    printf("│ 2. View All Students                    │\n");
    printf("│ 3. Search Student (by Roll/Name)        │\n");
    printf("│ 4. Advanced Search                      │\n");
    printf("│ 5. Update Student                       │\n");
    printf("│ 6. Delete Student                       │\n");
    printf("│ 7. Back to Main Menu                    │\n");
    printf("└─────────────────────────────────────────┘\n");
}

// Course Management Menu
void courseManagementMenu() {
    int choice;
    
    while (1) {
        printf("\n┌─── COURSE MANAGEMENT ───────────────────┐\n");
        printf("│ 1. Enroll Student in Course             │\n");
        printf("│ 2. Add/Update Grade                     │\n");
        printf("│ 3. View Student Courses & Grades        │\n");
        printf("│ 4. Back to Main Menu                    │\n");
        printf("└─────────────────────────────────────────┘\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                enrollCourse();
                break;
            case 2:
                addGrade();
                break;
            case 3:
                viewStudentCourses();
                break;
            case 4:
                return;
            default:
                printf("✗ Invalid choice!\n");
        }
    }
}

// Reports Menu
void reportsMenu() {
    int choice;
    
    while (1) {
        displayReportsMenu();
        printf("Enter your choice (1-6): ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                generateReport();
                break;
            case 2:
                viewTopStudents();
                break;
            case 3:
                viewFailingStudents();
                break;
            case 4:
                calculateClassStatistics();
                break;
            case 5:
                viewStudentsByGPA();
                break;
            case 6:
                return;
            default:
                printf("✗ Invalid choice!\n");
        }
    }
}

void displayReportsMenu() {
    printf("\n┌─── REPORTS & STATISTICS ───────────────┐\n");
    printf("│ 1. Generate Student Report              │\n");
    printf("│ 2. View Top 5 Students (by GPA)         │\n");
    printf("│ 3. View Failing Students (GPA < 2.0)    │\n");
    printf("│ 4. Class Statistics                     │\n");
    printf("│ 5. View by GPA Range                    │\n");
    printf("│ 6. Back to Main Menu                    │\n");
    printf("└─────────────────────────────────────────┘\n");
}

// ==================== STUDENT MANAGEMENT ====================

void addStudent() {
    if (totalStudents >= MAX_STUDENTS) {
        printf("\n✗ Cannot add more students! Maximum limit reached.\n");
        return;
    }
    
    printf("\n╔════════ ADD NEW STUDENT ════════╗\n");
    
    Student newStudent;
    memset(&newStudent, 0, sizeof(Student));
    
    printf("Enter Roll Number: ");
    scanf("%d", &newStudent.rollNo);
    clearInputBuffer();
    
    if (findStudentByRollNo(newStudent.rollNo) != -1) {
        printf("✗ A student with this roll number already exists!\n");
        logActivity("Failed: Duplicate roll number");
        return;
    }
    
    printf("Enter Full Name: ");
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;
    
    printf("Enter Email: ");
    fgets(newStudent.email, sizeof(newStudent.email), stdin);
    newStudent.email[strcspn(newStudent.email, "\n")] = 0;
    
    printf("Enter Phone Number: ");
    fgets(newStudent.phone, sizeof(newStudent.phone), stdin);
    newStudent.phone[strcspn(newStudent.phone, "\n")] = 0;
    
    printf("Enter Gender (M/F/Other): ");
    fgets(newStudent.gender, sizeof(newStudent.gender), stdin);
    newStudent.gender[strcspn(newStudent.gender, "\n")] = 0;
    
    printf("Enter Date of Birth (DD/MM/YYYY): ");
    fgets(newStudent.dateOfBirth, sizeof(newStudent.dateOfBirth), stdin);
    newStudent.dateOfBirth[strcspn(newStudent.dateOfBirth, "\n")] = 0;
    
    printf("Enter Address: ");
    fgets(newStudent.address, sizeof(newStudent.address), stdin);
    newStudent.address[strcspn(newStudent.address, "\n")] = 0;
    
    printf("Enter Initial GPA (0.0 - 4.0): ");
    scanf("%f", &newStudent.gpa);
    clearInputBuffer();
    
    if (newStudent.gpa < 0 || newStudent.gpa > 4.0) {
        printf("✗ Invalid GPA! Please enter a value between 0.0 and 4.0\n");
        return;
    }
    
    newStudent.enrolledCourses = 0;
    getSystemDate(newStudent.enrollmentDate);
    
    students[totalStudents] = newStudent;
    totalStudents++;
    
    printf("\n✓ Student added successfully! (ID: %d)\n", newStudent.rollNo);
    logActivity("Student added");
}

void viewAllStudents() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                         ALL STUDENTS RECORD                               ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    displayStudentHeader();
    for (int i = 0; i < totalStudents; i++) {
        displayStudentRow(students[i]);
    }
    printf("├────────────────────────────────────────────────────────────────────────────┤\n");
    printf("│ Total Students: %-69d │\n", totalStudents);
    printf("└────────────────────────────────────────────────────────────────────────────┘\n");
}

void displayStudentHeader() {
    printf("┌────┬──────────────────────────┬────────────────┬──────────────┬──────┬──────┐\n");
    printf("│Roll│Name                      │Email           │Phone         │Courses│GPA   │\n");
    printf("├────┼──────────────────────────┼────────────────┼──────────────┼──────┼──────┤\n");
}

void displayStudentRow(Student s) {
    printf("│%-4d│%-26s│%-16s│%-14s│%-6d│%-6.2f│\n",
           s.rollNo,
           s.name,
           s.email,
           s.phone,
           s.enrolledCourses,
           s.gpa);
}

void searchStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n┌─── SEARCH STUDENT ──────────────┐\n");
    printf("│ 1. Search by Roll Number        │\n");
    printf("│ 2. Search by Name               │\n");
    printf("└─────────────────────────────────┘\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    if (choice == 1) {
        printf("Enter Roll Number: ");
        int rollNo;
        scanf("%d", &rollNo);
        
        int index = findStudentByRollNo(rollNo);
        if (index != -1) {
            printf("\n✓ Student found!\n\n");
            displayStudentDetails(students[index]);
        } else {
            printf("\n✗ Student not found!\n");
            logActivity("Student search failed");
        }
    } 
    else if (choice == 2) {
        printf("Enter Name: ");
        char searchName[50];
        fgets(searchName, sizeof(searchName), stdin);
        searchName[strcspn(searchName, "\n")] = 0;
        
        int found = 0;
        for (int i = 0; i < totalStudents; i++) {
            if (strstr(students[i].name, searchName) != NULL) {
                if (!found) {
                    printf("\n✓ Search Results:\n\n");
                    found = 1;
                }
                printf("─────────────────────────────────────\n");
                displayStudentDetails(students[i]);
                printf("\n");
            }
        }
        
        if (!found) {
            printf("\n✗ No student found with that name!\n");
        }
    } 
    else {
        printf("✗ Invalid choice!\n");
    }
}

void searchAdvanced() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n┌─── ADVANCED SEARCH ─────────────────┐\n");
    printf("│ 1. Search by Email                  │\n");
    printf("│ 2. Search by Phone                  │\n");
    printf("│ 3. Search by Gender                 │\n");
    printf("│ 4. Search by GPA Range              │\n");
    printf("└─────────────────────────────────────┘\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    int found = 0;
    
    if (choice == 1) {
        printf("Enter Email: ");
        char searchEmail[50];
        fgets(searchEmail, sizeof(searchEmail), stdin);
        searchEmail[strcspn(searchEmail, "\n")] = 0;
        
        for (int i = 0; i < totalStudents; i++) {
            if (strcmp(students[i].email, searchEmail) == 0) {
                if (!found) printf("\n✓ Search Results:\n\n");
                displayStudentDetails(students[i]);
                printf("\n");
                found = 1;
            }
        }
    }
    else if (choice == 2) {
        printf("Enter Phone: ");
        char searchPhone[15];
        fgets(searchPhone, sizeof(searchPhone), stdin);
        searchPhone[strcspn(searchPhone, "\n")] = 0;
        
        for (int i = 0; i < totalStudents; i++) {
            if (strcmp(students[i].phone, searchPhone) == 0) {
                if (!found) printf("\n✓ Search Results:\n\n");
                displayStudentDetails(students[i]);
                printf("\n");
                found = 1;
            }
        }
    }
    else if (choice == 3) {
        printf("Enter Gender (M/F/Other): ");
        char searchGender[10];
        fgets(searchGender, sizeof(searchGender), stdin);
        searchGender[strcspn(searchGender, "\n")] = 0;
        
        printf("\n✓ Students with Gender: %s\n\n", searchGender);
        for (int i = 0; i < totalStudents; i++) {
            if (strcmp(students[i].gender, searchGender) == 0) {
                displayStudentRow(students[i]);
                found = 1;
            }
        }
    }
    else if (choice == 4) {
        printf("Enter Minimum GPA: ");
        float minGpa;
        scanf("%f", &minGpa);
        printf("Enter Maximum GPA: ");
        float maxGpa;
        scanf("%f", &maxGpa);
        clearInputBuffer();
        
        printf("\n✓ Students with GPA between %.2f and %.2f:\n\n", minGpa, maxGpa);
        for (int i = 0; i < totalStudents; i++) {
            if (students[i].gpa >= minGpa && students[i].gpa <= maxGpa) {
                displayStudentRow(students[i]);
                found = 1;
            }
        }
    }
    
    if (!found) {
        printf("\n✗ No students found matching the criteria!\n");
    }
}

void updateStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ UPDATE STUDENT ════════╗\n");
    printf("Enter Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    clearInputBuffer();
    
    int index = findStudentByRollNo(rollNo);
    if (index == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    printf("\n✓ Current Details:\n");
    displayStudentDetails(students[index]);
    
    printf("\nWhat would you like to update?\n");
    printf("1. Name          2. Email         3. Phone\n");
    printf("4. Gender        5. DOB            6. Address\n");
    printf("7. GPA           8. Back\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            printf("Enter new Name: ");
            fgets(students[index].name, sizeof(students[index].name), stdin);
            students[index].name[strcspn(students[index].name, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 2:
            printf("Enter new Email: ");
            fgets(students[index].email, sizeof(students[index].email), stdin);
            students[index].email[strcspn(students[index].email, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 3:
            printf("Enter new Phone: ");
            fgets(students[index].phone, sizeof(students[index].phone), stdin);
            students[index].phone[strcspn(students[index].phone, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 4:
            printf("Enter new Gender: ");
            fgets(students[index].gender, sizeof(students[index].gender), stdin);
            students[index].gender[strcspn(students[index].gender, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 5:
            printf("Enter new DOB: ");
            fgets(students[index].dateOfBirth, sizeof(students[index].dateOfBirth), stdin);
            students[index].dateOfBirth[strcspn(students[index].dateOfBirth, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 6:
            printf("Enter new Address: ");
            fgets(students[index].address, sizeof(students[index].address), stdin);
            students[index].address[strcspn(students[index].address, "\n")] = 0;
            printf("✓ Updated!\n");
            break;
        case 7:
            printf("Enter new GPA: ");
            scanf("%f", &students[index].gpa);
            if (students[index].gpa < 0 || students[index].gpa > 4.0) {
                printf("✗ Invalid GPA!\n");
                return;
            }
            printf("✓ Updated!\n");
            break;
        case 8:
            return;
        default:
            printf("✗ Invalid choice!\n");
    }
    
    logActivity("Student updated");
}

void deleteStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ DELETE STUDENT ════════╗\n");
    printf("Enter Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    clearInputBuffer();
    
    int index = findStudentByRollNo(rollNo);
    if (index == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    printf("\nStudent to be deleted:\n");
    displayStudentDetails(students[index]);
    
    printf("\n⚠ Are you sure? This cannot be undone! (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();
    
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = index; i < totalStudents - 1; i++) {
            students[i] = students[i + 1];
        }
        totalStudents--;
        printf("\n✓ Student deleted successfully!\n");
        logActivity("Student deleted");
    } else {
        printf("✗ Deletion cancelled.\n");
    }
}

void displayStudentDetails(Student s) {
    printf("┌───────────────────────────────────┐\n");
    printf("│ Roll Number:    %-17d │\n", s.rollNo);
    printf("│ Name:           %-17s │\n", s.name);
    printf("│ Email:          %-17s │\n", s.email);
    printf("│ Phone:          %-17s │\n", s.phone);
    printf("│ Gender:         %-17s │\n", s.gender);
    printf("│ Date of Birth:  %-17s │\n", s.dateOfBirth);
    printf("│ Address:        %-17s │\n", s.address);
    printf("│ Current GPA:    %-17.2f │\n", s.gpa);
    printf("│ Enrolled Courses: %-14d │\n", s.enrolledCourses);
    printf("│ Enrollment Date: %-16s │\n", s.enrollmentDate);
    printf("└───────────────────────────────────┘\n");
}

// ==================== COURSE MANAGEMENT ====================

void enrollCourse() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ ENROLL COURSE ════════╗\n");
    printf("Enter Student Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    clearInputBuffer();
    
    int studentIndex = findStudentByRollNo(rollNo);
    if (studentIndex == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    if (students[studentIndex].enrolledCourses >= MAX_COURSES) {
        printf("✗ Student has reached maximum course limit (%d)\n", MAX_COURSES);
        return;
    }
    
    int courseIdx = students[studentIndex].enrolledCourses;
    printf("Enter Course ID: ");
    scanf("%d", &students[studentIndex].courses[courseIdx].courseId);
    clearInputBuffer();
    
    printf("Enter Course Name: ");
    fgets(students[studentIndex].courses[courseIdx].courseName, 
          sizeof(students[studentIndex].courses[courseIdx].courseName), stdin);
    students[studentIndex].courses[courseIdx].courseName[strcspn(
        students[studentIndex].courses[courseIdx].courseName, "\n")] = 0;
    
    students[studentIndex].courses[courseIdx].grade = 0.0;
    students[studentIndex].enrolledCourses++;
    
    printf("\n✓ Student enrolled in course successfully!\n");
    logActivity("Student enrolled in course");
}

void addGrade() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ ADD/UPDATE GRADE ════════╗\n");
    printf("Enter Student Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    clearInputBuffer();
    
    int studentIndex = findStudentByRollNo(rollNo);
    if (studentIndex == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    if (students[studentIndex].enrolledCourses == 0) {
        printf("✗ Student has no enrolled courses!\n");
        return;
    }
    
    printf("\nEnrolled Courses:\n");
    for (int i = 0; i < students[studentIndex].enrolledCourses; i++) {
        printf("%d. %s (ID: %d) - Current Grade: %.2f\n",
               i + 1,
               students[studentIndex].courses[i].courseName,
               students[studentIndex].courses[i].courseId,
               students[studentIndex].courses[i].grade);
    }
    
    printf("\nEnter Course Number: ");
    int courseNum;
    scanf("%d", &courseNum);
    clearInputBuffer();
    
    if (courseNum < 1 || courseNum > students[studentIndex].enrolledCourses) {
        printf("✗ Invalid course number!\n");
        return;
    }
    
    printf("Enter Grade (0.0 - 4.0): ");
    scanf("%f", &students[studentIndex].courses[courseNum - 1].grade);
    clearInputBuffer();
    
    if (students[studentIndex].courses[courseNum - 1].grade < 0 || 
        students[studentIndex].courses[courseNum - 1].grade > 4.0) {
        printf("✗ Invalid grade!\n");
        return;
    }
    
    // Recalculate GPA
    students[studentIndex].gpa = calculateStudentGPA(studentIndex);
    
    printf("\n✓ Grade added successfully!\n");
    printf("Updated GPA: %.2f\n", students[studentIndex].gpa);
    logActivity("Grade added/updated");
}

void viewStudentCourses() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\nEnter Student Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    clearInputBuffer();
    
    int index = findStudentByRollNo(rollNo);
    if (index == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    if (students[index].enrolledCourses == 0) {
        printf("\n✗ Student has no enrolled courses.\n");
        return;
    }
    
    printf("\n╔════════ %s - COURSES & GRADES ════════╗\n", students[index].name);
    printf("┌────┬──────────────────────────┬───────┐\n");
    printf("│ ID │ Course Name              │ Grade │\n");
    printf("├────┼──────────────────────────┼───────┤\n");
    
    for (int i = 0; i < students[index].enrolledCourses; i++) {
        printf("│%-4d│%-26s│%-7.2f│\n",
               students[index].courses[i].courseId,
               students[index].courses[i].courseName,
               students[index].courses[i].grade);
    }
    
    printf("├────┼──────────────────────────┼───────┤\n");
    printf("│ Current GPA: %-43.2f│\n", students[index].gpa);
    printf("└────┴──────────────────────────┴───────┘\n");
}

// ==================== REPORTS & STATISTICS ====================

void generateReport() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              COMPREHENSIVE STUDENT REPORT                      ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Total Students: %d\n", totalStudents);
    printf("Generated on: ");
    char date[15];
    getSystemDate(date);
    printf("%s\n\n", date);
    
    printf("┌────┬──────────────────────────┬──────────┬──────┐\n");
    printf("│Roll│Name                      │Email     │GPA   │\n");
    printf("├────┼──────────────────────────┼──────────┼──────┤\n");
    
    for (int i = 0; i < totalStudents; i++) {
        printf("│%-4d│%-26s│%-10s│%-6.2f│\n",
               students[i].rollNo,
               students[i].name,
               students[i].email,
               students[i].gpa);
    }
    
    printf("└────┴──────────────────────────┴──────────┴──────┘\n");
}

void viewTopStudents() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ TOP 5 STUDENTS (BY GPA) ════════╗\n");
    
    // Create a copy and sort
    Student temp[MAX_STUDENTS];
    for (int i = 0; i < totalStudents; i++) {
        temp[i] = students[i];
    }
    
    // Bubble sort
    for (int i = 0; i < totalStudents - 1; i++) {
        for (int j = 0; j < totalStudents - i - 1; j++) {
            if (temp[j].gpa < temp[j + 1].gpa) {
                Student swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }
    
    printf("\n┌─────┬────┬──────────────────────────┬──────┐\n");
    printf("│Rank │Roll│Name                      │GPA   │\n");
    printf("├─────┼────┼──────────────────────────┼──────┤\n");
    
    int limit = totalStudents < 5 ? totalStudents : 5;
    for (int i = 0; i < limit; i++) {
        printf("│  %d  │%-4d│%-26s│%-6.2f│\n", i + 1, temp[i].rollNo, temp[i].name, temp[i].gpa);
    }
    
    printf("└─────┴────┴──────────────────────────┴──────┘\n");
}

void viewFailingStudents() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n╔════════ STUDENTS WITH GPA < 2.0 ════════╗\n");
    
    int found = 0;
    printf("\n┌────┬──────────────────────────┬──────┐\n");
    printf("│Roll│Name                      │GPA   │\n");
    printf("├────┼──────────────────────────┼──────┤\n");
    
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].gpa < 2.0) {
            printf("│%-4d│%-26s│%-6.2f│\n",
                   students[i].rollNo,
                   students[i].name,
                   students[i].gpa);
            found = 1;
        }
    }
    
    if (!found) {
        printf("│                           No failing students!                │\n");
    }
    printf("└────┴──────────────────────────┴──────┘\n");
}

void calculateClassStatistics() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    float totalGPA = 0, maxGPA = -1, minGPA = 5;
    int passCount = 0, failCount = 0;
    
    for (int i = 0; i < totalStudents; i++) {
        totalGPA += students[i].gpa;
        if (students[i].gpa > maxGPA) maxGPA = students[i].gpa;
        if (students[i].gpa < minGPA) minGPA = students[i].gpa;
        
        if (students[i].gpa >= 2.0) passCount++;
        else failCount++;
    }
    
    float avgGPA = totalGPA / totalStudents;
    float passPercentage = (passCount * 100.0) / totalStudents;
    
    printf("\n╔════════ CLASS STATISTICS ════════╗\n");
    printf("┌──────────────────────────────────┐\n");
    printf("│ Total Students:      %-12d │\n", totalStudents);
    printf("│ Average GPA:         %-12.2f │\n", avgGPA);
    printf("│ Highest GPA:         %-12.2f │\n", maxGPA);
    printf("│ Lowest GPA:          %-12.2f │\n", minGPA);
    printf("│ Passing Students:    %-12d │\n", passCount);
    printf("│ Failing Students:    %-12d │\n", failCount);
    printf("│ Pass Percentage:     %-11.2f%% │\n", passPercentage);
    printf("└──────────────────────────────────┘\n");
}

void viewStudentsByGPA() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n┌─── VIEW BY GPA RANGE ───────────┐\n");
    printf("│ 1. A Grade (3.5 - 4.0)         │\n");
    printf("│ 2. B Grade (3.0 - 3.49)        │\n");
    printf("│ 3. C Grade (2.5 - 2.99)        │\n");
    printf("│ 4. D Grade (2.0 - 2.49)        │\n");
    printf("│ 5. F Grade (Below 2.0)         │\n");
    printf("└─────────────────────────────────┘\n");
    printf("Enter choice: ");
    
    int choice;
    float minGpa, maxGpa;
    char grade[20];
    
    scanf("%d", &choice);
    clearInputBuffer();
    
    switch (choice) {
        case 1:
            minGpa = 3.5; maxGpa = 4.0; strcpy(grade, "A Grade");
            break;
        case 2:
            minGpa = 3.0; maxGpa = 3.49; strcpy(grade, "B Grade");
            break;
        case 3:
            minGpa = 2.5; maxGpa = 2.99; strcpy(grade, "C Grade");
            break;
        case 4:
            minGpa = 2.0; maxGpa = 2.49; strcpy(grade, "D Grade");
            break;
        case 5:
            minGpa = 0; maxGpa = 1.99; strcpy(grade, "F Grade");
            break;
        default:
            printf("✗ Invalid choice!\n");
            return;
    }
    
    printf("\n╔════════ %s ════════╗\n", grade);
    printf("┌────┬──────────────────────────┬──────┐\n");
    printf("│Roll│Name                      │GPA   │\n");
    printf("├────┼──────────────────────────┼──────┤\n");
    
    int found = 0;
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].gpa >= minGpa && students[i].gpa <= maxGpa) {
            printf("│%-4d│%-26s│%-6.2f│\n",
                   students[i].rollNo,
                   students[i].name,
                   students[i].gpa);
            found = 1;
        }
    }
    
    if (!found) {
        printf("│                  No students found!              │\n");
    }
    printf("└────┴──────────────────────────┴──────┘\n");
}

// ==================== UTILITY FUNCTIONS ====================

int findStudentByRollNo(int rollNo) {
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].rollNo == rollNo) {
            return i;
        }
    }
    return -1;
}

float calculateStudentGPA(int index) {
    if (students[index].enrolledCourses == 0) {
        return students[index].gpa;
    }
    
    float totalGrade = 0;
    for (int i = 0; i < students[index].enrolledCourses; i++) {
        totalGrade += students[index].courses[i].grade;
    }
    
    return totalGrade / students[index].enrolledCourses;
}

void getSystemDate(char *date) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    strftime(date, 15, "%d/%m/%Y", tm_info);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    
    if (file == NULL) {
        printf("\n✗ Error: Could not open file for writing!\n");
        return;
    }
    
    fwrite(&totalStudents, sizeof(int), 1, file);
    
    for (int i = 0; i < totalStudents; i++) {
        fwrite(&students[i], sizeof(Student), 1, file);
    }
    
    fclose(file);
    logActivity("Data saved to file");
}

void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    
    if (file == NULL) {
        printf("\n(No previous data found. Starting with empty system.)\n");
        return;
    }
    
    if (fread(&totalStudents, sizeof(int), 1, file) != 1) {
        fclose(file);
        return;
    }
    
    for (int i = 0; i < totalStudents; i++) {
        if (fread(&students[i], sizeof(Student), 1, file) != 1) {
            break;
        }
    }
    
    fclose(file);
    printf("\n(Loaded %d student(s) from file.)\n", totalStudents);
}

void logActivity(const char *activity) {
    FILE *logFile = fopen(LOG_FILENAME, "a");
    
    if (logFile == NULL) {
        return;
    }
    
    char date[15];
    getSystemDate(date);
    
    fprintf(logFile, "[%s] - %s\n", date, activity);
    fclose(logFile);
}
