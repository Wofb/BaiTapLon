#!/bin/bash

g++ -std=c++17 main.cpp PhanSo.cpp HonSo.cpp SoPhuc.cpp MaTran.cpp -o run.out || {
    echo "Compile Error"
    exit 1
}

for name in real phanso honso sophuc matran; do
    rm -f log.txt
    ./run.out < $name.inp > /dev/null
    diff -b -B log.txt $name.exp > /dev/null && echo "$name: PASSED!!" || echo "$name: FAILED -_-"
done