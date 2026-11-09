#include "Memory.h"
#include <iostream>
using namespace std;

Memory::Memory() {}

void Memory::Set(int address, string value)
{
    if (address < 0 || address > 255)
    {
        cout << "Memory address is not between 0 and 255\n";
        return;
    }

    memory[address] = value;
}

string Memory::Get(int address)
{
    if (address < 0 || address > 255)
    {
        cout << "Memory address is not between 0 and 255\n";
        return "00";
    }

    return memory[address];
}

void Memory::print()
{
    string hexDigits = "0123456789ABCDEF";
    cout << "   ";

    for (int col = 0; col < 16 ;++col)
    {
        cout << hexDigits[col] << "  ";
    }
    cout << endl;

    for (int row = 0; row < 16 ;++row)
    {
        cout << hexDigits[row] << "  ";

        for (int col = 0; col < 16 ;++col)
        {
            cout << memory[row * 16 + col] << " ";
        }
        cout << endl;
    }
}
