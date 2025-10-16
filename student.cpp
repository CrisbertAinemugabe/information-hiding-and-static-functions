#include "student.h"
#include <limits>

// Initialize static member
int Student::studentCount = 0;

// Constructor with initialization list
Student::Student() : GPA(0.0), CGPA(0.0), Total_CUs(0.0), semester(1) {
    ++studentCount;
    std::cout << "Student's name:" << std::endl;
    getline(std::cin >> std::ws, name);

    // Day, month, and year of birth with input validation
    while (true) {
        std::cout << "\nDay of birth: (1-31):" << std::endl;
        std::cin >> date_of_birth.day;
        if (std::cin.fail() || date_of_birth.day < 1 || date_of_birth.day > 31) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your input isn't valid. Please enter a day between 1 and 31." << std::endl;
        } else {
            break;
        }
    }
    while (true) {
        std::cout << "Month of birth: (1-12):" << std::endl;
        std::cin >> date_of_birth.month;
        if (std::cin.fail() || date_of_birth.month < 1 || date_of_birth.month > 12) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your input isn't valid. Please enter a month between 1 and 12." << std::endl;
        } else {
            break;
        }
    }
    while (true) {
        std::cout << "Year of birth: (1900-2024):" << std::endl;
        std::cin >> date_of_birth.year;
        if (std::cin.fail() || date_of_birth.year < 1900 || date_of_birth.year > 2024) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your input isn't valid. Please enter a year between 1900 and 2024." << std::endl;
        } else {
            break;
        }
    }

    std::cout << "\nRegistration number:" << std::endl;
    std::cin >> regNumber;
    
    std::cout << "\nCollege name:" << std::endl;
    getline(std::cin >> std::ws, college.name);
    std::cout << "College location:" << std::endl;
    getline(std::cin >> std::ws, college.location);

    std::cout << "\nCourse:" << std::endl;
    std::string course;
    std::cin >> course;
    setCourse(course);

    while (true) {
        std::cout << "\nCurrent semester (1-8):" << std::endl;
        int sem;
        std::cin >> sem;
        if (std::cin.fail() || sem < 1 || sem > 8) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Your input isn't valid. Please enter a semester between 1 and 8." << std::endl;
        } else {
            setSemester(sem);
            break;
        }
    }
}

// Static function implementation
int Student::getStudentCount() {
    return studentCount;
}

// Implement other getters and setters
std::string Student::getCourse() const { return course; }
void Student::setCourse(const std::string& course) { this->course = course; }

std::vector<double> Student::getMarks() const { return outcome.marks; }
void Student::setMarks(const std::vector<double>& marks) { this->outcome.marks = marks; }

void Student::setSemester(int semester) { this->semester = semester; }
int Student::getSemester() const { return semester; }

double Student::getGPA() const { return GPA; }
void Student::setGPA(double GPA) { this->GPA = GPA; }

double Student::getCGPA() const { return CGPA; }
void Student::setCGPA(double CGPA) { this->CGPA = CGPA; }

double Student::getTotal_CUs() const { return Total_CUs; }
void Student::setTotal_CUs(double Total_CUs) { this->Total_CUs = Total_CUs; }
