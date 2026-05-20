// Phase 1 - Error Handling: Opcode Error & Operand Error
// Program has intentional errors. OS detects and displays them.
// Compile: g++ phase1_05_error_handling.cpp -o errors

#include <iostream>
#include <cstring>
using namespace std;

char M[200][4];
char R[4], IR[4];
int IC;
bool toggle;

#define ERR_NONE    0
#define ERR_OPCODE  1
#define ERR_OPERAND 2

int errorCode = ERR_NONE;

void executeInstruction(bool& halt) {
    memcpy(IR, M[IC], 4);
    int currentIC = IC;
    IC++;
    string op(IR, 2);
    string operand(IR+2, 2);

    int addr = -1;
    try { addr = stoi(operand); } catch(...) { addr = -1; }

    // Validate operand range
    auto validAddr = [](int a) { return a >= 0 && a < 200; };

    if (op == "GD") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        cout << "Input: "; string v; cin >> v; while((int)v.size()<4) v+=' ';
        for(int i=0;i<4;i++) M[addr][i]=v[i];
    }
    else if (op == "PD") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        cout << "Output: " << string(M[addr],4) << "\n";
    }
    else if (op == "LR") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        memcpy(R, M[addr], 4);
    }
    else if (op == "SR") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        memcpy(M[addr], R, 4);
    }
    else if (op == "CR") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        toggle = (memcmp(R, M[addr], 4) == 0);
    }
    else if (op == "BT") {
        if (!validAddr(addr)) { errorCode = ERR_OPERAND; return; }
        if (toggle) IC = addr;
    }
    else if (op == "H " || op == "H") { halt = true; }
    else {
        // Unknown opcode!
        errorCode = ERR_OPCODE;
        cout << "[OS] Unknown opcode: '" << op << "' at IC=" << currentIC << "\n";
    }
}

void displayError() {
    cout << "\n=== OS ERROR REPORT ===\n";
    switch(errorCode) {
        case ERR_OPCODE:
            cout << "ERROR TYPE : Opcode Error\n";
            cout << "DESCRIPTION: Instruction at IC=" << IC-1 << " has an invalid opcode.\n";
            cout << "ACTION     : Program terminated.\n";
            break;
        case ERR_OPERAND:
            cout << "ERROR TYPE : Operand Error\n";
            cout << "DESCRIPTION: Instruction at IC=" << IC-1 << " has an out-of-range operand.\n";
            cout << "ACTION     : Program terminated.\n";
            break;
    }
}

int main() {
    cout << "=== Phase 1: Error Handling Demo ===\n\n";

    // Program with an opcode error: "XX10" is invalid
    memcpy(M[0], "PD10", 4);   // valid: print M[10]
    memcpy(M[1], "XX10", 4);   // INVALID opcode -> opcode error
    memcpy(M[2], "H   ", 4);
    memcpy(M[10], "Test", 4);

    cout << "--- Test 1: Opcode Error ---\n";
    IC = 0; errorCode = ERR_NONE;
    bool halt = false;
    while (!halt && errorCode == ERR_NONE && IC < 200)
        executeInstruction(halt);
    if (errorCode != ERR_NONE) displayError();

    // Program with operand error: "LR99" address out of range (if we set valid range smaller)
    cout << "\n--- Test 2: Valid program (no errors) ---\n";
    memcpy(M[0], "PD10", 4);
    memcpy(M[1], "H   ", 4);
    memcpy(M[10], "OK! ", 4);
    IC = 0; errorCode = ERR_NONE; halt = false;
    while (!halt && errorCode == ERR_NONE && IC < 200)
        executeInstruction(halt);
    if (errorCode == ERR_NONE) cout << "[OS] Program completed successfully.\n";

    return 0;
}
