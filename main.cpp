#include "student.h"
#include <iostream>
#include <ctime>
#include <limits>
#include <vector>

void track_current_sem(Student& student_1);
double grade_semester(Student& student_1);

int main() {
    char choice;

    do {
        // Dynamically allocate a Student object
        Student* student_1 = new Student();

        std::cout << "Number of students created: " << Student::getStudentCount() << std::endl;

        // Calculate age
        time_t now = time(0);
        tm* ltm = localtime(&now);
        int years = (1900 + ltm->tm_year) - student_1->date_of_birth.year;
        int months = (1 + ltm->tm_mon) - student_1->date_of_birth.month;
        int days = ltm->tm_mday - student_1->date_of_birth.day;

        if (months < 0 || (months == 0 && days < 0)) {
            years--;
            months += 12;
        }
        if (days < 0) {
            months--;
            days += 30;
        }

        std::cout << "\nStudent's age: " << years << " years, " << months << " months, and " << days << " days" << std::endl;

        track_current_sem(*student_1); // Pass the dereferenced pointer to the function

        // Free the dynamically allocated memory
        delete student_1;

        // Ask the user if they want to create another student
        std::cout << "\nDo you want to create another student? (y/n): ";
        std::cin >> choice;

        // Clear input buffer in case of invalid input
        while (std::cin.fail() || (choice != 'y' && choice != 'n')) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please enter 'y' or 'n': ";
            std::cin >> choice;
        }

    } while (choice == 'y');

    return 0;
}

void track_current_sem(Student& student_1) {
    double totalGPA = 0;
    for (int i = 1; i <= student_1.getSemester(); i++) {
        std::cout << "Grading for semester " << i << std::endl;
        double semesterGPA = grade_semester(student_1);
        totalGPA += semesterGPA;
        student_1.setGPA(semesterGPA);
    }

    double cgpa = totalGPA / student_1.getSemester();
    student_1.setCGPA(cgpa);

    std::cout << "\nThe student's semester " << student_1.getSemester() << " CGPA is: " << student_1.getCGPA() << std::endl;
}

double grade_semester(Student& student_1) {
    int num_course_units, credit_unit;
    std::cout << "\nNumber of course units: (1-6)" << std::endl;
    while (true) {
        std::cin >> num_course_units;
        // Validate input
        if (std::cin.fail() || num_course_units < 1 || num_course_units > 6) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your input isn't valid. Please enter a number between 1 and 6." << std::endl;
        } else {
            break; // Exit the loop if input is acceptable
        }
    }

    std::vector<int> grade_point(num_course_units);
    std::vector<double> GP_times_CU(num_course_units);
    double mark, semester_CU = 0, total_GP_times_CU = 0, gpa;

    for (int i = 0; i < num_course_units; i++) {
        std::cout << "Marks for course unit " << i + 1 << " (0-100):" << std::endl;
        while (true) {
            std::cin >> mark;
            // Validate input
            if (std::cin.fail() || mark < 0 || mark > 100) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "\nYour input isn't valid. Please enter a number between 0 and 100." << std::endl;
            } else {
                break; // Exit the loop if input is acceptable
            }
        }
        std::vector<double> marks = student_1.getMarks();
        marks.push_back(mark);
        student_1.setMarks(marks);

        // Capture Credit Units
        std::cout << "Credit units for course unit (3-5) " << i + 1 << ":" << std::endl;
        while (true) {
            std::cin >> credit_unit;
            // Validate input
            if (std::cin.fail() || credit_unit < 3 || credit_unit > 5) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "\nYour input isn't valid. Please enter a number between 3 and 5." << std::endl;
            } else {
                break; // Exit the loop if input is acceptable
            }
        }

        // Obtain grade point for every mark entered
        if (mark >= 90) {
            grade_point[i] = 5.0;
        } else if (mark >= 80) {
            grade_point[i] = 4.5;
        } else if (mark >= 75) {
            grade_point[i] = 4.0;
        } else if (mark >= 70) {
            grade_point[i] = 3.5;
        } else if (mark >= 60) {
            grade_point[i] = 3.0;
        } else if (mark >= 50) {
            grade_point[i] = 2.0;
        } else {
            grade_point[i] = 0.0; // for marks below 50
        }

        // Calculate GP times CU for each course unit
        GP_times_CU[i] = grade_point[i] * credit_unit;
        // Accumulate total GP times CU for each semester
        total_GP_times_CU += GP_times_CU[i];
        // Accumulate total credit units for each semester
        semester_CU += credit_unit;
    }

    // Calculate GPA
    if (semester_CU > 0) {
        gpa = total_GP_times_CU / semester_CU;
    } else {
        gpa = 0; // Avoid division by zero
    }
    std::cout << "\nThe semester's GPA: " << gpa << std::endl;
    return gpa;
}
