#include <iostream>
#include <fstream>

#define SQUARE(x) ((x) * (x))

inline double square(double x)
{
    return x * x;
}

int main()
{
    double value = 10;
    for (int i =0; i < value; ++i)
    {
        std::cout << square(i) << "\t";
        std::cout << std::endl;
        std::cout << SQUARE(i) << "\t";
        std::cout << std::endl;
    }
    return 0;
}