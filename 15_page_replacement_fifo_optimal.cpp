// Page Replacement: FIFO and Optimal
// Compile: g++ 15_page_replacement_fifo_optimal.cpp -o pr_fifo_opt

#include <iostream>
#include <vector>
#include <queue>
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
                frame.push_back(page); q.push(page);
            }
            cout << "Page " << page << " -> FAULT  | Frames: ";
        } else {
            cout << "Page " << page << " -> HIT    | Frames: ";
        }
        for (int f : frame) cout << f << " "; cout << "\n";
    }
    cout << "Total Page Faults (FIFO): " << faults << "\n";
}

void optimal(vector<int>& pages, int frames) {
    cout << "\n===== Optimal Page Replacement =====\n";
    vector<int> frame;
    int faults = 0;
    for (int i = 0; i < (int)pages.size(); i++) {
        int page = pages[i];
        if (find(frame.begin(), frame.end(), page) != frame.end()) {
            cout << "Page " << page << " -> HIT    | Frames: ";
        } else {
            faults++;
            if ((int)frame.size() < frames) frame.push_back(page);
            else {
                // find which frame is used farthest in future
                int replaceIdx = -1, farthest = -1;
                for (int k = 0; k < (int)frame.size(); k++) {
                    int j;
                    for (j = i+1; j < (int)pages.size(); j++)
                        if (pages[j] == frame[k]) break;
                    if (j > farthest) { farthest = j; replaceIdx = k; }
                }
                frame[replaceIdx] = page;
            }
            cout << "Page " << page << " -> FAULT  | Frames: ";
        }
        for (int f : frame) cout << f << " "; cout << "\n";
    }
    cout << "Total Page Faults (Optimal): " << faults << "\n";
}

int main() {
    int n, frames;
    cout << "Enter number of pages: "; cin >> n;
    vector<int> pages(n);
    cout << "Enter page reference string:\n";
    for (int& p : pages) cin >> p;
    cout << "Enter number of frames: "; cin >> frames;
    fifo(pages, frames);
    optimal(pages, frames);
    return 0;
}
