
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <sstream>
#include <queue>
#include <unordered_set>

const std::string INPUT_FILE = "../inputs/in-day06.txt";

std::unordered_map<int, std::vector<int>> connections;

int find_shortest_dist(int start, int target)
{
    if (start == target)
        return 0;

    std::queue<std::pair<int, int>> q;
    std::unordered_set<int> visited;

    q.push({start, 0});
    visited.insert(start);

    while (!q.empty())
    {
        auto [node, distance] = q.front();
        q.pop();

        auto it = connections.find(node);

        if (it == connections.end())
            continue;

        for (int neighbor : it->second)
        {
            if (neighbor == target)
                return distance + 1;
            if (visited.insert(neighbor).second)
                q.push({neighbor, distance + 1});
        }
    }
    return -1;
}

std::vector<std::vector<int>> find_candidates(
    const std::vector<std::vector<int>>& pts,
    const std::vector<int>& dists)
{
    int best = 0;
    for (int i = 1; i < 3; i++)
        if (dists[i] < dists[best])
            best = i;

    std::vector<int> pivot = pts[best];
    int radius = dists[best];

    std::vector<std::vector<int>> result;

    auto check = [&](const std::vector<int>& p)
    {
        for (int i = 0; i < 3; i++)
        {
            int dist = std::abs(p[0] - pts[i][0]) + std::abs(p[1] - pts[i][1]);
            if (dist != dists[i])
                return;
        }
        result.push_back(p);
    };

    for (int dx = -radius; dx <= radius; dx++)
    {
        int dy = radius - std::abs(dx);
        check({pivot[0] + dx, pivot[1] + dy});
        if (dy != 0)
            check({pivot[0] + dx, pivot[1] - dy});
    }
    return result;
}

void part1()
{
    std::cout << "Day 6 - Part 1" << "\n";
    std::vector<int> ids;

    std::vector<int> corners;

    for (const auto& con : connections)
    {
        if (con.second.size() == 2)
        {
            corners.push_back(con.first);
        }
    }

    int furthest_id = -1;
    int furthest_dist = -1;

    for (const auto& con : connections)
    {
        int corner_dist = -1;
        for (int corner : corners)
        {
            int dist = find_shortest_dist(corner, con.first);
            if (corner_dist == -1 || dist < corner_dist)
                corner_dist = dist;
        }
        if (corner_dist > furthest_dist)
        {
            furthest_id = con.first;
            furthest_dist = corner_dist;
        }
    }

    std::cout << furthest_id << "\n";
}

void part2()
{
    std::cout << "Day 6 - Part 2" << "\n";

    std::vector<std::vector<int>> points = {{ {47,30}, {29,59}, {56,35} }};

    int dist_1 = find_shortest_dist(1, 2026);
    int dist_2 = find_shortest_dist(2, 2026);
    int dist_3 = find_shortest_dist(3, 2026);

    std::vector<int> distances = { dist_1, dist_2, dist_3 };

    //since this is discrete space, multiple solutions are possible (mahattan distance radius = rectangle).
    // I got 4 solutions and I knew the right one is among them.
    auto res = find_candidates(points, distances); 
    for (auto& p : res)
        std::cout << p[0] << "," << p[1] << "\n";
}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    while (std::getline(input, line))
    {
        int dash_pos = line.find("-"); 

        int base_light = std::stoi(line.substr(0, dash_pos));

        std::stringstream rest(line.substr(dash_pos + 1, line.size()));
        std::string light;

        while (std::getline(rest, light, ','))
        {
            connections[base_light].push_back(std::stoi(light));
            connections[std::stoi(light)].push_back(base_light);
        }

    }

    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 6" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}