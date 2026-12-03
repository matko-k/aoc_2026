
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

const std::string INPUT_FILE = "../inputs/in-day03.txt";

std::vector<std::string> grid;

void part1()
{
    std::cout << "Day 3 - Part 1" << "\n";

    int len = grid[0].length();
    int hgt = grid.size();
    int squares = 0;
    for (int i = 0; i < hgt; i++)
    {
        for (int j = 0; j < len; j++)
        {
            if (grid[i][j] == '.')
                continue;
            
            int min_space = std::min(hgt - i - 1, len - j - 1);
            for (int k = 1; k <= min_space; k++)
            {
                if (grid[i][j + k] == '#' && grid[i + k][j] == '#' && grid[i + k][j + k] == '#')
                    squares++;
            }
        }
    }

    std::cout << squares << "\n";
}

void part2()
{
    std::cout << "Day 3 - Part 2" << "\n";

    int len = grid[0].length();
    int hgt = grid.size();
    int squares = 0;
    for (int i = 0; i < hgt; i++)
    {
        for (int j = 0; j < len; j++)
        {
            if (grid[i][j] == '.')
                continue;
            
            for (int k = i + 1; k < hgt; k++)
            {
                for (int l = j; l < len; l++)
                {
                    if (grid[k][l] == '.')
                        continue;
                    
                    int x_diff = l - j;
                    int y_diff = k - i;

                    if (i + x_diff < hgt && j - y_diff >= 0 &&
                        i + x_diff + y_diff < hgt && j - (y_diff - x_diff) >= 0 &&
                        grid[i + x_diff][j - y_diff] == '#' &&
                        grid[i + x_diff + y_diff][j - (y_diff - x_diff)] == '#')
                            squares ++;
                }
            }
        }
    }

    std::cout << squares << "\n";
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 3" << std::endl;

    std::ifstream input(INPUT_FILE);
    std::string line;
  
    while (std::getline(input, line))
    {
        grid.push_back(line);
    }

    input.close();

    part1();
    part2();

    return 0;
}