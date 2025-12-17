#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

const int MAX_STUDENTS = 50;
const int MAX_DAYS = 30;

float calculateAverageMarks(int marks[]);
char calculateGrade(float avg);

bool rollNumberCheck(int rollNumber, int rollNumbers[], int studentCount);
int calculateTotalMarks(int marks[]);

void addStudent(string names[], int marks[][3], int rollNumbers[], float averages[], char grades[], int &studentCount);
void displayAllStudents(string names[], int marks[][3], int rollNumbers[], float averages[], char grades[], int studentCount);
void searchByRollNumber(int rollNumbers[], int studentCount, string names[], int marks[][3], float averages[], char grades[]);
void updateMarks(int rollNumbers[], int studentCount, int marks[][3], float averages[], char grades[]);
void deleteByRollNumber(int rollNumbers[], int &studentCount, string names[], int marks[][3], float averages[], char grades[]);
void sortStudents(int rollNumbers[], string names[], int marks[][3], float averages[], char grades[], int studentCount);
void displayTop3Students(int rollNumbers[], string names[], int marks[][3], float averages[], char grades[], int studentCount);
void markStudentAttendance(int studentCount, bool attendance[][MAX_DAYS]);
void updateStudentAttendance(int rollNumbers[], bool attendance[][MAX_DAYS], int studentCount, int &totalAttendanceDays);
void displayStudentAttendance(int rollNumbers[], bool attendance[][MAX_DAYS], int studentCount);
void attendanceSummary(int rollNumbers[], int studentCount, bool attendance[][MAX_DAYS]);
void attendanceWarningList(int rollNumbers[], string names[], bool attendance[][MAX_DAYS], int studentCount, int totalAttendanceDays);
void gradeSummary(char grades[], int studentCount);
void exportDataToFile(string names[], int rollNumbers[], int marks[][3], float averages[], char grades[], bool attendance[][MAX_DAYS], int studentCount, int totalAttendanceDays);
//----------------------------------------------------------------------------------------------------------------------
float calculateAverageMarks(int marks[]) {
    int sum = marks[0] + marks[1] + marks[2];
    return sum / 3.0f;
}
char calculateGrade(float avg) {
    if (avg >= 85) return 'A';
    if (avg >= 70) return 'B';
    if (avg >= 50) return 'C';
    return 'F';
}
int calculateTotalMarks(int marks[]) {
    return marks[0] + marks[1] + marks[2];
}
bool rollNumberCheck(int rollNumber, int rollNumbers[], int studentCount) {
    for (int i = 0; i < studentCount; i++)
        if (rollNumbers[i] == rollNumber)
            return true;
    return false;
}
//----------------------------------------------------------------------------------------------------------------------
void addStudent(string names[], int marks[][3], int rollNumbers[], float averages[], char grades[], int &studentCount) {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Student limit reached.\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Student Name: ";
    getline(cin, names[studentCount]);
    cout << "Enter Roll Number: ";
    cin >> rollNumbers[studentCount];
    if (rollNumberCheck(rollNumbers[studentCount], rollNumbers, studentCount)) {
        cout << "Roll number already exists!\n";
        return;
    }
    for (int i = 0; i < 3; i++) {
        int m;
        cout << "Marks for Subject " << i + 1 << ": ";
        cin >> m;
        if (m < 0 || m > 100) {
            cout << "Invalid marks. Must be 0-100.\n";
            return;
        }
        marks[studentCount][i] = m;
    }
    averages[studentCount] = calculateAverageMarks(marks[studentCount]);
    grades[studentCount] = calculateGrade(averages[studentCount]);
    studentCount++;
    cout << "Student added successfully.\n";
}
void displayAllStudents(string names[], int marks[][3], int rollNumbers[], float averages[], char grades[], int studentCount) {
    if (studentCount == 0) {
        cout << "No students to display.\n";
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: " << names[i] << endl;
        cout << "Roll Number: " << rollNumbers[i] << endl;
        cout << "Marks: " << marks[i][0] << ", " << marks[i][1] << ", " << marks[i][2] << endl;
		cout << "Total: " << calculateTotalMarks(marks[i]) << endl;
		cout << "Average: " << averages[i] << endl;
		cout << "Grade: " << grades[i] << endl;
    }
}
void searchByRollNumber(int rollNumbers[], int studentCount, string names[], int marks[][3], float averages[], char grades[]) {
    int rn;
    cout << "Enter Roll Number: ";
    cin >> rn;
    for (int i = 0; i < studentCount; i++) {
        if (rollNumbers[i] == rn) {
            cout << "\nName: " << names[i] << endl;
            cout << "Marks: " << marks[i][0] << ", " << marks[i][1] << ", " << marks[i][2] << endl;
            cout << "Average: " << averages[i] << endl;
            cout << "Grade: " << grades[i] << endl;
            return;
        }
    }
    cout << "Student not found.\n";
}
void updateMarks(int rollNumbers[], int studentCount, int marks[][3], float averages[], char grades[]) {
    int rn;
    cout << "Enter Roll Number: ";
    cin >> rn;
    for (int i = 0; i < studentCount; i++) {
        if (rollNumbers[i] == rn) {
            for (int j = 0; j < 3; j++) {
                int mark;
                cout << "New marks for subject " << j + 1 << ": ";
                cin >> mark;
                if (mark < 0 || mark > 100) {
                    cout << "Invalid input.\n";
                    return;
                }
                marks[i][j] = mark;
            }
            averages[i] = calculateAverageMarks(marks[i]);
            grades[i] = calculateGrade(averages[i]);
            cout << "Marks updated successfully.\n";
            return;
        }
    }
    cout << "Roll number not found.\n";
}
void deleteByRollNumber(int rollNumbers[], int &studentCount, string names[],int marks[][3], float averages[], char grades[]) {
    int rn;
    cout << "Enter Roll Number to delete: ";
    cin >> rn;
    int index = -1;
    for (int i = 0; i < studentCount; i++)
        if (rollNumbers[i] == rn)
            index = i;
    if (index == -1) {
        cout << "Roll Number not found.\n";
        return;
    }
    for (int i = index; i < studentCount - 1; i++) {
        rollNumbers[i] = rollNumbers[i + 1];
        names[i] = names[i + 1];
        averages[i] = averages[i + 1];
        grades[i] = grades[i + 1];
        for (int j = 0; j < 3; j++)
            marks[i][j] = marks[i + 1][j];
    }
    studentCount--;
    cout << "Student deleted successfully.\n";
}
void sortStudents(int rollNumbers[], string names[], int marks[][3], float averages[], char grades[], int studentCount) {
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = i + 1; j < studentCount; j++) {
            if (averages[j] > averages[i]) {
                swap(rollNumbers[i], rollNumbers[j]);
                swap(names[i], names[j]);
                swap(averages[i], averages[j]);
                swap(grades[i], grades[j]);
                for (int k = 0; k < 3; k++)
                    swap(marks[i][k], marks[j][k]);
            }
        }
    }
}
void displayTop3Students(int rollNumbers[], string names[], int marks[][3], float averages[], char grades[], int studentCount) {
    if (studentCount < 3) {
        cout << "Not enough data for Top 3.\n";
        return;
    }
    sortStudents(rollNumbers, names, marks, averages, grades, studentCount);
    cout << "\n--- Top 3 Students ---\n";
    for (int i = 0; i < 3; i++) {
        cout << "Roll: " << rollNumbers[i]
             << " | Name: " << names[i]
             << " | Avg: " << averages[i]
             << " | Grade: " << grades[i] << endl;
    }
}
void markStudentAttendance(int studentCount, bool attendance[][MAX_DAYS],  int& totalAttendanceDays) {
    int day;
    cout << "Enter day number (1-30): ";
    cin >> day;
    if (day < 1 || day > MAX_DAYS) {
        cout << "Invalid day.\n";
        return;
    }
    day--;
    for (int i = 0; i < studentCount; i++) {
        char p;
        cout << "Student " << i + 1 << " (P/A): ";
        cin >> p;

        attendance[i][day] = (p == 'P' || p == 'p');
    }
    cout << "Attendance marked.\n";
    totalAttendanceDays++;
}
void updateStudentAttendance(int rollNumbers[], bool attendance[][MAX_DAYS], int studentCount) {
    int roll;
    cout << "Enter Roll Number to update attendance: ";
    cin >> roll;
    int index = -1;
    for (int i = 0; i < studentCount; i++) {
        if (rollNumbers[i] == roll) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        cout << "Roll Number not found!" << endl;
        return;
    }
    int day;
    cout << "Enter day number (1 to " << MAX_DAYS << "): ";
    cin >> day;
    if (day < 1 || day > MAX_DAYS) {
        cout << "Invalid day!" << endl;
        return;
    }
    char status;
    cout << "Mark attendance for Day " << day << " (P/A): ";
    cin >> status;
    status = toupper(status);
    if (status == 'P') {
        attendance[index][day - 1] = true;
    }
    else if (status == 'A') {
        attendance[index][day - 1] = false;
    }
    else {
        cout << "Invalid input!" << endl;
        return;
    }
    cout << "Attendance updated successfully for this student." << endl;
}
void displayStudentAttendance(int rollNumbers[], bool attendance[][MAX_DAYS], int studentCount, int totalAttendanceDays) {

    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    int index = -1;
    for (int i = 0; i < studentCount; i++) {
        if (rollNumbers[i] == roll) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    if (totalAttendanceDays == 0) {
        cout << "No attendance has been marked yet.\n";
        return;
    }

    cout << "\n--- Attendance Record for Roll " << roll << " ---\n";

    for (int d = 0; d < totalAttendanceDays; d++) {
        cout << "Day " << d + 1 << ": "
             << (attendance[index][d] ? "P" : "A") << endl;
    }
}

void attendanceSummary(int rollNumbers[], int studentCount, bool attendance[][MAX_DAYS], int &totalAttendanceDays) {
    cout << "\n--- Attendance Summary ---\n";
    for (int i = 0; i < studentCount; i++) {
        int present = 0;
        for (int j = 0; j < MAX_DAYS; j++)
            if (attendance[i][j])
                present++;
        float percentage = present * 100.0f / totalAttendanceDays;
        cout << "Roll " << rollNumbers[i]
             << " | Attendance: " << percentage << "%";
        if (percentage < 75)
            cout << "  **LOW ATTENDANCE**";
        cout << endl;
    }
}
void attendanceWarningList(int rollNumbers[], string names[], bool attendance[][MAX_DAYS], int studentCount, int totalAttendanceDays) {
    if (totalAttendanceDays == 0) {
        cout << "No attendance has been recorded yet." << endl;
        return;
    }
    cout << "\nStudents with Attendance Below 75%:\n";
    cout << "-----------------------------------\n";
    bool found = false;
    for (int i = 0; i < studentCount; i++) {
        int presentDays = 0;
        for (int d = 0; d < totalAttendanceDays; d++) {
            if (attendance[i][d] == true)
                presentDays++;
        }
        float percentage = (presentDays / float(totalAttendanceDays)) * 100;
        if (percentage < 75.0f) {
            found = true;
            cout << "Roll Number: " << rollNumbers[i] << "\n";
            cout << "Name: " << names[i] << "\n";
            cout << "Attendance: " << percentage << "%\n\n";
        }
    }
    if (!found) {
        cout << "All students have satisfactory attendance.\n";
    }
}
void gradeSummary(char grades[], int studentCount) {
    int A = 0, B = 0, C = 0, F = 0;
    for (int i = 0; i < studentCount; i++) {
        if (grades[i] == 'A') A++;
        else if (grades[i] == 'B') B++;
        else if (grades[i] == 'C') C++;
        else F++;
    }
    cout << "\n--- Grade Summary ---\n";
    cout << "A: " << A << endl;
    cout << "B: " << B << endl;
    cout << "C: " << C << endl;
    cout << "F: " << F << endl;
}
void exportDataToFile(string names[], int rollNumbers[], int marks[][3], float averages[], char grades[], bool attendance[][MAX_DAYS], int studentCount, int totalAttendanceDays) {
    ofstream file("StudentReport.txt");
    if (!file) {
        cout << "Error opening file.\n";
        return;
    }
    file << "--- Student Management System Report ---\n\n";
    for (int i = 0; i < studentCount; i++) {
        file << "Name: " << names[i] << "\n";
        file << "Roll: " << rollNumbers[i] << "\n";
        file << "Marks: " << marks[i][0] << ", " << marks[i][1] << ", " << marks[i][2] << "\n";
        file << "Total: " << calculateTotalMarks(marks[i]) << "\n";
        file << "Average: " << averages[i] << "\n";
        file << "Grade: " << grades[i] << "\n";
        int present = 0;
        for (int d = 0; d < totalAttendanceDays; d++)
            if (attendance[i][d]) present++;
        float percent = (totalAttendanceDays == 0) ? 0 : (present * 100.0f / totalAttendanceDays);
        file << "Attendance: " << percent << "%\n\n";
    }
    file.close();
    cout << "Data exported successfully to StudentReport.txt\n";
}
//----------------------------------------------------------------------------------------------------------------------
int main() {
    int rollNumbers[MAX_STUDENTS];
    string names[MAX_STUDENTS];
    int marks[MAX_STUDENTS][3];
    float averages[MAX_STUDENTS];
    char grades[MAX_STUDENTS];
    bool attendance[MAX_STUDENTS][MAX_DAYS] = {false};
    int studentCount = 0;
    int totalAttendanceDays = 0;
    int choice;
    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n2. Display All Students\n3. Search Student\n";
        cout << "4. Update Marks\n5. Delete Student\n6. Top 3 Students\n";
        cout << "7. Mark Attendance\n8. Update Attendance\n9. Display a Single Student's Attendance\n10. Attendance Summary\n";
        cout << "11. Grade Summary\n12. Check Attendance Status\n13. Export data to text file\n14. Exit";
        cout << "\n\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addStudent(names, marks, rollNumbers, averages, grades, studentCount); break;
            case 2: displayAllStudents(names, marks, rollNumbers, averages, grades, studentCount); break;
            case 3: searchByRollNumber(rollNumbers, studentCount, names, marks, averages, grades); break;
            case 4: updateMarks(rollNumbers, studentCount, marks, averages, grades); break;
            case 5: deleteByRollNumber(rollNumbers, studentCount, names, marks, averages, grades); break;
            case 6: displayTop3Students(rollNumbers, names, marks, averages, grades, studentCount); break;
            case 7: markStudentAttendance(studentCount, attendance, totalAttendanceDays); break;
            case 8: updateStudentAttendance(rollNumbers, attendance, studentCount); break;
            case 9: displayStudentAttendance(rollNumbers, attendance, studentCount); break;
            case 10: attendanceSummary(rollNumbers, studentCount, attendance, totalAttendanceDays); break;
            case 11: gradeSummary(grades, studentCount); break;
            case 12: attendanceWarningList(rollNumbers, names, attendance, studentCount, totalAttendanceDays); break;
            case 13: exportDataToFile(names, rollNumbers, marks, averages, grades, attendance, studentCount, totalAttendanceDays); break;
            case 14: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    }
    while (choice != 14);
    return 0;
}