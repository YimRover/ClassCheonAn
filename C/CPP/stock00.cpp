#include "stock00.hpp"
#include <iostream>

void Stock::acquire(const std::string& co, long n, double pr)
{
    company = co;
    if (n < 0)
    {
        std::cout << "주식 수는 음수가 될 수 없으므로, " << company << " shares를 0으로 설정합니다. \n";
        share = 0;
    }
    else share = n;
}
void Stock::buy (long num, double price)
{
    std::cout << "구매하고자 하는 주식 수를 입력하세요 : ";
    std::cin >> num;
    std::cout << "원하는 가격을 입력하세요 :";
    std::cin >> price;

    if (num < 0)
    {
        std::cout << "매입 주식 수는 음수가 될 수 없으므로, " << "거래가 취소되었습니다.\n";
    }
    else
    {
        share += num;
        share_value = price;
        set_tot();
    }
}
void Stock::sell(long num, double price)
{
    std::cout << "판매하고자 하는 주식 수를 입력하세요 : ";
    std::cin >> num;
    std::cout << "원하는 가격을 입력하세요 : ";
    std::cin >> price;
    
    if (num < 0)
    {
        std::cout << "매도 주식 수는 음수가 될 수 없으므로, " << "거래가 취소되었습니다.\n";
    }
    else if (num > share)
    {
        std::cout << "보유 주식보다 많은 주식을 매도할 수 없으므로, " << "거래가 취소되었습니다.\n";
    }    
    else
    {
        share -= num;
        share_value = price;
        set_tot();
    }
}
void Stock::update (double price)
{
    share_value = price;
    set_tot();
}
void Stock::show()
{
    std::cout << "회사명 : " << company << "주식 수 : " << share << '\n' << "주가 : $ " << total_value << '\n' ;
}