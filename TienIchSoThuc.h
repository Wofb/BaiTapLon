#ifndef TIENICHSOTHUC_H
#define TIENICHSOTHUC_H
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>

const double EPSILON = 1e-9;

inline bool isZero(double x) { return std::fabs(x) < EPSILON; }

inline bool equalReal(double a, double b) { return isZero(a - b); }

inline double chuanHoa(double x) { return isZero(x) ? 0.0 : x; }

inline std::string doubleToString(double x, int precision = 9) {
    std::ostringstream ss;
    ss << std::setprecision(precision) << chuanHoa(x);
    return ss.str();
}

#endif
