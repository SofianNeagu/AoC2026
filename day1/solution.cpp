#include <iostream>
#include <utility>
#include <fstream>
#include <unordered_map>
#include <queue>

int main()
{
    std::ifstream fileIn{"input.txt"};
    std::ofstream fileOut{"output.txt"};

    std::unordered_map<int, int> frequencyMap{};
    for (std::string line; std::getline(fileIn, line);)
    {
        const auto element = stoi(line);
        frequencyMap[element]++;
    }

    auto compFunction = [](const std::pair<int, int> &p1, const std::pair<int, int> &p2)
    {
        return p1.second > p2.second;
    };
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(compFunction)> max3;

    for (const auto &[item, frequency] : frequencyMap)
    {
        max3.emplace(item, frequency);
        if (max3.size() > 3)
            max3.pop();
    }

    auto result{1};
    for (int i = 0; i < 3; i++)
    {
        result *= max3.top().first;
        max3.pop();
    }

    fileOut << result;
    return 0;
}