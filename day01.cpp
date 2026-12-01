
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

const std::string INPUT_FILE = "../inputs/in-day01.txt";

bool cmp(std::pair<int, int> &a,
         std::pair<int, int> &b)
{
    return a.second > b.second;
}

void part1()
{

    std::cout << "Day 1 - Part 1" << "\n";

    std::ifstream input(INPUT_FILE);

    std::string line;

    std::unordered_map<int, int> id_counter;

    while (std::getline(input, line))
    {
        int id = std::stoi(line);

        if (id_counter.count(id) == 0)
        {
            id_counter[id] = 1;
            continue;
        }

        id_counter[id]++;
    }

    input.close();

    std::vector<std::pair<int, int>> sorted;

    for (auto &it : id_counter)
    {
        sorted.push_back(it);
    }

    std::sort(sorted.begin(), sorted.end(), cmp);

    std::cout << sorted[0].first * sorted[1].first * sorted[2].first << "\n";
}

void part2()
{
    std::cout << "Day 1 - Part 2" << "\n";
    ;

    std::ifstream input(INPUT_FILE);

    std::string line;

    std::unordered_map<int, int> id_counter;

    while (std::getline(input, line))
    {
        int id = std::stoi(line);

        if (id_counter.count(id) == 0)
        {
            id_counter[id] = 1;
            continue;
        }

        id_counter[id]++;
    }

    input.close();

    std::vector<std::pair<int, int>> sorted;

    for (auto &it : id_counter)
    {
        sorted.push_back(it);
    }

    std::sort(sorted.begin(), sorted.end(), cmp);

    std::cout << sorted[sorted.size() - 1].first * sorted[sorted.size() - 2].first * sorted[sorted.size() - 3].first << "\n";
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 1" << std::endl;

    part1();
    part2();

    return 0;
}