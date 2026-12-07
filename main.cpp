#include <bits/stdc++.h>

#include"Solver.h"
// #include"PhanSo.h"
// #include"HonSo.h"
// #include"SoPhuc.h"
// #include"TienIchSoThuc.h"
// #include"MaTran.h"

#define file "test"
using namespace std;

void Menu1(int *num_sys){
    cout<<"Chọn miền dữ liệu: " << endl;
    cout<<"1. Số thực" << endl;
    cout << "2. Phân Số" << endl;
    cout << "3. Hỗn Số" << endl;
    cout << "4. Số Phức" << endl;
    cout << "5. Ma Trận" << endl;

    cin >> *num_sys;
}

void Menu2(int *Equal_Type){
    cout << "Chọn dạng phương trình: " << endl;
    cout << "1. Ax + B = 0" << endl;
    cout << "2. Ax + B = Cx + D" << endl;

    
    cin >> *Equal_Type;
}

template <typename T>
void solve(int Equal_Type, ofstream &test){
    ofstream history("log.txt", ios::app);

    T a,b,c,d,x;
    State result;

    switch(Equal_Type){
            case 1:
                cout << "Nhập hệ số A, B: " << endl;
                cin >> a >> b;
                result = Dang1(a, b, x);
                break;
            case 2:
                cout << "Nhập hệ số A, B, C, D: " << endl;
                cin >> a >> b >> c >> d;
                result = Dang2(a, b, x, c, d);
                break;
    }

    switch(result){
        case VSN:
            test << "VSN" << endl;
            history << "VSN" << endl;
            break;
        case VN:
            test << "VN" << endl;
            history << "VN" << endl;
            break;
        case N0:
            if(abs(x) < 1e-9) x = 0;
            test << "x = " << x << endl;
            history << "x = " << x << endl;
            break;
    }
}


int main(){

    freopen(file".inp","r",stdin);
    ofstream test("test.out");

    int num_sys, Equal_Type;
    Menu1(&num_sys);    

    do{
        Menu2(&Equal_Type);
        if(Equal_Type == 0) break;
        switch(num_sys){
            //Double
            case 1:
                solve<double>(Equal_Type, test);
                break;

            //PhanSo
            case 2:
                //solve<PhanSo>(Equal_Type);
                break;

            //HonSo
            case 3:
                //solve<HonSo>(Equal_Type);
                break;

            //SoPhuc
            case 4:
                //solve<SoPhuc>(Equal_Type);
                break;

            //Ma Tran
            case 5:
                //solve<MaTran>(Equal_Type);
                break;
        }
    }while(1 == 1);
    return 0;
}