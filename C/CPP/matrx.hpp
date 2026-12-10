#pragma once

#include <iostream>
#include <vector>

class Matrix
{
protected:
    int box;
    int cols;
    std::vector<std::vector<int>> data;
public:
    Matrix(int x, int y) : box(x), cols(y), data(x, std::vector<int>(y,0)){}
    //생성자

    void set(const std:: vector<std::vector<int>>& values){
        if (values.size() != box || values[0].size() != cols) {
            throw std::invalid_argument("행렬의 크기가 일치하지 않습니다.");
        }
        data = values;
    }

    void input ()
    {
        for (int i = 0; i < box; ++i)
        {
            for (int j = 0; j < cols; ++j)
            {
                std::cin >> data[i][j];
            }
        }
    }
    void print() const {
        for (int i = 0; i < box; ++i){
            for (int j = 0; j < cols; ++j){
                std::cout << data[i][j] << "\t";
            }
            std::cout << "\n";
        }
    }
    Matrix operator+(const Matrix& other) const {
        if (this -> box != other.box || this ->cols != other.cols){
            throw std::invalid_argument("행렬의 크기가 일치하지 않아 더할 수 없습니다.");
        }
        Matrix result(box, cols);
        for (int i = 0; i < box; ++i){
            for (int j = 0; j < cols; ++j){
                result.data[i][j] = this -> data[i][j] + other.data[i][j];
            }
        }
    return result;
    }
    Matrix operator-(const Matrix& other) const {
        if (this -> box != other.box || this ->cols != other.cols){
            throw std::invalid_argument("행렬의 크기가 일치하지 않아 뺄 수 없습니다.");
        }
        Matrix result(box, cols);
        for (int i = 0; i < box; ++i){
            for (int j = 0; j < cols; ++j){
                result.data[i][j] = this -> data[i][j] - other.data[i][j];
            }
        }
    return result;
    }
    Matrix operator*(const Matrix& other) const {
        if (this -> box != other.box || this ->cols != other.cols){
            throw std::invalid_argument("행렬의 크기가 일치하지 않아 곱할 수 없습니다.");
        }
        Matrix result(box, cols);
        for (int i = 0; i < box; ++i){
            for (int j = 0; j < cols; ++j){
                result.data[i][j] = this -> data[i][j] * other.data[i][j];
            }
        }
    return result;
    }
    Matrix operator/(const Matrix& other) const {
        if (this -> box != other.box || this ->cols != other.cols){
            throw std::invalid_argument("행렬의 크기가 일치하지 않아 곱할 수 없습니다.");
        }
        Matrix result(box, cols);
        for (int i = 0; i < box; ++i){
            for (int j = 0; j < cols; ++j){
                result.data[i][j] = this -> data[i][j] / other.data[i][j];
            }
        }
    return result;
    }
};
