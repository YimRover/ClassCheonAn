#include "likep.hpp"

Matrix::Matrix()
{
    this -> data = std::make_unique <double [][Matrix::COLUMN]>(Matrix::ROW);
}
Matrix::Matrix (const std::array<std::array<double, Matrix::ROW>, Matrix::COLUMN>& _array) : Matrix()
{
    for (std::size_t row = 0; row != Matrix::ROW; ++row)
    {
        for (std::size_t column = 0; column != Matrix::COLUMN; ++column)
        {
            this -> data[row][column] = _array[row][column];
        }
    }
}
const std::unique_ptr<double [][Matrix::COLUMN]>&Matrix::getMatrix() const
{
    return this -> data;
}

// int main ()
// {
//     // std::array<int, 3> arr1 {{{1},{2},{3}}};
//     // for (int i = 0;  i < 3; ++i){
//     //     std::cout << arr1[i] << " ";
//     // }
//     // for (auto element : arr1)
//     // {
//     //     std::cout << element << " ";
//     // // }
//     // std::cout << std::endl;
//     // std::array<std::array<int, 3>,3> matrix1
//     // {{
//     //     {{1,2,3}},{{4,5,6}},{{7,8,9}}
//     // }};
//     // for (auto row : matrix1){
//     //     for (auto element : row){
//     //         std::cout << element << " ";}}
//     // std::cout << "\n";

//     return 0;
// }