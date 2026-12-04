#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

struct Subject {
    string name;
    int day;
    int month;
    int year;
};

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
    cin.ignore();
    getline(cin, s.name);
    cout << "Exam day (1-31): ";
    cin >> s.day;
    cout << "Exam month (1-12): ";
    cin >> s.month;
    cout << "Exam year (e.g. 2027): ";
    cin >> s.year;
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
        cout << i + 1 << ". " << subjects[i].name
             << " - " << daysLeft(subjects[i]) << " days left" << endl;
    }
}

int main() {
    vector<Subject> subjects;
    int choice = 0;

    while (choice != 3) {
        cout << "\n=== Study Planner v2 ===" << endl;
        cout << "1. Add subject" << endl;
        cout << "2. View subjects" << endl;
        cout << "3. Exit" << endl;
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) addSubject(subjects);
        else if (choice == 2) showSubjects(subjects);
    }

    cout << "Goodbye!" << endl;
    return 0;
}