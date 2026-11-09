#ifndef MEMORY_H
#define MEMORY_H
#include <string>
#include <vector>
using namespace std;

class Memory
{
private:
    vector<string> memory{256, "00"};

public:
    Memory();
    void Set(int address, string value);
    string Get(int address);
    void print();
};
#endif
