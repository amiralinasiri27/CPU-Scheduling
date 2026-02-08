#ifndef SJF_SCHEDULER_H
#define SJF_SCHEDULER_H

#include "Scheduler.h"
#include <queue>
#include <vector>
using namespace std;

// Comparator to sort processes by their CPU Burst Time (Shortest First)
struct SJFComparator {
    bool operator()(PCB* p1, PCB* p2) {
        // If burst times are equal, tie-break with Arrival Time (FCFS)
        if (p1->cpuBurstTime == p2->cpuBurstTime) {
            return p1->arrivalTime > p2->arrivalTime;
        }
        return p1->cpuBurstTime > p2->cpuBurstTime;
    }
};

class SJFScheduler : public Scheduler {
private:
    priority_queue<PCB*, vector<PCB*>, SJFComparator> readyQueue;

public:
    void addProcess(PCB* p) override;
    PCB* getNextProcess() override;
    bool isEmpty() override;
};

#endif