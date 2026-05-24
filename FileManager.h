#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "Student.h"

using namespace std;

class FileManager {
private:
    static vector<string> split(const string& line, char delimiter) {
        vector<string> parts;
        stringstream ss(line);
        string item;
        while (getline(ss, item, delimiter)) {
            parts.push_back(item);
        }
        return parts;
    }

public:
    static bool saveStudents(const vector<Student>& students, const string& fileName) {
        ofstream out(fileName);
        if (!out) return false;

        for (int i = 0; i < (int)students.size(); i++) {
            out << "S|" << students[i].getId() << "|" << students[i].getFullName() << "|"
                << students[i].getAge() << "|" << students[i].getMajor() << "|"
                << students[i].getYearLevel() << "|" << students[i].getGPA() << "\n";

            const vector<Course>& courses = students[i].getCourses();
            for (int j = 0; j < (int)courses.size(); j++) {
                out << "C|" << courses[j].getCode() << "|" << courses[j].getName() << "|"
                    << courses[j].getCredits() << "|" << courses[j].getGrade() << "\n";
            }

            out << "END\n";
        }

        return true;
    }

    static bool loadStudents(vector<Student>& students, const string& fileName) {
        ifstream in(fileName);
        if (!in) return false;

        students.clear();
        string line;
        Student current;
        bool inStudent = false;

        while (getline(in, line)) {
            if (line == "END") {
                if (inStudent) {
                    current.calculateGPA();
                    students.push_back(current);
                    inStudent = false;
                }
                continue;
            }

            vector<string> p = split(line, '|');
            if (p.empty()) continue;

            if (p[0] == "S" && p.size() >= 6) {
                current = Student(p[1], p[2], stoi(p[3]), p[4], stoi(p[5]));
                inStudent = true;
            } else if (p[0] == "C" && p.size() >= 5 && inStudent) {
                current.addCourse(Course(p[1], p[2], stoi(p[3]), stod(p[4])));
            }
        }

        return true;
    }
};

#endif
