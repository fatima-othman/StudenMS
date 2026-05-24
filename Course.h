#ifndef COURSE_H
#define COURSE_H

#include <string>

using namespace std;

class Course {
private:
    string code;
    string name;
    int credits;
    double grade;

public:
    Course() {
        code = "";
        name = "";
        credits = 3;
        grade = 0.0;
    }

    Course(const string& codeValue, const string& nameValue, int creditsValue, double gradeValue) {
        code = codeValue;
        name = nameValue;
        credits = creditsValue;
        grade = gradeValue;
    }

    string getCode() const { return code; }
    string getName() const { return name; }
    int getCredits() const { return credits; }
    double getGrade() const { return grade; }

    void setCode(const string& value) { code = value; }
    void setName(const string& value) { name = value; }
    void setCredits(int value) { credits = value; }
    void setGrade(double value) { grade = value; }

    double getGradePoint() const {
        if (grade >= 90) return 4.0;
        if (grade >= 85) return 3.7;
        if (grade >= 80) return 3.3;
        if (grade >= 75) return 3.0;
        if (grade >= 70) return 2.7;
        if (grade >= 65) return 2.3;
        if (grade >= 60) return 2.0;
        if (grade >= 55) return 1.7;
        if (grade >= 50) return 1.0;
        return 0.0;
    }
};

#endif
