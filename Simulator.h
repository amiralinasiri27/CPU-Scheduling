#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "PCB.h"
#include "Event.h"
#include "Scheduler.h"
#include <vector>
#include <queue>
#include <map>

using namespace std;

class Simulator {
private:
    int systemClock;
    int contextSwitchTime;
    priority_queue<Event, vector<Event>, greater<Event>> eventQueue;
    Scheduler* scheduler;
    PCB* activeProcess;
    map<int, PCB*> allProcesses; 
    vector<PCB> finishedProcesses;
    vector<PCB> processesCopy;

public:
    Simulator(Scheduler* sched, int csTime = 2);
    void initialize(const vector<PCB>& processes);
    void run();
    void scheduleNext();
    void handleArrival(int processID);
    void handleCompletion(); 
    void handleQuantumExpiration();
    
    vector<PCB> getResults() { return finishedProcesses; }
};

#endif