#include <bits/stdc++.h>
using namespace std;

struct Process {
    string pid;
    int at, bt, pr;
    int rt;      // remaining time
    int ft = 0;  // finish time
    int tat = 0; // turnaround time
    int wt = 0;  // waiting time
};

void calcTimes(Process &p) {
    p.tat = p.ft - p.at;
    p.wt = p.tat - p.bt;
}

void printResult(const string &name, const vector<Process> &p) {
    cout << "\n" << name << ":\n";
    cout << "PID  AT  BT  PR  FT  TAT  WT\n";
    for (auto &x : p) {
        cout << x.pid << "   " << x.at << "   "
             << x.bt << "   " << x.pr << "   "
             << x.ft << "   " << x.tat << "   "
             << x.wt << "\n";
    }
}

/* ---------- FCFS ---------- */
vector<Process> fcfs(vector<Process> p) {
    sort(p.begin(), p.end(), [](auto &a, auto &b){ return a.at < b.at; });
    int time = 0;
    for (auto &proc : p) {
        if (time < proc.at) time = proc.at;
        time += proc.bt;
        proc.ft = time;
        calcTimes(proc);
    }
    return p;
}

/* ---------- SJF Non-Preemptive ---------- */
vector<Process> sjf_np(vector<Process> p) {
    int n = p.size(), done = 0, time = 0;
    vector<int> used(n, 0);
    while (done < n) {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++) {
            if (!used[i] && p[i].at <= time && p[i].bt < best) {
                best = p[i].bt;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        time += p[idx].bt;
        p[idx].ft = time;
        calcTimes(p[idx]);
        used[idx] = 1;
        done++;
    }
    return p;
}

/* ---------- SJF Preemptive ---------- */
vector<Process> sjf_p(vector<Process> p) {
    int n = p.size(), done = 0;
    int time = 0;
    for (auto &x : p) x.rt = x.bt;

    // start from first arrival
    int min_at = p[0].at;
    for (auto &x : p) min_at = min(min_at, x.at);
    time = min_at;

    vector<int> finished(n, 0);
    while (done < n) {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++) {
            if (!finished[i] && p[i].at <= time && p[i].rt > 0 && p[i].rt < best) {
                best = p[i].rt;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].rt--;
        time++;
        if (p[idx].rt == 0) {
            p[idx].ft = time;
            calcTimes(p[idx]);
            finished[idx] = 1;
            done++;
        }
    }
    return p;
}

/* ---------- Priority Non-Preemptive ---------- */
vector<Process> priority_np(vector<Process> p) {
    int n = p.size(), done = 0, time = 0;
    vector<int> used(n, 0);
    while (done < n) {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++) {
            if (!used[i] && p[i].at <= time && p[i].pr < best) {
                best = p[i].pr;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        time += p[idx].bt;
        p[idx].ft = time;
        calcTimes(p[idx]);
        used[idx] = 1;
        done++;
    }
    return p;
}

/* ---------- Priority Preemptive ---------- */
vector<Process> priority_p(vector<Process> p) {
    int n = p.size(), done = 0;
    int time = 0;
    for (auto &x : p) x.rt = x.bt;

    int min_at = p[0].at;
    for (auto &x : p) min_at = min(min_at, x.at);
    time = min_at;

    vector<int> finished(n, 0);
    while (done < n) {
        int idx = -1, best = 1e9;
        for (int i = 0; i < n; i++) {
            if (!finished[i] && p[i].at <= time && p[i].rt > 0 && p[i].pr < best) {
                best = p[i].pr;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].rt--;
        time++;
        if (p[idx].rt == 0) {
            p[idx].ft = time;
            calcTimes(p[idx]);
            finished[idx] = 1;
            done++;
        }
    }
    return p;
}

/* ---------- Round Robin ---------- */
vector<Process> round_robin(vector<Process> p, int tq) {
    int n = p.size();
    for (auto &x : p) x.rt = x.bt;

    // order processes by arrival time (store indices)
    vector<int> order(n);
    for (int i = 0; i < n; i++) order[i] = i;
    sort(order.begin(), order.end(), [&](int a, int b){
        return p[a].at < p[b].at;
    });

    queue<int> q;
    int time = 0, done = 0, next = 0;
    // start at first arrival
    time = p[order[0]].at;
    q.push(order[0]);
    next = 1;

    vector<int> inQ(n, 0);
    inQ[order[0]] = 1;

    while (done < n) {
        if (q.empty()) {
            // jump to next arrival if no one is ready
            if (next < n) {
                time = max(time, p[order[next]].at);
                q.push(order[next]);
                inQ[order[next]] = 1;
                next++;
            }
            continue;
        }

        int idx = q.front();
        q.pop();
        inQ[idx] = 0;

        int run = min(tq, p[idx].rt);
        time = max(time, p[idx].at); // in case CPU was idle before this
        p[idx].rt -= run;
        time += run;

        // add newly arrived processes during this time slice
        while (next < n && p[order[next]].at <= time) {
            if (!inQ[order[next]] && p[order[next]].rt > 0) {
                q.push(order[next]);
                inQ[order[next]] = 1;
            }
            next++;
        }

        if (p[idx].rt > 0) {
            q.push(idx);
            inQ[idx] = 1;
        } else {
            p[idx].ft = time;
            calcTimes(p[idx]);
            done++;
        }
    }

    return p;
}

int main() {
    vector<Process> base = {
        {"P1", 0, 5, 2},
        {"P2", 1, 3, 1},
        {"P3", 2, 8, 3},
        {"P4", 3, 6, 2}
    };

    printResult("FCFS",          fcfs(base));
    printResult("SJF Non-Pre",   sjf_np(base));
    printResult("SJF Preemptive",sjf_p(base));
    printResult("Priority Non-Pre", priority_np(base));
    printResult("Priority Preemptive", priority_p(base));
    printResult("Round Robin (TQ=2)", round_robin(base, 2));

    return 0;
}
