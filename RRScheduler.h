#ifndef RR_SCHEDULER_H
#define RR_SCHEDULER_H

#include "Scheduler.h"
#include <queue>
#include <vector>
using namespace std;

class RRScheduler : public Scheduler {
private:
    queue<PCB*> readyQueue;
    int timeQuantum;

public:
    RRScheduler(int quantum) : timeQuantum(quantum) {}
    void addProcess(PCB* p) override;
    PCB* getNextProcess() override;
    bool isEmpty() override;
    int getQuantum() const { return timeQuantum; }
};

#endif