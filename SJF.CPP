#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;
    int at;
    int bt;
    int ct;
    int tat;
    int wt;
    bool done;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time & Burst Time for Process " << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt;
        p[i].done = false;
    }

    int completed = 0, current_time = 0;
    while (completed < n) {
        int idx = -1;
        int mn = INT_MAX;

        // খুঁজবো: কোন process ready হয়েছে এবং burst time সবচেয়ে ছোট
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].at <= current_time) {
                if (p[i].bt < mn) {
                    mn = p[i].bt;
                    idx = i;
                }
                else if (p[i].bt == mn) {
                    if (p[i].at < p[idx].at) idx = i;
                }
            }
        }

        if (idx == -1) {
            current_time++; // যদি কোন process ready না থাকে → CPU idle
        } else {
            p[idx].ct = current_time + p[idx].bt;
            current_time = p[idx].ct;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].done = true;
            completed++;
        }
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    double avg_tat = 0, avg_wt = 0;
    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << "\n";
        avg_tat += p[i].tat;
        avg_wt += p[i].wt;
    }

    cout << "\nAverage Turnaround Time = " << (avg_tat / n);
    cout << "\nAverage Waiting Time    = " << (avg_wt / n) << endl;

    return 0;
}
