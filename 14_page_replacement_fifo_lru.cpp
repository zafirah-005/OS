// Page Replacement: FIFO and LRU
// Compile: g++ 14_page_replacement_fifo_lru.cpp -o pr_fifo_lru

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
using namespace std;

void fifo(vector<int>& pages, int frames) {
    cout << "\n===== FIFO Page Replacement =====\n";
    queue<int> q;
    vector<int> frame;
    int faults = 0;
    for (int page : pages) {
        bool hit = find(frame.begin(), frame.end(), page) != frame.end();
        if (!hit) {
            faults++;
            if ((int)frame.size() < frames) { frame.push_back(page); q.push(page); }
            else {
                int old = q.front(); q.pop();
                frame.erase(find(frame.begin(), frame.end(), old));
                frame.push_back(page);
                q.push(page);
            }
            cout << "Page " << page << " -> FAULT  | Frames: ";
        } else {
            cout << "Page " << page << " -> HIT    | Frames: ";
        }
        for (int f : frame) cout << f << " ";
        cout << "\n";
    }
    cout << "Total Page Faults (FIFO): " << faults << "\n";
}

void lru(vector<int>& pages, int frames) {
    cout << "\n===== LRU Page Replacement =====\n";
    vector<int> frame;
    int faults = 0;
    for (int page : pages) {
        auto it = find(frame.begin(), frame.end(), page);
        if (it == frame.end()) {
            faults++;
            if ((int)frame.size() < frames) frame.push_back(page);
            else { frame.erase(frame.begin()); frame.push_back(page); }
            cout << "Page " << page << " -> FAULT  | Frames: ";
        } else {
            frame.erase(it);
            frame.push_back(page);
            cout << "Page " << page << " -> HIT    | Frames: ";
        }
        for (int f : frame) cout << f << " ";
        cout << "\n";
    }
    cout << "Total Page Faults (LRU): " << faults << "\n";
}

int main() {
    int n, frames;
    cout << "Enter number of pages: "; cin >> n;
    vector<int> pages(n);
    cout << "Enter page reference string:\n";
    for (int& p : pages) cin >> p;
    cout << "Enter number of frames: "; cin >> frames;
    fifo(pages, frames);
    lru(pages, frames);
    return 0;
}
