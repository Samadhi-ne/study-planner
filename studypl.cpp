#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

struct Subject {
    string name;
    int day;
    int month;
    int year;
    int totalTopics;
    int doneTopics;
};

int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= low && value <= high) return value;
            cout << "Please enter a number from " << low
                 << " to " << high << "." << endl;
        } else {
            if (cin.eof()) {
                cout << endl << "Input closed. Goodbye!" << endl;
                exit(0);
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "That is not a number. Try again." << endl;
        }
    }
}

int daysLeft(const Subject& s) {
    time_t now = time(0);
    tm exam = tm();
    exam.tm_mday = s.day;
    exam.tm_mon = s.month - 1;
    exam.tm_year = s.year - 1900;
    exam.tm_hour = 12;
    time_t examTime = mktime(&exam);
    return (int)(difftime(examTime, now) / (60 * 60 * 24));
}

bool closerExam(const Subject& a, const Subject& b) {
    return daysLeft(a) < daysLeft(b);
}

void addSubject(vector<Subject>& subjects) {
    Subject s;
    cout << "Subject name: ";
    getline(cin, s.name);
    if (s.name.empty()) {
        cout << "Name cannot be empty." << endl;
        return;
    }
    s.day = readInt("Exam day (1-31): ", 1, 31);
    s.month = readInt("Exam month (1-12): ", 1, 12);
    s.year = readInt("Exam year (e.g. 2027): ", 2026, 2100);
    s.totalTopics = readInt("Number of topics (1-200): ", 1, 200);
    s.doneTopics = 0;
    subjects.push_back(s);
    sort(subjects.begin(), subjects.end(), closerExam);
    cout << "Subject added!" << endl;
}

void showSubjects(const vector<Subject>& subjects) {
    if (subjects.empty()) {
        cout << "No subjects yet." << endl;
        return;
    }
    for (size_t i = 0; i < subjects.size(); i++) {
        int percent = 0;
        if (subjects[i].totalTopics > 0) {
            percent = subjects[i].doneTopics * 100 / subjects[i].totalTopics;
        }
        cout << i + 1 << ". " << subjects[i].name
             << " - " << daysLeft(subjects[i]) << " days left"
             << " - " << subjects[i].doneTopics << "/"
             << subjects[i].totalTopics << " topics (" << percent << "%)" << endl;
    }
}

void markTopicDone(vector<Subject>& subjects) {
    if (subjects.empty()) {
        cout << "No subjects yet." << endl;
        return;
    }
    showSubjects(subjects);
    int n = readInt("Which subject number? ", 1, (int)subjects.size());
    Subject& s = subjects[n - 1];
    if (s.doneTopics >= s.totalTopics) {
        cout << "All topics already done!" << endl;
        return;
    }
    s.doneTopics++;
    cout << "Topic marked done!" << endl;
}

void deleteSubject(vector<Subject>& subjects) {
    if (subjects.empty()) {
        cout << "No subjects yet." << endl;
        return;
    }
    showSubjects(subjects);
    int n = readInt("Which subject number to delete? ", 1, (int)subjects.size());
    cout << "Deleted " << subjects[n - 1].name << "." << endl;
    subjects.erase(subjects.begin() + (n - 1));
}

void suggestStudy(const vector<Subject>& subjects) {
    if (subjects.empty()) {
        cout << "No subjects yet." << endl;
        return;
    }
    const double HOURS_PER_TOPIC = 2.0;
    cout << fixed << setprecision(1);
    for (size_t i = 0; i < subjects.size(); i++) {
        int remaining = subjects[i].totalTopics - subjects[i].doneTopics;
        int days = daysLeft(subjects[i]);
        cout << i + 1 << ". " << subjects[i].name << ": ";
        if (remaining <= 0) {
            cout << "all topics done!" << endl;
        } else if (days <= 0) {
            cout << "exam is today or very soon, " << remaining
                 << " topics still left!" << endl;
        } else {
            double hoursNeeded = remaining * HOURS_PER_TOPIC;
            double perDay = hoursNeeded / days;
            cout << remaining << " topics left, study about "
                 << perDay << " hours per day" << endl;
        }
    }
}

void saveSubjects(const vector<Subject>& subjects) {
    ofstream file("subjects.txt");
    for (size_t i = 0; i < subjects.size(); i++) {
        file << subjects[i].name << "\n"
             << subjects[i].day << " " << subjects[i].month << " "
             << subjects[i].year << " " << subjects[i].totalTopics << " "
             << subjects[i].doneTopics << "\n";
    }
}

void loadSubjects(vector<Subject>& subjects) {
    ifstream file("subjects.txt");
    if (!file) return;
    Subject s;
    while (getline(file, s.name)) {
        if (!(file >> s.day >> s.month >> s.year
                   >> s.totalTopics >> s.doneTopics)) break;
        file.ignore();
        subjects.push_back(s);
    }
    sort(subjects.begin(), subjects.end(), closerExam);
}

int main() {
    vector<Subject> subjects;
    loadSubjects(subjects);
    int choice = 0;

    while (choice != 6) {
        cout << "\n=== Study Planner v6 ===" << endl;
        cout << "1. Add subject" << endl;
        cout << "2. View subjects" << endl;
        cout << "3. Mark topic done" << endl;
        cout << "4. Study suggestions" << endl;
        cout << "5. Delete subject" << endl;
        cout << "6. Exit" << endl;
        choice = readInt("Choose: ", 1, 6);

        if (choice == 1) {
            addSubject(subjects);
            saveSubjects(subjects);
        }
        else if (choice == 2) showSubjects(subjects);
        else if (choice == 3) {
            markTopicDone(subjects);
            saveSubjects(subjects);
        }
        else if (choice == 4) suggestStudy(subjects);
        else if (choice == 5) {
            deleteSubject(subjects);
            saveSubjects(subjects);
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}