#include <iostream>
#include <string>
#include "Machine.h"
using namespace std;

int main()
{
    Machine machine;
    string choice;

    while (true)
    {
        cout << "\n\n<-- Vole Machine Menu -->\n\n"
             << "1- Load a program from a file\n"
             << "2- Overwrite a register\n"
             << "3- Overwrite a memory cell\n"
             << "4- Display memory, PC, IR, registers and screen\n"
             << "5- Run the program at once\n"
             << "6- Run the program step by step\n"
             << "0- Exit\n"
             << "Your choice: ";

        if (!getline(cin, choice))
        {
            break;
        }

        if (choice == "1")
        {
            machine.loadProgramFile();
        }
        
        else if (choice == "2")
        {
            machine.overWriteRegister();
        }
        
        else if (choice == "3")
        {
            machine.overWriteMemory();
        }

        else if (choice == "4")
        {
            machine.displayState();
        }

        else if (choice == "5" || choice == "6")
        {
            bool ran;
            if (choice == "5")
            {
                ran = machine.runAll();
            }

            else
            {
                ran = machine.runStepByStep();
            }

            if (ran)
            {
                cout << "\n1- Load another program"
                     << "\n2- Exit"
                     << "\nYour choice: ";

                getline(cin, choice);

                if (choice == "1")
                {
                    machine.loadProgramFile();
                }

                else if (choice == "2")
                {
                    break;
                }

                else
                {
                    cout << "Back to the main menu.\n";
                }
            }
        }

        else if (choice == "0")
        {
            break;
        }

        else
        {
            cout << "Invalid choice, please try again\n";
        }
    }

    cout << "Thank you for using this program\n";

return 0;
}
