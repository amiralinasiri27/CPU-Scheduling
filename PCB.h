#ifndef PCB_H
#define PCB_H

#include <string>

enum class ProcessState { READY, RUNNING, WAITING, TERMINATED };

struct PCB {
    int processID;
    int arrivalTime;
    int cpuBurstTime;
    int remainingTime; // for preemptive algorithms
    int ioBurstTime;
    int priority;
    ProcessState state;

    // State Variables
    int startTime = -1;
    int completionTime = 0;
    int waitingTime = 0;
    int turnaroundTime = 0;
    int responseTime = -1;

    // constructor
    PCB(int id, int arrival, int cpu, int io, int prio)
        : processID(id), arrivalTime(arrival), cpuBurstTime(cpu), 
          remainingTime(cpu), ioBurstTime(io), priority(prio), 
          state(ProcessState::READY) {}
};

#endif