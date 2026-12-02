#include <iostream>
#include <fstream>

int main ()
{
    std::ifstream infile("capture.txt");
    std::string line;
    while (std::getline(infile, line))
    {
        std::cout << line << "\n";
    }
    infile.close();
    return 0;
}