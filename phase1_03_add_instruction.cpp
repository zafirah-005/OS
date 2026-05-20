// Phase 1 - Extended VM with new ADD instruction
// New instruction: AD <addr> -> R = R + M[addr]
// Program already loaded in memory, OS executes it
// Compile: g++ phase1_03_add_instruction.cpp -o addinstr

#include <iostream>
#include <cstring>
using namespace std;

char M[200][4];
char R[4], IR[4];
int IC;
bool toggle;

int errorCode = 0; // 0=none, 1=opcode, 2=operand

// Helper: word stored as 4-char int string e.g. "  42"
int wordToInt(char w[4]) {
    string s(w, 4);
    try { return stoi(s); } catch(...) { return 0; }
}
void intToWord(int val, char w[4]) {
    string s = to_string(val);
    while ((int)s.size() < 4) s = " " + s;
    if ((int)s.size() > 4) s = s.substr(s.size()-4);
    for (int i = 0; i < 4; i++) w[i] = s[i];
}

void executeInstruction(bool& halt) {
    memcpy(IR, M[IC], 4);
    IC++;
    string op(IR, 2);
    string operand(IR+2, 2);
    int addr = 0;
    try { addr = stoi(operand); } catch(...) {}

    if      (op == "LR") { memcpy(R, M[addr], 4); }
    else if (op == "SR") { memcpy(M[addr], R, 4); }
    else if (op == "CR") { toggle = (memcmp(R, M[addr], 4) == 0); }
    else if (op == "BT") { if (toggle) IC = addr; }
    else if (op == "PD") { cout << "Output: " << string(M[addr], 4) << "\n"; }
    else if (op == "GD") { cout << "Input: "; string v; cin >> v; while((int)v.size()<4) v+=' '; for(int i=0;i<4;i++) M[addr][i]=v[i]; }
    else if (op == "H ") { halt = true; }
    // NEW INSTRUCTION: AD = ADD
    else if (op == "AD") {
        int rval = wordToInt(R);
        int mval = wordToInt(M[addr]);
        intToWord(rval + mval, R);
        cout << "[AD] R = " << rval << " + " << mval << " = " << wordToInt(R) << "\n";
    }
    else { errorCode = 1; }
}

int main() {
    cout << "=== Phase 1: VM with ADD Instruction ===\n\n";

    // Program: LR10, AD11, SR12, PD12, H
    // M[10]=" 5  ", M[11]=" 3  " (values to add)
    memcpy(M[0], "LR10", 4);
    memcpy(M[1], "AD11", 4);
    memcpy(M[2], "SR12", 4);
    memcpy(M[3], "PD12", 4);
    memcpy(M[4], "H   ", 4);

    intToWord(5, M[10]);
    intToWord(3, M[11]);
    memcpy(M[12], "    ", 4);

    cout << "[OS] Program (with ADD) loaded. Executing...\n\n";
    IC = 0;
    bool halt = false;
    while (!halt && errorCode == 0 && IC < 200)
        executeInstruction(halt);

    if (errorCode == 1) cout << "[OS ERROR] Invalid opcode at IC=" << IC-1 << "\n";
    else cout << "[OS] Execution complete.\n";
    return 0;
}
