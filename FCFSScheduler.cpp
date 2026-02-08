#include "FCFSScheduler.h"

using namespace std;

void FCFSScheduler::addProcess(PCB* p) {
    p->state = ProcessState::READY;
    readyQueue.push(p);
}

PCB* FCFSScheduler::getNextProcess() {
    if (readyQueue.empty()) return nullptr;
    PCB* p = readyQueue.front();
    readyQueue.pop();
    return p;
}

bool FCFSScheduler::isEmpty() {
    return readyQueue.empty();
}