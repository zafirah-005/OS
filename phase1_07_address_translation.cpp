// Phase 1 - Address Translation using Paging
// Memory = 400 words, Page size = 10 words
// Given page table entries: [11, 23, 05]
// Translate virtual address (e.g. VA=12) to real address
// Compile: g++ phase1_07_address_translation.cpp -o addr_trans

#include <iostream>
using namespace std;

#define PAGE_SIZE 10

// Given page table: page 0 -> frame 11, page 1 -> frame 23, page 2 -> frame 05
int pageTable[] = {11, 23, 5};
int numPages = 3;

int translateAddress(int virtualAddr) {
    int pageNum  = virtualAddr / PAGE_SIZE;
    int offset   = virtualAddr % PAGE_SIZE;

    cout << "  Virtual Address : " << virtualAddr << "\n";
    cout << "  Page Number     : " << pageNum << "\n";
    cout << "  Offset          : " << offset << "\n";

    if (pageNum >= numPages) {
        cout << "  ERROR: Page fault! Page " << pageNum << " not in page table.\n";
        return -1;
    }

    int frameNum     = pageTable[pageNum];
    int realAddress  = frameNum * PAGE_SIZE + offset;

    cout << "  Frame Number    : " << frameNum << "\n";
    cout << "  Real Address    : " << realAddress
         << "  (frame " << frameNum << " * " << PAGE_SIZE << " + " << offset << ")\n";

    return realAddress;
}

int main() {
    cout << "=== Phase 1: Address Translation (Paging) ===\n\n";
    cout << "Page Table: Page0->Frame11, Page1->Frame23, Page2->Frame05\n";
    cout << "Page Size: " << PAGE_SIZE << " words\n\n";

    // Test with VA = 12
    cout << "--- Translating VA = 12 ---\n";
    int ra = translateAddress(12);
    if (ra != -1) cout << "  => Real Address = " << ra << "\n";

    // Test with VA = 0, 9, 25, 35
    int testAddrs[] = {0, 9, 25, 35};
    for (int va : testAddrs) {
        cout << "\n--- Translating VA = " << va << " ---\n";
        int r = translateAddress(va);
        if (r != -1) cout << "  => Real Address = " << r << "\n";
    }

    // Interactive mode
    cout << "\n--- Enter your own Virtual Address (or -1 to quit): ---\n";
    int va;
    while (cin >> va && va != -1) {
        cout << "\nTranslating VA = " << va << "\n";
        int r = translateAddress(va);
        if (r != -1) cout << "=> Real Address = " << r << "\n";
        cout << "\nEnter VA (-1 to quit): ";
    }

    return 0;
}
