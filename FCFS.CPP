
#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;        // Process ID
    int at;         // Arrival Time
    int bt;         // Burst Time
    int ct;         // Completion Time
    int tat;        // Turnaround Time
    int wt;         // Waiting Time
};

// Sort by Arrival Time, then by Process ID
bool cmp(Process a, Process b) {
    if (a.at == b.at) return a.pid < b.pid;
    return a.at < b.at;
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time & Burst Time for Process " << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt;
    }

    // Sort according to Arrival Time
    sort(p.begin(), p.end(), cmp);

    int current_time = 0;
    for (int i = 0; i < n; i++) {
        // If CPU is idle, jump to next arrival time
        if (current_time < p[i].at) {
            current_time = p[i].at;
        }

        p[i].ct = current_time + p[i].bt;   // Completion Time
        current_time = p[i].ct;

        p[i].tat = p[i].ct - p[i].at;       // Turnaround Time
        p[i].wt = p[i].tat - p[i].bt;       // Waiting Time
    }

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << "\n";
    }

    // Average TAT and WT
    double avg_tat = 0, avg_wt = 0;
    for (int i = 0; i < n; i++) {
        avg_tat += p[i].tat;
        avg_wt += p[i].wt;
    }

    cout << "\nAverage Turnaround Time = " << (avg_tat / n);
    cout << "\nAverage Waiting Time    = " << (avg_wt / n) << endl;

    return 0;
}
