// Banker's Algorithm (Deadlock Avoidance)
// Given: A=7, B=2, C=6
// Processes: P0..P4 with Allocation and Request as in the problem

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 5, m = 3;
    int available[] = {7, 2, 6};

    int allocation[5][3] = {
        {0,1,0},
        {2,0,0},
        {3,0,3},
        {2,1,1},
        {0,0,2}
    };
    int request[5][3] = {
        {0,0,0},
        {2,0,2},
        {0,0,0},
        {1,0,0},
        {0,0,2}
    };

    // Compute Need = Max - Allocation
    // Here we treat Request as Max for this problem statement
    int need[5][3];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = request[i][j];

    // Compute available = total - sum of allocations
    int avail[3];
    for (int j = 0; j < m; j++) {
        int sum = 0;
        for (int i = 0; i < n; i++) sum += allocation[i][j];
        avail[j] = available[j] - sum;
    }

    cout << "Available resources: ";
    for (int j = 0; j < m; j++) cout << avail[j] << " ";
    cout << "\n";

    vector<bool> finish(n, false);
    vector<int> safe_seq;
    int work[3];
    for (int j = 0; j < m; j++) work[j] = avail[j];

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                bool ok = true;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > work[j]) { ok = false; break; }
                if (ok) {
                    for (int j = 0; j < m; j++) work[j] += allocation[i][j];
                    finish[i] = true;
                    safe_seq.push_back(i);
                    count++;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    if ((int)safe_seq.size() == n) {
        cout << "System is in SAFE state.\nSafe sequence: ";
        for (int p : safe_seq) cout << "P" << p << " ";
        cout << "\n";
    } else {
        cout << "System is in UNSAFE state (deadlock possible).\n";
    }
    return 0;
}
