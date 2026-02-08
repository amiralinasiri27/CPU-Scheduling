#include "ProcessGenerator.h"
#include <random>
#include <fstream>
#include <iostream>
#include <algorithm>

using namespace std;

vector<PCB> ProcessGenerator::generateSynthetic(
    int count, 
    double arrivalLambda, 
    BurstDist distType, 
    double distParam1, 
    double distParam2
  ) 
{
    vector<PCB> processes;
    random_device rd;
    mt19937 gen(rd()); // generate random number

    exponential_distribution<double> arrivalDist(arrivalLambda);

    normal_distribution<double> cpuNormal(distParam1, distParam2);
    exponential_distribution<double> cpuExp(distParam1);

   
    uniform_int_distribution<int> ioDist(10, 100);

    uniform_int_distribution<int> priorityDist(1, 10);

    int currentTime = 0;
    for (int i = 0; i < count; ++i) {
        currentTime += static_cast<int>(arrivalDist(gen));

        int cpuBurst;
        if (distType == BurstDist::NORMAL) {
            cpuBurst = static_cast<int>(cpuNormal(gen));
        } else {
            cpuBurst = static_cast<int>(cpuExp(gen));
        }
        
        cpuBurst = max(1, cpuBurst);
        int ioBurst = ioDist(gen);
        int priority = priorityDist(gen);

        processes.emplace_back(i, currentTime, cpuBurst, ioBurst, priority);
    }

    return processes;
}

vector<PCB> ProcessGenerator::loadFromTrace(const std::string& filename) {
    vector<PCB> processes;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "ّFile not Found: " << filename << endl;
        return processes;
    }

    int id, arrival, cpu, io, prio;
    while (file >> id >> arrival >> cpu >> io >> prio) {
        processes.emplace_back(id, arrival, cpu, io, prio);
    }

    file.close();
    return processes;
}