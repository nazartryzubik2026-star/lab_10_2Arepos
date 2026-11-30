#include <iostream>
#include <string>
#include <limits>
#include "student10_2_a.h"

using namespace std;

namespace {
    void ClearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int ReadMenuItem() {
        int item;
        while (true) {
            cout << "Choose action:" << endl;
            cout << "  [1] - input data from keyboard" << endl;
            cout << "  [2] - print data table" << endl;
            cout << "  [3] - physical sort (avg desc, 3rd grade desc, surname desc)" << endl;
            cout << "  [4] - index sort and print" << endl;
            cout << "  [5] - binary search (by surname, avg, 3rd grade)" << endl;
            cout << "  [0] - exit" << endl;
            cout << "Enter choice: ";
            if (cin >> item && item >= 0 && item <= 5) {
                return item;
            }
            cout << "Invalid menu choice. Enter a number from 0 to 5." << endl;
            ClearInput();
        }
    }
}

int main() {
    Student* p = nullptr;
    int N = 0;
    int menuItem = -1;

    do {
        cout << endl;
        menuItem = ReadMenuItem();
        cout << endl;

        switch (menuItem) {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            SortPhysical(p, N);
            cout << "Array sorted physically." << endl;
            break;
        case 4: {
            int* idx = IndexSort(p, N);
            PrintIndexSorted(p, idx, N);
            delete[] idx;
            break;
        }
        case 5: {
            if (p == nullptr || N <= 0) {
                cout << "Array is empty. Input data first." << endl;
                break;
            }
            string prizv;
            double avg = 0.0;
            int info = 0;

            ClearInput();
            cout << "Enter search keys:" << endl;
            cout << "  last name: ";
            getline(cin, prizv);
            cout << "  average grade: ";
            while (!(cin >> avg)) {
                cout << "  invalid number, enter average grade again: ";
                ClearInput();
            }
            cout << "  third subject (CS) grade: ";
            while (!(cin >> info)) {
                cout << "  invalid integer, enter third subject grade again: ";
                ClearInput();
            }

            int found = BinSearch(p, N, prizv, avg, info);
            if (found != -1) {
                cout << "Student found at position #" << (found + 1) << "." << endl;
            }
            else {
                cout << "Student not found (ensure array is physically sorted first)." << endl;
            }
            break;
        }
        case 0:
            break;
        }
    } while (menuItem != 0);

    delete[] p;
    return 0;
}