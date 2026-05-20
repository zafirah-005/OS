// FCFS and Round Robin Scheduling
// Processes: P0(AT=0,BT=5), P1(AT=1,BT=3), P2(AT=2,BT=8), P3(AT=3,BT=6)

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Process {
    int id, at, bt, priority;
    int ft, tat, wt, remaining;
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

void round_robin(vector<Process> procs, int quantum) {
    cout << "\n===== Round Robin (Quantum=" << quantum << ") =====\n";
    int n = procs.size();
    for (auto& p : procs) p.remaining = p.bt;
    vector<int> ft(n,0);
    sort(procs.begin(), procs.end(), [](const Process& a, const Process& b){
        return a.at < b.at;
    });
    queue<int> rq;
    int time = 0, idx = 0;
    if (!procs.empty()) { rq.push(0); idx = 1; }
    while (!rq.empty()) {
        int i = rq.front(); rq.pop();
        int run = min(quantum, procs[i].remaining);
        time += run;
        procs[i].remaining -= run;
        // enqueue newly arrived
        while (idx < n && procs[idx].at <= time) { rq.push(idx); idx++; }
        if (procs[i].remaining > 0) rq.push(i);
        else ft[i] = time;
        if (rq.empty() && idx < n) { rq.push(idx); idx++; time = procs[idx-1].at; }
    }
    cout << "PID\tAT\tBT\tFT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        int tat = ft[i] - procs[i].at;
        int wt  = tat   - procs[i].bt;
        cout << "P" << procs[i].id << "\t" << procs[i].at << "\t" << procs[i].bt
             << "\t" << ft[i] << "\t" << tat << "\t" << wt << "\n";
    }
}

int main() {
    vector<Process> procs = {
        {0, 0, 5, 1},
        {1, 1, 3, 2},
        {2, 2, 8, 1},
        {3, 3, 6, 3}
    };
    fcfs(procs);
    int quantum;
    cout << "\nEnter time quantum for Round Robin: ";
    cin >> quantum;
    round_robin(procs, quantum);
    return 0;
}
