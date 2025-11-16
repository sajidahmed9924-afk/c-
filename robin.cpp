#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid;        // process ID
    int arrival;    // arrival time
    int burst;      // burst time
    int remaining;  // remaining burst time
    int completion; // completion time
    int turnaround; // turnaround time
    int waiting;    // waiting time
};

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> quantum;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter arrival and burst time for process " << i + 1 << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].pid = i + 1;
        p[i].remaining = p[i].burst;
    }

    queue<int> q;
    int time = 0, completed = 0;
    vector<bool> inQueue(n, false);

    // প্রথমে arrival time অনুযায়ী sort করা
    sort(p.begin(), p.end(), [](Process a, Process b) {
        return a.arrival < b.arrival;
    });

    q.push(0);
    inQueue[0] = true;
    time = p[0].arrival;

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        // যদি remaining burst time <= quantum হয়, তাহলে সম্পূর্ণ execute করো
        if (p[i].remaining <= quantum) {
            time += p[i].remaining;
            p[i].remaining = 0;
            p[i].completion = time;
            completed++;
        } else {
            time += quantum;
            p[i].remaining -= quantum;
        }

        // নতুন যেসব process ready হলো, সেগুলো queue তে দাও
        for (int j = 0; j < n; j++) {
            if (!inQueue[j] && p[j].arrival <= time && p[j].remaining > 0) {
                q.push(j);
                inQueue[j] = true;
            }
        }

        // যদি এই process এখনও শেষ না হয়, তাহলে আবার queue তে পাঠাও
        if (p[i].remaining > 0) q.push(i);

        // যদি queue ফাঁকা হয় কিন্তু কিছু process এখনো আসেনি
        if (q.empty()) {
            for (int j = 0; j < n; j++) {
                if (p[j].remaining > 0) {
                    q.push(j);
                    inQueue[j] = true;
                    time = max(time, p[j].arrival);
                    break;
                }
            }
        }
    }

    double totalWT = 0, totalTAT = 0;
    cout << "\nPID\tArrival\tBurst\tCompletion\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
        cout << p[i].pid << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].completion << "\t\t" << p[i].turnaround << "\t" << p[i].waiting << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time = " << totalWT / n << endl;
    cout << "Average Turnaround Time = " << totalTAT / n << endl;

    return 0;
}

