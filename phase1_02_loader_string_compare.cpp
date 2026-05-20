// Phase 1 - OS Loader: Load program from input device into memory
// Block size = 10 words, Memory = 200 words
// Program: Compare two strings and print whether same or not
// Compile: g++ phase1_02_loader.cpp -o loader

#include <iostream>
#include <cstring>
using namespace std;

char M[200][4];
char R[4], IR[4];
int IC;
bool toggle;

void loadBlock(const char program[][4], int numInstr) {
    cout << "[OS Loader] Loading program block by block (block size = 10 words)\n";
    int block = 0;
    for (int i = 0; i < numInstr; i++) {
        if (i % 10 == 0) cout << "  Loading block " << block++ << " into memory at word " << i << "\n";
        memcpy(M[i], program[i], 4);
    }
    cout << "[OS Loader] Done. " << numInstr << " words loaded.\n\n";
    IC = 0;
}

void executeInstruction(bool& halt) {
    memcpy(IR, M[IC], 4);
    IC++;
    string op(IR, 2);
    string operand(IR+2, 2);

    if (op == "LR") { int a = stoi(operand); memcpy(R, M[a], 4); }
    else if (op == "CR") { int a = stoi(operand); toggle = (memcmp(R, M[a], 4) == 0); }
    else if (op == "BT") { if (toggle) IC = stoi(operand); }
    else if (op == "PD") { int a = stoi(operand); cout << string(M[a], 4) << "\n"; }
    else if (op == "H ") { halt = true; }
}

int main() {
    cout << "=== Phase 1: String Compare Program + OS Loader ===\n\n";

    // String compare program
    // M[20] = string A, M[21] = string B
    // Program at M[0..]: LR20, CR21, BT05, PD30, H, PD31, H
    // M[30] = "SAME", M[31] = "DIFF"
    const char prog[10][4] = {
        {'L','R','2','0'},   // 0: LR 20 (load R with M[20])
        {'C','R','2','1'},   // 1: CR 21 (compare R with M[21])
        {'B','T','0','5'},   // 2: BT 05 (if equal jump to 5)
        {'P','D','3','1'},   // 3: PD 31 (print "DIFF")
        {'H',' ',' ',' '},   // 4: H
        {'P','D','3','0'},   // 5: PD 30 (print "SAME")
        {'H',' ',' ',' '},   // 6: H
    };

    loadBlock(prog, 7);

    // Put data
    memcpy(M[20], "ABCD", 4);  // String A
    memcpy(M[21], "ABCD", 4);  // String B (change to "WXYZ" to test different)
    memcpy(M[30], "SAME", 4);
    memcpy(M[31], "DIFF", 4);

    cout << "String A: " << string(M[20],4) << "\n";
    cout << "String B: " << string(M[21],4) << "\n";
    cout << "Result: ";

    bool halt = false;
    while (!halt && IC < 200) executeInstruction(halt);

    return 0;
}
