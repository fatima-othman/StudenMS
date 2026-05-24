#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <vector>
#include "Course.h"

using namespace std;

class Student {
private:
    string id;
    string fullName;
    int age;
    string major;
    int yearLevel;
    vector<Course> courses;
    double gpa;

public:
    Student() {
        id = "";
        fullName = "";
        age = 18;
        major = "";
        yearLevel = 1;
        gpa = 0.0;
    }

    Student(const string& idValue, const string& fullNameValue, int ageValue, const string& majorValue, int yearLevelValue) {
        id = idValue;
        fullName = fullNameValue;
        age = ageValue;
        major = majorValue;
        yearLevel = yearLevelValue;
        gpa = 0.0;
    }

    string getId() const { return id; }
    string getFullName() const { return fullName; }
    int getAge() const { return age; }
    string getMajor() const { return major; }
    int getYearLevel() const { return yearLevel; }
    double getGPA() const { return gpa; }
    const vector<Course>& getCourses() const { return courses; }

    void setFullName(const string& value) { fullName = value; }
    void setAge(int value) { age = value; }
    void setMajor(const string& value) { major = value; }
    void setYearLevel(int value) { yearLevel = value; }

    bool addCourse(const Course& course) {
        for (int i = 0; i < (int)courses.size(); i++) {
            if (toLower(courses[i].getCode()) == toLower(course.getCode())) return false;
        }
        courses.push_back(course);
        calculateGPA();
        return true;
    }

    bool removeCourse(const string& courseCode) {
        for (int i = 0; i < (int)courses.size(); i++) {
            if (toLower(courses[i].getCode()) == toLower(courseCode)) {
                courses.erase(courses.begin() + i);
                calculateGPA();
                return true;
            }
        }
        return false;
    }

    bool updateCourseGrade(const string& courseCode, double grade) {
        for (int i = 0; i < (int)courses.size(); i++) {
            if (toLower(courses[i].getCode()) == toLower(courseCode)) {
                courses[i].setGrade(grade);
                calculateGPA();
                return true;
            }
        }
        return false;
    }

    void calculateGPA() {
        if (courses.empty()) {
            gpa = 0.0;
            return;
        }

        double totalPoints = 0.0;
        int totalCredits = 0;

        for (int i = 0; i < (int)courses.size(); i++) {
            totalPoints += courses[i].getGradePoint() * courses[i].getCredits();
            totalCredits += courses[i].getCredits();
        }

        gpa = (totalCredits == 0) ? 0.0 : totalPoints / totalCredits;
    }

    static string toLower(string text) {
        for (char& ch : text) {
            if (ch >= 'A' && ch <= 'Z') ch = ch + 32;
        }
        return text;
    }
};

#endif
