#include <iostream>

void swap1(int& first, int& second)
{
    int temp = 0;
    temp = first;
    first = second;
    second = temp;
}
void swap2(int first, int second)
{
    int temp =0;
    temp = first;
    first = second;
    second = temp;
}


int main ()
{
    int value1 = 10;
    int value2 = 30;
    // int& refValue = value1 ;
    swap2(value1, value2);
    std::cout << value1 << ", " << value2 << "\n";
    swap1(value1, value2);
    std::cout << value1 << ", " << value2 << "\n";
    
    return 0;
}