#ifndef HONSO_H
#define HONSO_H

#include "PhanSo.h"

struct HonSo : public PhanSo {
    ll nguyen;

    HonSo(ll ng = 0, ll t = 0, ll m = 1);
    HonSo(const PhanSo& ps);

    // Chuyển dấu ra phần nguyên và rút gọn phần phân số
    void ChuanHoa();

    // Chuyển hỗn số thành phân số
    PhanSo HonsosangPhanso() const;

    // Toán tử đảo dấu (-x)
    HonSo operator - () const;

    // Các toán tử số học
    friend HonSo operator + (const HonSo& x, const HonSo& y);
    friend HonSo operator - (const HonSo& x, const HonSo& y);
    friend HonSo operator * (const HonSo& x, const HonSo& y);
    friend HonSo operator / (const HonSo& x, const HonSo& y);

    // Nhập xuất luồng
    friend istream& operator >> (istream& nhap, HonSo& x);
    friend ostream& operator << (ostream& xuat, const HonSo& x);
};

// Hàm abs() tương thích với Solver.h
double abs(const HonSo& x);

inline bool isZero(const HonSo& x){
    return x.nguyen == 0 && x.tu == 0;
}

#endif
