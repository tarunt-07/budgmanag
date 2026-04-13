#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

using namespace std;

class Student {
private:
    string regNo;
    string name;
    int cat1;
    int cat2;
    int fat;

public:
    Student() {
        regNo = "";
        name = "";
        cat1 = 0;
        cat2 = 0;
        fat = 0;
    }

    Student(string reg, string studentName, int c1, int c2, int f) {
        regNo = reg;
        name = studentName;
        cat1 = c1;
        cat2 = c2;
        fat = f;
    }

    string getRegNo() const {
        return regNo;
    }

    string getName() const {
        return name;
    }

    int getCat1() const {
        return cat1;
    }

    int getCat2() const {
        return cat2;
    }

    int getFat() const {
        return fat;
    }

    int getTotal() const {
        return cat1 + cat2 + fat;
    }

    double getAverage() const {
        return getTotal() / 3.0;
    }

    string getGrade() const {
        double avg = getAverage();

        if (avg >= 90) {
            return "A";
        }
        if (avg >= 75) {
            return "B";
        }
        if (avg >= 50) {
            return "C";
        }
        return "Fail";
    }

    bool isPassed() const {
        return getAverage() >= 50.0;
    }

    void updateMarks(int c1, int c2, int f) {
        cat1 = c1;
        cat2 = c2;
        fat = f;
    }

    void display() const {
        cout << left << setw(12) << regNo
             << setw(24) << name
             << setw(8) << cat1
             << setw(8) << cat2
             << setw(8) << fat
             << setw(8) << getTotal()
             << setw(10) << fixed << setprecision(2) << getAverage()
             << setw(8) << getGrade() << '\n';
    }
};

class StudentManager {
private:
    vector<Student> students;
    string fileName;
    static const int boxWidth = 64;
    static const int tableWidth = 86;

    void ensureFileExists() {
        ofstream file(fileName, ios::app);
        file.close();
    }

    void printLine(char ch = '=', int width = boxWidth) const {
        cout << string(width, ch) << '\n';
    }

    void printTitle() const {
        printLine('=');
        cout << "        SMART STUDENT PERFORMANCE SYSTEM\n";
        cout << "               MENTOR DASHBOARD\n";
        printLine('=');
    }

    void printSection(const string& title) const {
        cout << '\n';
        printLine('=');
        cout << title << '\n';
        printLine('=');
    }

    void showMessage(const string& type, const string& text) const {
        cout << "[" << type << "] " << text << '\n';
    }

    void printTableHeader() const {
        cout << left << setw(12) << "RegNo"
             << setw(24) << "Name"
             << setw(8) << "CAT1"
             << setw(8) << "CAT2"
             << setw(8) << "FAT"
             << setw(8) << "Total"
             << setw(10) << "Average"
             << setw(8) << "Grade" << '\n';
        printLine('-', tableWidth);
    }

    void printReportLine(const string& label, const string& value) const {
        cout << left << setw(22) << label << ": " << value << '\n';
    }

    string formatDouble(double value) const {
        stringstream out;
        out << fixed << setprecision(2) << value;
        return out.str();
    }

    static string trimText(const string& text) {
        size_t start = text.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            return "";
        }

        size_t end = text.find_last_not_of(" \t\r\n");
        return text.substr(start, end - start + 1);
    }

    string escapeJson(const string& text) const {
        string escaped;

        for (int i = 0; i < static_cast<int>(text.size()); i++) {
            char ch = text[i];

            if (ch == '\\') {
                escaped += "\\\\";
            } else if (ch == '"') {
                escaped += "\\\"";
            } else if (ch == '\n') {
                escaped += "\\n";
            } else if (ch == '\r') {
                escaped += "\\r";
            } else if (ch == '\t') {
                escaped += "\\t";
            } else {
                escaped += ch;
            }
        }

        return escaped;
    }

    string makeMessageJson(const string& title, const string& message, bool ok) const {
        stringstream out;
        out << "{"
            << "\"type\":\"message\","
            << "\"ok\":" << (ok ? "true" : "false") << ","
            << "\"title\":\"" << escapeJson(title) << "\","
            << "\"message\":\"" << escapeJson(message) << "\""
            << "}";
        return out.str();
    }

    string makeStudentsJson(const string& title,
                            const string& message,
                            const vector<Student>& list,
                            bool ok = true) const {
        stringstream out;
        out << "{"
            << "\"type\":\"students\","
            << "\"ok\":" << (ok ? "true" : "false") << ","
            << "\"title\":\"" << escapeJson(title) << "\","
            << "\"message\":\"" << escapeJson(message) << "\","
            << "\"students\":[";

        for (int i = 0; i < static_cast<int>(list.size()); i++) {
            if (i > 0) {
                out << ",";
            }

            out << "{"
                << "\"regNo\":\"" << escapeJson(list[i].getRegNo()) << "\","
                << "\"name\":\"" << escapeJson(list[i].getName()) << "\","
                << "\"cat1\":" << list[i].getCat1() << ","
                << "\"cat2\":" << list[i].getCat2() << ","
                << "\"fat\":" << list[i].getFat() << ","
                << "\"total\":" << list[i].getTotal() << ","
                << "\"average\":\"" << escapeJson(formatDouble(list[i].getAverage())) << "\","
                << "\"grade\":\"" << escapeJson(list[i].getGrade()) << "\""
                << "}";
        }

        out << "]"
            << "}";
        return out.str();
    }

    string makeStatsJson(const string& title,
                         const string& message,
                         const vector<pair<string, string>>& items,
                         bool ok = true) const {
        stringstream out;
        out << "{"
            << "\"type\":\"stats\","
            << "\"ok\":" << (ok ? "true" : "false") << ","
            << "\"title\":\"" << escapeJson(title) << "\","
            << "\"message\":\"" << escapeJson(message) << "\","
            << "\"items\":[";

        for (int i = 0; i < static_cast<int>(items.size()); i++) {
            if (i > 0) {
                out << ",";
            }

            out << "{"
                << "\"label\":\"" << escapeJson(items[i].first) << "\","
                << "\"value\":\"" << escapeJson(items[i].second) << "\""
                << "}";
        }

        out << "]"
            << "}";
        return out.str();
    }

    string makeReportJson(const string& title,
                          const string& message,
                          const string& reportText,
                          bool ok = true) const {
        stringstream out;
        out << "{"
            << "\"type\":\"report\","
            << "\"ok\":" << (ok ? "true" : "false") << ","
            << "\"title\":\"" << escapeJson(title) << "\","
            << "\"message\":\"" << escapeJson(message) << "\","
            << "\"fileName\":\"summary_report.txt\","
            << "\"report\":\"" << escapeJson(reportText) << "\""
            << "}";
        return out.str();
    }

    string toUpperText(string value) const {
        for (int i = 0; i < static_cast<int>(value.size()); i++) {
            value[i] = static_cast<char>(toupper(static_cast<unsigned char>(value[i])));
        }
        return value;
    }

    string toLowerText(string value) const {
        for (int i = 0; i < static_cast<int>(value.size()); i++) {
            value[i] = static_cast<char>(tolower(static_cast<unsigned char>(value[i])));
        }
        return value;
    }

    string normalizeGrade(string grade) const {
        string upper = toUpperText(trimText(grade));

        if (upper == "A") {
            return "A";
        }
        if (upper == "B") {
            return "B";
        }
        if (upper == "C") {
            return "C";
        }
        if (upper == "FAIL" || upper == "F") {
            return "Fail";
        }
        return "";
    }

    int findIndex(const string& regNo) const {
        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getRegNo() == regNo) {
                return i;
            }
        }
        return -1;
    }

    bool isValidMark(int mark) const {
        return mark >= 0 && mark <= 100;
    }

    bool isEmpty() const {
        return students.empty();
    }

    void clearInputLine() const {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    string readText(const string& prompt) const {
        string value;
        cout << prompt;
        getline(cin, value);
        return value;
    }

    int readInt(const string& prompt) {
        int value;

        while (true) {
            cout << prompt;

            if (cin >> value) {
                clearInputLine();
                return value;
            }

            cin.clear();
            clearInputLine();
            showMessage("ERROR", "Invalid input. Please enter numbers only.");
        }
    }

    double readDouble(const string& prompt) {
        double value;

        while (true) {
            cout << prompt;

            if (cin >> value) {
                clearInputLine();
                return value;
            }

            cin.clear();
            clearInputLine();
            showMessage("ERROR", "Invalid input. Please enter a valid number.");
        }
    }

    char readYesNo(const string& prompt) {
        char choice;

        while (true) {
            cout << prompt;

            if (cin >> choice) {
                clearInputLine();

                if (choice == 'Y' || choice == 'y' || choice == 'N' || choice == 'n') {
                    return choice;
                }
            } else {
                cin.clear();
                clearInputLine();
            }

            showMessage("ERROR", "Please enter Y for yes or N for no.");
        }
    }

    int readMark(const string& label) {
        while (true) {
            int mark = readInt("Enter " + label + " marks (0-100): ");

            if (isValidMark(mark)) {
                return mark;
            }

            showMessage("ERROR", "Marks must be between 0 and 100.");
        }
    }

    vector<Student> getSortedStudents(int option) const {
        vector<Student> sortedStudents = students;

        sort(sortedStudents.begin(), sortedStudents.end(), [this, option](const Student& a, const Student& b) {
            if (option == 1) {
                return a.getRegNo() < b.getRegNo();
            }
            if (option == 2) {
                string nameA = toLowerText(a.getName());
                string nameB = toLowerText(b.getName());

                if (nameA == nameB) {
                    return a.getRegNo() < b.getRegNo();
                }
                return nameA < nameB;
            }

            if (a.getTotal() == b.getTotal()) {
                return a.getRegNo() < b.getRegNo();
            }
            return a.getTotal() > b.getTotal();
        });

        return sortedStudents;
    }

    vector<Student> getStudentsByGrade(const string& grade) const {
        vector<Student> filteredStudents;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getGrade() == grade) {
                filteredStudents.push_back(students[i]);
            }
        }

        return filteredStudents;
    }

    vector<Student> getStudentsAboveAverage(double threshold) const {
        vector<Student> filteredStudents;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getAverage() >= threshold) {
                filteredStudents.push_back(students[i]);
            }
        }

        return filteredStudents;
    }

    int getPassedCount() const {
        int count = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].isPassed()) {
                count++;
            }
        }

        return count;
    }

    vector<pair<string, string>> buildClassStatisticsItems() const {
        vector<pair<string, string>> items;

        if (isEmpty()) {
            return items;
        }

        int highestTotal = students[0].getTotal();
        int lowestTotal = students[0].getTotal();
        int sum = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            int total = students[i].getTotal();

            if (total > highestTotal) {
                highestTotal = total;
            }
            if (total < lowestTotal) {
                lowestTotal = total;
            }

            sum += total;
        }

        double averageTotal = static_cast<double>(sum) / students.size();

        items.push_back(make_pair("Class Strength", to_string(students.size())));
        items.push_back(make_pair("Highest Total", to_string(highestTotal)));
        items.push_back(make_pair("Lowest Total", to_string(lowestTotal)));
        items.push_back(make_pair("Average Total", formatDouble(averageTotal)));
        return items;
    }

    vector<pair<string, string>> buildGradeDistributionItems() const {
        vector<pair<string, string>> items;

        if (isEmpty()) {
            return items;
        }

        int aCount = 0;
        int bCount = 0;
        int cCount = 0;
        int failCount = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            string grade = students[i].getGrade();

            if (grade == "A") {
                aCount++;
            } else if (grade == "B") {
                bCount++;
            } else if (grade == "C") {
                cCount++;
            } else {
                failCount++;
            }
        }

        items.push_back(make_pair("A Grade", to_string(aCount)));
        items.push_back(make_pair("B Grade", to_string(bCount)));
        items.push_back(make_pair("C Grade", to_string(cCount)));
        items.push_back(make_pair("Fail", to_string(failCount)));
        return items;
    }

    vector<pair<string, string>> buildPassFailSummaryItems() const {
        vector<pair<string, string>> items;

        if (isEmpty()) {
            return items;
        }

        int passCount = getPassedCount();
        int failCount = static_cast<int>(students.size()) - passCount;
        double passPercentage = (static_cast<double>(passCount) * 100.0) / students.size();

        items.push_back(make_pair("Total Students", to_string(students.size())));
        items.push_back(make_pair("Passed", to_string(passCount)));
        items.push_back(make_pair("Failed", to_string(failCount)));
        items.push_back(make_pair("Pass Percentage", formatDouble(passPercentage) + "%"));
        return items;
    }

    string generateSummaryReportText() const {
        stringstream report;
        report << "SMART STUDENT PERFORMANCE SYSTEM - SUMMARY REPORT\n";
        report << "===============================================\n\n";
        report << "Total Students : " << students.size() << '\n';

        if (isEmpty()) {
            report << "No student records available.\n";
            return report.str();
        }

        int highestTotal = students[0].getTotal();
        int lowestTotal = students[0].getTotal();
        int totalSum = 0;
        int passCount = 0;
        int aCount = 0;
        int bCount = 0;
        int cCount = 0;
        int failCount = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            int total = students[i].getTotal();
            string grade = students[i].getGrade();

            if (total > highestTotal) {
                highestTotal = total;
            }
            if (total < lowestTotal) {
                lowestTotal = total;
            }

            if (students[i].isPassed()) {
                passCount++;
            }

            if (grade == "A") {
                aCount++;
            } else if (grade == "B") {
                bCount++;
            } else if (grade == "C") {
                cCount++;
            } else {
                failCount++;
            }

            totalSum += total;
        }

        double averageTotal = static_cast<double>(totalSum) / students.size();
        double passPercentage = (static_cast<double>(passCount) * 100.0) / students.size();

        report << "Highest Total   : " << highestTotal << '\n';
        report << "Lowest Total    : " << lowestTotal << '\n';
        report << "Average Total   : " << formatDouble(averageTotal) << '\n';
        report << "Passed          : " << passCount << '\n';
        report << "Failed          : " << failCount << '\n';
        report << "Pass Percentage : " << formatDouble(passPercentage) << "%\n\n";
        report << "GRADE DISTRIBUTION\n";
        report << "A Grade : " << aCount << '\n';
        report << "B Grade : " << bCount << '\n';
        report << "C Grade : " << cCount << '\n';
        report << "Fail    : " << failCount << "\n\n";
        report << "STUDENT LIST\n";
        report << "RegNo,Name,CAT1,CAT2,FAT,Total,Average,Grade\n";

        vector<Student> sortedStudents = getSortedStudents(1);
        for (int i = 0; i < static_cast<int>(sortedStudents.size()); i++) {
            report << sortedStudents[i].getRegNo() << ","
                   << sortedStudents[i].getName() << ","
                   << sortedStudents[i].getCat1() << ","
                   << sortedStudents[i].getCat2() << ","
                   << sortedStudents[i].getFat() << ","
                   << sortedStudents[i].getTotal() << ","
                   << formatDouble(sortedStudents[i].getAverage()) << ","
                   << sortedStudents[i].getGrade() << '\n';
        }

        return report.str();
    }

    void printStudentList(const vector<Student>& list) const {
        if (list.empty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        printTableHeader();
        for (int i = 0; i < static_cast<int>(list.size()); i++) {
            list[i].display();
        }
    }

    void loadFromFile() {
        students.clear();

        ifstream file(fileName);
        if (!file.is_open()) {
            return;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            stringstream ss(line);
            string regNo;
            string name;
            string cat1Text;
            string cat2Text;
            string fatText;

            if (!getline(ss, regNo, ',')) continue;
            if (!getline(ss, name, ',')) continue;
            if (!getline(ss, cat1Text, ',')) continue;
            if (!getline(ss, cat2Text, ',')) continue;
            if (!getline(ss, fatText)) continue;

            try {
                int cat1 = stoi(cat1Text);
                int cat2 = stoi(cat2Text);
                int fat = stoi(fatText);

                if (findIndex(regNo) == -1 && isValidMark(cat1) && isValidMark(cat2) &&
                    isValidMark(fat)) {
                    students.push_back(Student(regNo, name, cat1, cat2, fat));
                }
            } catch (...) {
                continue;
            }
        }

        file.close();
    }

    void saveToFile() {
        ofstream file(fileName);

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            file << students[i].getRegNo() << ','
                 << students[i].getName() << ','
                 << students[i].getCat1() << ','
                 << students[i].getCat2() << ','
                 << students[i].getFat();

            if (i != static_cast<int>(students.size()) - 1) {
                file << '\n';
            }
        }

        file.close();
    }

public:
    StudentManager(string file = "students.txt") {
        fileName = file;
        ensureFileExists();
        loadFromFile();
    }

    string addStudentBrowser(const string& regNo,
                             const string& name,
                             int cat1,
                             int cat2,
                             int fat) {
        string cleanRegNo = trimText(regNo);
        string cleanName = trimText(name);

        if (cleanRegNo.empty()) {
            return makeMessageJson("Add Student", "Registration number cannot be empty.", false);
        }
        if (cleanName.empty()) {
            return makeMessageJson("Add Student", "Student name cannot be empty.", false);
        }
        if (findIndex(cleanRegNo) != -1) {
            return makeMessageJson("Add Student", "Duplicate RegNo not allowed.", false);
        }
        if (!isValidMark(cat1) || !isValidMark(cat2) || !isValidMark(fat)) {
            return makeMessageJson("Add Student", "Marks must be between 0 and 100.", false);
        }

        students.push_back(Student(cleanRegNo, cleanName, cat1, cat2, fat));
        saveToFile();
        return makeMessageJson("Add Student", "Student record added successfully.", true);
    }

    string searchStudentBrowser(const string& regNo) const {
        string cleanRegNo = trimText(regNo);

        if (cleanRegNo.empty()) {
            return makeMessageJson("Search Student", "Enter a registration number to search.", false);
        }

        int index = findIndex(cleanRegNo);
        if (index == -1) {
            return makeMessageJson("Search Student", "Student not found.", false);
        }

        vector<Student> result;
        result.push_back(students[index]);
        return makeStudentsJson("Search Result", "Student found successfully.", result, true);
    }

    string updateStudentBrowser(const string& regNo,
                                const string& name,
                                int cat1,
                                int cat2,
                                int fat) {
        string cleanRegNo = trimText(regNo);
        string cleanName = trimText(name);

        if (cleanRegNo.empty()) {
            return makeMessageJson("Update Student", "Registration number cannot be empty.", false);
        }
        (void)cleanName;

        int index = findIndex(cleanRegNo);
        if (index == -1) {
            return makeMessageJson("Update Student", "Student not found.", false);
        }
        if (!isValidMark(cat1) || !isValidMark(cat2) || !isValidMark(fat)) {
            return makeMessageJson("Update Student", "Marks must be between 0 and 100.", false);
        }

        students[index].updateMarks(cat1, cat2, fat);
        saveToFile();
        return makeMessageJson("Update Student", "Marks updated successfully.", true);
    }

    string deleteStudentBrowser(const string& regNo, bool isConfirmed) {
        string cleanRegNo = trimText(regNo);

        if (cleanRegNo.empty()) {
            return makeMessageJson("Delete Student", "Registration number cannot be empty.", false);
        }

        int index = findIndex(cleanRegNo);
        if (index == -1) {
            return makeMessageJson("Delete Student", "Student not found.", false);
        }
        if (!isConfirmed) {
            return makeMessageJson("Delete Student", "Enable delete confirmation before removing a record.", false);
        }

        students.erase(students.begin() + index);
        saveToFile();
        return makeMessageJson("Delete Student", "Student record deleted successfully.", true);
    }

    string displayAllStudentsBrowser() const {
        return makeStudentsJson(
            "All Student Records",
            isEmpty() ? "No student records available." : "Displaying all student records.",
            students,
            true
        );
    }

    string showToppersBrowser() const {
        if (isEmpty()) {
            return makeMessageJson("Topper Report", "No student records available.", false);
        }

        int highestTotal = students[0].getTotal();
        vector<Student> toppers;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getTotal() > highestTotal) {
                highestTotal = students[i].getTotal();
            }
        }

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getTotal() == highestTotal) {
                toppers.push_back(students[i]);
            }
        }

        return makeStudentsJson("Topper Report", "Highest Total: " + to_string(highestTotal), toppers, true);
    }

    string showClassStatisticsBrowser() const {
        if (isEmpty()) {
            return makeMessageJson("Class Statistics", "No student records available.", false);
        }

        return makeStatsJson(
            "Class Statistics",
            "Overall class performance summary.",
            buildClassStatisticsItems(),
            true
        );
    }

    string showGradeDistributionBrowser() const {
        if (isEmpty()) {
            return makeMessageJson("Grade Distribution", "No student records available.", false);
        }

        return makeStatsJson(
            "Grade Distribution",
            "Grade-wise student count.",
            buildGradeDistributionItems(),
            true
        );
    }

    string sortStudentsBrowser(int option) const {
        if (isEmpty()) {
            return makeMessageJson("Sort Students", "No student records available.", false);
        }

        string title = "Sorted Students";
        if (option == 1) {
            title = "Sorted by RegNo";
        } else if (option == 2) {
            title = "Sorted by Name";
        } else if (option == 3) {
            title = "Sorted by Total";
        }

        return makeStudentsJson(title, "Sorted student list ready.", getSortedStudents(option), true);
    }

    string filterStudentsByGradeBrowser(const string& gradeInput) const {
        if (isEmpty()) {
            return makeMessageJson("Filter by Grade", "No student records available.", false);
        }

        string grade = normalizeGrade(gradeInput);
        if (grade.empty()) {
            return makeMessageJson("Filter by Grade", "Invalid grade. Use A, B, C, or Fail.", false);
        }

        vector<Student> filteredStudents = getStudentsByGrade(grade);
        string message = filteredStudents.empty()
            ? "No students found for grade " + grade + "."
            : "Filtered students for grade " + grade + ".";

        return makeStudentsJson("Filter by Grade", message, filteredStudents, true);
    }

    string showPassFailSummaryBrowser() const {
        if (isEmpty()) {
            return makeMessageJson("Pass / Fail Summary", "No student records available.", false);
        }

        return makeStatsJson(
            "Pass / Fail Summary",
            "Pass percentage and student outcome summary.",
            buildPassFailSummaryItems(),
            true
        );
    }

    string showStudentsAboveThresholdBrowser(double threshold) const {
        if (isEmpty()) {
            return makeMessageJson("Above Threshold", "No student records available.", false);
        }
        if (threshold < 0.0 || threshold > 100.0) {
            return makeMessageJson("Above Threshold", "Threshold must be between 0 and 100.", false);
        }

        vector<Student> filteredStudents = getStudentsAboveAverage(threshold);
        string message = filteredStudents.empty()
            ? "No students found above the selected threshold."
            : "Students at or above average threshold " + formatDouble(threshold) + ".";

        return makeStudentsJson("Above Threshold", message, filteredStudents, true);
    }

    string exportSummaryReportBrowser() const {
        string reportText = generateSummaryReportText();
        ofstream reportFile("summary_report.txt");

        if (!reportFile.is_open()) {
            return makeMessageJson("Export Summary Report", "Could not create summary_report.txt.", false);
        }

        reportFile << reportText;
        reportFile.close();
        return makeReportJson(
            "Export Summary Report",
            "Summary exported to summary_report.txt.",
            reportText,
            true
        );
    }

    void addStudent() {
        printSection("ADD NEW STUDENT");

        string regNo = readText("Enter Registration Number: ");
        if (regNo.empty()) {
            showMessage("ERROR", "Registration number cannot be empty.");
            return;
        }

        if (findIndex(regNo) != -1) {
            showMessage("ERROR", "Duplicate RegNo not allowed.");
            return;
        }

        string name = readText("Enter Student Name: ");
        if (name.empty()) {
            showMessage("ERROR", "Student name cannot be empty.");
            return;
        }

        int cat1 = readMark("CAT1");
        int cat2 = readMark("CAT2");
        int fat = readMark("FAT");

        students.push_back(Student(regNo, name, cat1, cat2, fat));
        saveToFile();

        showMessage("SUCCESS", "Student record added successfully.");
    }

    void searchStudent() const {
        printSection("SEARCH STUDENT BY REGNO");

        string regNo = readText("Enter Registration Number: ");
        int index = findIndex(regNo);

        if (index == -1) {
            showMessage("ERROR", "Student not found.");
            return;
        }

        printStudentList(vector<Student>(1, students[index]));
    }

    void updateStudent() {
        printSection("UPDATE STUDENT MARKS");

        string regNo = readText("Enter Registration Number: ");
        int index = findIndex(regNo);

        if (index == -1) {
            showMessage("ERROR", "Student not found.");
            return;
        }

        cout << "Student Name: " << students[index].getName() << '\n';

        int cat1 = readMark("CAT1");
        int cat2 = readMark("CAT2");
        int fat = readMark("FAT");

        students[index].updateMarks(cat1, cat2, fat);
        saveToFile();

        showMessage("SUCCESS", "Marks updated successfully.");
    }

    void deleteStudent() {
        printSection("DELETE STUDENT RECORD");

        string regNo = readText("Enter Registration Number: ");
        int index = findIndex(regNo);

        if (index == -1) {
            showMessage("ERROR", "Student not found.");
            return;
        }

        char choice = readYesNo("Delete record of " + students[index].getName() + "? (Y/N): ");

        if (choice == 'Y' || choice == 'y') {
            students.erase(students.begin() + index);
            saveToFile();
            showMessage("SUCCESS", "Student record deleted.");
        } else {
            showMessage("INFO", "Delete cancelled.");
        }
    }

    void displayAllStudents() const {
        printSection("ALL STUDENT RECORDS");
        printStudentList(students);
    }

    void showToppers() const {
        printSection("TOPPER REPORT");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        int highestTotal = students[0].getTotal();
        vector<Student> toppers;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getTotal() > highestTotal) {
                highestTotal = students[i].getTotal();
            }
        }

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].getTotal() == highestTotal) {
                toppers.push_back(students[i]);
            }
        }

        printReportLine("Highest Total", to_string(highestTotal));
        cout << '\n';
        printStudentList(toppers);
    }

    void showClassStatistics() const {
        printSection("CLASS STATISTICS");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        int highestTotal = students[0].getTotal();
        int lowestTotal = students[0].getTotal();
        int sum = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            int total = students[i].getTotal();

            if (total > highestTotal) {
                highestTotal = total;
            }
            if (total < lowestTotal) {
                lowestTotal = total;
            }

            sum += total;
        }

        double averageTotal = static_cast<double>(sum) / students.size();

        printReportLine("Class Strength", to_string(students.size()));
        printReportLine("Highest Total", to_string(highestTotal));
        printReportLine("Lowest Total", to_string(lowestTotal));
        printReportLine("Average Total", formatDouble(averageTotal));
    }

    void showGradeDistribution() const {
        printSection("GRADE DISTRIBUTION");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        int aCount = 0;
        int bCount = 0;
        int cCount = 0;
        int failCount = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            string grade = students[i].getGrade();

            if (grade == "A") {
                aCount++;
            } else if (grade == "B") {
                bCount++;
            } else if (grade == "C") {
                cCount++;
            } else {
                failCount++;
            }
        }

        printReportLine("A Grade", to_string(aCount));
        printReportLine("B Grade", to_string(bCount));
        printReportLine("C Grade", to_string(cCount));
        printReportLine("Fail", to_string(failCount));
    }

    void sortStudentsMenu() {
        printSection("SORT STUDENTS");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        cout << "1. Sort by RegNo\n";
        cout << "2. Sort by Name\n";
        cout << "3. Sort by Total (Highest First)\n";
        printLine('-');

        int option = readInt("Choose sort option: ");
        if (option < 1 || option > 3) {
            showMessage("ERROR", "Invalid sort option.");
            return;
        }

        vector<Student> sortedStudents = getSortedStudents(option);
        printStudentList(sortedStudents);
    }

    void filterStudentsByGrade() const {
        printSection("FILTER STUDENTS BY GRADE");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        string gradeInput = readText("Enter grade to filter (A/B/C/Fail): ");
        string grade = normalizeGrade(gradeInput);

        if (grade.empty()) {
            showMessage("ERROR", "Invalid grade. Please enter A, B, C, or Fail.");
            return;
        }

        vector<Student> filteredStudents = getStudentsByGrade(grade);
        printReportLine("Selected Grade", grade);
        cout << '\n';

        if (filteredStudents.empty()) {
            showMessage("INFO", "No students found for the selected grade.");
            return;
        }

        printStudentList(filteredStudents);
    }

    void showPassFailSummary() const {
        printSection("PASS / FAIL SUMMARY");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        int passCount = getPassedCount();
        int failCount = static_cast<int>(students.size()) - passCount;
        double passPercentage = (static_cast<double>(passCount) * 100.0) / students.size();

        printReportLine("Total Students", to_string(students.size()));
        printReportLine("Passed", to_string(passCount));
        printReportLine("Failed", to_string(failCount));
        printReportLine("Pass Percentage", formatDouble(passPercentage) + "%");
    }

    void showStudentsAboveThreshold() {
        printSection("STUDENTS ABOVE AVERAGE THRESHOLD");

        if (isEmpty()) {
            showMessage("INFO", "No student records available.");
            return;
        }

        double threshold;

        while (true) {
            threshold = readDouble("Enter average threshold (0-100): ");

            if (threshold >= 0 && threshold <= 100) {
                break;
            }

            showMessage("ERROR", "Threshold must be between 0 and 100.");
        }

        vector<Student> filteredStudents = getStudentsAboveAverage(threshold);
        printReportLine("Average Threshold", formatDouble(threshold));
        cout << '\n';

        if (filteredStudents.empty()) {
            showMessage("INFO", "No students found above the selected threshold.");
            return;
        }

        printStudentList(filteredStudents);
    }

    void exportSummaryReport() const {
        printSection("EXPORT SUMMARY REPORT");

        ofstream reportFile("summary_report.txt");
        if (!reportFile.is_open()) {
            showMessage("ERROR", "Could not create summary_report.txt.");
            return;
        }

        reportFile << "SMART STUDENT PERFORMANCE SYSTEM - SUMMARY REPORT\n";
        reportFile << "===============================================\n\n";
        reportFile << "Total Students : " << students.size() << '\n';

        if (isEmpty()) {
            reportFile << "No student records available.\n";
            reportFile.close();
            showMessage("SUCCESS", "Summary exported to summary_report.txt.");
            return;
        }

        int highestTotal = students[0].getTotal();
        int lowestTotal = students[0].getTotal();
        int totalSum = 0;
        int passCount = 0;
        int aCount = 0;
        int bCount = 0;
        int cCount = 0;
        int failCount = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            int total = students[i].getTotal();
            string grade = students[i].getGrade();

            if (total > highestTotal) {
                highestTotal = total;
            }
            if (total < lowestTotal) {
                lowestTotal = total;
            }

            if (students[i].isPassed()) {
                passCount++;
            }

            if (grade == "A") {
                aCount++;
            } else if (grade == "B") {
                bCount++;
            } else if (grade == "C") {
                cCount++;
            } else {
                failCount++;
            }

            totalSum += total;
        }

        double averageTotal = static_cast<double>(totalSum) / students.size();
        double passPercentage = (static_cast<double>(passCount) * 100.0) / students.size();

        reportFile << "Highest Total   : " << highestTotal << '\n';
        reportFile << "Lowest Total    : " << lowestTotal << '\n';
        reportFile << "Average Total   : " << formatDouble(averageTotal) << '\n';
        reportFile << "Passed          : " << passCount << '\n';
        reportFile << "Failed          : " << failCount << '\n';
        reportFile << "Pass Percentage : " << formatDouble(passPercentage) << "%\n\n";
        reportFile << "GRADE DISTRIBUTION\n";
        reportFile << "A Grade : " << aCount << '\n';
        reportFile << "B Grade : " << bCount << '\n';
        reportFile << "C Grade : " << cCount << '\n';
        reportFile << "Fail    : " << failCount << "\n\n";
        reportFile << "STUDENT LIST\n";
        reportFile << "RegNo,Name,CAT1,CAT2,FAT,Total,Average,Grade\n";

        vector<Student> sortedStudents = getSortedStudents(1);
        for (int i = 0; i < static_cast<int>(sortedStudents.size()); i++) {
            reportFile << sortedStudents[i].getRegNo() << ','
                       << sortedStudents[i].getName() << ','
                       << sortedStudents[i].getCat1() << ','
                       << sortedStudents[i].getCat2() << ','
                       << sortedStudents[i].getFat() << ','
                       << sortedStudents[i].getTotal() << ','
                       << formatDouble(sortedStudents[i].getAverage()) << ','
                       << sortedStudents[i].getGrade() << '\n';
        }

        reportFile.close();
        showMessage("SUCCESS", "Summary exported to summary_report.txt.");
        showMessage("INFO", "In browser mode, the file is stored inside the current WebAssembly session.");
    }

    void showMenu() const {
        printTitle();
        cout << "CORE OPERATIONS\n";
        cout << "1. Add New Student\n";
        cout << "2. Search Student by RegNo\n";
        cout << "3. Update Student Marks\n";
        cout << "4. Delete Student Record\n";
        cout << "5. Display All Students\n";
        printLine('-');
        cout << "REPORTS\n";
        cout << "6. Show Topper(s) by Total\n";
        cout << "7. View Class Statistics\n";
        cout << "8. View Grade Distribution\n";
        cout << "10. Sort Students List\n";
        cout << "11. Filter Students by Grade\n";
        cout << "12. View Pass / Fail Summary\n";
        cout << "13. Students Above Average Threshold\n";
        cout << "14. Export Summary Report\n";
        printLine('-');
        cout << "9. Exit Dashboard\n";
        printLine('=');
    }

    void run() {
        int choice;

        do {
            cout << '\n';
            showMenu();
            choice = readInt("Enter your choice: ");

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
                    showToppers();
                    break;
                case 7:
                    showClassStatistics();
                    break;
                case 8:
                    showGradeDistribution();
                    break;
                case 9:
                    showMessage("INFO", "Program closed.");
                    break;
                case 10:
                    sortStudentsMenu();
                    break;
                case 11:
                    filterStudentsByGrade();
                    break;
                case 12:
                    showPassFailSummary();
                    break;
                case 13:
                    showStudentsAboveThreshold();
                    break;
                case 14:
                    exportSummaryReport();
                    break;
                default:
                    showMessage("ERROR", "Invalid menu choice. Please try again.");
            }
        } while (choice != 9);
    }
};

#ifdef __EMSCRIPTEN__
static StudentManager& getBrowserManager() {
    static StudentManager manager("students.txt");
    return manager;
}

static string& getBrowserResponseBuffer() {
    static string response;
    return response;
}

extern "C" {
EMSCRIPTEN_KEEPALIVE const char* ui_add_student(const char* regNo,
                                                const char* name,
                                                int cat1,
                                                int cat2,
                                                int fat) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().addStudentBrowser(
        regNo ? regNo : "",
        name ? name : "",
        cat1,
        cat2,
        fat
    );
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_search_student(const char* regNo) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().searchStudentBrowser(regNo ? regNo : "");
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_update_student(const char* regNo,
                                                   const char* name,
                                                   int cat1,
                                                   int cat2,
                                                   int fat) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().updateStudentBrowser(
        regNo ? regNo : "",
        name ? name : "",
        cat1,
        cat2,
        fat
    );
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_delete_student(const char* regNo, int isConfirmed) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().deleteStudentBrowser(regNo ? regNo : "", isConfirmed != 0);
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_display_all_students() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().displayAllStudentsBrowser();
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_show_topper() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().showToppersBrowser();
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_show_class_statistics() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().showClassStatisticsBrowser();
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_show_grade_distribution() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().showGradeDistributionBrowser();
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_sort_by_regno() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().sortStudentsBrowser(1);
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_sort_by_name() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().sortStudentsBrowser(2);
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_sort_by_total() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().sortStudentsBrowser(3);
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_filter_by_grade(const char* grade) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().filterStudentsByGradeBrowser(grade ? grade : "");
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_pass_fail_summary() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().showPassFailSummaryBrowser();
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_students_above_threshold(double threshold) {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().showStudentsAboveThresholdBrowser(threshold);
    return response.c_str();
}

EMSCRIPTEN_KEEPALIVE const char* ui_export_summary_report() {
    string& response = getBrowserResponseBuffer();
    response = getBrowserManager().exportSummaryReportBrowser();
    return response.c_str();
}
}
#endif

int main() {
#ifdef __EMSCRIPTEN__
    getBrowserManager();
    return 0;
#else
    StudentManager manager("students.txt");
    manager.run();
    return 0;
#endif
}
