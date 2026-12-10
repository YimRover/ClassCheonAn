#include "likep.cpp"

Matrix add(const Matrix& matrix1, const Matrix& matrix2)
{
    Matrix matrix;
    for (int row = 0; row != 3; ++row)
    {
        for (int column =0; column != 3; ++column)
        {
            matrix.getMatrix()[row][column] = matrix1.getMatrix()[row][column] + matrix2.getMatrix()[row][column];
        }
    }return matrix;
}

int main ()
{
    std::array<std::array<double, 3>,3>array1
    {{
        {{1.,2.,3.}},
        {{4.,5.,6.}},
        {{7.,8.,9.}}
    }};
    std::array<std::array<double, 3>,3>array2
    {{
        {{10., 11., 12.}},
        {{13., 14., 15.}},
        {{16., 17., 18.}}
    }};
    
    Matrix mat1(array1);
    Matrix mat2(array2);
    Matrix resultMatrix = add(mat1, mat2);
    const auto& result = resultMatrix.getMatrix();
    for (int row = 0; row != 3; ++row)
    {
        for (int column =0; column != 3; ++column)
        {
            std::cout << result[row][column] << " ";
        }std::cout << "\n";
    }
    
    return 0;
}