/*
 * Student Management System Header File
 * Contains structure definitions and function declarations
 */

#ifndef STUDENT_MANAGEMENT_H
#define STUDENT_MANAGEMENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* ===== CONSTANTS ===== */
#define MAX_STUDENTS 100
#define MAX_COURSES 5
#define FILENAME "students.dat"
#define LOG_FILENAME "system.log"

/* ===== STRUCTURES ===== */

/**
 * Course Structure
 * Represents a course with ID, name, and grade
 */
typedef struct {
    int courseId;              ///< Unique course ID
    char courseName[50];       ///< Course name
    float grade;               ///< Grade obtained (0.0-4.0)
} Course;

/**
 * Student Structure
 * Represents a student with personal and academic information
 */
typedef struct {
    int rollNo;                ///< Unique roll number
    char name[50];             ///< Student name
    char email[50];            ///< Email address
    char phone[15];            ///< Phone number
    char gender[10];           ///< Gender
    char dateOfBirth[15];      ///< Date of birth (DD/MM/YYYY)
    char address[100];         ///< Address
    float gpa;                 ///< Current GPA (0.0-4.0)
    int enrolledCourses;       ///< Number of enrolled courses
    Course courses[MAX_COURSES]; ///< Array of enrolled courses
    char enrollmentDate[15];   ///< Enrollment date
} Student;

/* ===== MENU FUNCTIONS ===== */

/**
 * Display main menu with options
 */
void displayMainMenu();

/**
 * Display student management submenu
 */
void displayStudentMenu();

/**
 * Display reports and statistics submenu
 */
void displayReportsMenu();

/**
 * Student management menu handler
 */
void studentManagementMenu();

/**
 * Course management menu handler
 */
void courseManagementMenu();

/**
 * Reports menu handler
 */
void reportsMenu();

/* ===== STUDENT MANAGEMENT FUNCTIONS ===== */

/**
 * Add a new student to the system
 * Validates roll number uniqueness and GPA range
 */
void addStudent();

/**
 * Display all students in the system in table format
 */
void viewAllStudents();

/**
 * Search for a student by roll number or name
 * Offers two search options
 */
void searchStudent();

/**
 * Advanced search with multiple criteria
 * Supports email, phone, gender, and GPA range search
 */
void searchAdvanced();

/**
 * Update student information
 * Allows updating individual fields
 * @param index Index of student in array
 */
void updateStudent();

/**
 * Delete a student from the system
 * Requires confirmation before deletion
 */
void deleteStudent();

/**
 * Display formatted student details
 * @param s Student structure to display
 */
void displayStudentDetails(Student s);

/**
 * Display student information in table row format
 * @param s Student structure to display
 */
void displayStudentRow(Student s);

/**
 * Display header for student table
 */
void displayStudentHeader();

/* ===== COURSE MANAGEMENT FUNCTIONS ===== */

/**
 * Enroll a student in a course
 * Allows up to MAX_COURSES courses per student
 */
void enrollCourse();

/**
 * Add or update grade for a course
 * Automatically recalculates student GPA
 */
void addGrade();

/**
 * View all courses and grades for a student
 * Displays course ID, name, and grade
 */
void viewStudentCourses();

/* ===== REPORT & STATISTICS FUNCTIONS ===== */

/**
 * Generate comprehensive report of all students
 * Includes roll number, name, email, and GPA
 */
void generateReport();

/**
 * Display top 5 students by GPA
 * Sorts and displays highest performing students
 */
void viewTopStudents();

/**
 * Display students with GPA below 2.0
 * Helps identify at-risk students
 */
void viewFailingStudents();

/**
 * Calculate and display class-wide statistics
 * Including average GPA, pass percentage, etc.
 */
void calculateClassStatistics();

/**
 * View students filtered by GPA range
 * Supports grade filters (A, B, C, D, F)
 */
void viewStudentsByGPA();

/* ===== FILE OPERATIONS ===== */

/**
 * Save all student data to binary file
 * File format: totalStudents followed by Student records
 */
void saveToFile();

/**
 * Load student data from binary file
 * Restores all students and course information
 */
void loadFromFile();

/**
 * Log system activity to log file
 * @param activity Activity description to log
 */
void logActivity(const char *activity);

/* ===== UTILITY FUNCTIONS ===== */

/**
 * Find student index by roll number
 * @param rollNo Roll number to search
 * @return Index in students array, or -1 if not found
 */
int findStudentByRollNo(int rollNo);

/**
 * Find course index for a student
 * @param rollNo Roll number of student
 * @param courseId Course ID to find
 * @return Index in courses array, or -1 if not found
 */
int findCourseByStudentAndId(int rollNo, int courseId);

/**
 * Calculate student's GPA from course grades
 * @param index Index of student in array
 * @return Calculated GPA value
 */
float calculateStudentGPA(int index);

/**
 * Get current system date
 * @param date Buffer to store date string (DD/MM/YYYY)
 */
void getSystemDate(char *date);

/**
 * Clear remaining characters from input buffer
 * Used after scanf to prevent issues with fgets
 */
void clearInputBuffer();

#endif /* STUDENT_MANAGEMENT_H */
