#ifndef FCFS_SCHEDULER_H
#define FCFS_SCHEDULER_H

#include "Scheduler.h"
#include <queue>
#include <vector>
using namespace std;

class FCFSScheduler : public Scheduler {
private:
    queue<PCB*> readyQueue;

public:
    void addProcess(PCB* p) override;
    PCB* getNextProcess() override;
    bool isEmpty() override;
};

#endif