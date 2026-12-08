#ifndef SOPHUC_H
#define SOPHUC_H
#include <iostream>
#include "TienIchSoThuc.h"

struct SoPhuc {
    double thuc, ao;

    SoPhuc(double t = 0, double a = 0) : thuc(t), ao(a) {}

    SoPhuc operator+(const SoPhuc& o) const;
    SoPhuc operator-(const SoPhuc& o) const;
    SoPhuc operator*(const SoPhuc& o) const;
    SoPhuc operator/(const SoPhuc& o) const;   
    SoPhuc operator-() const;

    bool operator==(const SoPhuc& o) const;
    bool operator!=(const SoPhuc& o) const;

    friend std::istream& operator>>(std::istream& in, SoPhuc& z);
    friend std::ostream& operator<<(std::ostream& out, const SoPhuc& z);
};

bool isZero(const SoPhuc& z);
double abs(const SoPhuc& z);  

#endif
