#include <iostream>

int main()
{
    register int count_fast = 10;
    // mov eax 10
    volatile int count_fast1 = 10;
    return 0;
}