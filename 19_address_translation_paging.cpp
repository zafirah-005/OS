// Address Translation using Paging
// User enters page size, page table, and virtual address
// Program computes and displays the physical address
// Compile: g++ 19_address_translation_paging.cpp -o addr_paging

#include <iostream>
#include <vector>
using namespace std;

int main() {
    int pageSize, numPages;

    cout << "=== Address Translation using Paging ===\n\n";
    cout << "Enter page size (in words): ";
    cin >> pageSize;
    cout << "Enter number of pages: ";
    cin >> numPages;

    vector<int> pageTable(numPages);
    cout << "Enter frame numbers for each page:\n";
    for (int i = 0; i < numPages; i++) {
        cout << "  Page " << i << " -> Frame: ";
        cin >> pageTable[i];
    }

    cout << "\nPage Table:\n";
    for (int i = 0; i < numPages; i++)
        cout << "  Page " << i << " -> Frame " << pageTable[i]
             << " (Physical base = " << pageTable[i] * pageSize << ")\n";

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        int va;
        cout << "\nEnter Virtual Address: ";
        cin >> va;

        int pageNum  = va / pageSize;
        int offset   = va % pageSize;

        cout << "  Virtual Address  : " << va << "\n";
        cout << "  Page Number      : " << pageNum << "\n";
        cout << "  Offset           : " << offset << "\n";

        if (pageNum >= numPages || pageNum < 0) {
            cout << "  [PAGE FAULT] Page " << pageNum << " is not in page table!\n";
        } else {
            int frame    = pageTable[pageNum];
            int physAddr = frame * pageSize + offset;
            cout << "  Frame Number     : " << frame << "\n";
            cout << "  Physical Address : " << physAddr << "\n";
            cout << "  Formula: " << frame << " x " << pageSize << " + " << offset << " = " << physAddr << "\n";
        }

        cout << "\nTranslate another address? (y/n): ";
        cin >> again;
    }

    return 0;
}
