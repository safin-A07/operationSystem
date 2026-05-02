
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    string id;
    int at, bt, ct, tat, wt;
    bool completed = false;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) cin >> p[i].id >> p[i].at >> p[i].bt;

    int completed = 0, curTime = 0;
    while (completed != n) {
        int idx = -1;
        int minBT = 1e9;

        // Find process that has arrived and has shortest burst time
        for (int i = 0; i < n; i++) {
            if (p[i].at <= curTime && !p[i].completed) {
                if (p[i].bt < minBT) {
                    minBT = p[i].bt;
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            p[idx].ct = curTime + p[idx].bt;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            p[idx].completed = true;
            curTime = p[idx].ct;
            completed++;
        } else {
            curTime++; // Idle time
        }
    }

    cout << "\nSJF (Non-Preemptive) Result:\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto i : p)
        cout << i.id << "\t" << i.at << "\t" << i.bt << "\t" << i.ct << "\t" << i.tat << "\t" << i.wt << endl;

    return 0;
}
