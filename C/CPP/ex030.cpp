#include <iostream>
struct BigData
{
    double stuff[20000];

};

int main ()
{
    BigData * ptr {nullptr};
    std::cout << "매우 큰 메모리" << "\n";
    try 
    {
        ptr = new BigData[100000];
    }
    catch(std::bad_array_new_length & ex)
    {
        std::cout << "예외 발생 (bad_array_new_length)" << "\n";
        std::cout << ex.what() << "\n";
        return 1;
    }
    catch(std::bad_alloc & ex)
    {
        std::cout << "예외 발생(bad_alloc)" << "\n";
        std::cout << ex.what() << "\n";
        return 1;
    }
      catch(std::exception & ex)
    {
        std::cout << "예외 발생(exception)" << "\n";
        std::cout << ex.what() << "\n";
        return 1;
    }  
    
    std::cout << "메모리 할당 성공" << "\n";
    ptr[0].stuff[0] = 1000.1234;
    std::cout << ptr[0].stuff[0] << "\n";
    delete[] ptr;
    ptr = nullptr;
    
    return 0;
}