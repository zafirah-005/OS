// Phase 1 - Time Limit & Line Limit Exceeded Errors
// OS detects when program runs too long or prints too many lines
// Compile: g++ phase1_06_time_line_limit.cpp -o limits

#include <iostream>
#include <cstring>
using namespace std;

char M[200][4];
char R[4], IR[4];
int IC;
bool toggle;

#define TIME_LIMIT 10   // max instructions
#define LINE_LIMIT 5    // max output lines
int instrCount = 0;
int lineCount  = 0;

#define ERR_NONE  0
#define ERR_TIME  3
#define ERR_LINE  4
int errorCode = ERR_NONE;

void executeInstruction(bool& halt) {
    if (instrCount >= TIME_LIMIT) { errorCode = ERR_TIME; return; }

    memcpy(IR, M[IC], 4);
    IC++;
    instrCount++;
    string op(IR, 2);
    string operand(IR+2, 2);
    int addr = stoi(operand);

    if      (op == "LR") { memcpy(R, M[addr], 4); }
    else if (op == "SR") { memcpy(M[addr], R, 4); }
    else if (op == "CR") { toggle = (memcmp(R, M[addr], 4) == 0); }
    else if (op == "BT") { if (toggle) IC = addr; }
    else if (op == "PD") {
        if (lineCount >= LINE_LIMIT) { errorCode = ERR_LINE; return; }
        cout << "Line " << lineCount+1 << ": " << string(M[addr],4) << "\n";
        lineCount++;
    }
    else if (op == "H ") { halt = true; }
}

void displayError() {
    cout << "\n=== OS ERROR REPORT ===\n";
    if (errorCode == ERR_TIME)
        cout << "ERROR: Time Limit Exceeded (ran " << instrCount << " instructions, limit=" << TIME_LIMIT << ")\n";
    else if (errorCode == ERR_LINE)
        cout << "ERROR: Line Limit Exceeded (printed " << lineCount << " lines, limit=" << LINE_LIMIT << ")\n";
    cout << "Program terminated by OS.\n";
}

int main() {
    cout << "=== Phase 1: Time & Line Limit Demo ===\n\n";

    // Program that loops forever (causes time limit)
    // BT00 at M[0] = infinite loop back to 0
    memcpy(M[0], "BT00", 4);

    // To trigger BT, toggle must be true — set via CR
    memcpy(M[10], "AAAA", 4);
    memcpy(M[11], "AAAA", 4);
    // LR10, CR11, BT03, H, PD10 (loop starts at BT03)
    memcpy(M[0], "LR10", 4);
    memcpy(M[1], "CR11", 4);
    memcpy(M[2], "BT02", 4); // loops back to self: IC=2 -> infinite

    cout << "--- Test: Time Limit ---\n";
    IC = 0; toggle = false; instrCount = 0; lineCount = 0; errorCode = ERR_NONE;
    bool halt = false;
    while (!halt && errorCode == ERR_NONE && IC < 200)
        executeInstruction(halt);
    if (errorCode != ERR_NONE) displayError();

    cout << "\n--- Test: Line Limit ---\n";
    // Program that prints 8 times (exceeds LINE_LIMIT=5)
    for (int i = 0; i < 8; i++) memcpy(M[i], "PD10", 4);
    memcpy(M[8], "H   ", 4);
    memcpy(M[10], "ABCD", 4);

    IC = 0; instrCount = 0; lineCount = 0; errorCode = ERR_NONE; halt = false;
    while (!halt && errorCode == ERR_NONE && IC < 200)
        executeInstruction(halt);
    if (errorCode != ERR_NONE) displayError();
    else cout << "[OS] Done.\n";

    return 0;
}
