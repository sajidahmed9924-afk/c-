#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, frames;
    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    vector<int> memory;       // frames
    vector<int> lastUsed;     // parallel vector storing last used index
    int pageFaults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        bool found = false;

        // Check if page is already in memory
        for (int j = 0; j < memory.size(); j++) {
            if (memory[j] == page) {
                found = true;
                lastUsed[j] = i;  // update last used
                break;
            }
        }

        // If not found → page fault occurs
        if (!found) {
            pageFaults++;
            if (memory.size() < frames) {
                memory.push_back(page);
                lastUsed.push_back(i);
            } else {
                // Find LRU page (minimum lastUsed)
                int lruIndex = 0;
                for (int j = 1; j < frames; j++) {
                    if (lastUsed[j] < lastUsed[lruIndex])
                        lruIndex = j;
                }
                memory[lruIndex] = page;
                lastUsed[lruIndex] = i;
            }
        }

        // Print current memory
        cout << "Step " << i + 1 << " -> ";
        for (int j = 0; j < memory.size(); j++)
            cout << memory[j] << " ";

        if (found)
            cout << "(Hit)";
        else
            cout << "(Miss)";
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << pageFaults << endl;
    cout << "Total Page Hits = " << n - pageFaults << endl;

    return 0;
}
