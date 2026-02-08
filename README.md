
# 🚀 CPU Scheduling Simulator

A high-performance C++ simulation environment for evaluating Operating System CPU scheduling algorithms. This project provides a comprehensive analysis of scheduling efficiency using advanced metrics and Python-based visualization.

---
## 🛠 Features

### 1. Implemented Algorithms
* **FCFS (First-Come, First-Served):** Non-preemptive, arrival-time-based scheduling.
* **SJF (Shortest Job First):** Optimized for minimum average waiting time.
* **Round Robin (RR):** Preemptive scheduling with a configurable Time Quantum.

### 2. Advanced Performance Metrics
Unlike standard simulators, this project calculates:
* **CPU Utilization (%):** Percentage of time the CPU was actively processing.
* **System Throughput:** Number of processes completed per millisecond.
* **Jain's Fairness Index:** A mathematical measure of how equitably resources were distributed among processes.
* **Average Waiting, Turnaround, and Response Times.**

### 3. Data-Driven Visualization
* **Data Generator:** A script to create large-scale synthetic workloads.
* **Jupyter Notebook:** Integrated Python analysis using `Pandas` and `Matplotlib` to generate Gantt charts and performance graphs.

---

# 📚 Requirements & Setup Guide

## **📦 Required Libraries & Tools**

### **1. C++ Compilation (Required for simulator core)**

Ubuntu/Debian
sudo apt-get install build-essential g++

 macOS
xcode-select --install

Windows
Install MinGW-w64 or use Visual Studio Build Tools

### **2. Python Environment (Required for visualization & analysis)**

Install required Python packages
pip install pandas matplotlib numpy jupyter

---
# **⚠️ How To Run**

1. open terminal and run this command :
		*g++ *.cpp -o scheduler*
	this command will compile all cpp files
2. run :
		.\scheduler.exe
	now the application is running
	you can choose the version of data to use
	1. data generated with statistic distributions
	2. read data from files
	after running you can see the results of each process 
	and the metrics of each algorithm in terminal 
3. after running a results.csv file will be generated 
	now you can open Ploting.ipynb file and run commands 
	to see the plots of different metrics