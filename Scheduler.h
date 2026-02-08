#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "PCB.h"
#include <vector>
#include <queue>

class Scheduler {
public:
    virtual void addProcess(PCB* p) = 0;
    virtual PCB* getNextProcess() = 0;
    virtual bool isEmpty() = 0;
    virtual ~Scheduler() {}
};

#endif