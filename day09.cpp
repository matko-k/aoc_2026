
#include <iostream>
#include <fstream>
#include <string>
#include <functional>

const std::string INPUT_FILE = "../inputs/in-day09.txt";

const std::unordered_map<char, int> COST = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
int EXPECTED_LOOP_LEN;

std::vector<std::string> _input_grid;

std::string get_candidates_based_on_top(char top)
{
    if (top == '.')
        return "|-F7LJ";
    if (top == '|' || top == 'F' || top == '7')
        return "|LJ";
    if (top == '-' || top == 'L' || top == 'J' || top == '#')
        return "-F7";
    return "";
}

std::string get_candidates_based_on_bottom(char bottom)
{
    if (bottom == '.')
        return "|-F7LJ";
    if (bottom == '|' || bottom == 'L' || bottom == 'J')
        return "|F7";
    if (bottom == '-' || bottom == 'F' || bottom == '7' || bottom == '#')
        return "-LJ";
    return "";
}

std::string get_candidates_based_on_left(char left)
{
    if (left == '.')
        return "|-F7LJ";
    if (left == '-' || left == 'F' || left == 'L')
        return "-7J";
    if (left == '|' || left == '7' || left == 'J' || left == '#')
        return "|FL";
    return "";
}

std::string get_candidates_based_on_right(char right)
{
    if (right == '.')
        return "|-F7LJ";
    if (right == '-' || right == '7' || right == 'J')
        return "-FL";
    if (right == '|' || right == 'F' || right == 'L' || right == '#')
        return "|7J";
    return "";
}

std::string exits(char c)
{
    if (c == '|')
        return "^v";
    if (c == '-')
        return "<>";
    if (c == 'F')
        return "v>";
    if (c == '7')
        return "v<";
    if (c == 'L')
        return "^>";
    if (c == 'J')
        return "^<";    
    return "";
}

char opposite(char dir)
{
    return dir == '^' ? 'v' : dir == 'v' ? '^' : dir == '<' ? '>' : '<';
}

bool closes_premature_loop(const std::vector<std::string>& grid, char c, int i, int j)
{
    char dir = exits(c)[0];
    int curr_i = i;
    int curr_j = j;
    int loop_len = 1;

    while (true)
    {
        int next_i = curr_i + (dir == 'v') - (dir == '^');
        int next_j = curr_j + (dir == '>') - (dir == '<');
        if (next_i < 0 || next_j < 0 || next_i >= grid.size() || next_j >= grid[0].size())
            return false;

        char back = opposite(dir);

        if (next_i == i && next_j == j)
        {
            if (exits(c).find(back) == std::string::npos)
                return false;
            if (loop_len == EXPECTED_LOOP_LEN)
                return false;
            return true;
        }

        std::string exit = exits(grid[next_i][next_j]);
        
        int p = exit.find(back);
        if (p == std::string::npos)
            return false;

        dir = exit[1 - p];
        curr_i = next_i;
        curr_j = next_j;
        loop_len++;
    }
}

std::string find_candidates(const std::vector<std::string>& grid, int i, int j)
{
    char top    = i == 0 ? '#' : grid[i - 1][j];
    char bottom = i == grid.size() - 1 ? '#' : grid[i + 1][j];
    char left   = j == 0 ? '#' : grid[i][j - 1];
    char right  = j == grid[i].size() - 1 ? '#' : grid[i][j + 1];

    std::string pt = get_candidates_based_on_top(top);
    std::string pb = get_candidates_based_on_bottom(bottom);
    std::string pl = get_candidates_based_on_left(left);
    std::string pr = get_candidates_based_on_right(right);

    std::string result;
    for (char c : pt)
    {
        if (pb.find(c) == std::string::npos) continue;
        if (pl.find(c) == std::string::npos) continue;
        if (pr.find(c) == std::string::npos) continue;
        if (closes_premature_loop(grid, c, i, j)) continue;
        result += c;
    }
    return result;
}

bool propagate(std::vector<std::string>& grid)
{
    bool changed = true;
    while (changed)
    {
        changed = false;
        for (int i = 0; i < grid.size(); i++)
            for (int j = 0; j < grid[i].size(); j++)
            {
                if (grid[i][j] != '.')
                    continue;

                std::string candidates = find_candidates(grid, i, j);

                if (candidates.size() == 0)
                    return false;

                if (candidates.size() == 1)
                {
                    grid[i][j] = candidates[0];
                    changed = true;
                }
            }
    }
    return true;
}

void part1()
{
    std::cout << "Day 9 - Part 1" << "\n";

    std::vector<std::string> grid = _input_grid;

    propagate(grid);

    long cost = 0;
    
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid[i].size(); j++)
        {
            if (grid[i][j] == '.' || grid[i][j] == '#')
                continue;
                
            cost += (1 + i + j*1000) * COST.at(grid[i][j]);
        }
    }

    std::cout << cost << "\n";
}

void part2()
{
    std::cout << "Day 9 - Part 2" << "\n";

    std::vector<std::string> grid = _input_grid;

    EXPECTED_LOOP_LEN = 0;
    for (auto& row : grid)
        for (char c : row)
            if (c != '#')
                EXPECTED_LOOP_LEN++;

    
    std::function<bool(std::vector<std::string>& grid)> fill_grid = [&](std::vector<std::string>& grid) -> bool
    {
        if (!propagate(grid))
            return false;

        int best_i = -1;
        int best_j = -1;

        std::string best;
        for (int i = 0; i < grid.size(); i++)
            for (int j = 0; j < grid[i].size(); j++)
            {
                if (grid[i][j] != '.')
                    continue;

                std::string candidates = find_candidates(grid, i, j);

                if (best_i < 0 || candidates.size() < best.size())
                {
                    best_i = i;
                    best_j = j;
                    best = candidates;
                }
            }

        if (best_i < 0)
            return true;

        for (char c : best)
        {
            std::vector<std::string> next = grid;
            next[best_i][best_j] = c;
            if (fill_grid(next))
            {
                grid = next;
                return true;
            }
        }
        return false;
    };

    fill_grid(grid);

    long cost = 0;
    
    for (int i = 0; i < grid.size(); i++)
    {
        for (int j = 0; j < grid[i].size(); j++)
        {
            if (grid[i][j] == '.' || grid[i][j] == '#')
                continue;

            cost += (1 + i + j*1000) * COST.at(grid[i][j]);
        }
    }

    std::cout << cost << "\n";
}

void parse_input()
{
    std::ifstream input(INPUT_FILE);
    std::string line;

    while (std::getline(input, line))
    {
        _input_grid.push_back(line);
    }

    input.close();
}

int main()
{
    std::cout << "Advent of Code 2026 - Day 9" << std::endl;

    parse_input();

    part1();
    part2();

    return 0;
}