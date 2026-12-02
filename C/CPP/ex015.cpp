#include <iostream>
#include <fstream>

int main ()
{
    int firstNumber {0};
    int secondNumber {0};
    std::cin >> firstNumber;
    std::cin >> secondNumber;
    std::ofstream outfile ("result.txt"); //txt 파일을 생성하는 것 ()안에는 파일 이름과 형식
    outfile << "입력한 두수의 덧셈 : " << firstNumber + secondNumber << "\r\n";
    outfile << "입력한 두수의 뺄셈 : " << firstNumber - secondNumber << "\r\n";
    outfile.close (); //close 
    std::ifstream infile ("result.txt");
    std::string line;
    while (std::getline(infile, line))
    {
        std::cout << line << "\n";
    }
    infile.close();
    return 0;
}