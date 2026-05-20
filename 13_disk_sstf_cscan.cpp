// Disk Scheduling: SSTF and C-SCAN
// Compile: g++ 13_disk_sstf_cscan.cpp -o disk_sstf_cscan

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
using namespace std;

void sstf_disk(vector<int> requests, int head) {
    cout << "\n===== SSTF Disk Scheduling =====\n";
    int total = 0, curr = head;
    vector<bool> visited(requests.size(), false);
    cout << "Seek order: " << curr;
    for (int i = 0; i < (int)requests.size(); i++) {
        int minDist = INT_MAX, idx = -1;
        for (int j = 0; j < (int)requests.size(); j++)
            if (!visited[j] && abs(requests[j] - curr) < minDist) {
                minDist = abs(requests[j] - curr); idx = j;
            }
        visited[idx] = true;
        total += minDist;
        curr = requests[idx];
        cout << " -> " << curr;
    }
    cout << "\nTotal seek operations: " << total << "\n";
    cout << "Average seek time: " << (double)total / requests.size() << "\n";
}

void cscan_disk(vector<int> requests, int head, int disk_size) {
    cout << "\n===== C-SCAN Disk Scheduling =====\n";
    vector<int> sorted = requests;
    sorted.push_back(0);
    sorted.push_back(disk_size - 1);
    sort(sorted.begin(), sorted.end());

    int total = 0, curr = head;
    cout << "Seek order: " << curr;

    // go right first
    for (int r : sorted) {
        if (r >= head) { total += abs(r - curr); curr = r; cout << " -> " << curr; }
    }
    // jump to 0 and continue
    total += curr + (disk_size - 1); // jump to end then to 0
    curr = 0;
    cout << " -> 0";
    for (int r : sorted) {
        if (r < head) { total += abs(r - curr); curr = r; cout << " -> " << curr; }
    }
    cout << "\nTotal seek operations: " << total << "\n";
    cout << "Average seek time: " << (double)total / requests.size() << "\n";
}

int main() {
    int head, n, disk_size = 200;
    cout << "Enter initial head position: "; cin >> head;
    cout << "Enter number of requests: "; cin >> n;
    vector<int> requests(n);
    cout << "Enter requests:\n";
    for (int& r : requests) cin >> r;

    sstf_disk(requests, head);
    cscan_disk(requests, head, disk_size);
    return 0;
}
