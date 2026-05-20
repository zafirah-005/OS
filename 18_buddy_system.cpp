// Buddy System Memory Allocation
// Total memory = 256 units. Allocate/deallocate using buddy system.
// Compile: g++ 18_buddy_system.cpp -o buddy

#include <iostream>
#include <map>
#include <cmath>
using namespace std;

#define TOTAL_MEM 256

// Map: start_address -> block_size (for free blocks)
map<int, int> freeBlocks;

void initMemory() {
    freeBlocks.clear();
    freeBlocks[0] = TOTAL_MEM;
    cout << "[Buddy] Memory initialized: 1 block of " << TOTAL_MEM << " units\n";
}

int nextPow2(int n) {
    int p = 1;
    while (p < n) p <<= 1;
    return p;
}

int allocate(int size) {
    int needed = nextPow2(size);
    cout << "\n[Buddy] Request: " << size << " -> rounded to " << needed << "\n";

    // Find smallest sufficient free block
    for (auto& [addr, blkSize] : freeBlocks) {
        if (blkSize >= needed) {
            // Split until we get the exact size
            while (blkSize / 2 >= needed) {
                int half = blkSize / 2;
                int buddyAddr = addr + half;
                freeBlocks[buddyAddr] = half;
                blkSize = half;
                cout << "  Split -> [" << addr << "," << blkSize
                     << "] and buddy [" << buddyAddr << "," << half << "]\n";
            }
            freeBlocks.erase(addr);
            cout << "  Allocated " << needed << " units at address " << addr << "\n";
            return addr;
        }
    }
    cout << "  Allocation FAILED (not enough memory)\n";
    return -1;
}

void deallocate(int addr, int size) {
    int blkSize = nextPow2(size);
    cout << "\n[Buddy] Free block at addr=" << addr << " size=" << blkSize << "\n";
    freeBlocks[addr] = blkSize;

    // Try to merge with buddy
    while (true) {
        int buddyAddr = addr ^ blkSize; // XOR gives buddy address
        if (freeBlocks.count(buddyAddr) && freeBlocks[buddyAddr] == blkSize) {
            cout << "  Merging [" << addr << "," << blkSize
                 << "] with buddy [" << buddyAddr << "," << blkSize << "]\n";
            freeBlocks.erase(addr);
            freeBlocks.erase(buddyAddr);
            addr = min(addr, buddyAddr);
            blkSize *= 2;
            freeBlocks[addr] = blkSize;
        } else break;
    }
    cout << "  Free block: [" << addr << "," << blkSize << "]\n";
}

void printFreeList() {
    cout << "Free blocks: ";
    for (auto& [a, s] : freeBlocks) cout << "[addr=" << a << " size=" << s << "] ";
    cout << "\n";
}

int main() {
    cout << "=== Buddy System Memory Allocator ===\n";
    initMemory();
    printFreeList();

    int a1 = allocate(30);  // needs 32
    int a2 = allocate(60);  // needs 64
    int a3 = allocate(10);  // needs 16
    printFreeList();

    deallocate(a1, 30);
    printFreeList();

    deallocate(a3, 10);
    printFreeList();

    deallocate(a2, 60);
    printFreeList();

    return 0;
}
