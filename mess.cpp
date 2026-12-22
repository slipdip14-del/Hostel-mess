#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

struct Student {
    int id;
    string name;
    string room;
    int bill;
    int paid;
};

Student s[100];
int total = 0;

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void heading(string title) {
    system("cls");
    color(11);
    cout << "====================================\n";
    cout << "   MessMate - Hostel B (UET KSK)\n";
    cout << "====================================\n";
    color(14);
    cout << title << "\n\n";
    color(7);
}

string readText(string msg) {
    string text = "";
    while (text == "") {
        cout << msg;
        if (!getline(cin, text)) exit(0);
    }
    return text;
}

int readNumber(string msg) {
    while (true) {
        string text = readText(msg);
        if (text.length() < 6 && text.find_first_not_of("0123456789") == string::npos)
            return stoi(text);
        cout << "Enter a valid number.\n";
    }
}

void saveData() {
    ofstream file("students.txt");
    for (int i = 0; i < total; i++) {
        file << s[i].id << endl;
        file << s[i].name << endl;
        file << s[i].room << endl;
        file << s[i].bill << endl;
        file << s[i].paid << endl;
    }
}

void loadData() {
    ifstream file("students.txt");
    string line;
    while (total < 100 && getline(file, line)) {
        s[total].id = stoi(line);
        getline(file, s[total].name);
        getline(file, s[total].room);
        getline(file, line);
        s[total].bill = stoi(line);
        getline(file, line);
        s[total].paid = stoi(line);
        total++;
    }
}

void showStudent(int i) {
    cout << "ID: " << s[i].id << "  Name: " << s[i].name << "  Room: " << s[i].room;
    cout << "  Bill: " << s[i].bill << "  Paid: " << s[i].paid;
    cout << "  Due: " << s[i].bill - s[i].paid << endl;
}

int searchStudent() {
    int id = readNumber("Enter student ID: ");
    for (int i = 0; i < total; i++) {
        if (s[i].id == id) {
            showStudent(i);
            return i;
        }
    }
    cout << "Student not found.\n";
    return -1;
}

void addStudent() {
    if (total == 100) {
        cout << "List is full.\n";
        return;
    }
    if (total == 0)
        s[total].id = 1;
    else
        s[total].id = s[total - 1].id + 1;
    s[total].name = readText("Name: ");
    s[total].room = readText("Room: ");
    s[total].bill = 0;
    s[total].paid = 0;
    cout << "Student added. ID is " << s[total].id << endl;
    total++;
    saveData();
}

void viewStudents() {
    if (total == 0)
        cout << "No students yet.\n";
    for (int i = 0; i < total; i++)
        showStudent(i);
}

void updateStudent() {
    int i = searchStudent();
    if (i == -1) return;
    s[i].name = readText("New name: ");
    s[i].room = readText("New room: ");
    saveData();
    cout << "Record updated.\n";
}

void deleteStudent() {
    int i = searchStudent();
    if (i == -1) return;
    if (readText("Delete? (y/n): ") != "y") return;
    for (int j = i; j < total - 1; j++)
        s[j] = s[j + 1];
    total--;
    saveData();
    cout << "Record deleted.\n";
}

void addMeal() {
    int i = searchStudent();
    if (i == -1) return;
    s[i].bill += readNumber("Meal price: ");
    saveData();
    cout << "Meal added to bill.\n";
}

void payBill() {
    int i = searchStudent();
    if (i == -1) return;
    int amount = readNumber("Amount paid: ");
    if (amount > s[i].bill - s[i].paid) {
        cout << "Amount is more than due.\n";
        return;
    }
    s[i].paid += amount;
    saveData();
    cout << "Payment saved.\n";
}

int main() {
    heading("ADMIN LOGIN");
    while (readText("Password: ") != "admin123")
        cout << "Wrong password.\n";

    loadData();
    int choice;
    do {
        heading("MAIN MENU");
        cout << "1. Add student\n2. View students\n3. Search student\n4. Update student\n";
        cout << "5. Delete student\n6. Add meal\n7. Pay bill\n0. Exit\n\n";
        choice = readNumber("Enter choice: ");
        heading("MessMate");

        switch (choice) {
        case 1: addStudent(); break;
        case 2: viewStudents(); break;
        case 3: searchStudent(); break;
        case 4: updateStudent(); break;
        case 5: deleteStudent(); break;
        case 6: addMeal(); break;
        case 7: payBill(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }
        if (choice != 0) system("pause");
    } while (choice != 0);
    return 0;
}