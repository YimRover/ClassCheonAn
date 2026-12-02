#include <iostream>
struct Travel_time // 기본적으로 public
{
    int hour;
    int min;
};
class TravelTime // 기본적으로 private
{
    private:
    int hour;
    int min;
    public :
    void setHour(int _hour)
    {hour  = _hour ;}
    int getHour() const
    {return this -> hour ;}
    void setMin(int min)
    {this -> min = min; }
    int getMin () const
    {return this -> min;}
};

int main ()
{
    Travel_time tt;
    tt.hour = 1;
    tt.min = 30;
    TravelTime tt2;
    tt2.setHour(1);
    tt2.setMin(45);
    std::cout << "hello world" << "\r\n";
    std::cout << tt.hour << "\n";
    std::cout << tt2.getHour() << "\n";
    return 0;
}