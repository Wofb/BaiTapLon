#ifndef PHANSO_H
#define PHANSO_H

#include <iostream>
#include <numeric>
#include <cmath>
#include<cstdlib>

using namespace std;
typedef long long ll;

struct PhanSo {
    ll tu, mau;
    bool hople;

    PhanSo(ll t = 0, ll m = 1);

    // Xử lí mẫu bằng 0 và chuẩn hóa dấu ở tử
    bool Xulimau();

    // Đưa phân số về dạng tối giản
    void RutGon();

    // Toán tử đảo dấu (-x)
    PhanSo operator - () const;

    // Các toán tử số học cơ bản
    friend PhanSo operator + (const PhanSo& x, const PhanSo& y);
    friend PhanSo operator - (const PhanSo& x, const PhanSo& y);
    friend PhanSo operator * (const PhanSo& x, const PhanSo& y);
    friend PhanSo operator / (const PhanSo& x, const PhanSo& y);

    // Toán tử so sánh
    bool operator == (const PhanSo& b) const;
    bool operator != (const PhanSo& b) const;

    // Nhập xuất luồng
    friend istream& operator >> (istream& nhap, PhanSo& x);
    friend ostream& operator << (ostream& xuat, const PhanSo& x);
};

// Hàm abs() tương thích với Solver.h
double abs(const PhanSo& x);

inline bool isZero(const PhanSo& x){
    return x.tu == 0;
}
#endif
