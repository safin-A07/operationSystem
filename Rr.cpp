#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Process {
    string id;
    int at, bt, rt, ct, tat, wt;
};

int main() {
    int n, tq;
    cout << "Enter n and Time Quantum: ";
    cin >> n >> tq;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i].id >> p[i].at >> p[i].bt;
        p[i].rt = p[i].bt;
    }

    queue<int> q;
    int curTime = 0, completed = 0;
    vector<bool> inQueue(n, false);

    // Initial sort or finding first process
    curTime = p[0].at;
    q.push(0);
    inQueue[0] = true;

    while (completed < n) {
        int idx = q.front();
        q.pop();

        int execute = min(p[idx].rt, tq);
        p[idx].rt -= execute;
        curTime += execute;

        // Check for new arrivals while executing
        for (int i = 0; i < n; i++) {
            if (!inQueue[i] && p[i].at <= curTime) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (p[idx].rt > 0) {
            q.push(idx); // Put back in queue
        } else {
            completed++;
            p[idx].ct = curTime;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
        }

        if(q.empty() && completed < n) { // Handle CPU idle gap
             for(int i=0; i<n; i++) {
                 if(!inQueue[i]) { q.push(i); inQueue[i]=true; curTime=p[i].at; break; }
             }
        }
    }

    cout << "\nRound Robin Result:\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto i : p)
        cout << i.id << "\t" << i.at << "\t" << i.bt << "\t" << i.ct << "\t" << i.tat << "\t" << i.wt << endl;

    return 0;
}
