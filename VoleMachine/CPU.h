#ifndef CPU_H
#define CPU_H
#include <string>
#include <vector>
#include "Register.h"
#include "Memory.h"
#include "ALU.h"
#include "CU.h"
using namespace std;

const int SCREEN_ADDRESS = 255;

class CPU
{
private:
    int programCounter;
    string instructionRegister;
    bool halted;
    string errorMessage;
    vector<string> screen;
    Register reg;
    Memory memory;
    ALU alu;
    CU cu;

public:
    CPU();
    Register& regg();
    Memory& mem();

    void reset(int startAddress);
    bool fetch();
    bool isValidInstruction();
    void execute();
    void step();

    int getPC();
    string getIR();
    bool isHalted();
    string getError();
    vector<string> getScreen();
    void printScreen();
};
#endif