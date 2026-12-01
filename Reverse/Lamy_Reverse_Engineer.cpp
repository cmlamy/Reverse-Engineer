// Filename: Lamy_Reverse_Engineer.cpp
// Description: Converts MIPS machine instructions into assembly
// Author: Camila Lamy
// Date Modified: November 29, 2026

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Instructions {
    string inst;
    int code;
    int functionCode;
};

struct RegTable {
    string reg;
    int address;
};

string getRegister(int address, RegTable registers[]) {

    for (int i = 0; i < 6; i++) {

        if (registers[i].address == address) {
            return registers[i].reg;
        }

    }

    return "Unknown";
}

int main() {

    Instructions instr[5] = {
        {"add", 0, 32},
        {"addi", 8, -1},
        {"sub", 0, 34},
        {"lw", 35, -1},
        {"sw", 43, -1}
    };

    RegTable registers[6] = {
        {"$0", 0},
        {"$t0", 8},
        {"$t1", 9},
        {"$t2", 10},
        {"$s0", 16},
        {"$s1", 17}
    };

    ifstream inputFile("test2.txt");

    if (!inputFile) {
        cout << "Error opening file." << endl;
        return 1;
    }

    unsigned int instruction;

    while (inputFile >> hex >> instruction) {

        int opcode = (instruction >> 26) & 63;
        int rs = (instruction >> 21) & 31;
        int rt = (instruction >> 16) & 31;
        int rd = (instruction >> 11) & 31;
        int functionCode = instruction & 63;
        int immediate = instruction & 65535;

        bool found = false;

        for (int i = 0; i < 5; i++) {

            if (instr[i].code == opcode) {

                if (opcode == 0) {

                    if (instr[i].functionCode == functionCode) {
                        found = true;
                    }

                }
                else {
                    found = true;
                }

                if (found) {

                    cout << instr[i].inst << " ";

                    if (instr[i].inst == "add") {

                        cout << getRegister(rd, registers) << ", "
                             << getRegister(rs, registers) << ", "
                             << getRegister(rt, registers) << endl;

                    }

                    else if (instr[i].inst == "sub") {

                        cout << getRegister(rd, registers) << ", "
                             << getRegister(rs, registers) << ", "
                             << getRegister(rt, registers) << endl;

                    }

                    else if (instr[i].inst == "addi") {

                        cout << getRegister(rt, registers) << ", "
                             << getRegister(rs, registers) << ", "
                             << immediate << endl;

                    }

                    else if (instr[i].inst == "lw") {

                        cout << getRegister(rt, registers) << ", "
                             << immediate << "("
                             << getRegister(rs, registers) << ")"
                             << endl;

                    }

                    else if (instr[i].inst == "sw") {

                        cout << getRegister(rt, registers) << ", "
                             << immediate << "("
                             << getRegister(rs, registers) << ")"
                             << endl;

                    }

                    break;
                }
            }
        }

        if (!found) {
            cout << "Unknown instruction" << endl;
        }
    }

    inputFile.close();

    return 0;
}
