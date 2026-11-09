#include "CU.h"
using namespace std;

CU::CU() {}

void CU::load(int regIndex, int address, Register& reg, Memory& mem)
{
    string value = mem.Get(address);
    reg.Set_reg(regIndex, value);
}

void CU::loadValue(int regIndex, string value, Register& reg)
{
    reg.Set_reg(regIndex, value);
}

void CU::store(int regIndex, int address, Register& reg, Memory& mem)
{
    string value = reg.Get_Specific_Reg(regIndex);
    mem.Set(address, value);
}

void CU::move(int fromReg, int toReg, Register& reg)
{
    string value = reg.Get_Specific_Reg(fromReg);
    reg.Set_reg(toReg, value);
}

bool CU::jump(int regIndex, Register& reg)
{
    return reg.Get_Specific_Reg(regIndex) == reg.Get_Specific_Reg(0);
}
