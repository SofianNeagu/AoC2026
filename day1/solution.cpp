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

    auto compFunctionMax = [](const std::pair<int, int> &p1, const std::pair<int, int> &p2)
    {
        return p1.second > p2.second;
    };
    auto compFunctionMin = [](const std::pair<int, int> &p1, const std::pair<int, int> &p2)
    {
        return p1.second < p2.second;
    };
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(compFunctionMax)> max3;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(compFunctionMin)> min3;

    for (const auto &[item, frequency] : frequencyMap)
    {
        min3.emplace(item, frequency);
        max3.emplace(item, frequency);

        if (min3.size() > 3)
            min3.pop();
        if (max3.size() > 3)
            max3.pop();
    }

    long long resultMax{1ll}, resultMin{1ll};
    for (int i = 0; i < 3; i++)
    {
        resultMin *= min3.top().first;
        resultMax *= max3.top().first;
        min3.pop();
        max3.pop();
    }

    fileOut << resultMin << "\n"
            << resultMax;
    return 0;
}