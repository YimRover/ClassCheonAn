#pragma once
// #ifndef __STOCK00_H__ // 옛날 스타일
// #define __STOCK00_H__
// #endif
#include <iostream>
#include <string>

class Stock
{
private :
    std::string company;
    long share;
    double share_value;
    double total_value;
    void set_tot() { this -> total_value = this -> share * this -> share_value ;}
public :
    // Stock()
    // {std::cout << "생성자" << std::endl;}
    // ~Stock()
    // {std::cout << "소멸자" << std::endl;}
    void acquire(const std::string& co, long n, double pr);//메소드 선언,타입을 정해주면 굳이 변수 이름을 쓸 필요는 없다.
    void buy (long, double);
    void sell (long, double);
    void update (double price);
    void show();
};
