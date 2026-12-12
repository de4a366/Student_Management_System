#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    static const int MAX_COURSES = 20;
    string name;
    string courses[MAX_COURSES];
    int courseCount;

public:
    Student() : name(""), courseCount(0) {}

    Student(string studentName)
        : name(studentName), courseCount(0) {}

    string getName() const {
        return name;
    }

    int findCourseIndex(const string& courseName) const {
        for (int i = 0; i < courseCount; i++) {
            if (courses[i] == courseName) {
                return i;
            }
        }
        return -1;
    }

    bool addCourse(const string& courseName) {
        if (courseCount >= MAX_COURSES) {
            return false;
        }
        if (findCourseIndex(courseName) != -1) {
            return false;
        }
        courses[courseCount] = courseName;
        courseCount++;
        return true;
    }

    bool deleteCourse(const string& courseName) {
        int idx = findCourseIndex(courseName);
        if (idx == -1) {
            return false;
        }
        for (int i = idx; i < courseCount - 1; i++) {
            courses[i] = courses[i + 1];
        }
        courseCount--;
        return true;
    }

    void display() const {
        cout << "Student: " << name << "\n";
        cout << "  Courses: ";
        if (courseCount == 0) {
            cout << "None";
        } else {
            for (int i = 0; i < courseCount; i++) {
                cout << courses[i];
                if (i < courseCount - 1) {
                    cout << ", ";
                }
            }
        }
        cout << "\n";
    }
};

class StudentManagementSystem {
private:
    static const int MAX_STUDENTS = 100;
    Student students[MAX_STUDENTS];
    int studentCount;

    int findStudentIndexByName(const string& name) const {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getName() == name) {
                return i;
            }
        }
        return -1;
    }

    void showMenu() const {
        cout << "\n=== Student Management System ===\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Add Course to Student\n";
        cout << "4. Delete Course from Student\n";
        cout << "5. Display All Students\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";
    }

    void addStudent() {
        if (studentCount >= MAX_STUDENTS) {
            cout << "Student list is full.\n";
            return;
        }

        string name;
        cout << "Enter student name: ";
        cin >> name;

        if (findStudentIndexByName(name) != -1) {
            cout << "Student already exists.\n";
            return;
        }

        students[studentCount] = Student(name);
        studentCount++;
        cout << "Student \"" << name << "\" added.\n";
    }

    void deleteStudent() {
        string name;
        cout << "Enter student name: ";
        cin >> name;

        int idx = findStudentIndexByName(name);
        if (idx == -1) {
            cout << "Student not found.\n";
            return;
        }

        for (int i = idx; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        cout << "Student \"" << name << "\" deleted.\n";
    }

    void addCourseToStudent() {
        string name;
        string courseName;

        cout << "Enter student name: ";
        cin >> name;

        int idx = findStudentIndexByName(name);
        if (idx == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter course name: ";
        getline(cin>> ws, courseName) ;

        if (students[idx].addCourse(courseName)) {
            cout << "Course \"" << courseName << "\" added to " << students[idx].getName() << ".\n";
        } else {
            cout << "Could not add course (duplicate or limit reached).\n";
        }
    }

    void deleteCourseFromStudent() {
        string name;
        string courseName;

        cout << "Enter student name: ";
        cin >> name;

        int idx = findStudentIndexByName(name);
        if (idx == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter course name to delete: ";
        cin >> courseName;

        if (students[idx].deleteCourse(courseName)) {
            cout << "Course \"" << courseName << "\" removed.\n";
        } else {
            cout << "Course not found for this student.\n";
        }
    }

    void displayAllStudents() const {
        if (studentCount == 0) {
            cout << "No students found.\n";
            return;
        }

        for (int i = 0; i < studentCount; i++) {
            students[i].display();
        }
    }

public:
    StudentManagementSystem() : studentCount(0) {}

    void run() {
        int choice;
        while (true) {
            showMenu();
            cin >> choice;

            if (choice == 1) {
                addStudent();
            } else if (choice == 2) {
                deleteStudent();
            } else if (choice == 3) {
                addCourseToStudent();
            } else if (choice == 4) {
                deleteCourseFromStudent();
            } else if (choice == 5) {
                displayAllStudents();
            } else if (choice == 6) {
                cout << "Goodbye!\n";
                break;
            } else {
                cout << "Invalid option.\n";
            }
        }
    }
};

int main() 
{
    StudentManagementSystem sms;
    sms.run();
    return 0;
}