#include <iostream>
#include <vector>
using namespace std;

void firstFit(vector<int> block, vector<int> process) {
    vector<int> alloc(process.size(), -1);

    for (int i = 0; i < process.size(); i++) {
        for (int j = 0; j < block.size(); j++) {
            if (block[j] >= process[i]) {
                alloc[i] = j;
                block[j] -= process[i];
                break;
            }
        }
    }

    cout << "\nFirst Fit Allocation:\n";
    for (int i = 0; i < process.size(); i++) {
        cout << "Process " << i + 1 << " -> ";
        if (alloc[i] != -1)
            cout << "Block " << alloc[i] + 1 << "\n";
        else
            cout << "Not Allocated\n";
    }
}

void bestFit(vector<int> block, vector<int> process) {
    vector<int> alloc(process.size(), -1);

    for (int i = 0; i < process.size(); i++) {
        int bestIdx = -1;
        for (int j = 0; j < block.size(); j++) {
            if (block[j] >= process[i]) {
                if (bestIdx == -1 || block[j] < block[bestIdx])
                    bestIdx = j;
            }
        }
        if (bestIdx != -1) {
            alloc[i] = bestIdx;
            block[bestIdx] -= process[i];
        }
    }

    cout << "\nBest Fit Allocation:\n";
    for (int i = 0; i < process.size(); i++) {
        cout << "Process " << i + 1 << " -> ";
        if (alloc[i] != -1)
            cout << "Block " << alloc[i] + 1 << "\n";
        else
            cout << "Not Allocated\n";
    }
}

void worstFit(vector<int> block, vector<int> process) {
    vector<int> alloc(process.size(), -1);

    for (int i = 0; i < process.size(); i++) {
        int worstIdx = -1;
        for (int j = 0; j < block.size(); j++) {
            if (block[j] >= process[i]) {
                if (worstIdx == -1 || block[j] > block[worstIdx])
                    worstIdx = j;
            }
        }
        if (worstIdx != -1) {
            alloc[i] = worstIdx;
            block[worstIdx] -= process[i];
        }
    }

    cout << "\nWorst Fit Allocation:\n";
    for (int i = 0; i < process.size(); i++) {
        cout << "Process " << i + 1 << " -> ";
        if (alloc[i] != -1)
            cout << "Block " << alloc[i] + 1 << "\n";
        else
            cout << "Not Allocated\n";
    }
}

void nextFit(vector<int> block, vector<int> process) {
    vector<int> alloc(process.size(), -1);
    int j = 0; // starting index for next fit

    for (int i = 0; i < process.size(); i++) {
        int count = 0;
        while (count < block.size()) {
            if (block[j] >= process[i]) {
                alloc[i] = j;
                block[j] -= process[i];
                break;
            }
            j = (j + 1) % block.size();
            count++;
        }
    }

    cout << "\nNext Fit Allocation:\n";
    for (int i = 0; i < process.size(); i++) {
        cout << "Process " << i + 1 << " -> ";
        if (alloc[i] != -1)
            cout << "Block " << alloc[i] + 1 << "\n";
        else
            cout << "Not Allocated\n";
    }
}

int main() {
    int nb, np;
    cout << "Enter number of memory blocks: ";
    cin >> nb;
    cout << "Enter number of processes: ";
    cin >> np;

    vector<int> block(nb), process(np);
    cout << "Enter block sizes:\n";
    for (int i = 0; i < nb; i++) cin >> block[i];

    cout << "Enter process sizes:\n";
    for (int i = 0; i < np; i++) cin >> process[i];

    firstFit(block, process);
    bestFit(block, process);
    worstFit(block, process);
    nextFit(block, process);

    return 0;
}
