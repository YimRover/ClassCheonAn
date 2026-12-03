#include <iostream>

template<typename T> 
void swap (T &a, T &b)
{
    T temp;
    //decltype(a) temp; // a를 통해 T타입인걸 추론해서 temp에 타입을 넣어줌
    temp = a;
    a = b;
    b = temp;
}

int main ()
{
    int value1 = 10;
    int value2 = 50;
    swap(value1, value2);
    std::cout << value1 << ", " << value2 << "\n";
    return 0;
}