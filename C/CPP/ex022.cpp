#include <iostream>

int* func(int& first)
{
    int value = first;
    int * ptr = &value;
    return ptr;
}
int* func1()
{
    int ptr = 10;
    return &ptr; // 로컬 변수의 주소값을 던지면, 주소값을 결국 못찾게 되어서, 코어가 덤프
}
int main ()
{
    int value = 10;
    int * result = func(value);
    std::cout << *result << "\n";
    return 0;
}