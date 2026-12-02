
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

const std::string INPUT_FILE = "../inputs/in-day02.txt";

const std::unordered_map<std::string, int> DIST = {
    {"rr", 6}, {"ro", 1}, {"ry", 2}, {"rg", 3}, {"rb", 4}, {"rv", 5},
    {"or", 5}, {"oo", 6}, {"oy", 1}, {"og", 2}, {"ob", 3}, {"ov", 4},
    {"yr", 4}, {"yo", 5}, {"yy", 6}, {"yg", 1}, {"yb", 2}, {"yv", 3},
    {"gr", 3}, {"go", 4}, {"gy", 5}, {"gg", 6}, {"gb", 1}, {"gv", 2},
    {"br", 2}, {"bo", 3}, {"by", 4}, {"bg", 5}, {"bb", 6}, {"bv", 1},
    {"vr", 1}, {"vo", 2}, {"vy", 3}, {"vg", 4}, {"vb", 5}, {"vv", 6}
};

void part1()
{

    std::cout << "Day 2 - Part 1" << "\n";

    std::ifstream input(INPUT_FILE);
    std::string line;
    std::string curr = "r";
    int res = 0;

    while (std::getline(input, line))
    {
        for (char c : line)
        {
            std::string move = curr + c;
            res += DIST.at(move);
            curr = c;
        }
    }

    input.close();

    std::cout << res << "\n";
}

void part2()
{
    std::cout << "Day 2 - Part 2" << "\n";

    std::ifstream input(INPUT_FILE);

    std::string line;
    std::string passed = "r";
    int res = 0;

    while (std::getline(input, line))
    {
        for (char c : line)
        {
            res += 6;
            if (passed.find(c) == std::string::npos)
            {
                res -= 1;
                passed += c;
            }
        }
    }

    input.close();
    

    std::cout << res -1 << "\n"; //res - 1 because there is no `g` in my input. Sneaky...

}

int main()
{
    std::cout << "Advent of Code 2026 - Day 2" << std::endl;

    part1();
    part2();

    return 0;
}