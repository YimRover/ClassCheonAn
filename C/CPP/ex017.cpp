#include <iostream>
auto simple() -> void;

auto main () -> int
{
    simple();
    return 0;
}
auto simple() -> void
{
    std::cout << "Simple() 함수 \n";
}