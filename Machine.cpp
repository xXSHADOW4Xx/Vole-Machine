#include "Machine.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
using namespace std;

Machine::Machine() {}

bool Machine::isValidByte(string &text)
{
    return text.size() == 2 && alu.isValidHexadecimal(text);
}

void Machine::loadProgramFile()
{
    string fileName;
    cout << "Enter file name: ";
    getline(cin, fileName);

    ifstream file(fileName.c_str());
    if (file.fail())
    {
        cout << "Failed to open file\n";
        return;
    }

    string startText;
    cout << "Enter the start address in hex (even number, 00 to FE): ";
    getline(cin, startText);

    if (startText.size() > 2 || !alu.isValidHexadecimal(startText))
    {
        cout << "Invalid address\n";
        return;
    }

    int start = alu.hexToDec(startText);

    if (start % 2 != 0 || start > 254)
    {
        cout << "The start address must be an even number less than FF\n";
        return;
    }

    vector<string> bytes;
    string line;

    while (getline(file, line))
    {
        size_t firstNonSpace = line.find_first_not_of(" \t\r\n");
        if (firstNonSpace == string::npos || line[firstNonSpace] == ';')
        {
            continue;
        }

        size_t commentPos = line.find(';');
        if (commentPos != string::npos)
        {
            line = line.substr(0, commentPos);
        }

        stringstream ss(line);
        string token;
        while (ss >> token)
        {
            if (token.size() == 4)
            {
                string b1 = token.substr(0, 2);
                string b2 = token.substr(2, 2);

                if (!isValidByte(b1) || !isValidByte(b2))
                {
                    cout << "Invalid token \"" << token << "\" in the file.\n";
                    return;
                }
                bytes.push_back(alu.toUpper(b1));
                bytes.push_back(alu.toUpper(b2));
            }

            else if (token.size() == 2)
            {
                if (!isValidByte(token))
                {
                    cout << "Invalid token \"" << token << "\" in the file.\n";
                    return;
                }
                bytes.push_back(alu.toUpper(token));
            }

            else
            {
                cout << "Invalid token size \"" << token << "\". Each token must be 2 or 4 hex digits.\n";
                return;
            }
        }
    }

    if (bytes.empty())
    {
        cout << "The file is empty\n";
        return;
    }

    if (bytes.size() % 2 != 0)
    {
        cout << "The number of bytes must be even (each instruction is 2 bytes)\n";
        return;
    }

    if (start + int(bytes.size()) > 256)
    {
        cout << "The program does not fit in memory from this address\n";
        return;
    }

    for (int i = 0; i < 256; ++i)
    {
        processor.mem().Set(i, "00");
    }

    for (int i = 0; i < int(bytes.size()); ++i)
    {
        processor.mem().Set(start + i, bytes[i]);
    }

    processor.reset(start);
    programLoaded = true;

    cout << "Program loaded (" << bytes.size() << " bytes starting at address " << alu.decToHex(start) << ")\n";
    displayState();
}

void Machine::overWriteRegister()
{
    string indexText, valueText;
    cout << "Enter the register number in hex (0 to F): ";
    getline(cin, indexText);

    if (indexText.size() != 1 || !alu.isValidHexadecimal(indexText))
    {
        cout << "Invalid register number\n";
        return;
    }

    cout << "Enter the new value (2 hex digits): ";
    getline(cin, valueText);

    if (!isValidByte(valueText))
    {
        cout << "Invalid value\n";
        return;
    }

    processor.regg().Set_reg(alu.hexToDec(indexText), alu.toUpper(valueText));
    cout << "Register updated\n";
}

void Machine::overWriteMemory()
{
    string addressText, valueText;
    cout << "Enter the memory address in hex (00 to FF): ";
    getline(cin, addressText);

    if (!isValidByte(addressText))
    {
        cout << "Invalid address\n";
        return;
    }

    cout << "Enter the new value (2 hex digits): ";
    getline(cin, valueText);

    if (!isValidByte(valueText))
    {
        cout << "Invalid value\n";
        return;
    }

    processor.mem().Set(alu.hexToDec(addressText), alu.toUpper(valueText));
    cout << "Memory cell updated\n";
}

void Machine::displayState()
{
    cout << "\n\n================ Machine State ================\n\n";
    cout << "Memory:\n";
    processor.mem().print();

    int pc = processor.getPC();
    string pcText;

    if (pc > 255)
    {
        pcText = "100";
    }

    else
    {
        pcText = alu.decToHex(pc);
    }

    cout << "\nPC: " << pcText << "     IR: " << processor.getIR() << endl;
    cout << "\nRegisters: ";
    processor.regg().Print();
    cout << "\nScreen: ";
    processor.printScreen();

    if (processor.getError() != "")
    {
        cout << "\nError: " << processor.getError() << endl;
    }
}

bool Machine::runAll()
{
    if (!programLoaded)
    {
        cout << "No program is loaded. Load a program first.\n";
        return false;
    }

    if (processor.isHalted())
    {
        cout << "The program has already finished. Load it again to run it again.\n";
        return false;
    }

    int steps = 0;
    while (!processor.isHalted() && steps < 1000)
    {
        processor.step();
        steps++;
    }

    if (!processor.isHalted())
    {
        cout << "Stopped after " << 1000 << " steps (maybe an endless loop).\n";
    }
    else if (processor.getError() == "")
    {
        cout << "Program finished (HALT).\n";
    }

    displayState();

    return true;
}

bool Machine::runStepByStep()
{
    if (!programLoaded)
    {
        cout << "No program is loaded. Load a program first.\n";
        return false;
    }

    if (processor.isHalted())
    {
        cout << "The program has already finished. Load it again to run it again.\n";
        return false;
    }

    string line;
    while (!processor.isHalted())
    {
        processor.step();
        displayState();
        if (processor.isHalted())
        {
            break;
        }
        cout << "Press Enter to run the next step...";

        if (!getline(cin, line))
        {
            break;
        }
    }

    if (processor.isHalted() && processor.getError() == "")
    {
        cout << "Program finished (HALT).\n";
    }

    return true;
}