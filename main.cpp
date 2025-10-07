#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <iomanip>
using namespace std;

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int start_time;
    int finish_time;
    int waiting_time;
    int turnaround_time;
    int response_time;
    bool started;
};

vector<Process> readInput(string filename) {
    ifstream fin(filename);
    vector<Process> processes;
    Process p;
    while (fin >> p.pid >> p.arrival >> p.burst) {
        p.remaining = p.burst;
        p.started = false;
        p.start_time = -1;
        processes.push_back(p);
    }
    return processes;
}

void simulateFCFS(vector<Process>& processes) {
    int time = 0;
    int completed = 0;
    int n = processes.size();
    queue<int> ready;  // queue of indices of processes
    int busy_time = 0;

    cout << "Scheduling algorithm: FCFS\n";
    cout << "Total " << n << " tasks are read. press 'enter' to start...\n";
    cin.ignore();

    while (completed < n) {
        // add new arrivals
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == time) {
                ready.push(i);
            }
        }

        if (!ready.empty()) {
            int idx = ready.front();
            Process &p = processes[idx];

            // if first time running, record start
            if (!p.started) {
                p.started = true;
                p.start_time = time;
            }

            // run process for 1 ms
            cout << "<system time " << time << "> process " << p.pid << " is running\n";
            p.remaining--;
            busy_time++;

            // if finished
            if (p.remaining == 0) {
                p.finish_time = time + 1;
                p.turnaround_time = p.finish_time - p.arrival;
                p.waiting_time = p.turnaround_time - p.burst;
                p.response_time = p.start_time - p.arrival;

                cout << "<system time " << (time + 1) << "> process " << p.pid << " is finished........\n";

                ready.pop();
                completed++;
            }
        } else {
            cout << "<system time " << time << "> idle\n";
        }
        time++;
    }

    cout << "<system time " << time << "> All processes finish ....................\n\n";

    // Stats
    double avg_wait = 0, avg_turnaround = 0, avg_response = 0;
    for (auto &p : processes) {
        avg_wait += p.waiting_time;
        avg_turnaround += p.turnaround_time;
        avg_response += p.response_time;
    }
    avg_wait /= n;
    avg_turnaround /= n;
    avg_response /= n;
    double cpu_usage = (100.0 * busy_time) / time;

    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << "Average CPU usage : " << cpu_usage << " %\n";
    cout << "Average waiting time : " << avg_wait << "\n";
    cout << "Average response time : " << avg_response << "\n";
    cout << "Average turnaround time : " << avg_turnaround << "\n";
    cout << "============================================================\n";
}

void simulateRR(vector<Process>& processes, int quantum) {
    int time = 0;
    int completed = 0;
    int n = processes.size();
    queue<int> ready;
    int busy_time = 0;

    cout << "Scheduling algorithm: RR (time quantum = " << quantum << ")\n";
    cout << "Total " << n << " tasks are read. press 'enter' to start...\n";
    cin.ignore();

    while (completed < n) {
        // Add arrivals
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival == time) {
                ready.push(i);
            }
        }

        if (!ready.empty()) {
            int idx = ready.front();
            ready.pop();
            Process &p = processes[idx];

            if (!p.started) {
                p.started = true;
                p.start_time = time;
            }

            int run_time = min(quantum, p.remaining);

            for (int t = 0; t < run_time; t++) {
                cout << "<system time " << time << "> process " << p.pid << " is running\n";
                p.remaining--;
                busy_time++;
                time++;

                // Add arrivals during execution
                for (int i = 0; i < n; i++) {
                    if (processes[i].arrival == time) {
                        ready.push(i);
                    }
                }

                if (p.remaining == 0) break;
            }

            if (p.remaining == 0) {
                p.finish_time = time;
                p.turnaround_time = p.finish_time - p.arrival;
                p.waiting_time = p.turnaround_time - p.burst;
                p.response_time = p.start_time - p.arrival;
                cout << "<system time " << time << "> process " << p.pid << " is finished........\n";
                completed++;
            } else {
                ready.push(idx); // back to queue
            }
        } else {
            cout << "<system time " << time << "> idle\n";
            time++;
        }
    }

    cout << "<system time " << time << "> All processes finish ....................\n\n";

    // Stats
    double avg_wait = 0, avg_turnaround = 0, avg_response = 0;
    for (auto &p : processes) {
        avg_wait += p.waiting_time;
        avg_turnaround += p.turnaround_time;
        avg_response += p.response_time;
    }
    avg_wait /= n;
    avg_turnaround /= n;
    avg_response /= n;
    double cpu_usage = (100.0 * busy_time) / time;

    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << "Average CPU usage : " << cpu_usage << " %\n";
    cout << "Average waiting time : " << avg_wait << "\n";
    cout << "Average response time : " << avg_response << "\n";
    cout << "Average turnaround time : " << avg_turnaround << "\n";
    cout << "============================================================\n";
}

void simulateSJF(vector<Process>& processes) {
    int time = 0;
    int completed = 0;
    int n = processes.size();
    int busy_time = 0;

    cout << "Scheduling algorithm: SJF (preemptive)\n";
    cout << "Total " << n << " tasks are read. press 'enter' to start...\n";
    cin.ignore();

    while (completed < n) {
        int idx = -1;
        int min_remaining = 1e9;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival <= time && processes[i].remaining > 0) {
                if (processes[i].remaining < min_remaining) {
                    min_remaining = processes[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            Process &p = processes[idx];

            if (!p.started) {
                p.started = true;
                p.start_time = time;
            }

            cout << "<system time " << time << "> process " << p.pid << " is running\n";
            p.remaining--;
            busy_time++;
            time++;

            if (p.remaining == 0) {
                p.finish_time = time;
                p.turnaround_time = p.finish_time - p.arrival;
                p.waiting_time = p.turnaround_time - p.burst;
                p.response_time = p.start_time - p.arrival;
                cout << "<system time " << time << "> process " << p.pid << " is finished........\n";
                completed++;
            }
        } else {
            cout << "<system time " << time << "> idle\n";
            time++;
        }
    }

    cout << "<system time " << time << "> All processes finish ....................\n\n";

    // Stats
    double avg_wait = 0, avg_turnaround = 0, avg_response = 0;
    for (auto &p : processes) {
        avg_wait += p.waiting_time;
        avg_turnaround += p.turnaround_time;
        avg_response += p.response_time;
    }
    avg_wait /= n;
    avg_turnaround /= n;
    avg_response /= n;
    double cpu_usage = (100.0 * busy_time) / time;

    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << "Average CPU usage : " << cpu_usage << " %\n";
    cout << "Average waiting time : " << avg_wait << "\n";
    cout << "Average response time : " << avg_response << "\n";
    cout << "Average turnaround time : " << avg_turnaround << "\n";
    cout << "============================================================\n";
}


int main() {
    string filename, policy;
    cout << "Enter input filename: ";
    cin >> filename;
    cout << "Enter policy (FCFS/RR/SJF): ";
    cin >> policy;

    vector<Process> processes = readInput(filename);

    if (policy == "FCFS") {
        simulateFCFS(processes);
    } else if (policy == "RR") {
        int quantum;
        cout << "Enter time quantum: ";
        cin >> quantum;
        simulateRR(processes, quantum);
    } else if (policy == "SJF") {
        simulateSJF(processes);
    } else if (policy == " ") {
        cout << "Unknown policy.\n";
    }else{
        cout << "Unknown policy.\n";
    }

    return 0;
}
