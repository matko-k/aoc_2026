
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <sstream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <cmath>

const std::string INPUT_FILE = "../inputs/in-day07.txt";

struct Equation
{
    int type; // 0 = at, 1 = from, 2 = between
    std::string id;
    std::string a;
    std::string b;
    int x;
    int y;
};

std::vector<Equation> _equations;

std::unordered_map<std::string, std::vector<int>> _known_locations;
std::unordered_map<std::string, std::vector<std::string>> _between_instructions;
std::unordered_map<std::string, std::pair<std::string, std::vector<int>>> _from_instructions;

void part1()
{
    std::cout << "Day 7 - Part 1" << "\n";

    auto known_locations = _known_locations;

    while (known_locations.count("SHOVEL") == 0)
    {
        for (const auto& in : _between_instructions)
        {
            std::string id = in.first;
            std::string base1 = in.second[0];
            std::string base2 = in.second[1];
            if (known_locations.count(id) > 0)
                continue;
            if (known_locations.count(base1) > 0 && known_locations.count(base2) > 0)
            {
                std::vector<int> pos1 = known_locations[base1];
                std::vector<int> pos2 = known_locations[base2];
                known_locations[id] = {(pos1[0] + pos2[0]) / 2, (pos1[1] + pos2[1]) / 2};
            }
        }


        for (const auto& in : _from_instructions)
        {
            std::string id = in.first;
            std::string base = in.second.first;
            if (known_locations.count(id) > 0)
                continue;
            if (known_locations.count(base) > 0)
            {
                std::vector<int> pos = known_locations[base];
                std::vector<int> offset = in.second.second;
                known_locations[id] = {pos[0] + offset[0], pos[1] + offset[1]};
            }
        }
    }

    std::vector<int> shovel_pos = known_locations["SHOVEL"];
    std::cout << shovel_pos[0] << "," << shovel_pos[1] << "\n";
}

void part2()
{
    std::cout << "Day 7 - Part 2" << "\n";

    std::unordered_map<std::string, std::vector<int>> touching;
    for (int i = 0; i < (int)_equations.size(); i++)
    {
        const Equation& e = _equations[i];
        touching[e.id].push_back(i);
        if (e.type >= 1)
            touching[e.a].push_back(i);
        if (e.type == 2)
            touching[e.b].push_back(i);
    }

    std::unordered_map<std::string, int> index;
    std::vector<std::string> unknowns;
    std::vector<int> used;
    std::vector<bool> seen(_equations.size(), false);

    std::queue<std::string> todo;

    auto add = [&](const std::string& id)
    {
        if (index.count(id) > 0)
            return;
        index[id] = unknowns.size();
        unknowns.push_back(id);
        todo.push(id);
    };

    add("X");
    while (!todo.empty())
    {
        std::string id = todo.front();
        todo.pop();

        for (int i : touching[id])
        {
            if (seen[i])
                continue;
            seen[i] = true;
            used.push_back(i);

            const Equation& e = _equations[i];
            add(e.id);
            if (e.type >= 1)
                add(e.a);
            if (e.type == 2)
                add(e.b);
        }
    }

    int n = unknowns.size();
    int rows = used.size();
    std::vector<std::vector<double>> m(rows, std::vector<double>(n + 2, 0.0));

    for (int r = 0; r < rows; r++)
    {
        const Equation& e = _equations[used[r]];

        if (e.type == 0)
        {
            // id = (x,y)
            m[r][index[e.id]] += 1;
            m[r][n] = e.x;
            m[r][n + 1] = e.y;
        }
        else if (e.type == 1)
        {
            // id - a = (x,y)
            m[r][index[e.id]] += 1;
            m[r][index[e.a]] -= 1;
            m[r][n] = e.x;
            m[r][n + 1] = e.y;
        }
        else
        {
            // 2*id - a - b = 0
            m[r][index[e.id]] += 2;
            m[r][index[e.a]] -= 1;
            m[r][index[e.b]] -= 1;
        }
    }

    // Gauss elimination
    std::vector<int> pivot_row(n, -1);
    int row = 0;
    for (int c = 0; c < n && row < rows; c++)
    {
        int best = row;
        for (int r = row; r < rows; r++)
            if (std::fabs(m[r][c]) > std::fabs(m[best][c]))
                best = r;
        if (std::fabs(m[best][c]) < 1e-9)
            continue;

        std::swap(m[best], m[row]);

        double div = m[row][c];
        for (int k = c; k < n + 2; k++)
            m[row][k] /= div;

        for (int r = 0; r < rows; r++)
        {
            if (r == row || std::fabs(m[r][c]) < 1e-9)
                continue;
            double f = m[r][c];
            for (int k = c; k < n + 2; k++)
                m[r][k] -= f * m[row][k];
        }

        pivot_row[c] = row;
        row++;
    }
   
    int pr = pivot_row[0];
    std::cout << m[pr][n] << "," << m[pr][n + 1] << "\n";
}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    while (std::getline(input, line))
    {
        std::stringstream ss(line);
        std::string id;
        std::string pos;

        ss >> id;

        if (line.find ("at") != std::string::npos)
        {
            ss >> pos >> pos >> pos;
            int comma = pos.find(',');
            int x = std::stoi(pos.substr(0, comma));
            int y = std::stoi(pos.substr(comma + 1, pos.size()));

            _known_locations[id] = {x, y};
            _equations.push_back({0, id, "", "", x, y});
        }

        if (line.find ("from") != std::string::npos)
        {
            ss >> pos >> pos;
            int comma = pos.find(',');
            int x = std::stoi(pos.substr(0, comma));
            int y = std::stoi(pos.substr(comma + 1, pos.size()));

            std::string base;
            ss >> base >> base;
            _from_instructions[id] = {base, {x, y}};
            _equations.push_back({1, id, base, "", x, y});
        }

        if (line.find ("between") != std::string::npos)
        {
            std::string base1;
            std::string base2;
            ss >> base1 >> base1 >> base1;
            ss >> base2 >> base2;
            _between_instructions[id] = {base1, base2};
            _equations.push_back({2, id, base1, base2, 0, 0});
        }
    }

    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 7" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}