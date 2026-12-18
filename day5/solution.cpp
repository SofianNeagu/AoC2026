#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <print>
#include <string>
#include <unordered_set>
#include <numeric>

std::vector<std::string> splitString(const std::string &_string)
{
    auto iss = std::istringstream{_string};
    std::string part;
    std::vector<std::string> stringParts;
    while (std::getline(iss, part, ' '))
    {
        std::erase(part, '[');
        std::erase(part, ']');
        stringParts.emplace_back(part);
    }
    return stringParts;
}

void turnBase8(size_t &_nr)
{
    size_t base8{0}, current10{1};
    while (_nr)
    {
        const auto currentDigit = _nr % 8;
        base8 = currentDigit * current10 + base8;
        current10 *= 10, _nr /= 8;
    }
    _nr = base8;
}

void processInstruction(size_t &_nr, const std::string &instruction)
{
    if (instruction == "oct")
    {
        turnBase8(_nr);
    }
    else if (instruction == "bksp")
    {
        _nr /= 10;
    }
    else if (instruction.length() == 1)
    {
        const auto toAppend = instruction[0] - '0';
        _nr *= 10;
        _nr += toAppend;
    }
    else if (instruction.length() == 2)
    {
        if (instruction[0] == '*')
        {
            const auto toMultiply = instruction[1] - '0';
            _nr *= toMultiply;
        }
        else if (instruction[0] == '/')
        {
            const auto toDivide = instruction[1] - '0';
            _nr /= toDivide;
        }
    }
    else if (instruction.length() == 4)
    {
        auto stringNr = std::to_string(_nr);
        std::replace(stringNr.begin(), stringNr.end(), instruction[0], instruction[3]);
        _nr = std::stoull(stringNr);
    }
}

void processInstructionsWorker(const std::vector<std::string> &instructions, std::vector<int> &_idx, size_t value, std::unordered_set<size_t> &reachedNrs)
{
    if (value / 10000)
        return;
    if (!_idx.empty() && !reachedNrs.insert(value).second)
        return;
    for (int i = 0; i < instructions.size(); i++)
    {
        _idx.push_back(i);
        size_t next = value;
        processInstruction(next, instructions[i]);
        processInstructionsWorker(instructions, _idx, next, reachedNrs);
        _idx.pop_back();
    }
}

size_t processInstructions(const std::vector<std::string> &instructions)
{
    std::vector<int> temp;
    std::unordered_set<size_t> reachedNrs;
    processInstructionsWorker(instructions, temp, 0, reachedNrs);
    return std::accumulate(reachedNrs.begin(), reachedNrs.end(), size_t{0});
}

int main(void)
{
    std::ifstream fileIn{"input.txt"};
    std::string fileContent{std::istreambuf_iterator<char>{fileIn}, {}};
    const auto instructions = splitString(fileContent);
    std::ofstream fileOut{"output.txt"};
    fileOut << processInstructions(instructions);
    return 0;
}