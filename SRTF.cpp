#include <iostream>
#include <vector>
using namespace std;

struct Process {
    string id;
    int at, bt, rt, ct, tat, wt;
};

int main() {
    int n;
    cin >> n;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        cin >> p[i].id >> p[i].at >> p[i].bt;
        p[i].rt = p[i].bt;
    }

    int completed = 0, currentTime = 0, minRate = 1e9, shortest = 0;
    bool found = false;

    while (completed != n) {
        for (int i = 0; i < n; i++) {
            if (p[i].at <= currentTime && p[i].rt < minRate && p[i].rt > 0) {
                minRate = p[i].rt;
                shortest = i;
                found = true;
            }
        }

        if (!found) { currentTime++; continue; }

        p[shortest].rt--;
        minRate  = (p[shortest].rt == 0) ? 1e9 : p[shortest].rt;

        if (p[shortest].rt == 0) {
            completed++;
            found = false;
            p[shortest].ct = currentTime + 1;
            p[shortest].tat = p[shortest].ct - p[shortest].at;
            p[shortest].wt = p[shortest].tat - p[shortest].bt;
        }
        currentTime++;
    }

    cout << "\nSRTF Result:\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for (auto i : p)
        cout << i.id << "\t" << i.at << "\t" << i.bt << "\t" << i.ct << "\t" << i.tat << "\t" << i.wt << endl;

    return 0;
}
