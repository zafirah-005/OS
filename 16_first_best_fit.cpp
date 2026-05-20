// Memory Placement Strategies: First Fit & Best Fit
// Compile: g++ 16_first_best_fit.cpp -o placement1

#include <iostream>
#include <vector>
using namespace std;

struct Block { int size; bool free; int id; };

void printMemory(vector<Block>& mem) {
    cout << "Memory state: ";
    for (auto& b : mem)
        cout << "[" << (b.free ? "FREE" : "P"+to_string(b.id)) << ":" << b.size << "] ";
    cout << "\n";
}

void firstFit(vector<Block> mem, vector<int> requests) {
    cout << "\n===== First Fit =====\n";
    int pid = 1;
    for (int req : requests) {
        bool allocated = false;
        for (auto& b : mem) {
            if (b.free && b.size >= req) {
                cout << "Process P" << pid << " (" << req << ") -> block of size " << b.size << "\n";
                b.id = pid; b.free = false; b.size = req;
                allocated = true; break;
            }
        }
        if (!allocated) cout << "Process P" << pid << " (" << req << ") -> NOT allocated (no fit)\n";
        pid++;
    }
    printMemory(mem);
}

void bestFit(vector<Block> mem, vector<int> requests) {
    cout << "\n===== Best Fit =====\n";
    int pid = 1;
    for (int req : requests) {
        int best = -1;
        for (int i = 0; i < (int)mem.size(); i++)
            if (mem[i].free && mem[i].size >= req)
                if (best == -1 || mem[i].size < mem[best].size) best = i;
        if (best != -1) {
            cout << "Process P" << pid << " (" << req << ") -> block of size " << mem[best].size << "\n";
            mem[best].id = pid; mem[best].free = false; mem[best].size = req;
        } else {
            cout << "Process P" << pid << " (" << req << ") -> NOT allocated\n";
        }
        pid++;
    }
    printMemory(mem);
}

int main() {
    // Memory blocks: sizes 100, 500, 200, 300, 600 (all free)
    vector<Block> mem = {{100,true,0},{500,true,0},{200,true,0},{300,true,0},{600,true,0}};
    vector<int> requests = {212, 417, 112, 426};

    cout << "Memory blocks: 100, 500, 200, 300, 600\n";
    cout << "Process requests: 212, 417, 112, 426\n";

    firstFit(mem, requests);
    bestFit(mem, requests);
    return 0;
}
