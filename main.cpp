#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int G = 5;

struct Student {
    string name;
    int grades[G];
};

int readStudents(const string& fn, Student s[], int maxN) {
    ifstream fin(fn);
    if (!fin.is_open()) { cout << "No file\n"; return 0; }

    int n = 0;
    while (n < maxN && fin >> s[n].name) {
        for (int i = 0; i < G; ++i) fin >> s[n].grades[i];
        ++n;
    }
    return n;
}

double avg(const Student* s, int idx) {
    int sum = 0;
    for (int i = 0; i < G; ++i) sum += s[idx].grades[i];
    return (double)sum / G;
}

void sortByAvg(Student s[], int n) {
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - 1 - i; ++j)
            if (avg(s, j) < avg(s, j + 1)) {
                Student t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
}

void writeStudents(const string& fn, const Student* s, int n) {
    ofstream fout(fn);
    for (int i = 0; i < n; ++i) {
        fout << s[i].name;
        for (int j = 0; j < G; ++j) fout << " " << s[i].grades[j];
        fout << " avg=" << avg(s, i) << "\n";
    }
}

int main() {
    Student s[100];
    int n = readStudents("in.txt", s, 100);
    if (n == 0) { cout << "Empty\n"; return 1; }

    sortByAvg(s, n);
    writeStudents("out.txt", s, n);
    cout << "Done\n";
    return 0;
}