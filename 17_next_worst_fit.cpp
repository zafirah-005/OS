// Memory Placement Strategies: Next Fit & Worst Fit
// Compile: g++ 17_next_worst_fit.cpp -o placement2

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

void nextFit(vector<Block> mem, vector<int> requests) {
    cout << "\n===== Next Fit =====\n";
    int pid = 1, lastPos = 0;
    int n = mem.size();
    for (int req : requests) {
        bool allocated = false;
        for (int count = 0; count < n; count++) {
            int i = (lastPos + count) % n;
            if (mem[i].free && mem[i].size >= req) {
                cout << "Process P" << pid << " (" << req << ") -> block " << i << " (size " << mem[i].size << ")\n";
                mem[i].id = pid; mem[i].free = false; mem[i].size = req;
                lastPos = i; allocated = true; break;
            }
        }
        if (!allocated) cout << "Process P" << pid << " (" << req << ") -> NOT allocated\n";
        pid++;
    }
    printMemory(mem);
}

void worstFit(vector<Block> mem, vector<int> requests) {
    cout << "\n===== Worst Fit =====\n";
    int pid = 1;
    for (int req : requests) {
        int worst = -1;
        for (int i = 0; i < (int)mem.size(); i++)
            if (mem[i].free && mem[i].size >= req)
                if (worst == -1 || mem[i].size > mem[worst].size) worst = i;
        if (worst != -1) {
            cout << "Process P" << pid << " (" << req << ") -> block of size " << mem[worst].size << "\n";
            mem[worst].id = pid; mem[worst].free = false; mem[worst].size = req;
        } else {
            cout << "Process P" << pid << " (" << req << ") -> NOT allocated\n";
        }
        pid++;
    }
    printMemory(mem);
}

int main() {
    vector<Block> mem = {{100,true,0},{500,true,0},{200,true,0},{300,true,0},{600,true,0}};
    vector<int> requests = {212, 417, 112, 426};

    cout << "Memory blocks: 100, 500, 200, 300, 600\n";
    cout << "Process requests: 212, 417, 112, 426\n";

    nextFit(mem, requests);
    worstFit(mem, requests);
    return 0;
}
