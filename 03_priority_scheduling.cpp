// Priority Scheduling – Non-Preemptive and Preemptive
// Processes: P0(AT=0,BT=5,Pr=1), P1(AT=1,BT=3,Pr=2), P2(AT=2,BT=8,Pr=1), P3(AT=3,BT=6,Pr=3)
// Lower priority number = higher priority

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

struct Process {
    int id, at, bt, priority;
    int ft, tat, wt, remaining;
    bool done;
};

void priority_nonpreemptive(vector<Process> procs) {
    cout << "\n===== Priority Non-Preemptive =====\n";
    int n = procs.size();
    for (auto& p : procs) p.done = false;
    int time = 0, complete = 0;
    while (complete < n) {
        int best = -1, bestPri = INT_MAX;
        for (int i = 0; i < n; i++)
            if (!procs[i].done && procs[i].at <= time && procs[i].priority < bestPri) {
                bestPri = procs[i].priority; best = i;
            }
        if (best == -1) { time++; continue; }
        time += procs[best].bt;
        procs[best].ft  = time;
        procs[best].tat = procs[best].ft - procs[best].at;
        procs[best].wt  = procs[best].tat - procs[best].bt;
        procs[best].done = true;
        complete++;
    }
    cout << "PID\tAT\tBT\tPri\tFT\tTAT\tWT\n";
    for (auto& p : procs)
        cout << "P" << p.id << "\t" << p.at << "\t" << p.bt << "\t" << p.priority
             << "\t" << p.ft << "\t" << p.tat << "\t" << p.wt << "\n";
}

void priority_preemptive(vector<Process> procs) {
    cout << "\n===== Priority Preemptive =====\n";
    int n = procs.size();
    for (auto& p : procs) { p.remaining = p.bt; p.done = false; p.ft = 0; }
    int time = 0, complete = 0;
    vector<int> ft(n,0), tat(n,0), wt(n,0);
    while (complete < n) {
        int best = -1, bestPri = INT_MAX;
        for (int i = 0; i < n; i++)
            if (!procs[i].done && procs[i].at <= time && procs[i].priority < bestPri) {
                bestPri = procs[i].priority; best = i;
            }
        if (best == -1) { time++; continue; }
        procs[best].remaining--;
        time++;
        if (procs[best].remaining == 0) {
            procs[best].done = true;
            complete++;
            ft[best]  = time;
            tat[best] = ft[best] - procs[best].at;
            wt[best]  = tat[best] - procs[best].bt;
        }
    }
    cout << "PID\tAT\tBT\tPri\tFT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << "P" << procs[i].id << "\t" << procs[i].at << "\t" << procs[i].bt
             << "\t" << procs[i].priority << "\t" << ft[i] << "\t" << tat[i] << "\t" << wt[i] << "\n";
}

int main() {
    vector<Process> procs = {
        {0, 0, 5, 1},
        {1, 1, 3, 2},
        {2, 2, 8, 1},
        {3, 3, 6, 3}
    };
    priority_nonpreemptive(procs);
    priority_preemptive(procs);
    return 0;
}
