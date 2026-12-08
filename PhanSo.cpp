#include "PhanSo.h"

PhanSo::PhanSo(ll t, ll m) {
    tu = t;
    mau = m;
    hople = true;
    RutGon();
}

bool PhanSo::Xulimau() {
    if (mau == 0) {
        cout << "Lỗi định dạng số. Mẫu số bằng 0" << endl;
        hople = false;
        return false;
    }
    if (mau < 0) {
        tu = -tu;
        mau = -mau;
    }
    return true;
}

void PhanSo::RutGon() {
    if (!Xulimau()) return;
    ll a = llabs(tu), b = llabs(mau);
    ll ucln = std::gcd(a, b);
    tu /= ucln;
    mau /= ucln;
}

PhanSo PhanSo::operator - () const {
    return PhanSo(-tu, mau);
}

PhanSo operator + (const PhanSo& x, const PhanSo& y) {
    return PhanSo(x.tu * y.mau + x.mau * y.tu, x.mau * y.mau);
}

PhanSo operator - (const PhanSo& x, const PhanSo& y) {
    return PhanSo(x.tu * y.mau - x.mau * y.tu, x.mau * y.mau);
}

PhanSo operator * (const PhanSo& x, const PhanSo& y) {
    return PhanSo(x.tu * y.tu, x.mau * y.mau);
}

PhanSo operator / (const PhanSo& x, const PhanSo& y) {
    return PhanSo(x.tu * y.mau, x.mau * y.tu);
}

bool PhanSo::operator == (const PhanSo& b) const {
    return tu * b.mau == b.tu * mau;
}

bool PhanSo::operator != (const PhanSo& b) const {
    return tu * b.mau != b.tu * mau;
}

istream& operator >> (istream& nhap, PhanSo& x) {
    nhap >> x.tu >> x.mau;
    x.hople = true;
    x.RutGon();
    return nhap;
}

ostream& operator << (ostream& xuat, const PhanSo& x) {
    if (!x.hople) return xuat;
    if (x.mau == 1) xuat << x.tu;
    else xuat << x.tu << "/" << x.mau;
    return xuat;
}

double abs(const PhanSo& x) {
    if (!x.hople || x.mau == 0) return 0.0;
    return static_cast<double>(llabs(x.tu)) / x.mau;
}
