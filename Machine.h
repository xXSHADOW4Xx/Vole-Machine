#ifndef MACHINE_H
#define MACHINE_H
#include "CPU.h"
#include "ALU.h"
using namespace std;

class Machine {
private:
    CPU processor;
    ALU alu;
    bool programLoaded = false;

    bool isValidByte(string& text);

public:
    Machine();
    void loadProgramFile();
    void overWriteRegister();
    void overWriteMemory();
    void displayState();
    bool runAll();
    bool runStepByStep();
};
#endif
