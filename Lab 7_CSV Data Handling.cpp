// Lab 7_CSV Data Handling.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

/* Activity 1
int main()
{
    ifstream file("students.csv");

    if (!file) 
    {
        cout << "Error: students.csv not found!" << endl;
        return 1;
    }

    cout << "=== Student Records ===\n" << endl;

    string line;

    getline(file, line);

    while (getline(file, line))
    {
        string name, ageStr, marksStr;

        stringstream ss(line);

        getline(ss, name, ',');
        getline(ss, ageStr, ',');
        getline(ss, marksStr, ',');

        int age = stoi(ageStr);
        double marks = stod(marksStr);

        cout << "Name: " << left << setw(6) << name
            << " | Age: " << left << setw(3) << age
            << " | Marks: " << fixed << setprecision(2) << marks << endl;

        cout << "--------------------------------------" << endl;
    }

    file.close();
    return 0;
}*/
/* Activity 2
int main() {
    ifstream file("students.csv");
    if (!file)
    {
        cout << "Error: Cannot open students.csv" << endl;
        return 1;
    }

    // ── Accumulators ────────────────────────────────────────
    int count = 0; double total = 0; double high = 0; double low = 100;
    int passC = 0; int failC = 0;
    string topName = "", lowName = "";

    // ── Skip header ─────────────────────────────────────────
    string line;
    getline(file, line);

    // ── Print table header ──────────────────────────────────
    cout << left << setw(10) << "Name"
        << setw(6) << "Age"
        << setw(8) << "Marks"
        << "Status" << endl;
    cout << string(34, '-') << endl;

    // ── Main loop — read, parse, display, accumulate ─────────
    while (getline(file, line))
    {
        string name, ageStr, marksStr;
        stringstream ss(line);
        getline(ss, name, ',');
        getline(ss, ageStr, ',');
        getline(ss, marksStr, ',');
        int age = stoi(ageStr);
        double marks = stod(marksStr);
        string status = (marks >= 50) ? "PASS" : "FAIL";

        // Display formatted row
        cout << fixed << setprecision(1);
        cout << left << setw(10) << name
            << setw(6) << age
            << setw(8) << marks
            << status << endl;

        // Accumulate
        count++; total += marks;
        if (marks > high)
        {
            high = marks; topName = name;
        }
        if (marks < low)
        {
            low = marks; lowName = name;
        }
        if (marks >= 50)
        {
            passC++;
        }
        else
        {
            failC++;
        }
    }
    file.close();
    // Print Summary
    cout << string(34, '=') << endl;
    cout << fixed << setprecision(2);
    cout << "Total students: " << count << endl;
    cout << "Class average: " << total / count << endl;
    cout << "Highest mark: " << high << " (" << topName << ")" << endl;
    cout << "Lowest mark: " << low << " (" << lowName << ")" << endl;
    cout << "Passed: " << passC << endl;
    cout << "Failed: " << failC << endl;
    return 0;
}*/
/********** Activity 3: Writing CSV Data **********/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip> // For setprecision and setw
using namespace std;

int main() {
    ifstream file("courses.csv");

    if (!file)
    {
        cout << "Error: courses.csv not found!" << endl;
        return 1;
    }

    string line;

    // Skip header
    getline(file, line);

    // Accumulators
    int count = 0;
    double totalPercent = 0;
    double highest = 0;
    double lowest = 100;

    string topName = "", topSubject = "";
    string lowName = "", lowSubject = "";

    int mathCount = 0;
    int physicsCount = 0;

    cout << "=== Course Records ===\n" << endl;

    while (getline(file, line))
    {
        string name, subject, scoreStr, maxStr;

        stringstream ss(line);

        getline(ss, name, ',');
        getline(ss, subject, ',');
        getline(ss, scoreStr, ',');
        getline(ss, maxStr, ',');

        double score = stod(scoreStr);
        double maxScore = stod(maxStr);

        double percent = (score / maxScore) * 100;

        string status = (percent >= 60) ? "PASS" : "FAIL";

        cout << left << setw(6) << name << " | "
            << left << setw(12) << subject << " | "
            << fixed << setprecision(2) << score 
            << "/" << fixed << setprecision(2) << maxScore << " | "
            << fixed << setprecision(2) << percent << "% | "
            << status << endl;

        // Accumulate
        count++;
        totalPercent += percent;

        if (percent > highest) 
        {
            highest = percent;
            topName = name;
            topSubject = subject;
        }
        if (percent < lowest) 
        {
            lowest = percent;
            lowName = name;
            lowSubject = subject;
        }

        if (subject == "Mathematics")
        {
            mathCount++;
        }
        if (subject == "Physics")
        {
            physicsCount++;
        }
    }

    file.close();

    cout << "\n=========== SUMMARY ===========" << endl;
    cout << "Total rows: " << count << endl;
    cout << "Average %: " << totalPercent / count << endl;
    cout << "Highest: " << highest << "% (" << topName << " - " << topSubject << ")" << endl;
    cout << "Lowest: " << lowest << "% (" << lowName << " - " << lowSubject << ")" << endl;
    cout << "Mathematics rows: " << mathCount << endl;
    cout << "Physics rows: " << physicsCount << endl;

    return 0;
}