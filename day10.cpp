
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <queue>
#include <set>
#include <climits>
#include <map>

const std::string INPUT_FILE = "../inputs/in-day10.txt";

std::vector<std::vector<std::string>> _input_regions;

std::string find_shortest_path(const std::vector<std::string>& region)
{
    int robot_i;
    int robot_j;
    int shelter_i;
    int shelter_j;

    for (int i = 0; i < region.size(); i++)
        for (int j = 0; j < region[i].size(); j++)
        {
            if(region[i][j] == '@')
            {
                robot_i = i;
                robot_j = j;
            }
            if(region[i][j] == 'S')
            {
                shelter_i = i;
                shelter_j = j;
            }
        }
    
    const std::string MOVES = "UDLR";

    std::queue<std::pair<int, int>> q;
    std::vector<std::vector<char>> moves(region.size(), std::vector<char>(region[0].size(), 'X'));
    std::vector<std::vector<bool>> visited(region.size(), std::vector<bool>(region[0].size(), false));

    q.push({robot_i, robot_j});
    visited[robot_i][robot_j] = true;

    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();

        if (i == shelter_i && j == shelter_j)
            break;

        std::vector<std::pair<int, int>> neighbours = {
            {i - 1, j},
            {i + 1, j},
            {i, j - 1},
            {i, j + 1}};

        for (int k = 0; k < neighbours.size(); k++)
        {
            auto [n_i, n_j] = neighbours[k];
            if (region[n_i][n_j] == '#' || visited[n_i][n_j])
                continue;
            
            visited[n_i][n_j] = true;
            moves[n_i][n_j] = MOVES[k];
            q.push({n_i, n_j});
        }
    }

    if (!visited[shelter_i][shelter_j])
        return "";

    std::string path;

    int i = shelter_i;
    int j = shelter_j;

    while (i != robot_i || j != robot_j)
    {
        char m = moves[i][j];
        path += m;
        if (m == 'U')
            i++;
        if (m == 'D')
            i--;
        if (m == 'L')
            j++;
        if (m == 'R')
            j--;
    }
    std::reverse(path.begin(), path.end());

    return path;
}

long long encode(const std::vector<std::pair<int, int>>& robots, int rows, int cols)
{
    long long state = 0;
    for (auto [i, j] : robots)
        state = state * rows * cols + i * cols + j;
    return state;
}

std::vector<std::pair<int, int>> decode(long long state, int count, int rows, int cols)
{
    std::vector<std::pair<int, int>> robots(count);
    for (int k = count - 1; k >= 0; k--)
    {
        int cell = state % (rows * cols);
        state /= rows * cols;
        robots[k] = {cell / cols, cell % cols};
    }
    return robots;
}

bool all_in_shelters(const std::vector<std::pair<int, int>>& robots, const std::vector<std::string>& region)
{
    std::set<std::pair<int, int>> occupied;
    for (auto [i, j] : robots)
    {
        if (region[i][j] != 'S')
            return false;
        occupied.insert({i, j});
    }

    return occupied.size() == robots.size();
}


std::string find_shortest_path_part2(const std::vector<std::string>& region)
{
    int rows = region.size();
    int cols = region[0].size();

    const std::string MOVES = "UDLR";
    const int DI[] = {-1, 1, 0, 0};
    const int DJ[] = {0, 0, -1, 1};

    std::vector<int> robots;

    std::queue<int> q;
    std::vector<int> heuristic_dist(rows * cols, 1000000);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            if (region[i][j] == '@')
                robots.push_back(i * cols + j);
            if (region[i][j] == 'S')
            {
                heuristic_dist[i * cols + j] = 0;
                q.push(i * cols + j);
            }
        }

    while (!q.empty())
    {
        int cell = q.front();
        q.pop();
        for (int k = 0; k < 4; k++)
        {
            int n_i = cell / cols + DI[k];
            int n_j = cell % cols + DJ[k];
            if (region[n_i][n_j] == '#')
                continue;
            if (heuristic_dist[n_i * cols + n_j] > heuristic_dist[cell] + 1)
            {
                heuristic_dist[n_i * cols + n_j] = heuristic_dist[cell] + 1;
                q.push(n_i * cols + n_j);
            }
        }
    }

    auto heuristic = [&](const std::vector<int>& cells)
    {
        int h = 0;
        for (int cell : cells)
            h = std::max(h, heuristic_dist[cell]);
        return h;
    };

    std::map<std::vector<int>, int> g_cost;
    std::map<std::vector<int>, std::pair<std::vector<int>, char>> came_from;

    using Entry = std::tuple<int, int, std::vector<int>>;
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> open;

    g_cost[robots] = 0;
    open.push({heuristic(robots), 0, robots});

    while (!open.empty())
    {
        auto [f, neg_g, current] = open.top();
        open.pop();

        if (-neg_g != g_cost[current])
            continue;

        if (heuristic(current) == 0)
        {
            std::string path;
            for (auto state = current; state != robots; state = came_from[state].first)
                path += came_from[state].second;
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (int k = 0; k < 4; k++)
        {
            auto next = current;

            for (int& cell : next)
            {
                int n_i = cell / cols + DI[k];
                int n_j = cell % cols + DJ[k];
                if (region[n_i][n_j] != '#')
                    cell = n_i * cols + n_j;
            }

            int g = g_cost[current] + 1;

            auto it = g_cost.find(next);
            if (it != g_cost.end() && it->second <= g)
                continue;

            g_cost[next] = g;
            came_from[next] = {current, MOVES[k]};
            open.push({g + heuristic(next), -g, next});
        }
    }

    return "";
}

void part1()
{
    std::cout << "Day 10 - Part 1" << "\n";

    long result = 1;

    for (const auto& region : _input_regions)
    {
        std::vector<int> separators;

        int region_result = 0;

        for (int j = 0; j < region[0].size(); j++)
        {
            bool is_separator = true;
            for (int i = 0; i < region.size(); i++)
            {
                if (region[i][j] != '#')
                {
                    is_separator = false;
                    break;
                }
            }
            if (is_separator)
                separators.push_back(j);
        }
        for (int i = 0; i < separators.size() - 1; i++)
        {
            std::vector<std::string> subregion;
            for (const auto& row : region)
            {
                subregion.push_back(row.substr(separators[i], separators[i + 1] - separators[i] + 1));
            }

            std::string instructions = find_shortest_path(subregion);
            region_result += instructions.size();
        }

        result *= region_result;
    }


    std::cout << result << "\n";
}

void part2()
{
    std::cout << "Day 10 - Part 2" << "\n";

    long result = 1;

    for (const auto& region : _input_regions)
    {
        std::string instructions = find_shortest_path_part2(region);
        result *= instructions.size();
        std::cout<<instructions.size()<<"\n";

    }

    std::cout << result << "\n";
}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    std::vector<std::string> region;

    while (std::getline(input, line))
    {
        if (line.empty())
        {
            _input_regions.push_back(region);
            region.clear();
            continue;
        }

        region.push_back(line);
    }
    _input_regions.push_back(region);
    
    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 10" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}