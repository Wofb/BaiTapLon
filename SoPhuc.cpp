#include "SoPhuc.h"
#include <cmath>
#include <stdexcept>
using namespace std;

SoPhuc SoPhuc::operator+(const SoPhuc& o) const { return SoPhuc(thuc + o.thuc, ao + o.ao); }
SoPhuc SoPhuc::operator-(const SoPhuc& o) const { return SoPhuc(thuc - o.thuc, ao - o.ao); }
SoPhuc SoPhuc::operator-() const { return SoPhuc(-thuc, -ao); }

SoPhuc SoPhuc::operator*(const SoPhuc& o) const {
    return SoPhuc(thuc * o.thuc - ao * o.ao,
                  thuc * o.ao + ao * o.thuc);
}
SoPhuc SoPhuc::operator/(const SoPhuc& o) const {
    double mau = o.thuc * o.thuc + o.ao * o.ao;
    if (isZero(mau)) throw runtime_error("Chia cho so phuc 0 + 0i");
    return SoPhuc((thuc * o.thuc + ao * o.ao) / mau,
                  (ao * o.thuc - thuc * o.ao) / mau);
}

bool SoPhuc::operator==(const SoPhuc& o) const {
    return equalReal(thuc, o.thuc) && equalReal(ao, o.ao);
}
bool SoPhuc::operator!=(const SoPhuc& o) const { return !(*this == o); }

bool isZero(const SoPhuc& z) { return isZero(z.thuc) && isZero(z.ao); }
double abs(const SoPhuc& z) { return sqrt(z.thuc * z.thuc + z.ao * z.ao); }

istream& operator>>(istream& in, SoPhuc& z) {
    in >> z.thuc >> z.ao;
    return in;
}
ostream& operator<<(ostream& out, const SoPhuc& z) {
    double a = chuanHoa(z.thuc), b = chuanHoa(z.ao);

    if (b == 0) { out << doubleToString(a); return out; }
    double bb = fabs(b);
    string ims = equalReal(bb, 1.0) ? "i" : doubleToString(bb) + "i";

    if (a == 0) {                       
        out << (b < 0 ? "-" : "") << ims;
    } else {                            
        out << doubleToString(a) << (b < 0 ? " - " : " + ") << ims;
    }
    return out;
}
