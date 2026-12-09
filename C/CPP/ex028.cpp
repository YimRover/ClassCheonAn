#include <iostream>
/* 클래스의 상속 */


class A {
protected:
    int value1;
    int value2;
public:
    A()
    {
        this -> value1 = 0;
        this -> value2 = 0;
    }
    void setValue1 (int value1) {
        this -> value1 = value1;
    }
    void setValue2 (int value2) {
        this -> value2 = value2;
    }
};

class B : public A {
protected:
    int value3;
    int value4;
public:
    void showValue (){
        std::cout << this -> value1 << "\n";
        std::cout << this -> value2 << "\n";
        std::cout << this -> value3 << "\n";
        std::cout << this -> value4 << "\n";
    }
};

int main ()
{
    A a;
    B b;
    b.setValue1(10);
    b.showValue();
    return 0;
}