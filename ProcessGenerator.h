#ifndef PROCESS_GENERATOR_H
#define PROCESS_GENERATOR_H

#include "PCB.h"
#include <vector>
#include <string>

// CPU burst
enum class BurstDist { NORMAL, EXPONENTIAL };

class ProcessGenerator {
public:
    static std::vector<PCB> generateSynthetic(
        int count, 
        double arrivalLambda, 
        BurstDist distType, 
        double distParam1, 
        double distParam2
    );

    // Read From File
    static std::vector<PCB> loadFromTrace(const std::string& filename);
};

#endif