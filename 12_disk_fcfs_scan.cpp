// Disk Scheduling: FCFS and SCAN
// Compile: g++ 12_disk_fcfs_scan.cpp -o disk_fcfs_scan

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

void fcfs_disk(vector<int> requests, int head) {
    cout << "\n===== FCFS Disk Scheduling =====\n";
    int total = 0, curr = head;
    cout << "Seek order: " << curr;
    for (int r : requests) {
        total += abs(r - curr);
        curr = r;
        cout << " -> " << curr;
    }
    cout << "\nTotal seek operations: " << total << "\n";
    cout << "Average seek time: " << (double)total / requests.size() << "\n";
}

void scan_disk(vector<int> requests, int head, int disk_size) {
    cout << "\n===== SCAN Disk Scheduling =====\n";
    vector<int> left, right;
    for (int r : requests) {
        if (r < head) left.push_back(r);
        else right.push_back(r);
    }
    sort(left.rbegin(), left.rend());
    sort(right.begin(), right.end());

    int total = 0, curr = head;
    cout << "Seek order: " << curr;
    for (int r : right) {
        total += abs(r - curr);
        curr = r;
        cout << " -> " << curr;
    }
    for (int r : left) {
        total += abs(r - curr);
        curr = r;
        cout << " -> " << curr;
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

    fcfs_disk(requests, head);
    scan_disk(requests, head, disk_size);
    return 0;
}
