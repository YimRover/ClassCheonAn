#include <iostream>
int func (int value = 10) // 매개변수를 선언한 func함수
{return value ;}
double func (double value) // 같은 이름의 func 함수지만 타입이 달라 사용이 가능 C++에서 사용가능 함수오버로딩
{return value;}

int main ()
{
    std::cout << func(100) << "\n"; // 위에 int타입 func함수를 호출
    std::cout << func(10.0) << "\n";// 위에 double타입 func함수를 호출
    std::cout << func() << "\n"; // 매개변수가 존재하는 int타입 func함수를 호출
    return 0;
}