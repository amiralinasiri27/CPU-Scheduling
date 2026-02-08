#include "Simulator.h"
#include "RRScheduler.h"
#include <iostream>

using namespace std;

Simulator::Simulator(Scheduler* sched, int csTime) 
    : scheduler(sched), contextSwitchTime(csTime), systemClock(0), activeProcess(nullptr) {}

void Simulator::initialize(const vector<PCB>& processes) {
    this->processesCopy = processes;
    for (auto& p : processesCopy) {
        allProcesses[p.processID] = &p; 
        eventQueue.push({p.arrivalTime, EventType::ARRIVAL, p.processID});
    }
}

void Simulator::run() {
    while (!eventQueue.empty()) {
        Event currentEvent = eventQueue.top();
        eventQueue.pop();
        systemClock = currentEvent.time;

        switch (currentEvent.type) {
            case EventType::ARRIVAL:
                handleArrival(currentEvent.processID);
                break;
            case EventType::CPU_COMPLETE:
                handleCompletion();
                break;
            case EventType::QUANTUM_EXPIRED:
                handleQuantumExpiration(); 
                break;
        }

        if (activeProcess == nullptr) {
            scheduleNext();
        }
    }
}

void Simulator::handleArrival(int processID) {
    scheduler->addProcess(allProcesses[processID]);
}

void Simulator::handleCompletion() {
    activeProcess->completionTime = systemClock;
    activeProcess->turnaroundTime = activeProcess->completionTime - activeProcess->arrivalTime;
    activeProcess->waitingTime = activeProcess->turnaroundTime - activeProcess->cpuBurstTime;
    activeProcess->state = ProcessState::TERMINATED;
    finishedProcesses.push_back(*activeProcess);
    activeProcess = nullptr; 
}

void Simulator::handleQuantumExpiration() {
    RRScheduler* rr = dynamic_cast<RRScheduler*>(scheduler);
    if (rr) {
        activeProcess->remainingTime -= rr->getQuantum();
        activeProcess->state = ProcessState::READY;
        scheduler->addProcess(activeProcess);
        activeProcess = nullptr;
    }
}

void Simulator::scheduleNext() {
    if (!scheduler->isEmpty()) {
        activeProcess = scheduler->getNextProcess();
        systemClock += contextSwitchTime; 

        if (activeProcess->startTime == -1) {
            activeProcess->startTime = systemClock;
            activeProcess->responseTime = systemClock - activeProcess->arrivalTime;
        }

        activeProcess->state = ProcessState::RUNNING;

        RRScheduler* rr = dynamic_cast<RRScheduler*>(scheduler);
        if (rr) {
            int q = rr->getQuantum();
            if (activeProcess->remainingTime > q) {
                eventQueue.push({systemClock + q, EventType::QUANTUM_EXPIRED, activeProcess->processID});
            } else {
                eventQueue.push({systemClock + activeProcess->remainingTime, EventType::CPU_COMPLETE, activeProcess->processID});
            }
        } else {
            eventQueue.push({systemClock + activeProcess->remainingTime, EventType::CPU_COMPLETE, activeProcess->processID});
        }
    }
}