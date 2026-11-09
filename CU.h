#ifndef CU_H
#define CU_H
#include <string>
#include "Register.h"
#include "Memory.h"
using namespace std;

class CU
{
public:
    CU();
    void load(int regIndex, int address, Register& reg, Memory& mem);
    void loadValue(int regIndex, string value, Register& reg);
    void store(int regIndex, int address, Register& reg, Memory& mem);
    void move(int fromReg, int toReg, Register& reg);
    bool jump(int regIndex, Register& reg);
};
#endif
