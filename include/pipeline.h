#ifndef PIPELINE_H
#define PIPELINE_H

#include <vector>
#include <string>

class Pipeline
{
private:
    std::vector<std::string> instructions;
    int stages = 5;

    bool forwarding;

public:
    Pipeline(std::vector<std::string> instr, bool forwardingMode);

    bool hasDependency(std::string a, std::string b);

    void simulate();
};

#endif