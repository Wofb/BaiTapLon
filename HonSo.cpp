#include "HonSo.h"

HonSo::HonSo(ll ng, ll t, ll m) : PhanSo(t, m) {
    nguyen = ng;
    ChuanHoa();
}

HonSo::HonSo(const PhanSo& ps) : PhanSo(ps) {
    nguyen = 0;
    ChuanHoa();
}

void HonSo::ChuanHoa() {
    if (!Xulimau()) return;
    ll trituyetdoitu = llabs(tu);
    ll them_nguyen = trituyetdoitu / mau;
    ll tuhonso = trituyetdoitu % mau;

    ll dau = 1;
    if (nguyen < 0 || (nguyen == 0 && tu < 0)) {
        dau = -1;
    }

    ll tong_nguyen = llabs(nguyen) + them_nguyen;
    nguyen = dau * tong_nguyen;
    tu = tuhonso;

    // Giữ dấu ở tử nếu phần nguyên bằng 0 (ví dụ: -1/3)
    if (nguyen == 0) tu = dau * tuhonso;

    ll a = llabs(tu), b = llabs(mau);
    ll ucln = std::gcd(a, b);
    tu /= ucln;
    mau /= ucln;
}

PhanSo HonSo::HonsosangPhanso() const {
    if (!hople) return PhanSo(0, 1);
    ll dau = (nguyen < 0) ? -1 : 1;
    ll tong_tu = dau * (llabs(nguyen) * mau + tu);
    return PhanSo(tong_tu, mau);
}

HonSo HonSo::operator - () const {
    return HonSo(-HonsosangPhanso());
}

HonSo operator + (const HonSo& x, const HonSo& y) {
    return HonSo(x.HonsosangPhanso() + y.HonsosangPhanso());
}

HonSo operator - (const HonSo& x, const HonSo& y) {
    return HonSo(x.HonsosangPhanso() - y.HonsosangPhanso());
}

HonSo operator * (const HonSo& x, const HonSo& y) {
    return HonSo(x.HonsosangPhanso() * y.HonsosangPhanso());
}

HonSo operator / (const HonSo& x, const HonSo& y) {
    return HonSo(x.HonsosangPhanso() / y.HonsosangPhanso());
}

istream& operator >> (istream& nhap, HonSo& x) {
    nhap >> x.nguyen >> x.tu >> x.mau;
    x.hople = true;
    x.ChuanHoa();
    return nhap;
}

ostream& operator << (ostream& xuat, const HonSo& x) {
    if (!x.hople) return xuat;
    if (x.tu == 0) {
        xuat << x.nguyen;
    } else if (x.nguyen == 0) {
        xuat << x.tu << "/" << x.mau;
    } else {
        xuat << x.nguyen << " " << x.tu << "/" << x.mau;
    }
    return xuat;
}

double abs(const HonSo& x) {
    return abs(x.HonsosangPhanso());
}
