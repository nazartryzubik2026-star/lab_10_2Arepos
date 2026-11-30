#pragma once
#include <string>

enum Spec { KN, INF, ME, FI, TN };

struct Student {
    std::string prizv;
    int kurs;
    Spec spec;
    int physics;
    int math;
    int info;
    double avg;
};

std::string GetSpecName(Spec spec);
double CalcAvg(int physics, int math, int info);

void Create(Student*& p, int& N);
void Print(const Student* p, const int N);

void SortPhysical(Student* p, const int N);
int* IndexSort(const Student* p, const int N);
void PrintIndexSorted(const Student* p, const int* I, const int N);

int BinSearch(const Student* p, const int N, const std::string& prizv,
    const double avg, const int info);