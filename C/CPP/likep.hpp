#pragma once
#include <vector>
#include <array>
#include <memory>
#include <iostream>

class Matrix
{
private:
    static constexpr std::size_t ROW{3};
    static constexpr std::size_t COLUMN{3};
    std::unique_ptr<double [][Matrix::COLUMN]> data;
public:
    ~Matrix()= default;
    Matrix& operator=(const Matrix &) = delete;
    Matrix(const Matrix&) = delete;
    Matrix(Matrix&&) = default;
    Matrix& operator=(Matrix&&) = default;
    Matrix();
    Matrix(const std::array<std::array<double, Matrix::ROW>,Matrix::COLUMN>&);
    const std::unique_ptr<double [][Matrix::COLUMN]> &getMatrix() const;
};