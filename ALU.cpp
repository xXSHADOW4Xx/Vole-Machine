#include "ALU.h"
#include <cmath>
#include <cctype>
using namespace std;

int ALU::hexToDec(const string& hex)
{
    int value = 0;

    for (int i = 0; i < int(hex.size()) ;++i)
    {
        char c = hex[i];
        int digit;

        if (c >= '0' && c <= '9')
        {
            digit = c - '0';
        }

        else if (c >= 'A' && c <= 'F')
        {
            digit = c - 'A' + 10;
        }

        else
        {
            digit = c - 'a' + 10;
        }
        value = value * 16 + digit;
    }

return value;
}

string ALU::decToHex(int value)
{
    string hexDigits = "0123456789ABCDEF";
    value = ((value % 256) + 256) % 256;
    string result = "";
    result += hexDigits[value / 16];
    result += hexDigits[value % 16];

return result;
}

bool ALU::isValidHexadecimal(const string& hex)
{
    if (hex.empty())
    {
        return false;
    }

    for (int i = 0; i < int(hex.size()) ;++i)
    {
        if (!isxdigit(hex[i]))
        {
            return false;
        }
    }

return true;
}

string ALU::toUpper(string text)
{
    for (int i = 0; i < int(text.size()) ;++i)
    {
        text[i] = toupper(text[i]);
    }

return text;
}

string ALU::add(const string& a, const string& b)
{
    int sum = hexToDec(a) + hexToDec(b);

return decToHex(sum % 256);
}

float ALU::hexToFloat(const string& hex)
{
    int value = hexToDec(hex);
    int sign = value / 128;
    int exponent = (value / 16) % 8;
    int mantissa = value % 16;

    float result = (mantissa / 16.0) * pow(2, exponent - 4);
    if (sign == 1)
    {
        result = -result;
    }

return result;
}

string ALU::floatToHex(float value)
{
    if (value == 0)
    {
        return "00";
    }

    int sign = 0;
    if (value < 0)
    {
        sign = 1;
        value = -value;
    }

    int exponent = 4;
    while (value >= 1 && exponent < 7)
    {
        value = value / 2;
        exponent++;
    }
    while (value < 0.5 && exponent > 0)
    {
        value = value * 2;
        exponent--;
    }

    int mantissa = int(value * 16);
    if (mantissa > 15)
    {
        mantissa = 15;
    }

return decToHex(sign * 128 + exponent * 16 + mantissa);
}

string ALU::addFloat(const string& a, const string& b)
{
    float result = hexToFloat(a) + hexToFloat(b);

return floatToHex(result);
}

string ALU::bitOr(const string& a, const string& b)
{
    return decToHex(hexToDec(a) | hexToDec(b));
}

string ALU::bitAnd(const string& a, const string& b)
{
    return decToHex(hexToDec(a) & hexToDec(b));
}

string ALU::bitXor(const string& a, const string& b)
{
    return decToHex(hexToDec(a) ^ hexToDec(b));
}

string ALU::rotateRight(const string& a, int steps)
{
    int value = hexToDec(a);
    for (int i = 0; i < steps ;++i)
    {
        int lastBit = value % 2;
        value = value / 2;

        if (lastBit == 1)
        {
            value = value + 128;
        }
    }

return decToHex(value);
}
