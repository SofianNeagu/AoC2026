#include <fstream>
#include <iostream>
#include <vector>

void trimNewlines(std::string &_string)
{
    std::erase(_string, '\n');
    std::erase(_string, '\r');
}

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
    std::string barcode = {std::istreambuf_iterator<char>{fileIn}, {}};
    trimNewlines(barcode);

    std::ofstream fileOut{"output.txt"};
    fileOut << getInstructionNr(barcode);
    return 0;
}