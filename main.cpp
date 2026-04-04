#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

class Student {
private:
    string regNo;
    string name;
    int cat1;
    int cat2;
    int fat;
    int total;
    double average;
    string grade;

public:
    Student() : regNo(""), name(""), cat1(0), cat2(0), fat(0), total(0), average(0.0), grade("Fail") {}

    Student(const string &regNo, const string &name, int cat1, int cat2, int fat)
        : regNo(regNo), name(name), cat1(cat1), cat2(cat2), fat(fat), total(0), average(0.0), grade("Fail") {
        computeTotal();
        computeAverage();
        computeGrade();
    }

    void computeTotal() {
        total = cat1 + cat2 + fat;
    }

    void computeAverage() {
        average = total / 3.0;
    }

    void computeGrade() {
        if (average >= 85)
            grade = "A";
        else if (average >= 70)
            grade = "B";
        else if (average >= 50)
            grade = "C";
        else
            grade = "Fail";
    }

    void updateMarks(int newCat1, int newCat2, int newFat) {
        cat1 = newCat1;
        cat2 = newCat2;
        fat = newFat;
        computeTotal();
        computeAverage();
        computeGrade();
    }

    void display() const {
        cout << left << setw(12) << regNo
             << setw(22) << name
             << setw(8) << cat1
             << setw(8) << cat2
             << setw(8) << fat
             << setw(10) << total
             << setw(10) << fixed << setprecision(2) << average
             << setw(8) << grade << "\n";
    }

    // Getters
    string getRegNo() const { return regNo; }
    string getName() const { return name; }
    int getCat1() const { return cat1; }
    int getCat2() const { return cat2; }
    int getFat() const { return fat; }
    int getTotal() const { return total; }
    double getAverage() const { return average; }
    string getGrade() const { return grade; }
};

class StudentManager {
private:
    vector<Student> students;
    string fileName;

    bool isValidMark(int mark) const {
        return mark >= 0 && mark <= 100;
    }

    bool regNoExists(const string &regNo) const {
        for (const auto &student : students) {
            if (student.getRegNo() == regNo) {
                return true;
            }
        }
        return false;
    }

    int findStudentIndexByRegNo(const string &regNo) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getRegNo() == regNo) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    int inputMark(const string &label) {
        int mark;
        while (true) {
            cout << "Enter " << label << " marks (0-100): ";
            if (!(cin >> mark)) {
                cout << "Invalid input. Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            if (!isValidMark(mark)) {
                cout << "Marks must be between 0 and 100. Try again.\n";
                continue;
            }
            break;
        }
        return mark;
    }

    string trim(const string &s) const {
        size_t start = s.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            return "";
        }
        size_t end = s.find_last_not_of(" \t\r\n");
        return s.substr(start, end - start + 1);
    }

public:
    StudentManager(const string &fileName = "students.txt") : fileName(fileName) {
        loadFromFile();
    }

    void loadFromFile() {
        students.clear();

        ifstream fin(fileName);
        if (!fin.is_open()) {
            // Not a fatal error; file may not exist on first run.
            cout << "Info: Could not open " << fileName << " for reading. Starting with empty records.\n";
            return;
        }

        string line;
        int lineNo = 0;
        while (getline(fin, line)) {
            ++lineNo;
            if (trim(line).empty()) {
                continue;
            }

            string regNo, name, cat1Str, cat2Str, fatStr;
            stringstream ss(line);

            if (!getline(ss, regNo, ',') || !getline(ss, name, ',') ||
                !getline(ss, cat1Str, ',') || !getline(ss, cat2Str, ',') ||
                !getline(ss, fatStr)) {
                cout << "Warning: Skipping invalid line " << lineNo << " in file.\n";
                continue;
            }

            regNo = trim(regNo);
            name = trim(name);
            cat1Str = trim(cat1Str);
            cat2Str = trim(cat2Str);
            fatStr = trim(fatStr);

            try {
                int cat1 = stoi(cat1Str);
                int cat2 = stoi(cat2Str);
                int fat = stoi(fatStr);

                if (regNo.empty() || name.empty() || !isValidMark(cat1) || !isValidMark(cat2) || !isValidMark(fat)) {
                    cout << "Warning: Skipping invalid data at line " << lineNo << " in file.\n";
                    continue;
                }

                if (regNoExists(regNo)) {
                    cout << "Warning: Duplicate RegNo " << regNo << " found in file. Keeping first, skipping duplicate.\n";
                    continue;
                }

                students.emplace_back(regNo, name, cat1, cat2, fat);
            } catch (...) {
                cout << "Warning: Non-numeric marks at line " << lineNo << ". Skipping line.\n";
            }
        }

        fin.close();
    }

    void saveToFile() const {
        ofstream fout(fileName);
        if (!fout.is_open()) {
            cout << "Error: Could not open " << fileName << " for writing.\n";
            return;
        }

        for (const auto &student : students) {
            fout << student.getRegNo() << ","
                 << student.getName() << ","
                 << student.getCat1() << ","
                 << student.getCat2() << ","
                 << student.getFat() << "\n";
        }

        fout.close();
    }

    void addStudent() {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string regNo, name;
        cout << "Enter RegNo: ";
        getline(cin, regNo);
        regNo = trim(regNo);

        if (regNo.empty()) {
            cout << "RegNo cannot be empty.\n";
            return;
        }

        if (regNoExists(regNo)) {
            cout << "Duplicate RegNo not allowed. Student already exists.\n";
            return;
        }

        cout << "Enter Name: ";
        getline(cin, name);
        name = trim(name);

        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        int cat1 = inputMark("CAT1");
        int cat2 = inputMark("CAT2");
        int fat = inputMark("FAT");

        students.emplace_back(regNo, name, cat1, cat2, fat);
        saveToFile();

        cout << "Student added successfully.\n";
    }

    void searchStudent() const {
        if (students.empty()) {
            cout << "No student records available.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string regNo;
        cout << "Enter RegNo to search: ";
        getline(cin, regNo);
        regNo = trim(regNo);

        int index = findStudentIndexByRegNo(regNo);
        if (index == -1) {
            cout << "Student with RegNo " << regNo << " not found.\n";
            return;
        }

        cout << "\nStudent Found:\n";
        cout << left << setw(12) << "RegNo"
             << setw(22) << "Name"
             << setw(8) << "CAT1"
             << setw(8) << "CAT2"
             << setw(8) << "FAT"
             << setw(10) << "Total"
             << setw(10) << "Average"
             << setw(8) << "Grade" << "\n";
        cout << string(86, '-') << "\n";
        students[index].display();
    }

    void updateStudent() {
        if (students.empty()) {
            cout << "No student records available to update.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string regNo;
        cout << "Enter RegNo to update: ";
        getline(cin, regNo);
        regNo = trim(regNo);

        int index = findStudentIndexByRegNo(regNo);
        if (index == -1) {
            cout << "Student with RegNo " << regNo << " not found.\n";
            return;
        }

        cout << "Updating marks for " << students[index].getName() << " (" << regNo << ")\n";

        int cat1 = inputMark("CAT1");
        int cat2 = inputMark("CAT2");
        int fat = inputMark("FAT");

        students[index].updateMarks(cat1, cat2, fat);
        saveToFile();

        cout << "Student marks updated successfully.\n";
    }

    void deleteStudent() {
        if (students.empty()) {
            cout << "No student records available to delete.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string regNo;
        cout << "Enter RegNo to delete: ";
        getline(cin, regNo);
        regNo = trim(regNo);

        int index = findStudentIndexByRegNo(regNo);
        if (index == -1) {
            cout << "Student with RegNo " << regNo << " not found.\n";
            return;
        }

        cout << "Are you sure you want to delete " << students[index].getName() << " (" << regNo << ")? (Y/N): ";
        char choice;
        cin >> choice;

        if (choice == 'Y' || choice == 'y') {
            students.erase(students.begin() + index);
            saveToFile();
            cout << "Student record deleted successfully.\n";
        } else {
            cout << "Delete operation cancelled.\n";
        }
    }

    void displayAllStudents() const {
        if (students.empty()) {
            cout << "No student records available.\n";
            return;
        }

        cout << "\nAll Student Records:\n";
        cout << left << setw(12) << "RegNo"
             << setw(22) << "Name"
             << setw(8) << "CAT1"
             << setw(8) << "CAT2"
             << setw(8) << "FAT"
             << setw(10) << "Total"
             << setw(10) << "Average"
             << setw(8) << "Grade" << "\n";
        cout << string(86, '-') << "\n";

        for (const auto &student : students) {
            student.display();
        }
    }

    void showTopper() const {
        if (students.empty()) {
            cout << "No student records available.\n";
            return;
        }

        int maxTotal = students[0].getTotal();
        for (const auto &student : students) {
            maxTotal = max(maxTotal, student.getTotal());
        }

        cout << "\nTopper(s) - Highest Total: " << maxTotal << "\n";
        cout << left << setw(12) << "RegNo"
             << setw(22) << "Name"
             << setw(8) << "CAT1"
             << setw(8) << "CAT2"
             << setw(8) << "FAT"
             << setw(10) << "Total"
             << setw(10) << "Average"
             << setw(8) << "Grade" << "\n";
        cout << string(86, '-') << "\n";

        for (const auto &student : students) {
            if (student.getTotal() == maxTotal) {
                student.display();
            }
        }
    }

    void showClassStatistics() const {
        if (students.empty()) {
            cout << "No student records available.\n";
            return;
        }

        int highest = students[0].getTotal();
        int lowest = students[0].getTotal();
        double sum = 0.0;

        for (const auto &student : students) {
            highest = max(highest, student.getTotal());
            lowest = min(lowest, student.getTotal());
            sum += student.getTotal();
        }

        double classAvgTotal = sum / students.size();

        cout << "\nClass Statistics:\n";
        cout << "Highest Total       : " << highest << "\n";
        cout << "Lowest Total        : " << lowest << "\n";
        cout << "Class Average Total : " << fixed << setprecision(2) << classAvgTotal << "\n";
    }

    void showGradeDistribution() const {
        if (students.empty()) {
            cout << "No student records available.\n";
            return;
        }

        int countA = 0, countB = 0, countC = 0, countFail = 0;

        for (const auto &student : students) {
            if (student.getGrade() == "A")
                ++countA;
            else if (student.getGrade() == "B")
                ++countB;
            else if (student.getGrade() == "C")
                ++countC;
            else
                ++countFail;
        }

        cout << "\nGrade Distribution:\n";
        cout << "A    : " << countA << "\n";
        cout << "B    : " << countB << "\n";
        cout << "C    : " << countC << "\n";
        cout << "Fail : " << countFail << "\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n=========== Smart Student Performance System ===========\n";
            cout << "1. Add New Student\n";
            cout << "2. Search Student by RegNo\n";
            cout << "3. Update Student Marks\n";
            cout << "4. Delete Student Record\n";
            cout << "5. Display All Students\n";
            cout << "6. Show Topper(s)\n";
            cout << "7. Show Class Statistics\n";
            cout << "8. Show Grade Distribution\n";
            cout << "9. Exit\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid input. Please enter a number from 1 to 9.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    addStudent();
                    break;
                case 2:
                    searchStudent();
                    break;
                case 3:
                    updateStudent();
                    break;
                case 4:
                    deleteStudent();
                    break;
                case 5:
                    displayAllStudents();
                    break;
                case 6:
                    showTopper();
                    break;
                case 7:
                    showClassStatistics();
                    break;
                case 8:
                    showGradeDistribution();
                    break;
                case 9:
                    cout << "Exiting... Thank you!\n";
                    break;
                default:
                    cout << "Invalid choice. Please select between 1 and 9.\n";
            }

        } while (choice != 9);
    }
};

int main() {
    StudentManager manager("students.txt");
    manager.menu();
    return 0;
}
