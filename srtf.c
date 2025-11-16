#include <iostream>
#include <vector>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int waiting;
    int turnaround;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter arrival time and burst time for process " << p[i].pid << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].remaining = p[i].burst;
        p[i].completion = 0;
        p[i].waiting = 0;
        p[i].turnaround = 0;
    }

    int completed = 0;
    int currentTime = 0;

    while (completed < n) {
        // find process with minimum remaining time among arrived ones
        int idx = -1;
        int minRem = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= currentTime && p[i].remaining > 0) {
                if (p[i].remaining < minRem) {
                    minRem = p[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process is ready — idle time
            currentTime++;
            continue;
        }

        // run the selected process for 1 unit
        p[idx].remaining--;
        currentTime++;

        // if it finishes now
        if (p[idx].remaining == 0) {
            p[idx].completion = currentTime;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
    }

    double totalWT = 0, totalTAT = 0;
    cout << "\nPID  Arrival  Burst  Completion  Turnaround  Waiting\n";
    for (auto &pr : p) {
        cout << pr.pid << "     "
             << pr.arrival << "        "
             << pr.burst << "        "
             << pr.completion << "           "
             << pr.turnaround << "           "
             << pr.waiting << "\n";
        totalWT += pr.waiting;
        totalTAT += pr.turnaround;
    }

    cout << "Average waiting time = " << (totalWT / n) << "\n";
    cout << "Average turnaround time = " << (totalTAT / n) << "\n";

    return 0;
}

