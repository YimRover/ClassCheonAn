#include "stock00.cpp"
#include <iostream>

int main ()
{
    Stock resort_grup ;
    resort_grup.acquire ("SUNSETRESORT", 20, 12.5);
    resort_grup.show();
    resort_grup.buy(0,0);
    resort_grup.show();
    resort_grup.sell (0,0);
    resort_grup.show();
    resort_grup.buy(0,0);
    resort_grup.show();
    resort_grup.sell(0,0);
    resort_grup.show();
    return 0;
}