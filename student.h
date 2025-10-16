#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
#include <vector>

// College class declaration
class College {
public:
    std::string name, location;
};

// DateOfBirth class declaration
class DateOfBirth {
public:
    int day, month, year;
};

// Student class declaration
class Student {
private:
    static int studentCount; // Static member to count objects
    std::string course;
    struct semesterOutcome {
        std::vector<double> marks;
        std::vector<int> credit_units;
    } outcome;
    int semester;
    double GPA, CGPA, Total_CUs;

public:
    std::string name;
    std::string regNumber;
    College college;
    DateOfBirth date_of_birth;

    // Constructor
    Student();

    // Getters and Setters
    std::string getCourse() const;
    void setCourse(const std::string& course);

    std::vector<double> getMarks() const;
    void setMarks(const std::vector<double>& marks);

    void setSemester(int semester);
    int getSemester() const;

    double getGPA() const;
    void setGPA(double GPA);

    double getCGPA() const;
    void setCGPA(double CGPA);

    double getTotal_CUs() const;
    void setTotal_CUs(double Total_CUs);

    // Static function to get the count of students
    static int getStudentCount();
};

#endif
