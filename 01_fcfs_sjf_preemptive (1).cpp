// FCFS and SJF (Preemptive / SRTF) Scheduling
// Processes: P0(AT=0,BT=5), P1(AT=1,BT=3), P2(AT=2,BT=8), P3(AT=3,BT=6)

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

struct Process {
    int id, at, bt, priority, st;
    int ft, tat, wt;
    int remaining;
};

void fcfs(vector<Process> procs) {
    cout << "\n===== FCFS =====\n";
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){
        return a.at < b.at;
    });
    int time = 0;
    for (auto& p : procs) {
        if (time < p.at) time = p.at;
        p.ft  = time + p.bt;
        p.tat = p.ft - p.at;
        p.wt  = p.tat - p.bt;
        time  = p.ft;
    }
    cout << "PID\tAT\tBT\tFT\tTAT\tWT\n";
    for (auto& p : procs)
        cout << "P" << p.id << "\t" << p.at << "\t" << p.bt << "\t"
             << p.ft << "\t" << p.tat << "\t" << p.wt << "\n";
}

void sjf_preemptive(vector<Process> procs) {
    cout << "\n===== SJF Preemptive (SRTF) =====\n";
    int n = procs.size();
    for (auto& p : procs) p.remaining = p.bt;
    vector<int> ft(n,0), tat(n,0), wt(n,0);
    int complete = 0, time = 0, minRem = INT_MAX, shortest = -1;
    bool found = false;
    while (complete != n) {
        for (int i = 0; i < n; i++)
            if (procs[i].at <= time && procs[i].remaining < minRem && procs[i].remaining > 0) {
                minRem = procs[i].remaining;
                shortest = i;
                found = true;
            }
        if (!found) { time++; continue; }
        procs[shortest].remaining--;
        minRem = procs[shortest].remaining;
        if (minRem == 0) minRem = INT_MAX;
        if (procs[shortest].remaining == 0) {
            complete++;
            found = false;
            ft[shortest]  = time + 1;
            tat[shortest] = ft[shortest] - procs[shortest].at;
            wt[shortest]  = tat[shortest] - procs[shortest].bt;
        }
        time++;
    }
    cout << "PID\tAT\tBT\tFT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << "P" << procs[i].id << "\t" << procs[i].at << "\t" << procs[i].bt
             << "\t" << ft[i] << "\t" << tat[i] << "\t" << wt[i] << "\n";
}

int main() {
    vector<Process> procs = {
        {0, 0, 5, 1, 0},
        {1, 1, 3, 2, 11},
        {2, 2, 8, 1, 14},
        {3, 3, 6, 3, 5}
    };
    fcfs(procs);
    sjf_preemptive(procs);
    return 0;
}
