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

const double EPS       = 1e-9;   // so sanh bang nhau / "bang 0" (tuong doi)
const double EPS_PIVOT = 1e-12;  // nguong phan tu tru, NHAN voi do lon ma tran
const int    MAXN      = 5;      // cap toi da cua MaTran

// Nem ra khi het du lieu nhap (EOF / Ctrl+D / Ctrl+Z)
struct HetDuLieu {};

struct MaTran {
    int n;
    double a[MAXN + 1][MAXN + 1];   // dung chi so 1..n

    MaTran(int _n = 0, double val = 0);

    void khoiTaoDonVi();
    bool laMaTranKhong() const;
    bool laSuyBien() const;
    bool huuHan() const;            // moi phan tu deu la so huu han (khong NaN/Inf)
    double docLonNhat() const;      // max |a[i][j]|
    int  hang() const;              // hang (rank) cua ma tran

    MaTran layMaTranCon(int hangBo, int cotBo) const;
    int timHangTru(int cot, int hangBatDau) const;
    void hoanDoiHang(int h1, int h2);
    void chiaHang(int hang, double heSo);
    void khuHang(int hangNguon, int hangDich, double heSo);

    double det() const;
    bool timNghichDao(MaTran& res) const;   // khong nem loi; false neu suy bien
    MaTran nghichDao() const;               // NEM domain_error neu suy bien

    // Khac cap -> NEM invalid_argument (khong am tham tra ve ma tran rong nua)
    MaTran operator+(const MaTran& b) const;
    MaTran operator-(const MaTran& b) const;
    MaTran operator*(const MaTran& b) const;
    // N / M  :=  M^-1 * N   (chia trai, nghiem cua M*X = N). NEM neu M suy bien.
    MaTran operator/(const MaTran& b) const;
    MaTran operator-() const;

    bool operator==(const MaTran& b) const;
    bool operator!=(const MaTran& b) const;
    bool operator==(double val) const;      // so sanh voi val * I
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

#endif
