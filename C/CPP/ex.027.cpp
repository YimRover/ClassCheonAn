#include <iostream>
#include <cstring>

class StringBad{
private:
    char * str;
    int len;
    static int num_string;
public:
    StringBad() // defult 생성자
    {
        this -> str = nullptr; // 기본적으로 생성이 되는데, 여기를 초기화
        this -> len = 0;
        num_string = 0;
        std::cout << "생성자 StringBad()" << "\n";
    }
    StringBad (const char* str)// 클래스에 *를 사용하면 위험함, 복사생성자
    {
        this -> len = std::strlen(str);
        this -> str = new char[len+1];
        std::strcpy (this -> str, str);
        std::cout << "생성자 (const char * str)" << "\n";
    }
    StringBad(const StringBad & rhs)
    {
        this -> str = new char[rhs.len +1];
        std::cout << "생성자 (const StringBad & rhs)" << "\n";
    }
    StringBad& operator = (const StringBad & rhs)
    {
        std::cout << "StringBad& opearator = (const StringBad & rhs)" << "\n";
        if (this == &rhs) return *this;
        delete[] this -> str;
        this -> len = rhs.len;
        this -> str = rhs.str;

    }

    void printStringBad()
    {
        std::cout << this -> str << "\n";
    }
    ~StringBad() // 소멸자
    {
        std::cout << "소멸자" << "\n";
        if (this -> str == nullptr){
            return;
        }
        delete[] this -> str;
        this -> str = nullptr;
    }
};

int main ()
{
    return 0;
}