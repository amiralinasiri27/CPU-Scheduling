#include "RRScheduler.h"

using namespace std;

void RRScheduler::addProcess(PCB* p) {
    p->state = ProcessState::READY;
    readyQueue.push(p);
}

PCB* RRScheduler::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    PCB* p = readyQueue.front();
    readyQueue.pop();
    return p;
}

bool RRScheduler::isEmpty() {
    return readyQueue.empty();
}
