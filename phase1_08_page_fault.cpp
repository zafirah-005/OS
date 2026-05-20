// Phase 1 - Page Fault Handling (Valid & Invalid)
// Memory = 400 words, Page size = 10, 3 page frames available
// Valid page fault: page on disk, load it in
// Invalid page fault: page doesn't exist at all
// Compile: g++ phase1_08_page_fault.cpp -o pagefault

#include <iostream>
#include <cstring>
using namespace std;

#define PAGE_SIZE   10
#define NUM_FRAMES  40    // 400 / 10
#define TOTAL_PAGES 5     // process has 5 logical pages

char M[400][4];
int  pageTable[TOTAL_PAGES]; // -1 = not loaded, -2 = invalid
bool frameUsed[NUM_FRAMES];

// Simulate: pages 0,1,2 are valid (may or may not be in memory)
// pages 3,4 are also valid; page 5+ is invalid
// At start, only page 0 is loaded into frame 2

void initPageTable() {
    for (int i = 0; i < TOTAL_PAGES; i++) pageTable[i] = -1; // none loaded
    memset(frameUsed, false, sizeof(frameUsed));

    // Preload page 0 into frame 2
    pageTable[0] = 2;
    frameUsed[2] = true;

    // Simulate disk content for pages 1 and 2
    // (In real OS these would be on disk; we'll fake-load them on fault)
}

int allocFrame() {
    for (int i = 0; i < NUM_FRAMES; i++)
        if (!frameUsed[i]) { frameUsed[i] = true; return i; }
    return -1;
}

void loadPageFromDisk(int pageNum) {
    int frame = allocFrame();
    if (frame == -1) { cout << "[OS] Out of physical memory!\n"; return; }
    pageTable[pageNum] = frame;
    // Simulate loading: fill with dummy data
    for (int w = 0; w < PAGE_SIZE; w++) {
        char data[4];
        snprintf(data, 4, "P%1dW%1d", pageNum, w);
        memcpy(M[frame * PAGE_SIZE + w], data, 4);
    }
    cout << "[OS] Valid Page Fault: Page " << pageNum
         << " loaded from disk into frame " << frame << "\n";
}

int accessMemory(int virtualAddr) {
    if (virtualAddr < 0) {
        cout << "[OS] Invalid Page Fault: Negative address " << virtualAddr << "\n";
        return -1;
    }

    int pageNum = virtualAddr / PAGE_SIZE;
    int offset  = virtualAddr % PAGE_SIZE;

    if (pageNum >= TOTAL_PAGES) {
        cout << "[OS] Invalid Page Fault: Page " << pageNum
             << " does not belong to this process (max page = " << TOTAL_PAGES-1 << ")\n";
        return -1;
    }

    if (pageTable[pageNum] == -1) {
        // Valid page fault — page exists but not in memory
        loadPageFromDisk(pageNum);
    }

    int physAddr = pageTable[pageNum] * PAGE_SIZE + offset;
    cout << "[OS] VA=" << virtualAddr << " -> Page=" << pageNum
         << " Frame=" << pageTable[pageNum] << " PA=" << physAddr << "\n";
    return physAddr;
}

int main() {
    cout << "=== Phase 1: Page Fault Handling ===\n\n";
    initPageTable();

    cout << "--- Accessing VA=5 (page 0, already loaded) ---\n";
    accessMemory(5);

    cout << "\n--- Accessing VA=15 (page 1, NOT in memory) -> valid page fault ---\n";
    accessMemory(15);

    cout << "\n--- Accessing VA=27 (page 2, NOT in memory) -> valid page fault ---\n";
    accessMemory(27);

    cout << "\n--- Accessing VA=60 (page 6, doesn't exist) -> invalid page fault ---\n";
    accessMemory(60);

    cout << "\n--- Accessing VA=-1 -> invalid page fault ---\n";
    accessMemory(-1);

    return 0;
}
