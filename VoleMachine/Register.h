#ifndef REGISTER_H
#define REGISTER_H
#include <string>
#include <vector>
using namespace std;

class Register
{
private:
    vector<string> registers{16, "00"};

public:
    Register();
    void Set_reg(int index, string value);
    string Get_Specific_Reg(int index);
    void Print();
};
#endif
