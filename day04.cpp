
#include <iostream>
#include <fstream>
#include <string>

const std::string INPUT_FILE = "../inputs/in-day04.txt";

std::string find_shortest_pattern(const std::string& original)
{
    for (int i = 1; i <= original.size(); i++)
    {
        std::string pattern(i, '?');
        bool valid = true;

        for (int j = 0; j < original.size(); j++)
        {
            int pos = j % i;

            if (original[j] == '?')
                continue;
            
            if (pattern[pos] == '?')
                pattern[pos] = original[j];
            else if (pattern[pos] != original[j])
            {
                valid = false;
                break;
            }
        }

        if (valid)
            return pattern;
    }

    return "";
}

void part1()
{

    std::cout << "Day 4 - Part 1" << "\n";

    std::ifstream input(INPUT_FILE);
    std::string line;

    int res = 0;

    while (std::getline(input, line))
    {
        std::string pattern = find_shortest_pattern(line);

        res += pattern.size();

    }

    input.close();

    std::cout << res << "\n";
}

void part2()
{
    std::cout << "Day 4 - Part 2" << "\n";

    std::ifstream input(INPUT_FILE);
    std::string line;

    std::string barcode = "";

    while (std::getline(input, line))
    {
        barcode += line;
    }

    input.close();

    std::string pattern = find_shortest_pattern(barcode);

    std::cout << pattern.size() << "\n";
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 4" << std::endl;

    part1();
    part2();

    return 0;
}