#include <fstream>
#include <iostream>
#include <vector>
#include <print>

int getSquares(size_t cornerRow, size_t cornerCol, const std::vector<std::string> &forest)
{
    int rowNr = forest.size(), colNr = forest[0].size(), squares{};
    for (size_t diagRow = cornerRow + 1, diagCol = cornerCol + 1; diagRow < rowNr && diagCol < colNr; diagRow++, diagCol++)
    {
        if (forest[diagRow][diagCol] == '#')
        {
            const auto bottomLeft = forest[diagRow][cornerCol], topRight = forest[cornerRow][diagCol];
            if (bottomLeft == '#' && topRight == '#')
                squares++;
        }
    }
    return squares;
}

int getSquaresRotated(int cornerRow, int cornerCol, const std::vector<std::string> &forest)
{
    int rowNr = forest.size(), colNr = forest[0].size(), squares{};
    for (int deltaRow = 0; cornerCol - deltaRow >= 0; deltaRow++)
    {
        for (int deltaCol = 1; cornerCol + deltaCol < colNr && cornerRow + deltaCol + deltaRow < rowNr; deltaCol++)
        {
            if (forest[cornerRow + deltaCol][cornerCol - deltaRow] == '#' && forest[cornerRow + deltaRow][cornerCol + deltaCol] == '#' && forest[cornerRow + deltaCol + deltaRow][cornerCol + deltaCol - deltaRow] == '#')
                squares++;
        }
    }
    return squares;
}

int main()
{
    std::ifstream fileIn{"input.txt"};
    std::vector<std::string> forest;
    for (std::string line; std::getline(fileIn, line);)
    {
        forest.push_back(line);
    }

    // fix top-left corner and count valid squares from there
    size_t rowNr = forest.size(), colNr = forest[0].size(), squares{};
    for (size_t row = 0; row < rowNr; row++)
    {
        for (size_t col = 0; col < colNr; col++)
        {
            if (forest[row][col] == '#')
                squares += getSquaresRotated(row, col, forest);
        }
    }

    std::ofstream fileOut{"output.txt"};
    fileOut << squares;
    return 0;
}