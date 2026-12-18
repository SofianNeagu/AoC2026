#include <fstream>
#include <iostream>
#include <vector>

size_t getInstructionNr(const std::string &iStream)
{
    const auto streamSize = iStream.size();
    size_t modFactor{1};
    while (modFactor <= streamSize)
    {
        std::vector<char> modVector(modFactor, '?');
        bool found{true};
        for (size_t iIdx = 0; iIdx < streamSize; iIdx++)
        {
            const auto instruction = iStream[iIdx];
            if (instruction == '?')
                continue;
            auto &valueInMod = modVector[iIdx % modFactor];
            if (valueInMod == '?')
                valueInMod = instruction;
            else if (valueInMod != instruction)
            {
                found = false;
                break;
            }
        }
        if (found)
            return modFactor;
        else
            modFactor++;
    }
    return modFactor;
}

int main()
{
    std::ifstream fileIn{"input.txt"};

    size_t instructions{};
    for (std::string line; std::getline(fileIn, line);)
    {
        instructions += getInstructionNr(line);
    }

    std::ofstream fileOut{"output.txt"};
    fileOut << instructions;
    return 0;
}