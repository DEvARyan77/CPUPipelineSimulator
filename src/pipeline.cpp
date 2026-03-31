#include "../include/pipeline.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>   // for std::max
#include <vector>

// Helper structure to store instruction info
struct InstrInfo {
    std::string dest;
    std::vector<std::string> srcs;
};

Pipeline::Pipeline(std::vector<std::string> instr, bool forwardingMode)
{
    instructions = instr;
    forwarding = forwardingMode;
}

bool Pipeline::hasDependency(std::string a, std::string b)
{
    std::stringstream sa(a), sb(b);

    std::string op1, d1, s11, s12;
    std::string op2, d2, s21, s22;

    sa >> op1 >> d1 >> s11 >> s12;
    sb >> op2 >> d2 >> s21 >> s22;

    if (d1 == s21 || d1 == s22)
        return true;

    return false;
}

void Pipeline::simulate()
{
    const std::vector<std::string> stageNames = {"IF","ID","EX","MEM","WB"};
    const int n = instructions.size();

    // Parse each instruction into destination and source registers
    std::vector<InstrInfo> infos(n);
    for (int i = 0; i < n; ++i) {
        std::stringstream ss(instructions[i]);
        std::string op, dest, src1, src2;
        ss >> op >> dest >> src1 >> src2;
        infos[i].dest = dest;
        if (!src1.empty()) infos[i].srcs.push_back(src1);
        if (!src2.empty()) infos[i].srcs.push_back(src2);
    }

    // Start cycle for each instruction (IF stage)
    std::vector<int> startCycle(n);
    startCycle[0] = 1;   // first instruction starts at cycle 1

    for (int i = 1; i < n; ++i) {
        // Base start: one cycle after the previous instruction
        int earliest = startCycle[i-1] + 1;

        // Check dependencies with all previous instructions
        for (int j = 0; j < i; ++j) {
            // For each source of current instruction, see if it matches destination of previous instruction j
            for (const std::string& src : infos[i].srcs) {
                if (src == infos[j].dest) {
                    // Result of instruction j becomes available:
                    // - with forwarding: after EX stage (startCycle[j] + 3)
                    // - without forwarding: after WB stage (startCycle[j] + 5)
                    int availability = startCycle[j] + (forwarding ? 3 : 5);
                    // ID stage of instruction i occurs at startCycle[i] + 1.
                    // It must be at least 'availability', so startCycle[i] must be >= availability - 1.
                    int requiredStart = availability - 1;
                    if (requiredStart > earliest)
                        earliest = requiredStart;
                    // Once a dependency on j is found, no need to check other sources for the same j
                    break;
                }
            }
        }
        startCycle[i] = earliest;
    }

    // Determine the maximum cycle number to display (last stage of last instruction)
    int maxCycle = 0;
    for (int i = 0; i < n; ++i) {
        int lastStageCycle = startCycle[i] + stages - 1;   // stages = 5, so last stage at start+4
        if (lastStageCycle > maxCycle)
            maxCycle = lastStageCycle;
    }

    // Print the pipeline table
    std::cout << "\nPipeline Execution Table\n\n";
    std::cout << std::setw(18) << "Instruction";
    for (int c = 1; c <= maxCycle; ++c)
        std::cout << std::setw(6) << c;
    std::cout << "\n";

    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(18) << instructions[i];
        for (int c = 1; c <= maxCycle; ++c) {
            int stageIndex = c - startCycle[i];
            if (stageIndex >= 0 && stageIndex < stages)
                std::cout << std::setw(6) << stageNames[stageIndex];
            else
                std::cout << std::setw(6) << "-";
        }
        std::cout << "\n";
    }
}