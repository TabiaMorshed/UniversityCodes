#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Process
{
    int id;
    int arrivalTime;
    int cpuTime;
    int priority;
    int waitingTime;
    int turnaroundTime;
};

bool sortByArrival(const Process &a, const Process &b)
{
    return a.arrivalTime < b.arrivalTime;
}

bool sortByPriority(const Process &a, const Process &b)
{
    return a.priority < b.priority;
}

void calculateTimes(vector<Process> &processes)
{
    processes[0].waitingTime = 0;
    processes[0].turnaroundTime = processes[0].cpuTime;

    for (int i = 1; i < processes.size(); ++i)
    {
        processes[i].waitingTime = processes[i - 1].turnaroundTime;
        processes[i].turnaroundTime = processes[i].waitingTime + processes[i].cpuTime;
    }
}

int main()
{
    int numProcesses;
    cout << "Enter the number of processes: ";
    cin >> numProcesses;

    vector<Process> processes(numProcesses);

    cout << "Enter the CPU times:\n";
    for (int i = 0; i < numProcesses; ++i)
    {
        cin >> processes[i].cpuTime;
    }

    cout << "Enter the arrival times:\n";
    for (int i = 0; i < numProcesses; ++i)
    {
        cin >> processes[i].arrivalTime;
    }

    cout << "Enter the priorities:\n";
    for (int i = 0; i < numProcesses; ++i)
    {
        cin >> processes[i].priority;
        processes[i].id = i + 1;
    }

    sort(processes.begin(), processes.end(), sortByArrival);

    vector<Process> readyQueue;
    int currentTime = 0;

    while (!processes.empty() || !readyQueue.empty())
    {
        while (!processes.empty() && processes[0].arrivalTime <= currentTime)
        {
            readyQueue.push_back(processes[0]);
            processes.erase(processes.begin());
        }

        if (!readyQueue.empty())
        {
            sort(readyQueue.begin(), readyQueue.end(), sortByPriority);
            Process currentProcess = readyQueue[0];
            readyQueue.erase(readyQueue.begin());

            currentProcess.waitingTime = currentTime - currentProcess.arrivalTime;
            currentProcess.turnaroundTime = currentProcess.waitingTime + currentProcess.cpuTime;

            currentTime += currentProcess.cpuTime;

            cout << "Process " << currentProcess.id << " : ";
            cout << "Waiting Time : " << currentProcess.waitingTime << " ";
            cout << "Turnaround Time : " << currentProcess.turnaroundTime << "\n";

            processes.push_back(currentProcess);
        }
        else
        {
            currentTime = processes[0].arrivalTime;
        }
    }

    calculateTimes(processes);

    double avgWaitingTime = 0;
    double avgTurnaroundTime = 0;

    for (const auto &process : processes)
    {
        avgWaitingTime += process.waitingTime;
        avgTurnaroundTime += process.turnaroundTime;
    }

    avgWaitingTime /= numProcesses;
    avgTurnaroundTime /= numProcesses;

    cout << "Average Waiting time : " << avgWaitingTime << "\n";
    cout << "Average Turnaround time : " << avgTurnaroundTime << "\n";

    return 0;
}
