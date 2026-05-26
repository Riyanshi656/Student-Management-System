#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Student {
public:
    int rollNo;
    string name;
    float marks;

    void addStudent() {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Marks: ";
        cin >> marks;

        ofstream file("students.txt", ios::app);

        file << rollNo << endl;
        file << name << endl;
        file << marks << endl;

        file.close();

        cout << "\nStudent Record Added Successfully!\n";
    }

    void displayStudents() {
        ifstream file("students.txt");

        if (!file) {
            cout << "\nNo Records Found!\n";
            return;
        }

        cout << "\n--- Student Records ---\n";

        while (file >> rollNo) {
            file.ignore();

            getline(file, name);

            file >> marks;

            cout << "\nRoll No: " << rollNo;
            cout << "\nName: " << name;
            cout << "\nMarks: " << marks << endl;
        }

        file.close();
    }

    void searchStudent() {
        int r;
        bool found = false;

        cout << "\nEnter Roll Number to Search: ";
        cin >> r;

        ifstream file("students.txt");

        while (file >> rollNo) {
            file.ignore();

            getline(file, name);

            file >> marks;

            if (rollNo == r) {
                cout << "\nStudent Found!";
                cout << "\nRoll No: " << rollNo;
                cout << "\nName: " << name;
                cout << "\nMarks: " << marks << endl;

                found = true;
                break;
            }
        }

        if (!found) {
            cout << "\nStudent Not Found!\n";
        }

        file.close();
    }

    void deleteStudent() {
        int r;
        bool found = false;

        cout << "\nEnter Roll Number to Delete: ";
        cin >> r;

        ifstream file("students.txt");
        ofstream temp("temp.txt");

        while (file >> rollNo) {
            file.ignore();

            getline(file, name);

            file >> marks;

            if (rollNo != r) {
                temp << rollNo << endl;
                temp << name << endl;
                temp << marks << endl;
            } else {
                found = true;
            }
        }

        file.close();
        temp.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (found)
            cout << "\nRecord Deleted Successfully!\n";
        else
            cout << "\nStudent Not Found!\n";
    }
};

int main() {
    Student s;
    int choice;

    do {
        cout << "\n====== STUDENT MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                s.addStudent();
                break;

            case 2:
                s.displayStudents();
                break;

            case 3:
                s.searchStudent();
                break;

            case 4:
                s.deleteStudent();
                break;

            case 5:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
