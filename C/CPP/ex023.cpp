#include <iostream>
#include <fstream>
#include <cstdlib>

void file_it(std::ostream& os, double fo, const double fe[], int n);
const int LIMIT = 5;

int main ()
{
    std::ofstream fout;
    const char * fn = "ep - data.txt";
    fout.open(fn);
    if (!fout.is_open())
    {
        std::cout << fn << "파일을 열 수 없습니다. \n";
        exit (EXIT_FAILURE);
    }
    double objective;
    std::cout << "대물렌즈 초점거리를 " << "mm 단위로 입력하십시오 : ";
    std::cin >> objective;
    double eps[LIMIT];
    std::cout << LIMIT << "가지 대안렌즈의 초점거리를 " << "mm 단위로 입력하십시오. " << "\n";
    for (int i = 0; i < LIMIT; ++i)
    {
        std::cout << "대안렌즈 #" << i+1 << ": ";
        std::cin >> eps[i];
    }
    file_it (fout, objective, eps, LIMIT);
    file_it (std::cout, objective, eps, LIMIT);
    std::cout << "종료\n";
    return 0;
}
void file_it(std::ostream& os, double fo, const double fe[], int n)
{
    std::ios_base::fmtflags initial;
    initial = os.setf(std::ios_base::fixed);
    os.precision(0);
    os << "대물렌즈의 초점거리 :" << fo << " mm\n";
    os.setf(std::ios::showpoint);
    os.precision(1);
    os.width(17);
    os << "대안렌즈 초점거리";
    os.width(15);
    os << "확대배율" << std::endl;
    for (int i  =0; i < n; ++i)
    {
        os.width(17);
        os << fe[i];
        os.width(15);
        os << int(fo/fe[i] + 0.5 )<< std::endl;
    }
    os.setf(initial);
}