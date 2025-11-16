#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes: ";

    cin >> n;
    cout << "Enter number of resources: ";
    cin >> m;

    int alloc[n][m], maxNeed[n][m], avail[m];

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> maxNeed[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> avail[j];

    // Need Matrix
    int need[n][m];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = maxNeed[i][j] - alloc[i][j];

    vector<int> safeSeq;
    vector<bool> finish(n, false);
    int count = 0;

    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++){
                    if (need[i][j] > avail[j])
                        break;}

                if (j == m) {  // all resources can be allocated
                    for (int k = 0; k < m; k++)
                        avail[k] += alloc[i][k];
                    safeSeq.push_back(i);
                    finish[i] = true;
                    found = true;
                    count++;
                }
            }
        }

        if (!found) {
            cout << "\nSystem is in UNSAFE state!";
            return 0;
        }
    }

    cout << "\nSystem is in SAFE state.\nSafe Sequence: ";
    for (int i = 0; i < n; i++)
        cout << "P" << safeSeq[i];
    cout << endl;

    return 0;
}


