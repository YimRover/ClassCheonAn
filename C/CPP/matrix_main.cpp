#include "matrx.hpp"

int main()
{
    Matrix mat1(3,3);
    Matrix mat2(3,3);

    mat1.set({{0,0,0},{0,0,0},{0,0,0}});
    mat2.set({{0,0,0},{0,0,0},{0,0,0}});
    std::cout << "===== 행렬1을 입력하세요 =====" << "\n";
    mat1.input();
    std::cout << "===== 행렬 1 =====" << "\n";
    mat1.print();
    std::cout << "===== 행렬2를 입력하세요 =====" << "\n";
    mat2.input();
    std::cout << "===== 행렬 2 =====" << "\n";
    mat2.print();

    Matrix matSumadd = mat1 + mat2;
    std::cout << "===== 두 행렬 합 결과 =====" << "\n";
    matSumadd.print();

    Matrix matSumminus = mat1 - mat2;
    std::cout << "===== 두 행렬 뺄셈 결과 =====" << "\n";
    matSumminus.print();

    Matrix matSumaddadd = mat1 * mat2;
    std::cout << "===== 두 행렬 곱 결과 =====" << "\n";
    matSumaddadd.print();

    Matrix matSumdevide = mat1 / mat2;
    std::cout << "===== 두 행렬 나눗셈 결과 =====" << "\n";
    matSumdevide.print();

    return 0;
}