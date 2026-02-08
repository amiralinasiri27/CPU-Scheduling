#include "PriorityScheduler.h"

using namespace std;

void PriorityScheduler::addProcess(PCB* p) {
    p->state = ProcessState::READY;
    readyQueue.push(p);
}

PCB* PriorityScheduler::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    PCB* p = readyQueue.top();
    readyQueue.pop();
    return p;
}

bool PriorityScheduler::isEmpty() {
    return readyQueue.empty();
}