// Phase 1 - Virtual Machine Simulator
// Virtual Machine: 1 General Purpose Register (R), IR, IC, Toggle (T)
// Instructions: GD, PD, LR, SR, CR, BT, H
// Memory: 200 words, block size 10
// This version: prints Hello World, executes program, displays errors

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
using namespace std;

// ---- Memory & Registers ----
char M[200][4];   // 200 words, each 4 chars
char R[4];        // General Purpose Register
char IR[4];       // Instruction Register
int  IC;          // Instruction Counter
bool toggle;      // Toggle register (for BT)

// ---- Error codes ----
#define NO_ERR  0
#define OPCODE_ERR  1
#define OPERAND_ERR 2
#define TIME_LIMIT  3
#define LINE_LIMIT  4

int errorCode = NO_ERR;

// ---- Utility ----
void clearWord(char w[4]) { memset(w, ' ', 4); }

// ---- Load program into memory (OS loader) ----
// Reads from input file, loads block by block
void loadProgram(const char* filename) {
    ifstream fin(filename);
    if (!fin) { cout << "Cannot open input file\n"; return; }

    string line;
    int memAddr = 0;
    cout << "[OS] Loading program into memory...\n";

    while (getline(fin, line)) {
        if (line.substr(0,2) == "$M") {
            // Start of program data
            continue;
        }
        if (line.substr(0,2) == "$E") break; // End of program
        if (line.substr(0,2) == "$D") {       // Data card
            continue;
        }
        // Each line = one instruction (4 chars), pad/trim to 4
        while ((int)line.size() < 4) line += ' ';
        for (int i = 0; i < 4; i++) M[memAddr][i] = line[i];
        cout << "[OS] Loaded word " << memAddr << ": " << string(M[memAddr],4) << "\n";
        memAddr++;
        if (memAddr >= 200) break;
    }
    fin.close();
    IC = 0;
    cout << "[OS] Program loaded. Starting execution at IC=0\n\n";
}

// ---- Execute one instruction ----
void executeInstruction() {
    // Fetch
    memcpy(IR, M[IC], 4);
    IC++;

    string op(IR, 2);
    string operand(IR+2, 2);

    // Decode & Execute
    if (op == "GD") {
        // Get Data: read a word from input and store at M[operand]
        string addr_s = operand;
        int addr = stoi(addr_s);
        if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
        cout << "[GD] Enter data for memory[" << addr << "]: ";
        string val; cin >> val;
        while ((int)val.size() < 4) val += ' ';
        for (int i = 0; i < 4; i++) M[addr][i] = val[i];
    }
    else if (op == "PD") {
        // Print Data: print M[operand]
        string addr_s = operand;
        int addr = stoi(addr_s);
        if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
        cout << string(M[addr], 4);
    }
    else if (op == "LR") {
        // Load Register: R = M[operand]
        int addr = stoi(operand);
        if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
        memcpy(R, M[addr], 4);
    }
    else if (op == "SR") {
        // Store Register: M[operand] = R
        int addr = stoi(operand);
        if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
        memcpy(M[addr], R, 4);
    }
    else if (op == "CR") {
        // Compare Register: toggle = (R == M[operand])
        int addr = stoi(operand);
        if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
        toggle = (memcmp(R, M[addr], 4) == 0);
    }
    else if (op == "BT") {
        // Branch if Toggle: if toggle, IC = operand
        if (toggle) {
            int addr = stoi(operand);
            if (addr < 0 || addr >= 200) { errorCode = OPERAND_ERR; return; }
            IC = addr;
        }
    }
    else if (op == "H ") {
        // Halt
        cout << "\n[OS] Program halted normally.\n";
        IC = -1; // signal halt
    }
    else {
        errorCode = OPCODE_ERR;
    }
}

// ---- Display errors ----
void displayError() {
    cout << "\n[OS ERROR] ";
    switch(errorCode) {
        case OPCODE_ERR:  cout << "Invalid opcode at IC=" << IC-1 << "\n"; break;
        case OPERAND_ERR: cout << "Invalid operand at IC=" << IC-1 << "\n"; break;
        case TIME_LIMIT:  cout << "Time Limit Exceeded\n"; break;
        case LINE_LIMIT:  cout << "Line Limit Exceeded\n"; break;
        default:          cout << "Unknown error\n";
    }
}

// ---- Hardcoded Hello World program in memory ----
void loadHelloWorld() {
    // Store "Hell" at M[10], "o Wo" at M[11], "rld " at M[12]
    memcpy(M[10], "Hell", 4);
    memcpy(M[11], "o Wo", 4);
    memcpy(M[12], "rld ", 4);
    // Program: PD10, PD11, PD12, H
    memcpy(M[0], "PD10", 4);
    memcpy(M[1], "PD11", 4);
    memcpy(M[2], "PD12", 4);
    memcpy(M[3], "H   ", 4);
    IC = 0;
    cout << "[OS] Hello World program loaded into memory.\n\n";
}

int main() {
    cout << "=== Phase 1 Virtual Machine Simulator ===\n\n";
    loadHelloWorld();

    int timeLimit = 10, steps = 0;
    while (IC != -1 && errorCode == NO_ERR) {
        if (IC < 0 || IC >= 200) { errorCode = OPERAND_ERR; break; }
        executeInstruction();
        steps++;
        if (steps > timeLimit) { errorCode = TIME_LIMIT; break; }
    }

    if (errorCode != NO_ERR) displayError();
    else cout << "\n[OS] Execution complete. Steps used: " << steps << "\n";

    return 0;
}
