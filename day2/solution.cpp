#include <iostream>
#include <fstream>
#include <unordered_map>

int main(void)
{
    std::ifstream fileIn{"input.txt"};
    std::string fileContent = {std::istreambuf_iterator<char>{fileIn}, {}};

    const std::unordered_map<char, int> charPos = {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}};
    int within6{1};
    long long jumped{};

    // roygbv -> sort r,v,b,g,y,o for max jumps
    constexpr std::string_view orderString = "rvbgyo";
    std::sort(fileContent.begin(), fileContent.end(), [&orderString](const char first, const char second)
              { return orderString.find(first) < orderString.find(second); });

    for (const auto currentIndication : fileContent)
    {
        // [] doesnt work due to const map
        const auto indicationIndex = charPos.at(currentIndication);
        if (indicationIndex > within6)
        {
            jumped += indicationIndex - within6;
        }
        else
        {
            jumped += indicationIndex - within6 + 6;
        }
        within6 = indicationIndex;
    }
    std::ofstream fileOut{"output.txt"};
    fileOut << jumped;
    return 0;
}