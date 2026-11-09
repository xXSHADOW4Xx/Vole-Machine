#include "CPU.h"
#include <iostream>
using namespace std;

CPU::CPU():programCounter(0), instructionRegister("0000"), halted(false), errorMessage("") {}

Register& CPU::regg()
{
    return reg;
}

Memory& CPU::mem()
{
    return memory;
}

void CPU::reset(int startAddress)
{
    programCounter = startAddress;
    instructionRegister = "0000";
    halted = false;
    errorMessage = "";
    screen.clear();
}

bool CPU::fetch()
{
    if (programCounter % 2 != 0 || programCounter < 0 || programCounter > 254)
    {
        halted = true;
        errorMessage = "Program counter is not a valid instruction address (it must be even and less than FF)";
        return false;
    }

    instructionRegister = memory.Get(programCounter) + memory.Get(programCounter + 1);
    programCounter = programCounter + 2;
    return true;
}

bool CPU::isValidInstruction()
{
    char c = instructionRegister[0];
    bool isValidcode = false;

    if ((c >= '1' && c <= '9') || (c >= 'A' && c <= 'C'))
    {
        isValidcode = true;
    }

    if (!isValidcode)
    {
        return false;
    }

    if (c == '4' && instructionRegister[1] != '0')
    {
        return false;
    }

    if (c == 'A' && instructionRegister[2] != '0')
    {
        return false;
    }

    if (c == 'C')
    {
        if (instructionRegister[1] != '0' || instructionRegister[2] != '0' || instructionRegister[3] != '0')
        {
            return false;
        }
    }

    return true;
}

void CPU::execute()
{
    char c = instructionRegister[0];
    int r = alu.hexToDec(instructionRegister.substr(1, 1));
    int xy = alu.hexToDec(instructionRegister.substr(2, 2));
    int s = alu.hexToDec(instructionRegister.substr(2, 1));
    int t = alu.hexToDec(instructionRegister.substr(3, 1));

    switch (c)
    {
        case '1':
            cu.load(r, xy, reg, memory);
            break;

        case '2':
            cu.loadValue(r, instructionRegister.substr(2, 2), reg);
            break;

        case '3':
            cu.store(r, xy, reg, memory);

            if (xy == 0)
            {
                screen.push_back(reg.Get_Specific_Reg(r));
            }
            break;

        case '4':
            cu.move(s, t, reg);
            break;

        case '5':
            reg.Set_reg(r, alu.add(reg.Get_Specific_Reg(s), reg.Get_Specific_Reg(t)));
            break;

        case '6':
            reg.Set_reg(r, alu.addFloat(reg.Get_Specific_Reg(s), reg.Get_Specific_Reg(t)));
            break;

        case '7':
            reg.Set_reg(r, alu.bitOr(reg.Get_Specific_Reg(s), reg.Get_Specific_Reg(t)));
            break;

        case '8':
            reg.Set_reg(r, alu.bitAnd(reg.Get_Specific_Reg(s), reg.Get_Specific_Reg(t)));
            break;

        case '9':
            reg.Set_reg(r, alu.bitXor(reg.Get_Specific_Reg(s), reg.Get_Specific_Reg(t)));
            break;

        case 'A':
            reg.Set_reg(r, alu.rotateRight(reg.Get_Specific_Reg(r), t));
            break;

        case 'B':
            if (cu.jump(r, reg))
            {
                if (xy % 2 != 0)
                {
                    halted = true;
                    errorMessage = "Jump to an odd address (" + alu.decToHex(xy) + ")";
                }

                else
                {
                    programCounter = xy;
                }
            }
            break;

        case 'C':
            halted = true;
            break;
    }
}

void CPU::step()
{
    if (halted)
    {
        return;
    }

    if (!fetch())
    {
        return;
    }

    if (!isValidInstruction())
    {
        halted = true;
        errorMessage = "Invalid instruction " + instructionRegister + " at address " + alu.decToHex(programCounter - 2);
        return;
    }
    execute();
}

int CPU::getPC()
{
    return programCounter;
}

string CPU::getIR()
{
    return instructionRegister;
}

bool CPU::isHalted()
{
    return halted;
}

string CPU::getError()
{
    return errorMessage;
}

void CPU::printScreen()
{
    cout << "[";

    for (int i = 0; i < (int)screen.size(); i++)
    {
        cout << screen[i];

        if (i != (int)screen.size() - 1)
        {
            cout << " , ";
        }
    }

    cout << "]" << endl;

    string text = "";
    for (int i = 0; i < (int)screen.size(); i++)
    {
        int code = alu.hexToDec(screen[i]);
        if (code >= 32 && code < 127)
        {
            text += (char)code;
        }
    }
    cout << "Text: " << text << endl;
}
