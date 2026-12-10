#ifndef SOLVER_H
#define SOLVER_H
#include<cmath>
#include<stdexcept>

using namespace std;

enum State{
    VSN,
    VN,
    N0,
    SuyBien
};

template <typename T>
inline bool isZero(const T& v){
    return abs(v) < 1e-9;
}

template <typename T>

inline State solver(T m, T n, T &x){
    if(isZero(m)){
        if(isZero(n)) return VSN;
        return VN;
    }

    try {
        x = n/m;
    } catch(const domain_error&) {
        return SuyBien;
    }

    return N0;
}

template <typename T>
inline State Dang1(T a, T b, T &x){
    return solver(a, -b, x);
}

template <typename T>

inline State Dang2(T a, T b, T &x, T c, T d){
    return solver(a - c, d - b, x);
}

#endif