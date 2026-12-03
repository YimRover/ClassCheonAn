#include <iostream>
#include <array> //자료 구조

const int Seasons =4;
const std::array<std::string, Seasons> Season_name {"Spring", "Summer", "Fall", "Winter"};
void fill(std::array<double, Seasons> *pa);
void show(std::array<double, Seasons> da);

int main ()
{
    std::array<double, Seasons> expenses ;
    fill (&expenses);
    show (expenses);
    // std::cout << da[0] << "\n"; //새로운 줄로 간다. 버퍼를 비워주진 않는다.
    // std::cout << da[1] << std::endl; //endl은 여기서 끝의 라인이다. 버퍼를 비우기도한다.
    return 0;
}
void fill(std::array<double, Seasons> *pa)
{
    for (int i = 0; i < Seasons; ++i)
    {
        std::cout << Season_name[i] << "에 소요되는 비용 : ";
        std::cin >> (*pa)[i];
        // pa -> at(i) = static_cast<double>(i+10.0); 
    }
}

void show(std::array<double, Seasons> da)
{
    double total = 0.0;
    std::cout << "\n계절별 비용 \n";
    for (int i = 0; i < Seasons; ++i)
    {
        std::cout << Season_name[i] << " : $" << da[i] << "\n";
        total +=da[i];
    }
    std::cout<< "총 비용 : $" << total << "\n";
}