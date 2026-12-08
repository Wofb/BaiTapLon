#!/bin/bash

g++ -std=c++17 main.cpp PhanSo.cpp HonSo.cpp SoPhuc.cpp -o run.out || {
    echo "Compile Error"
    exit 1
}

for name in real phanso honso sophuc; do
    ./run.out < $name.inp > /dev/null
    diff test.out $name.exp && echo "$name: PASSED!!" || echo "$name: FAILED -_-"
done