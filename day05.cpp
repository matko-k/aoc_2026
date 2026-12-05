
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <format>
#include <algorithm>
#include <set>
#include <numeric>

const std::string INPUT_FILE = "../inputs/in-day05.txt";

std::vector<std::function<std::string(std::string)>> buttons;

void part1()
{
    std::cout << "Day 5 - Part 1" << "\n";

    std::set<int> results;

    for (int i = 0; i < buttons.size(); i++)
        results.insert(std::stoi(buttons[i]("0")));
    
    for (int i = 0; i < buttons.size(); i++)
        for (int j = 0; j < buttons.size(); j++)
            results.insert(std::stoi(buttons[j](buttons[i]("0"))));

    for (int i = 0; i < buttons.size(); i++)
        for (int j = 0; j < buttons.size(); j++)
            for (int k = 0; k < buttons.size(); k++)
                results.insert(std::stoi(buttons[k](buttons[j](buttons[i]("0")))));

    std::cout << std::accumulate(results.begin(), results.end(), 0) << "\n";
}

void part2()
{
    std::cout << "Day 5 - Part 2" << "\n";

    std::set<int> results;

    const std::vector<std::function<std::string(std::string)>> buttons_loc = buttons;
    std::function<void(std::string)> find_results = [&results, &buttons_loc, &find_results](std::string val)
    {
        if (results.contains(std::stoi(val)))
            return;
        if (val.size() > 4)
            return;

        results.insert(std::stoi(val));
        
        for (const auto& but : buttons_loc)
        {
            find_results(but(val));
        }
    }; 

    find_results("0");

    std::cout << std::accumulate(results.begin(), results.end(), 0) << "\n";
}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    while (std::getline(input, line))
    {
        int start = 0;

        while ((start = line.find('[', start)) != std::string::npos)
        {
            int end = line.find(']', start);

            if (end == std::string::npos)
                break;

            std::string command = line.substr(start + 1, end - start - 1);
            std::function<std::string(std::string)> func;

            if (command == "bksp")
            {
                func = [](std::string val) -> std::string
                {
                    if (val.size() == 1)
                        return "0";
                    return val.substr(0, val.size() - 1);
                };
            }
            if (command == "oct")
            {
                func = [](std::string val) -> std::string
                {
                    int x = std::stoi(val);
                    return std::format("{:o}", x);
                };
            }
            if (command.find("*") != std::string::npos)
            {
                func = [command](std::string val) -> std::string
                {
                    int x = std::stoi(command.substr(1, command.size()));
                    return std::to_string(std::stoi(val) * x);
                };
            }
            if (command.find("/") != std::string::npos)
            {
                func = [command](std::string val) -> std::string
                {
                    int x = std::stoi(command.substr(1, command.size()));
                    return std::to_string(std::stoi(val) / x);
                };
            }
            if (command.find("->") != std::string::npos)
            {
                func = [command](std::string val) -> std::string
                {
                    char left = command[0];
                    char right = command[command.size() - 1];

                    std::string res = "";
                    for (char c : val)
                    {
                        if (c == left)
                        {
                            res += right;
                            continue;
                        }
                        res += c;
                    }
                    return res;
                };
            }
            if (std::ranges::all_of(command, [](char c) { return c >= '0' && c <= '9'; }))
            {
                func = [command](std::string val) -> std::string
                {
                    if (val == "0")
                        return command;
                    return val + command;
                };
            }

            buttons.push_back(func);
            start = end + 1;
        }
    }

    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 5" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}