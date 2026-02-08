#ifndef STATISTICS_H
#define STATISTICS_H

#include "PCB.h"
#include <vector>
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

// To save information in a CSV file and plotting with Matplotlib
static void writeCSV(const string& algoName,
                     double avgWait,
                     double avgTurn,
                     double avgResp,
                     double cpuUtil,
                     double throughput,
                     double fairness) {

    ofstream file("results.csv", ios::app);

    file << algoName << ","
         << avgWait << ","
         << avgTurn << ","
         << avgResp << ","
         << cpuUtil << ","
         << throughput << ","
         << fairness << "\n";

    file.close();
}


class Statistics {
public:
    static void report(const vector<PCB>& finishedProcesses,
                       const string& algoName) {

        double totalWait = 0;
        double totalTurnaround = 0;
        double totalResponse = 0;
        double totalBurst = 0;
        double totalTime = 0;

        // For Jain's Fairness Index
        double sumX = 0;
        double sumXSquare = 0;

        int n = finishedProcesses.size();

        cout << "\n--- Performance Metrics: " << algoName << " ---" << endl;
        cout << "PID\tArrival\tBurst\tWait\tTurnaround\tResponse" << endl;

        for (const auto& p : finishedProcesses) {
            totalWait += p.waitingTime;
            totalTurnaround += p.turnaroundTime;
            totalResponse += p.responseTime;
            totalBurst += p.cpuBurstTime;

            // completion time = arrival + turnaround
            double finishTime = p.arrivalTime + p.turnaroundTime;
            if (finishTime > totalTime)
                totalTime = finishTime;

            // Normalized Turnaround Time (xi)
            double xi = static_cast<double>(p.turnaroundTime) / p.cpuBurstTime;
            sumX += xi;
            sumXSquare += xi * xi;

            cout << p.processID << "\t"
                 << p.arrivalTime << "\t"
                 << p.cpuBurstTime << "\t"
                 << p.waitingTime << "\t"
                 << p.turnaroundTime << "\t\t"
                 << p.responseTime << endl;
        }

        cout << fixed << setprecision(2);

        cout << endl;
        cout << endl;

        cout << algoName << " $:" << endl;

        cout << "\nAverage Waiting Time: "
             << totalWait / n << " ms" << endl;

        cout << "Average Turnaround Time: "
             << totalTurnaround / n << " ms" << endl;

        cout << "Average Response Time: "
             << totalResponse / n << " ms" << endl;

        // CPU Utilization (%)
        double cpuUtilization = (totalBurst / totalTime) * 100.0;
        cout << "CPU Utilization: "
             << cpuUtilization << " %" << endl;

        // Throughput (processes per unit time)
        double throughput = n / totalTime;
        cout << "Throughput: "
             << throughput << " processes per ms" << endl;

        // Jain's Fairness Index
        double fairnessIndex = (sumX * sumX) / (n * sumXSquare);
        cout << "Fairness Index (Jain): "
             << fairnessIndex << endl;

        cout << "-------------------------------------------\n" << endl;

        writeCSV(algoName,
         totalWait / n,
         totalTurnaround / n,
         totalResponse / n,
         cpuUtilization,
         throughput,
         fairnessIndex);
    }
};

#endif
