#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n, capacity;
    cout << "Enter number of pages: ";
    cin >> n;

    vector<int> pages(n);
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter frame capacity: ";
    cin >> capacity;

    vector<int> memory;  // stores current pages in memory
    queue<int> q;        // keeps track of FIFO order
    int pageFaults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        bool found = false;

        // check if page is already in memory
        for (int j = 0; j < memory.size(); j++) {
            if (memory[j] == page) {
                found = true;
                break;
            }
        }

        // if not found → page fault occurs
        if (!found) {
            if (memory.size() < capacity) {
                memory.push_back(page);
                q.push(page);
            } else {
                int oldest = q.front();
                q.pop();
                // replace oldest page
                for (int j = 0; j < memory.size(); j++) {
                    if (memory[j] == oldest) {
                        memory[j] = page;
                        break;
                    }
                }
                q.push(page);
            }
            pageFaults++;
        }

        // print current memory
        cout << "After page " << page << ": ";
        for (int j = 0; j < memory.size(); j++)
            cout << memory[j] << " ";
        cout << endl;
    }

    cout << "\nTotal Page Faults = " << pageFaults << endl;

    return 0;
}
