// Deadlock Detection Algorithm
// Compile: g++ 11_deadlock_detection.cpp -o deadlock_det

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes: "; cin >> n;
    cout << "Enter number of resource types: "; cin >> m;

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> request(n, vector<int>(m));
    vector<int> available(m);

    cout << "Enter Allocation matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> allocation[i][j];

    cout << "Enter Request matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> request[i][j];

    cout << "Enter Available resources:\n";
    for (int j = 0; j < m; j++) cin >> available[j];

    vector<bool> finish(n, false);
    // processes with no allocation are marked finished
    for (int i = 0; i < n; i++) {
        bool allZero = true;
        for (int j = 0; j < m; j++) if (allocation[i][j] != 0) { allZero = false; break; }
        if (allZero) finish[i] = true;
    }

    vector<int> work = available;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (request[i][j] > work[j]) { ok = false; break; }
            if (ok) {
                for (int j = 0; j < m; j++) work[j] += allocation[i][j];
                finish[i] = true;
                changed = true;
            }
        }
    }

    cout << "\nDeadlock Detection Result:\n";
    bool deadlock = false;
    for (int i = 0; i < n; i++)
        if (!finish[i]) { cout << "P" << i << " is DEADLOCKED\n"; deadlock = true; }
    if (!deadlock) cout << "No deadlock detected. All processes can complete.\n";
    return 0;
}
