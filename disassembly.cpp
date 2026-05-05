#include <iostream>     // for use of cin, cout, endl
#include <string>      // for use of strings, string member functions
#include <cmath>        // for use of pow(x,y) function
// NO OTHER LIBRARIES ARE ALLOWED!

using namespace std;


// function: disassemble takes in a string representing
//          an assembled MIPS instruction as a string
//          and returns the instruction itself
//
//          This is a limited disassembler: we can safely assume the input is:
//          a) legitimate (an actual MIPS instruction)
//          b) is ONLY an I-type and ONLY one of: addi, addiu, andi, ori, slti, sltiu
//          c) has ONLY registers $t0 thru $t7, or $s0 thru $s7 in the instruction
//
string disassemble( string hex ) {

    // You want to retrieve all the separate fields of an I-type instruction
    //      to help you figure out what the assembly instruction is.
    //
    // HINT: Use bitwise masking and bit-shifting to isolate the 
    //      different parts of the hex instruction!
    unsigned int machineCode = 0;

    for (int i = 0; i < 8; i++) {
        char c = hex[i];
        int value = 0;

        if (c >= '0' && c <= '9') {
            value = c - '0';
        }
        else if (c >= 'A' && c <= 'F') {
            value = c - 'A' + 10;
        }
        else if (c >= 'a' && c <= 'f') {
            value = c - 'a' + 10;
        }

        machineCode = machineCode * 16 + value;
    }

    int opcode = (machineCode >> 26) & 0x3F;
    int rs = (machineCode >> 21) & 0x1F;
    int rt = (machineCode >> 16) & 0x1F;
    int imm = machineCode & 0xFFFF;

    if (imm >= 32768) {
        imm = imm - 65536;
    }

    string instruction;

    if (opcode == 8) {
        instruction = "addi";
    }
    else if (opcode == 9) {
        instruction = "addiu";
    }
    else if (opcode == 12) {
        instruction = "andi";
    }
    else if (opcode == 13) {
        instruction = "ori";
    }
    else if (opcode == 10) {
        instruction = "slti";
    }
    else if (opcode == 11) {
        instruction = "sltiu";
    }

    string rtName;

    if (rt >= 8 && rt <= 15) {
        rtName = "$t";
        rtName += char('0' + rt - 8);
    }
    else {
        rtName = "$s";
        rtName += char('0' + rt - 16);
    }

    string rsName;

    if (rs >= 8 && rs <= 15) {
        rsName = "$t";
        rsName += char('0' + rs - 8);
    }
    else {
        rsName = "$s";
        rsName += char('0' + rs - 16);
    }

    string result = instruction + " " + rtName + ", " + rsName + ", " + to_string(imm);

    return result;    
}

int main() {
// Do NOT change ANY code in main() function!!
//      or you will fail this task (get a zero)

    string hex, inst;
    
    cout << "Enter your assembled instruction as a hex number: 0x";
    cin >> hex;
    
    inst = disassemble( hex );
    cout << "Your instruction is:\n" << inst << endl;

    return 0;
}


