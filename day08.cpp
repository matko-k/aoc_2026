
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <sstream>
#include <queue>
#include <unordered_set>
#include <cmath>

const std::string INPUT_FILE = "../inputs/in-day08.txt";

std::string _seed;
int _pw_start;
int _pw_length;

int f(int in) {
    int m = in - 6;                       // in must be >= 6
    return (1 + (int)std::sqrt(1 + 8.0 * m)) / 2;
}

void part1()
{
    std::cout << "Day 8 - Part 1" << "\n";

    std::string pw = _seed;

    int step = 1;

    while (pw.length() < _pw_length + _pw_start)
    {
        std::string app = pw.substr(step - 1, step);
        std::reverse(app.begin(), app.end());
        pw += app;
        step++;
    }

    std::cout << pw.substr(_pw_start - 1, _pw_length) << "\n";
}

void part2()
{
    std::cout << "Day 8 - Part 2" << "\n";

    std::string res = "";

    long offset = 100000000000000;

    for (int i = 0; i < _pw_length; i++)
    {
        long index = offset + _pw_start + i - 1;

        while (index >= _seed.length())
        {
            long step = 1;
            long block_start = _seed.length();

            while (block_start + step <= index)
            {
                block_start += step;
                step++;
            }
            long block_offset = index - block_start;

            long base_block_start = 2 * step - 2;
            index = base_block_start - block_offset;
        }

        res += _seed[index];
    }

    std::cout<< res << "\n";

}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    int p;
    std::getline(input, line);
    p = line.find(":");
    _seed = line.substr(p + 2, line.size());
    
    std::getline(input, line);
    p = line.find(":");
    _pw_start = std::stoi(line.substr(p + 2, line.size()));

    std::getline(input, line);
    p = line.find(":");
    _pw_length = std::stoi(line.substr(p + 2, line.size()));

    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 8" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}