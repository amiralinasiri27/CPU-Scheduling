#include "SJFScheduler.h"

using namespace std;

void SJFScheduler::addProcess(PCB* p) {
    p->state = ProcessState::READY;
    // priority_queue automatically sorts by shortest burst time
    readyQueue.push(p); 
}

PCB* SJFScheduler::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    PCB* p = readyQueue.top(); // Get the shortest job
    readyQueue.pop();
    return p;
}

bool SJFScheduler::isEmpty() {
    return readyQueue.empty();
}