#pragma once

#include <iostream>

class Matrix
{
protected:
    int a [3][3];
    
public:

    void func()
    {
        std::cout << "행렬 입력" << "\n";
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                std::cin >> a[i][j];
                std::cout << i + 1 <<"번째 행 " << j + 1  << "번째 열 ";
                std::cout << a[i][j] << "\n";
            }
            std::cout << "\n";
        }

    }
    void show()
    {
        std::cout << a[0][0] << a[0][1] << a[0][2] << "\n"
        << a[1][0] << a[1][1] << a[1][2] << "\n"
        << a[2][0] << a[2][1] << a[2][2] << "\n";
    } 
};
