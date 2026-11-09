#ifndef ALU_H
#define ALU_H
#include <string>
using namespace std;

class ALU
{
private:
    float hexToFloat(const string& hex);
    string floatToHex(float value);

public:
    int hexToDec(const string& hex);
   string decToHex(int value);
    bool isValidHexadecimal(const string& hex);
    string toUpper(const string text);

    string add(const string& a, const string& b);
    string addFloat(const string& a, const string& b);
    string bitOr(const string& a, const string& b);
    string bitAnd(const string& a, const string& b);
    string bitXor(const string& a, const string& b);
    string rotateRight(const string& a, int steps);
};
#endif
