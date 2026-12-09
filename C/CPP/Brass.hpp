#pragma once
#include <iostream>
#include <string>

class Brass
{
private:
    std::string fullName;
    long accNum;
    double balance;
public:
    Brass(const std::string & s = "Nullbody", long an = -1, double bal = 0.0);
    void deposit (double amt);
    virtual void withDraw (double amt);
    double Balance () const;
    virtual void viewAcct () const;
    virtual ~Brass(){}
};
class BrassPlus : public Brass{
private:
    double maxLoan;
    double rate;
    double owesBank;
public:
    BrassPlus (const std::string & s = "Nullbody", long an = -1, double bal = 0.0, double m1 = 500, double r = 0.11125);
    BrassPlus (const Brass & ba, double m1 = 500, double r = 0.11125);
    virtual void viewAcct () const;
    virtual void WithDraw (double amt);
    void resetMax(double m) {maxLoan = m;}
    void resetRate (double r) {rate = r;};
    void resetOwes(){owesBank = 0;}
    virtual ~BrassPlus();
};
