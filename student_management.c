#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define FILENAME "students.dat"

// Structure for student data
typedef struct {
    int rollNo;
    char name[50];
    char email[50];
    char phone[15];
    float gpa;
} Student;

// Global variables
Student students[MAX_STUDENTS];
int totalStudents = 0;

// Function declarations
void displayMenu();
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void displayStudentDetails(Student s);
void saveToFile();
void loadFromFile();
int findStudentByRollNo(int rollNo);
void sortStudentsByRollNo();

// Main function
int main() {
    int choice;
    
    // Load existing data from file
    loadFromFile();
    
    printf("\n======================================\n");
    printf("  STUDENT MANAGEMENT SYSTEM\n");
    printf("======================================\n\n");
    
    while (1) {
        displayMenu();
        printf("Enter your choice (1-7): ");
        scanf("%d", &choice);
        getchar(); // consume newline
        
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
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                saveToFile();
                printf("\n✓ Data saved successfully!\n");
                break;
            case 7:
                printf("\nThank you for using Student Management System!\n");
                saveToFile();
                exit(0);
            default:
                printf("\n✗ Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}

// Display menu
void displayMenu() {
    printf("\n--- MAIN MENU ---\n");
    printf("1. Add New Student\n");
    printf("2. View All Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Save Data\n");
    printf("7. Exit\n");
    printf("-----------------\n");
}

// Add a new student
void addStudent() {
    if (totalStudents >= MAX_STUDENTS) {
        printf("\n✗ Cannot add more students! Maximum limit reached.\n");
        return;
    }
    
    printf("\n--- ADD NEW STUDENT ---\n");
    
    Student newStudent;
    
    printf("Enter Roll Number: ");
    scanf("%d", &newStudent.rollNo);
    getchar();
    
    // Check if roll number already exists
    if (findStudentByRollNo(newStudent.rollNo) != -1) {
        printf("✗ A student with this roll number already exists!\n");
        return;
    }
    
    printf("Enter Name: ");
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0; // Remove newline
    
    printf("Enter Email: ");
    fgets(newStudent.email, sizeof(newStudent.email), stdin);
    newStudent.email[strcspn(newStudent.email, "\n")] = 0;
    
    printf("Enter Phone Number: ");
    fgets(newStudent.phone, sizeof(newStudent.phone), stdin);
    newStudent.phone[strcspn(newStudent.phone, "\n")] = 0;
    
    printf("Enter GPA (0.0 - 4.0): ");
    scanf("%f", &newStudent.gpa);
    
    if (newStudent.gpa < 0 || newStudent.gpa > 4.0) {
        printf("✗ Invalid GPA! Please enter a value between 0.0 and 4.0\n");
        return;
    }
    
    students[totalStudents] = newStudent;
    totalStudents++;
    
    printf("\n✓ Student added successfully!\n");
}

// View all students
void viewAllStudents() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n--- ALL STUDENTS ---\n");
    printf("%-6s %-25s %-25s %-15s %-6s\n", "Roll", "Name", "Email", "Phone", "GPA");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < totalStudents; i++) {
        printf("%-6d %-25s %-25s %-15s %.2f\n", 
               students[i].rollNo,
               students[i].name,
               students[i].email,
               students[i].phone,
               students[i].gpa);
    }
    printf("------------------------------------------------------------------------\n");
    printf("Total Students: %d\n", totalStudents);
}

// Search for a student
void searchStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n--- SEARCH STUDENT ---\n");
    printf("1. Search by Roll Number\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    if (choice == 1) {
        printf("Enter Roll Number: ");
        int rollNo;
        scanf("%d", &rollNo);
        
        int index = findStudentByRollNo(rollNo);
        if (index != -1) {
            printf("\n--- STUDENT FOUND ---\n");
            displayStudentDetails(students[index]);
        } else {
            printf("\n✗ Student not found!\n");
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
                    printf("\n--- SEARCH RESULTS ---\n");
                    found = 1;
                }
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

// Update student information
void updateStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n--- UPDATE STUDENT ---\n");
    printf("Enter Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    getchar();
    
    int index = findStudentByRollNo(rollNo);
    if (index == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    printf("\nCurrent Details:\n");
    displayStudentDetails(students[index]);
    
    printf("\nWhat would you like to update?\n");
    printf("1. Name\n");
    printf("2. Email\n");
    printf("3. Phone\n");
    printf("4. GPA\n");
    printf("Enter choice: ");
    
    int choice;
    scanf("%d", &choice);
    getchar();
    
    switch (choice) {
        case 1:
            printf("Enter new Name: ");
            fgets(students[index].name, sizeof(students[index].name), stdin);
            students[index].name[strcspn(students[index].name, "\n")] = 0;
            break;
        case 2:
            printf("Enter new Email: ");
            fgets(students[index].email, sizeof(students[index].email), stdin);
            students[index].email[strcspn(students[index].email, "\n")] = 0;
            break;
        case 3:
            printf("Enter new Phone: ");
            fgets(students[index].phone, sizeof(students[index].phone), stdin);
            students[index].phone[strcspn(students[index].phone, "\n")] = 0;
            break;
        case 4:
            printf("Enter new GPA: ");
            scanf("%f", &students[index].gpa);
            if (students[index].gpa < 0 || students[index].gpa > 4.0) {
                printf("✗ Invalid GPA!\n");
                return;
            }
            break;
        default:
            printf("✗ Invalid choice!\n");
            return;
    }
    
    printf("\n✓ Student updated successfully!\n");
}

// Delete a student
void deleteStudent() {
    if (totalStudents == 0) {
        printf("\n✗ No students in the system.\n");
        return;
    }
    
    printf("\n--- DELETE STUDENT ---\n");
    printf("Enter Roll Number: ");
    int rollNo;
    scanf("%d", &rollNo);
    getchar();
    
    int index = findStudentByRollNo(rollNo);
    if (index == -1) {
        printf("✗ Student not found!\n");
        return;
    }
    
    printf("\nStudent to be deleted:\n");
    displayStudentDetails(students[index]);
    
    printf("\nAre you sure? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    
    if (confirm == 'y' || confirm == 'Y') {
        // Shift elements to fill the gap
        for (int i = index; i < totalStudents - 1; i++) {
            students[i] = students[i + 1];
        }
        totalStudents--;
        printf("✓ Student deleted successfully!\n");
    } else {
        printf("✗ Deletion cancelled.\n");
    }
}

// Display student details
void displayStudentDetails(Student s) {
    printf("Roll Number: %d\n", s.rollNo);
    printf("Name: %s\n", s.name);
    printf("Email: %s\n", s.email);
    printf("Phone: %s\n", s.phone);
    printf("GPA: %.2f\n", s.gpa);
}

// Find student by roll number
int findStudentByRollNo(int rollNo) {
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].rollNo == rollNo) {
            return i;
        }
    }
    return -1;
}

// Save data to file
void saveToFile() {
    FILE *file = fopen(FILENAME, "wb");
    
    if (file == NULL) {
        printf("\n✗ Error: Could not open file for writing!\n");
        return;
    }
    
    // Write total number of students
    fwrite(&totalStudents, sizeof(int), 1, file);
    
    // Write all student records
    for (int i = 0; i < totalStudents; i++) {
        fwrite(&students[i], sizeof(Student), 1, file);
    }
    
    fclose(file);
}

// Load data from file
void loadFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    
    if (file == NULL) {
        printf("\n(No previous data found. Starting with empty system.)\n");
        return;
    }
    
    // Read total number of students
    if (fread(&totalStudents, sizeof(int), 1, file) != 1) {
        fclose(file);
        return;
    }
    
    // Read all student records
    for (int i = 0; i < totalStudents; i++) {
        if (fread(&students[i], sizeof(Student), 1, file) != 1) {
            break;
        }
    }
    
    fclose(file);
    printf("\n(Loaded %d student(s) from file.)\n", totalStudents);
}
