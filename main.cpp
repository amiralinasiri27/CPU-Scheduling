#include <iostream>
#include <vector>
#include <string>
#include "ProcessGenerator.h"
#include "Simulator.h"
#include "FCFSScheduler.h"
#include "SJFScheduler.h"
#include "PriorityScheduler.h"
#include "RRScheduler.h"
#include "Statistics.h"

using namespace std;

void runSimulation(vector<PCB> processes, Scheduler* scheduler, string algoName) {
    // We pass a copy of processes because each simulation modifies the PCBs
    Simulator sim(scheduler, 2); // 2ms Context Switch cost
    sim.initialize(processes);
    sim.run();
    
    vector<PCB> results = sim.getResults();
    Statistics::report(results, algoName);
}

int main() {
    int choice;
    vector<PCB> workload;

    cout << "--- CPU Scheduler Simulator Project ---" << endl;
    cout << "1. Generate Synthetic Workload (Statistical Distributions)" << endl;
    cout << "2. Load from Trace Files (.txt)" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        // According to doc: Arrival (Poisson/Exp), CPU Burst (Normal or Exp)
        cout << "Generating 100 processes using Normal distribution for CPU Burst..." << endl;
        workload = ProcessGenerator::generateSynthetic(100, 0.05, BurstDist::NORMAL, 50.0, 20.0);
    } else {
        string filename;
        cout << "Enter trace filename (e.g., data/mixed.txt): ";
        cin >> filename;
        workload = ProcessGenerator::loadFromTrace(filename);
    }

    if (workload.empty()) {
        cout << "No processes loaded. Exiting." << endl;
        return 1;
    }

    // Run simulations for different algorithms
    
    // 1. FCFS
    FCFSScheduler* fcfs = new FCFSScheduler();
    runSimulation(workload, fcfs, "FCFS");
    delete fcfs;

    // 2. SJF (Non-preemptive)
    SJFScheduler* sjf = new SJFScheduler();
    runSimulation(workload, sjf, "SJF");
    delete sjf;

    // 3. Priority (Non-preemptive)
    PriorityScheduler* prio = new PriorityScheduler();
    runSimulation(workload, prio, "Priority");
    delete prio;

    // 4. Round Robin (Quantum = 20ms)
    RRScheduler* rr = new RRScheduler(20);
    runSimulation(workload, rr, "Round Robin (q=20)");
    delete rr;

    return 0;
}