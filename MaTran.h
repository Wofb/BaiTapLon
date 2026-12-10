#ifndef MATRAN_H
#define MATRAN_H

#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
#include <algorithm>
#include <limits>
#include <stdexcept>

using namespace std;

const double EPS       = 1e-9;   
const double EPS_PIVOT = 1e-12;  
const int    MAXN      = 4;

struct HetDuLieu {};

struct MaTran {
    int n;
    double a[MAXN + 1][MAXN + 1];

    MaTran(int _n = 0, double val = 0);

    void khoiTaoDonVi();
    bool laMaTranKhong() const;
    bool laSuyBien() const;
    bool huuHan() const;
    double docLonNhat() const;
    int  hang() const;

    MaTran layMaTranCon(int hangBo, int cotBo) const;
    int timHangTru(int cot, int hangBatDau) const;
    void hoanDoiHang(int h1, int h2);
    void chiaHang(int hang, double heSo);
    void khuHang(int hangNguon, int hangDich, double heSo);

    double det() const;
    bool timNghichDao(MaTran& res) const;
    MaTran nghichDao() const;

    MaTran operator+(const MaTran& b) const;
    MaTran operator-(const MaTran& b) const;
    MaTran operator*(const MaTran& b) const;

    MaTran operator/(const MaTran& b) const;
    MaTran operator-() const;

    bool operator==(const MaTran& b) const;
    bool operator!=(const MaTran& b) const;
    bool operator==(double val) const;
    bool operator!=(double val) const;

    friend istream& operator>>(istream& is, MaTran& m);
    friend ostream& operator<<(ostream& os, const MaTran& m);
};

enum KetQuaPT { PT_VO_NGHIEM, PT_DUY_NHAT, PT_VO_SO_NGHIEM };

/* Giai M*X = N. X: nghiem duy nhat / mot nghiem rieng (tham so tu do = 0).
 soThamSo: so tham so tu do cho MOI cot cua X (= n - rank(M)).*/
KetQuaPT giaiPhuongTrinhMaTran(const MaTran& M, const MaTran& N, MaTran& X, int& soThamSo);

void xoaBoDemNhap();
int nhapSoNguyen(const string& thongBao);
int nhapCapMaTran();
MaTran nhapMaTran(int n, const string& ten);
void bienLuanPhuongTrinhMaTran(const MaTran& M, const MaTran& N);
void giaiDang1MaTran();
void giaiDang2MaTran();
void chayMenuTestMaTran();

inline bool isZero(const MaTran& M){
    return M.laMaTranKhong();
}
#endif
