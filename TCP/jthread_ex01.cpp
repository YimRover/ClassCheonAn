#include <iostream>
#include <thread>
#include <print>
#include <chrono>

using namespace std::chrono_literals;

void func1(int id)
{
    for (int i = 0; i < 10; ++i)
    {
        std::cout << i + 1 << ", ";
        std::this_thread::sleep_for(100ms);
    }
    std::cout << "\r\n";
}

void func2(int param, std::string str)
{
    std::this_thread::sleep_for (5s);
    std::cout << str << "\r\n";
}

int main ()
{
    std::println("{}", "Jthread 사용하기");
    std::cout << "Join + Thread use" << "\r\n";
    std::string str1 = "Thread2";

    std::jthread thread1(func1, 0);
    std::jthread thread2(func2, 10, str1);
    
    return 0;
}