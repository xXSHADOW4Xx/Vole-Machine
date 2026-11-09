#include "Register.h"
#include <iostream>
using namespace std;

Register::Register() {}

void Register::Set_reg(int index, string value)
{
    if (index < 0 || index > 15)
    {
        cout << "Register index is not between 0 and 15\n";
        return;
    }

    registers[index] = value;
}

string Register::Get_Specific_Reg(int index)
{
    if (index < 0 || index > 15)
    {
        cout << "Register index is not between 0 and 15\n";
        return "00";
    }

    return registers[index];
}

void Register::Print()
{
    string hexDigits = "0123456789ABCDEF";

    for (int i = 0; i < 16 ;++i)
    {
        cout << "R" << hexDigits[i] << ": " << registers[i] << "   ";

        if ((i + 1) % 4 == 0)
        {
            cout << endl;
        }
    }
}
