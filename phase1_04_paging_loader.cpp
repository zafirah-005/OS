// Phase 1 - OS Loader with Paging
// Memory = 400 words, Page size = 10 words
// Loads "welcome message" program using paging
// Compile: g++ phase1_04_paging_loader.cpp -o paging

#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

#define MEM_SIZE   400
#define PAGE_SIZE  10
#define NUM_FRAMES (MEM_SIZE / PAGE_SIZE)  // 40 frames

char M[MEM_SIZE][4];      // physical memory
int pageTable[10];         // page table (max 10 pages per process)
bool frameUsed[NUM_FRAMES];

char R[4], IR[4];
int IC;

// ---- OS: Allocate a free frame ----
int allocFrame() {
    for (int i = 0; i < NUM_FRAMES; i++)
        if (!frameUsed[i]) { frameUsed[i] = true; return i; }
    return -1; // out of memory
}

// ---- OS: Load program using paging ----
void loadWithPaging(const char program[][4], int numWords) {
    int numPages = (numWords + PAGE_SIZE - 1) / PAGE_SIZE;
    cout << "[OS Pager] Program needs " << numPages << " page(s), " << numWords << " words\n";

    for (int p = 0; p < numPages; p++) {
        int frame = allocFrame();
        if (frame == -1) { cout << "Out of memory!\n"; return; }
        pageTable[p] = frame;
        cout << "  Page " << p << " -> Frame " << frame
             << " (physical addr " << frame * PAGE_SIZE << ")\n";

        for (int w = 0; w < PAGE_SIZE; w++) {
            int logicalWord = p * PAGE_SIZE + w;
            int physicalWord = frame * PAGE_SIZE + w;
            if (logicalWord < numWords)
                memcpy(M[physicalWord], program[logicalWord], 4);
            else
                memset(M[physicalWord], ' ', 4);
        }
    }
    IC = pageTable[0] * PAGE_SIZE; // start at physical address of page 0
    cout << "[OS Pager] Program loaded. Execution starts at physical addr " << IC << "\n\n";
}

// ---- Address translation ----
int translateAddress(int logicalAddr) {
    int page   = logicalAddr / PAGE_SIZE;
    int offset = logicalAddr % PAGE_SIZE;
    int frame  = pageTable[page];
    return frame * PAGE_SIZE + offset;
}

void executeInstruction(bool& halt) {
    memcpy(IR, M[IC], 4);
    IC++;
    string op(IR, 2);
    string operand(IR+2, 2);
    int logAddr = stoi(operand);
    int physAddr = translateAddress(logAddr);

    if      (op == "PD") { cout << string(M[physAddr], 4); }
    else if (op == "LR") { memcpy(R, M[physAddr], 4); }
    else if (op == "SR") { memcpy(M[physAddr], R, 4); }
    else if (op == "H ") { halt = true; }
}

int main() {
    cout << "=== Phase 1: Paging Loader — Welcome Message ===\n\n";
    memset(frameUsed, false, sizeof(frameUsed));

    // Data stored at logical addresses 10,11,12,13 (page 1)
    // Program at logical 0..5 (page 0)
    const char prog[14][4] = {
        {'P','D','1','0'},  // 0: PD 10
        {'P','D','1','1'},  // 1: PD 11
        {'P','D','1','2'},  // 2: PD 12
        {'P','D','1','3'},  // 3: PD 13
        {'H',' ',' ',' '},  // 4: H
        {' ',' ',' ',' '},  // 5: padding
        {' ',' ',' ',' '},  // 6: padding
        {' ',' ',' ',' '},  // 7
        {' ',' ',' ',' '},  // 8
        {' ',' ',' ',' '},  // 9
        {'W','e','l','c'},  // 10: data "Welc"
        {'o','m','e',' '},  // 11: data "ome "
        {'M','s','g','!'},  // 12: data "Msg!"
        {'\n',' ',' ',' '}, // 13: newline
    };

    loadWithPaging(prog, 14);

    bool halt = false;
    cout << "Output: ";
    while (!halt && IC < MEM_SIZE) executeInstruction(halt);
    cout << "\n[OS] Execution complete.\n";
    return 0;
}
