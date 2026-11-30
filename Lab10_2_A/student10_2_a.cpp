#include "student10_2_a.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

namespace {
    void ClearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int ReadIntInRange(const string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val && val >= minVal && val <= maxVal) {
                return val;
            }
            cout << "Invalid input. Enter an integer between "
                << minVal << " and " << maxVal << "." << endl;
            ClearInput();
        }
    }

    bool IsBeforeInOrder(const Student& a, const Student& b) {
        const double eps = 1e-6;
        if (fabs(a.avg - b.avg) > eps) {
            return a.avg > b.avg;
        }
        if (a.info != b.info) {
            return a.info > b.info;
        }
        return a.prizv > b.prizv;
    }
}

string GetSpecName(Spec spec) {
    switch (spec) {
    case KN:  return "Computer Science";
    case INF: return "Informatics";
    case ME:  return "Math and Economics";
    case FI:  return "Physics and CS";
    case TN:  return "Manual Training";
    default:  return "Unknown Specialty";
    }
}

double CalcAvg(int physics, int math, int info) {
    return (physics + math + info) / 3.0;
}

void Create(Student*& p, int& N) {
    delete[] p;
    N = ReadIntInRange("Enter number of students: ", 1, 10000);
    p = new Student[N];

    for (int i = 0; i < N; i++) {
        cout << "Student #" << i + 1 << ":" << endl;
        ClearInput();
        cout << "  last name: ";
        getline(cin, p[i].prizv);
        while (p[i].prizv.empty()) {
            cout << "  last name cannot be empty. Enter last name: ";
            getline(cin, p[i].prizv);
        }

        p[i].kurs = ReadIntInRange("  course (1-6): ", 1, 6);
        int ispec = ReadIntInRange("  specialty (0-CS, 1-INF, 2-ME, 3-FI, 4-TN): ", 0, 4);
        p[i].spec = static_cast<Spec>(ispec);

        p[i].physics = ReadIntInRange("  physics grade (1-5): ", 1, 5);
        p[i].math = ReadIntInRange("  math grade (1-5): ", 1, 5);
        p[i].info = ReadIntInRange("  computer science grade (1-5): ", 1, 5);
        p[i].avg = CalcAvg(p[i].physics, p[i].math, p[i].info);
        cout << endl;
    }
}

void Print(const Student* p, const int N) {
    if (p == nullptr || N <= 0) {
        cout << "Array is empty." << endl;
        return;
    }

    cout << "=======================================================================================" << endl;
    cout << "|  #  |    Last Name    | Course |        Specialty        | Phy | Mat | CS  |  Avg  |" << endl;
    cout << "---------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++) {
        cout << "| " << setw(3) << right << i + 1 << " "
            << "| " << setw(15) << left << p[i].prizv << " "
            << "| " << setw(6) << right << p[i].kurs << " "
            << "| " << setw(23) << left << GetSpecName(p[i].spec) << " "
            << "| " << setw(3) << right << p[i].physics << " "
            << "| " << setw(3) << right << p[i].math << " "
            << "| " << setw(3) << right << p[i].info << " "
            << "| " << setw(5) << fixed << setprecision(2) << right << p[i].avg << " |" << endl;
    }

    cout << "=======================================================================================" << endl;
    cout << endl;
}

void SortPhysical(Student* p, const int N) {
    if (p == nullptr || N <= 1) {
        return;
    }

    for (int i0 = 0; i0 < N - 1; i0++) {
        for (int i1 = 0; i1 < N - i0 - 1; i1++) {
            if (!IsBeforeInOrder(p[i1], p[i1 + 1])) {
                Student tmp = p[i1];
                p[i1] = p[i1 + 1];
                p[i1 + 1] = tmp;
            }
        }
    }
}

int* IndexSort(const Student* p, const int N) {
    if (p == nullptr || N <= 0) {
        return nullptr;
    }

    int* I = new int[N];
    for (int i = 0; i < N; i++) {
        I[i] = i;
    }

    for (int i = 1; i < N; i++) {
        int value = I[i];
        int j = i - 1;
        while (j >= 0 && !IsBeforeInOrder(p[I[j]], p[value])) {
            I[j + 1] = I[j];
            j--;
        }
        I[j + 1] = value;
    }

    return I;
}

void PrintIndexSorted(const Student* p, const int* I, const int N) {
    if (p == nullptr || I == nullptr || N <= 0) {
        cout << "Index array is empty." << endl;
        return;
    }

    cout << "=======================================================================================" << endl;
    cout << "|  #  |    Last Name    | Course |        Specialty        | Phy | Mat | CS  |  Avg  |" << endl;
    cout << "---------------------------------------------------------------------------------------" << endl;

    for (int i = 0; i < N; i++) {
        const Student& s = p[I[i]];
        cout << "| " << setw(3) << right << i + 1 << " "
            << "| " << setw(15) << left << s.prizv << " "
            << "| " << setw(6) << right << s.kurs << " "
            << "| " << setw(23) << left << GetSpecName(s.spec) << " "
            << "| " << setw(3) << right << s.physics << " "
            << "| " << setw(3) << right << s.math << " "
            << "| " << setw(3) << right << s.info << " "
            << "| " << setw(5) << fixed << setprecision(2) << right << s.avg << " |" << endl;
    }

    cout << "=======================================================================================" << endl;
    cout << endl;
}

int BinSearch(const Student* p, const int N, const std::string& prizv,
    const double avg, const int info) {
    if (p == nullptr || N <= 0) {
        return -1;
    }

    const double eps = 1e-6;
    int L = 0;
    int R = N - 1;

    while (L <= R) {
        int m = L + (R - L) / 2;

        bool sameAvg = fabs(p[m].avg - avg) <= eps;
        bool sameInfo = (p[m].info == info);
        bool samePrizv = (p[m].prizv == prizv);

        if (sameAvg && sameInfo && samePrizv) {
            return m;
        }

        bool targetComesEarlier = false;
        if (!sameAvg) {
            targetComesEarlier = (avg > p[m].avg);
        }
        else if (!sameInfo) {
            targetComesEarlier = (info > p[m].info);
        }
        else {
            targetComesEarlier = (prizv > p[m].prizv);
        }

        if (targetComesEarlier) {
            R = m - 1;
        }
        else {
            L = m + 1;
        }
    }

    return -1;
}