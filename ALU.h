#ifndef ALU_H
#define ALU_H
#include <string>
using namespace std;

class ALU
{
private:
    float hexToFloat(string& hex);
    string floatToHex(float value);

public:
    int hexToDec(string& hex);
    string decToHex(int value);
    bool isValidHexadecimal(string& hex);
    string toUpper(string text);

    string add(string& a, string& b);
    string addFloat(string& a, string& b);
    string bitOr(string& a, string& b);
    string bitAnd(string& a, string& b);
    string bitXor(string& a, string& b);
    string rotateRight(string& a, int steps);
};
#endif
