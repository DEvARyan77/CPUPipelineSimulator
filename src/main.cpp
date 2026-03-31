#include <iostream>
#include <vector>
#include <string>

#include "../include/pipeline.h"

int main()
{
    int n;
    int mode;

    std::cout<<"Enter number of instructions: ";
    std::cin>>n;

    std::cin.ignore();

    std::vector<std::string> instructions(n);

    std::cout<<"Enter instructions (example: ADD R1 R2 R3)\n";

    for(int i=0;i<n;i++)
        std::getline(std::cin,instructions[i]);

    std::cout<<"\nPipeline Mode\n";
    std::cout<<"1. No Forwarding\n";
    std::cout<<"2. With Forwarding\n";
    std::cout<<"Choose: ";
    std::cin>>mode;

    bool forwarding = (mode==2);

    Pipeline pipeline(instructions, forwarding);

    pipeline.simulate();

    return 0;
}