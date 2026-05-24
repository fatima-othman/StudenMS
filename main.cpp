#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

#include "FileManager.h"
#include "Student.h"

const string DATA_FILE = "students_data.txt";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string inputNonEmpty(const string& msg) {
    string s;
    while (true) {
        cout << msg;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Input cannot be empty.\n";
    }
}

int inputInt(const string& msg, int minV, int maxV) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= minV && x <= maxV) {
            clearInput();
            return x;
        }
        cout << "Invalid number.\n";
        clearInput();
    }
}

double inputDouble(const string& msg, double minV, double maxV) {
    double x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= minV && x <= maxV) {
            clearInput();
            return x;
        }
        cout << "Invalid value.\n";
        clearInput();
    }
}

int findById(const vector<Student>& students, const string& id) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (Student::toLower(students[i].getId()) == Student::toLower(id)) return i;
    }
    return -1;
}

void printStudents(const vector<Student>& list) {
    if (list.empty()) {
        cout << "No students found.\n";
        return;
    }

    cout << "ID         Name                      Age  Major             Year  GPA\n";
    cout << "-----------------------------------------------------------------------\n";
    for (int i = 0; i < (int)list.size(); i++) {
        cout << left << setw(11) << list[i].getId()
                  << setw(26) << list[i].getFullName()
                  << setw(5) << list[i].getAge()
                  << setw(18) << list[i].getMajor()
                  << setw(6) << list[i].getYearLevel()
                  << fixed << setprecision(2) << list[i].getGPA() << "\n";
    }
}

void printCourses(const Student& s) {
    const vector<Course>& c = s.getCourses();
    if (c.empty()) {
        cout << "No courses.\n";
        return;
    }

    cout << "Code       Name                           Credits   Grade\n";
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < (int)c.size(); i++) {
        cout << left << setw(10) << c[i].getCode()
                  << setw(30) << c[i].getName()
                  << setw(10) << c[i].getCredits()
                  << fixed << setprecision(2) << c[i].getGrade() << "\n";
    }
}

void addStudent(vector<Student>& students) {
    cout << "\n--- Add Student ---\n";

    string id;
    while (true) {
        id = inputNonEmpty("Student ID: ");
        if (findById(students, id) == -1) break;
        cout << "Duplicate ID is not allowed.\n";
    }

    string name = inputNonEmpty("Full Name: ");
    int age = inputInt("Age (15-100): ", 15, 100);
    string major = inputNonEmpty("Major: ");
    int year = inputInt("Year Level (1-8): ", 1, 8);

    students.push_back(Student(id, name, age, major, year));
    cout << "Student added.\n";
}

void manageCourses(Student& s) {
    while (true) {
        cout << "\n--- Course Menu ---\n";
        cout << "1) Add Course\n2) Remove Course\n3) Update Grade\n4) Show Courses\n5) Back\n";
        int ch = inputInt("Choose: ", 1, 5);

        if (ch == 1) {
            string code = inputNonEmpty("Course code: ");
            string name = inputNonEmpty("Course name: ");
            int credits = inputInt("Credits (1-10): ", 1, 10);
            double grade = inputDouble("Grade (0-100): ", 0, 100);

            if (s.addCourse(Course(code, name, credits, grade))) cout << "Course added.\n";
            else cout << "Course already exists.\n";
        } else if (ch == 2) {
            string code = inputNonEmpty("Course code to remove: ");
            if (s.removeCourse(code)) cout << "Course removed.\n";
            else cout << "Course not found.\n";
        } else if (ch == 3) {
            string code = inputNonEmpty("Course code: ");
            double grade = inputDouble("New grade (0-100): ", 0, 100);
            if (s.updateCourseGrade(code, grade)) cout << "Grade updated.\n";
            else cout << "Course not found.\n";
        } else if (ch == 4) {
            printCourses(s);
            cout << "GPA: " << fixed << setprecision(2) << s.getGPA() << "\n";
        } else {
            break;
        }
    }
}

void searchStudent(const vector<Student>& students) {
    cout << "1) Search by ID\n2) Search by Name\n";
    int ch = inputInt("Choose: ", 1, 2);

    if (ch == 1) {
        string id = inputNonEmpty("Enter ID: ");
        int idx = findById(students, id);
        if (idx == -1) cout << "Not found.\n";
        else {
            vector<Student> one;
            one.push_back(students[idx]);
            printStudents(one);
            printCourses(students[idx]);
        }
    } else {
        string key = Student::toLower(inputNonEmpty("Enter name keyword: "));
        vector<Student> found;
        for (int i = 0; i < (int)students.size(); i++) {
            if (Student::toLower(students[i].getFullName()).find(key) != string::npos) {
                found.push_back(students[i]);
            }
        }
        printStudents(found);
    }
}

void updateStudent(vector<Student>& students) {
    string id = inputNonEmpty("Enter student ID: ");
    int idx = findById(students, id);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "1) Full Name\n2) Age\n3) Major\n4) Year Level\n5) Manage Courses\n";
    int ch = inputInt("Choose: ", 1, 5);

    if (ch == 1) students[idx].setFullName(inputNonEmpty("New full name: "));
    else if (ch == 2) students[idx].setAge(inputInt("New age (15-100): ", 15, 100));
    else if (ch == 3) students[idx].setMajor(inputNonEmpty("New major: "));
    else if (ch == 4) students[idx].setYearLevel(inputInt("New year level (1-8): ", 1, 8));
    else manageCourses(students[idx]);

    cout << "Student updated.\n";
}

void deleteStudent(vector<Student>& students) {
    string id = inputNonEmpty("Enter student ID to delete: ");
    int idx = findById(students, id);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }

    string confirm = inputNonEmpty("Type YES to confirm: ");
    if (confirm == "YES") {
        students.erase(students.begin() + idx);
        cout << "Student deleted.\n";
    } else {
        cout << "Delete canceled.\n";
    }
}

void sortStudents(vector<Student>& students) {
    cout << "1) By ID\n2) By Name\n3) By GPA (Desc)\n4) By Major\n";
    int ch = inputInt("Choose sort type: ", 1, 4);

    if (ch == 1) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return Student::toLower(a.getId()) < Student::toLower(b.getId());
        });
    } else if (ch == 2) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return Student::toLower(a.getFullName()) < Student::toLower(b.getFullName());
        });
    } else if (ch == 3) {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return a.getGPA() > b.getGPA();
        });
    } else {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return Student::toLower(a.getMajor()) < Student::toLower(b.getMajor());
        });
    }

    cout << "Sorted successfully.\n";
}

void report(const vector<Student>& students) {
    cout << "\n--- Report ---\n";
    cout << "Total students: " << students.size() << "\n";

    if (!students.empty()) {
        double sum = 0.0;
        for (int i = 0; i < (int)students.size(); i++) sum += students[i].getGPA();
        cout << "Average GPA: " << fixed << setprecision(2) << (sum / students.size()) << "\n";
    }
}

void topStudents(const vector<Student>& students) {
    if (students.empty()) {
        cout << "No students available.\n";
        return;
    }

    vector<Student> temp = students;
    sort(temp.begin(), temp.end(), [](const Student& a, const Student& b) {
        return a.getGPA() > b.getGPA();
    });

    int n = min(5, (int)temp.size());
    vector<Student> top(temp.begin(), temp.begin() + n);
    printStudents(top);
}

void byMajor(const vector<Student>& students) {
    string major = Student::toLower(inputNonEmpty("Enter major: "));
    vector<Student> filtered;

    for (int i = 0; i < (int)students.size(); i++) {
        if (Student::toLower(students[i].getMajor()) == major) filtered.push_back(students[i]);
    }

    printStudents(filtered);
}

int main() {
    vector<Student> students;

    if (FileManager::loadStudents(students, DATA_FILE)) {
        cout << "Data loaded. Students count: " << students.size() << "\n";
    } else {
        cout << "No data file found. Starting empty system.\n";
    }

    while (true) {
        cout << "\n===== Student Management System =====\n";
        cout << "1) Add Student\n";
        cout << "2) View All Students\n";
        cout << "3) Search Student\n";
        cout << "4) Update Student\n";
        cout << "5) Delete Student\n";
        cout << "6) Sort Students\n";
        cout << "7) Report\n";
        cout << "8) Top Students\n";
        cout << "9) Students By Major\n";
        cout << "10) Count Students\n";
        cout << "11) Save\n";
        cout << "12) Exit\n";

        int choice = inputInt("Enter choice (1-12): ", 1, 12);

        if (choice == 1) addStudent(students);
        else if (choice == 2) printStudents(students);
        else if (choice == 3) searchStudent(students);
        else if (choice == 4) updateStudent(students);
        else if (choice == 5) deleteStudent(students);
        else if (choice == 6) sortStudents(students);
        else if (choice == 7) report(students);
        else if (choice == 8) topStudents(students);
        else if (choice == 9) byMajor(students);
        else if (choice == 10) cout << "Total students: " << students.size() << "\n";
        else if (choice == 11) {
            if (FileManager::saveStudents(students, DATA_FILE)) cout << "Data saved successfully.\n";
            else cout << "Could not save file.\n";
        }
        else {
            if (FileManager::saveStudents(students, DATA_FILE)) cout << "Data saved. Goodbye.\n";
            else cout << "Goodbye (save failed).\n";
            break;
        }
    }

    return 0;
}

