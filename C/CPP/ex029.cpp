#include <iostream>
#include "Brass.hpp"

int main ()
{
    BrassPlus bp;
    bp.deposit(100.0);
    Brass br;
    br.deposit(200.0);
    Brass parent = BrassPlus();
    parent.viewAcct();
    BrassPlus child = BrassPlus();
    Brass * ptrParent = new BrassPlus (); // 동적으로 사용을 했을 시 부모 Brass 에서 자식인 BrassPlus를 사용할 수 있다.
    ptrParent -> viewAcct();
    delete ptrParent;
    ptrParent = nullptr;
    BrassPlus childBrassPlus;
    Brass& refParent = childBrassPlus;
    refParent.viewAcct();

    return 0;

}