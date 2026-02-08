#include <fstream>
#include <iostream>

using namespace std;

void createTraceFiles() {
    // 1. CPU-intensive
    ofstream cpuFile("cpu_intensive.txt");
    for(int i=0; i<100; ++i) 
        cpuFile << i << " " << i*10 << " " << 100+rand()%50 << " " << 5+rand()%5 << " " << 1+rand()%10 << endl;

    // 2. I/O-intensive
    ofstream ioFile("io_intensive.txt");
    for(int i=0; i<100; ++i) 
        ioFile << i << " " << i*10 << " " << 5+rand()%10 << " " << 100+rand()%50 << " " << 1+rand()%10 << endl;

    // 3. Mixed
    ofstream mixedFile("mixed.txt");
    for(int i=0; i<100; ++i) 
        mixedFile << i << " " << i*10 << " " << 20+rand()%60 << " " << 20+rand()%60 << " " << 1+rand()%10 << endl;

    cout << "Data Generated Successfully!" << endl;
}

int main() {
  createTraceFiles();
  return 0;
}