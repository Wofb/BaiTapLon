#include "MaTran.h"
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cctype>

namespace {
// Hai so bang nhau theo sai so TUONG DOI (voi gia tri nho thi la tuyet doi)
bool ganBang(double x, double y) {
    if(!isfinite(x) || !isfinite(y)) return false;
    double m = max(1.0, max(fabs(x), fabs(y)));
    return fabs(x - y) <= EPS * m;
}
}

MaTran::MaTran(int _n, double val) {
    if(_n < 0) _n = 0;
    if(_n > MAXN) _n = MAXN;
    n = _n;
    for(int i=1;i<=MAXN;i++)
        for(int j=1;j<=MAXN;j++) a[i][j] = (i==j && i<=n) ? val : 0.0;
}

void MaTran::khoiTaoDonVi() {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) a[i][j] = (i == j) ? 1.0 : 0.0;
}

bool MaTran::laMaTranKhong() const {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            if(!(fabs(a[i][j]) <= EPS)) return false;   // NaN cung -> false
    return true;
}

bool MaTran::huuHan() const {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            if(!isfinite(a[i][j])) return false;
    return true;
}

double MaTran::docLonNhat() const {
    double m = 0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) m = max(m, fabs(a[i][j]));
    return m;
}

bool MaTran::laSuyBien() const {
    MaTran tmp(n);
    return !timNghichDao(tmp);
}

int MaTran::hang() const {
    MaTran t = *this;
    double tol = EPS_PIVOT * t.docLonNhat();
    int r = 0;
    for(int c=1;c<=n && r<n;c++) {
        int piv = t.timHangTru(c, r+1);
        if(fabs(t.a[piv][c]) <= tol) continue;
        t.hoanDoiHang(r+1, piv);
        r++;
        for(int k=r+1;k<=n;k++) t.khuHang(r, k, t.a[k][c] / t.a[r][c]);
    }
    return r;
}

MaTran MaTran::layMaTranCon(int hangBo, int cotBo) const {
    MaTran sub(n - 1);
    int r = 1;
    for(int i=1;i<=n;i++) {
        if(i == hangBo) continue;
        int c = 1;
        for(int j=1;j<=n;j++) {
            if(j == cotBo) continue;
            sub.a[r][c++] = a[i][j];
        }
        r++;
    }
    return sub;
}

int MaTran::timHangTru(int cot, int hangBatDau) const {
    int piv = hangBatDau;
    for(int i=hangBatDau+1;i<=n;i++)
        if(fabs(a[i][cot]) > fabs(a[piv][cot])) piv = i;
    return piv;
}

void MaTran::hoanDoiHang(int h1, int h2) {
    if(h1 == h2) return;
    for(int j=1;j<=n;j++) swap(a[h1][j], a[h2][j]);
}

void MaTran::chiaHang(int hang, double heSo) {
    for(int j=1;j<=n;j++) a[hang][j] /= heSo;
}

void MaTran::khuHang(int hangNguon, int hangDich, double heSo) {
    for(int j=1;j<=n;j++) a[hangDich][j] -= heSo * a[hangNguon][j];
}

double MaTran::det() const {
    if(n <= 0) return 0.0;
    if(n == 1) return a[1][1];
    if(n == 2) return a[1][1]*a[2][2] - a[1][2]*a[2][1];
    double res = 0;
    for(int c=1;c<=n;c++) {
        double sign = (c % 2 == 1) ? 1.0 : -1.0;
        res += sign * a[1][c] * layMaTranCon(1, c).det();
    }
    return res;
}

bool MaTran::timNghichDao(MaTran& res) const {
    if(n <= 0 || !huuHan()) return false;
    double tol = EPS_PIVOT * docLonNhat();      // nguong TUONG DOI theo do lon ma tran
    if(tol <= 0) return false;                  // ma tran khong

    MaTran inv(n);                              // lam tren ban nhap -> an toan khi res la *this
    inv.khoiTaoDonVi();
    MaTran tmp = *this;

    for(int i=1;i<=n;i++) {
        int piv = tmp.timHangTru(i, i);
        double div = tmp.a[piv][i];
        if(fabs(div) <= tol) return false;
        tmp.hoanDoiHang(i, piv);
        inv.hoanDoiHang(i, piv);

        tmp.chiaHang(i, div);
        inv.chiaHang(i, div);

        for(int k=1;k<=n;k++) {
            if(k == i) continue;
            double f = tmp.a[k][i];
            tmp.khuHang(i, k, f);
            inv.khuHang(i, k, f);
        }
    }
    if(!inv.huuHan()) return false;             // tran so
    res = inv;
    return true;
}

MaTran MaTran::nghichDao() const {
    MaTran res(n);
    if(!timNghichDao(res))
        throw domain_error("Ma tran suy bien (hoac khong hop le): khong co nghich dao");
    return res;
}

MaTran MaTran::operator+(const MaTran& b) const {
    if(n != b.n) throw invalid_argument("Cong ma tran khac cap");
    MaTran c(n);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) c.a[i][j] = a[i][j] + b.a[i][j];
    return c;
}

MaTran MaTran::operator-(const MaTran& b) const {
    if(n != b.n) throw invalid_argument("Tru ma tran khac cap");
    MaTran c(n);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) c.a[i][j] = a[i][j] - b.a[i][j];
    return c;
}

MaTran MaTran::operator*(const MaTran& b) const {
    if(n != b.n) throw invalid_argument("Nhan ma tran khac cap");
    MaTran c(n);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            for(int k=1;k<=n;k++) c.a[i][j] += a[i][k] * b.a[k][j];
    return c;
}

MaTran MaTran::operator/(const MaTran& b) const {
    if(n != b.n) throw invalid_argument("Chia ma tran khac cap");
    return b.nghichDao() * (*this);
}

MaTran MaTran::operator-() const {
    MaTran c(n);
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) c.a[i][j] = -a[i][j];
    return c;
}

bool MaTran::operator==(const MaTran& b) const {
    if(n != b.n) return false;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            if(!ganBang(a[i][j], b.a[i][j])) return false;
    return true;
}

bool MaTran::operator!=(const MaTran& b) const {
    return !(*this == b);
}

bool MaTran::operator==(double val) const {
    return *this == MaTran(n, val);             // so sanh voi val*I (val=0 -> ma tran khong)
}

bool MaTran::operator!=(double val) const {
    return !(*this == val);
}

istream& operator>>(istream& is, MaTran& m) {
    for(int i=1;i<=m.n;i++) {
        for(int j=1;j<=m.n;j++) {
            while(!(is >> m.a[i][j])) {
                if(is.eof()) return is;         // het du lieu: dung, KHONG lap vo han
                is.clear();
                is.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Gia tri khong hop le tai [" << i << "][" << j << "], nhap lai: ";
            }
        }
    }
    return is;
}

ostream& operator<<(ostream& os, const MaTran& m) {
    ios_base::fmtflags f = os.flags();
    streamsize p = os.precision();
    os << "\n" << fixed << setprecision(2);
    for(int i=1;i<=m.n;i++) {
        for(int j=1;j<=m.n;j++) {
            double v = m.a[i][j];
            if(fabs(v) < 0.005) v = 0.0;        // tranh in "-0.00"
            os << setw(8) << v << " ";
        }
        os << "\n";
    }
    os.flags(f);                                // tra lai dinh dang cu cho stream
    os.precision(p);
    return os;
}

// ---------------- Giai M*X = N (Gauss-Jordan tren [M | N]) ----------------
KetQuaPT giaiPhuongTrinhMaTran(const MaTran& M, const MaTran& N, MaTran& X, int& soThamSo) {
    int n = M.n;
    X = MaTran(n);
    soThamSo = 0;
    double g[MAXN + 1][2*MAXN + 1];
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) { g[i][j] = M.a[i][j]; g[i][n+j] = N.a[i][j]; }

    double tolM = EPS_PIVOT * M.docLonNhat();
    double tolN = EPS * max(M.docLonNhat(), N.docLonNhat());
    int pivCol[MAXN + 1] = {0};
    int r = 0;
    for(int c=1;c<=n && r<n;c++) {
        int piv = r+1;
        for(int i=r+2;i<=n;i++) if(fabs(g[i][c]) > fabs(g[piv][c])) piv = i;
        if(fabs(g[piv][c]) <= tolM || fabs(g[piv][c]) == 0) continue;
        r++;
        for(int j=1;j<=2*n;j++) swap(g[r][j], g[piv][j]);
        double d = g[r][c];
        for(int j=1;j<=2*n;j++) g[r][j] /= d;
        for(int i=1;i<=n;i++) {
            if(i == r) continue;
            double f = g[i][c];
            for(int j=1;j<=2*n;j++) g[i][j] -= f * g[r][j];
        }
        pivCol[r] = c;
    }
    // Hang con lai: ve trai = 0 -> ve phai phai = 0, neu khong thi vo nghiem
    for(int i=r+1;i<=n;i++)
        for(int j=1;j<=n;j++)
            if(fabs(g[i][n+j]) > tolN) return PT_VO_NGHIEM;

    for(int i=1;i<=r;i++)
        for(int j=1;j<=n;j++) X.a[pivCol[i]][j] = g[i][n+j];   // an tu do = 0
    soThamSo = n - r;
    return (r == n) ? PT_DUY_NHAT : PT_VO_SO_NGHIEM;
}

// --- CAC HAM TIEN ICH ROI BEN NGOAI ---

void xoaBoDemNhap() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Doc ca dong, phai la so nguyen "sach" (khong nhan 3.5, 3abc, rong...)
int nhapSoNguyen(const string& thongBao) {
    string s;
    while(true) {
        cout << thongBao;
        if(!getline(cin, s)) throw HetDuLieu();
        errno = 0;
        char* end = nullptr;
        long v = strtol(s.c_str(), &end, 10);
        bool loi = (end == s.c_str()) || errno == ERANGE || v < INT_MIN || v > INT_MAX;
        if(!loi) {
            while(*end && isspace((unsigned char)*end)) end++;
            loi = (*end != '\0');
        }
        if(!loi) return (int)v;
        cout << "Vui long nhap so nguyen hop le!\n";
    }
}

int nhapCapMaTran() {
    int n;
    string tb = "Nhap cap ma tran n (1.." + to_string(MAXN) + "): ";
    do {
        n = nhapSoNguyen(tb);
        if(n < 1 || n > MAXN)
            cout << "Cap ma tran khong hop le! Chi nhan 1.." << MAXN << ".\n";
    } while(n < 1 || n > MAXN);
    return n;
}

MaTran nhapMaTran(int n, const string& ten) {
    MaTran m(n);
    cout << "Nhap ma tran " << ten << " (" << n << "x" << n << "):\n";
    cin >> m;
    if(cin.fail()) throw HetDuLieu();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');   // bo phan thua cua dong cuoi
    return m;
}

void bienLuanPhuongTrinhMaTran(const MaTran& M, const MaTran& N) {
    if(!M.huuHan() || !N.huuHan()) {
        cout << "Du lieu co gia tri khong huu han (NaN/Inf), khong giai duoc.\n";
        return;
    }
    MaTran X;
    int t;
    switch(giaiPhuongTrinhMaTran(M, N, X, t)) {
        case PT_VO_NGHIEM:
            cout << "Phuong trinh VO NGHIEM (rank(M) != rank(M|N)).\n";
            break;
        case PT_DUY_NHAT:
            if(!X.huuHan()) { cout << "Ket qua bi tran so.\n"; break; }
            cout << "Nghiem duy nhat X =" << X;
            break;
        case PT_VO_SO_NGHIEM:
            cout << "Phuong trinh co VO SO NGHIEM (rank(M) = " << M.n - t
                 << " < " << M.n << ", moi cot co " << t << " tham so tu do).\n";
            cout << "Mot nghiem rieng (tham so tu do = 0) X =" << X;
            break;
    }
}

void giaiDang1MaTran() {
    int n = nhapCapMaTran();
    MaTran A = nhapMaTran(n, "A");
    MaTran B = nhapMaTran(n, "B");
    bienLuanPhuongTrinhMaTran(A, -B);
}

void giaiDang2MaTran() {
    int n = nhapCapMaTran();
    MaTran A = nhapMaTran(n, "A");
    MaTran B = nhapMaTran(n, "B");
    MaTran C = nhapMaTran(n, "C");
    MaTran D = nhapMaTran(n, "D");
    bienLuanPhuongTrinhMaTran(A - C, D - B);
}

void chayMenuTestMaTran() {
    try {
        while(true) {
            cout << "\n--- TEST MIEN MA TRAN ---\n";
            cout << "1. Dang 1: A*X + B = 0\n";
            cout << "2. Dang 2: A*X + B = C*X + D\n";
            cout << "0. Thoat\n";
            int chon = nhapSoNguyen("Chon: ");
            if(chon == 0) break;
            if(chon == 1) giaiDang1MaTran();
            else if(chon == 2) giaiDang2MaTran();
            else cout << "Lua chon khong hop le!\n";
        }
    } catch(const HetDuLieu&) {
        cout << "\nHet du lieu nhap, thoat chuong trinh.\n";
    } catch(const exception& e) {
        cout << "\nLoi: " << e.what() << "\n";
    }
}
