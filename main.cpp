#include <iostream>
#include <fstream>
#include <limits>
#include <type_traits>
#include"Solver.h"
#include"PhanSo.h"
#include"HonSo.h"
#include"SoPhuc.h"
#include"TienIchSoThuc.h"
#include"MaTran.h"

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

void Tutorial(int num_sys){
    switch(num_sys){
        case 1: 
            cout << endl << "Mỗi hệ số nhập một số thực, ví dụ -3.45: " << endl; 
            break;
        case 2: 
            cout << endl << "Mỗi hệ số nhập: tử mẫu. Ví dụ -3/4 nhập là: -3 4: " << endl;
            break;
        case 3: 
            cout << endl << "Mỗi hệ số nhập: nguyên tử mẫu. Ví dụ -2 1/4 nhập là: -2 1 4: " << endl; 
            break;
        case 4: 
            cout << endl << "Mỗi hệ số nhập: phần thực phần ảo. Ví dụ 3 - i nhập là: 3 -1: " << endl; 
            break;
        case 5:
            cout << endl << "Nhập cấp N, rồi nhập từng dòng, gồm N số" << endl;
            break;
    }
}

void Menu2(int *Equal_Type){
    cout << "Chọn dạng phương trình: " << endl;
    cout << "1. Ax + B = 0" << endl;
    cout << "2. Ax + B = Cx + D" << endl;
    cout << "0. Thoát" << endl;
    
    if(!(cin >> *Equal_Type)) *Equal_Type = 0;

}

template <typename T>
inline void Clean(T &){}
inline void Clean(double &x){
    if(isZero(x)) x = 0;
}

template <typename T>
T CreateCoefficient(int){
    return T();
}
template <>
inline MaTran CreateCoefficient<MaTran>(int n){
    return MaTran(n);
}

template <typename T>
void solve(int Equal_Type){
    ofstream history("log.txt", ios::app);

    if(Equal_Type != 1 && Equal_Type != 2){
        cout << "Không có dạng phương trình tương ứng" << endl;
        return;
    }

    int n = 0;
    if(is_same<T, MaTran>:: value){
        cin.ignore(numeric_limits<streamsize>::max(), '\n');   // bỏ xuống dòng còn sót
        n = nhapCapMaTran();
    }

    T a = CreateCoefficient<T>(n), b = CreateCoefficient<T>(n), c = CreateCoefficient<T>(n), d = CreateCoefficient<T>(n), x = CreateCoefficient<T>(n);
    State result;

    switch(Equal_Type){
            case 1:
                if(is_same<T, MaTran>::value) cout << "Nhập lần lượt ma trận A, B: " << endl;
                else cout << "Nhập hệ số A, B: " << endl;
                cin >> a >> b;
                result = Dang1(a, b, x);
                break;
            case 2:
                if(is_same<T, MaTran>::value) cout << "Nhập lần lượt ma trận A, B, C, D: " << endl;
                else cout << "Nhập hệ số A, B, C, D: " << endl;
                cin >> a >> b >> c >> d;
                result = Dang2(a, b, x, c, d);
                break;
    }

    switch(result){
        case VSN:
            cout << "VSN" << endl;
            history << "VSN" << endl;
            break;
        case VN:
            cout << "VN" << endl;
            history << "VN" << endl;
            break;
        case N0:
            Clean(x);
            cout << "x = " << x << endl;
            history << "x = " << x << endl;
            break;
        case SuyBien:
            cout << "Ma trận hệ số suy biến, không giải được bằng nghịch đảo duy nhất" << endl;
            history << "Ma trận hệ số suy biến, không giải được bằng nghịch đảo duy nhất" << endl;
            break;
    }
}


int main(){
    {
        ofstream ("log.txt");
    }

    int num_sys, Equal_Type;
    Menu1(&num_sys);    
    Tutorial(num_sys);

    do{
        Menu2(&Equal_Type);
        if(Equal_Type == 0) break;
        switch(num_sys){
            //Double
            case 1:
                solve<double>(Equal_Type);
                break;

            //PhanSo
            case 2:
                solve<PhanSo>(Equal_Type);
                break;

            //HonSo
            case 3:
                solve<HonSo>(Equal_Type);
                break;

            //SoPhuc
            case 4:
                solve<SoPhuc>(Equal_Type);
                break;

            //Ma Tran
            case 5:
                solve<MaTran>(Equal_Type);
                break;
        }
    }while(true);
    return 0;
}