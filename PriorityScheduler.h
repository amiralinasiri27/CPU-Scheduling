#ifndef PRIORITY_SCHEDULER_H
#define PRIORITY_SCHEDULER_H

#include "Scheduler.h"
#include <queue>
#include <vector>
using namespace std;

struct PriorityComparator {
    bool operator()(PCB* p1, PCB* p2) {
        if (p1->priority == p2->priority) {
            return p1->arrivalTime > p2->arrivalTime;
        }
        return p1->priority > p2->priority; // Lower number = Higher priority
    }
};

class PriorityScheduler : public Scheduler {
private:
    priority_queue<PCB*, vector<PCB*>, PriorityComparator> readyQueue;

public:
    void addProcess(PCB* p) override;
    PCB* getNextProcess() override;
    bool isEmpty() override;
};

#endif