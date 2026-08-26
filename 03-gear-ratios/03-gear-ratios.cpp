#include "../include/grid.hpp"
#include <_ctype.h>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

bool isValid(Grid& grid, Position start) {
    for (Position pos = start; pos.x < grid.width() && isdigit(grid[pos]); ++pos.x) {
        for (Position adj : pos.neighbors8()) {
            if (!grid.inBounds(adj)) continue;
            char c = grid[adj];
            if (c != '.' && !isdigit(c)) {
                return true;
            }
        }
    }
    return false;
}

int readNumber(Grid& grid, Grid::iterator& it) {
    std::string s;
    for (int y = it->y; it->y == y && isnumber(grid[*it]); ++it) {
        s.push_back(grid[*it]);
    }
    return atoi(s.c_str());
}

void skipNumber(Grid& grid, Grid::iterator& it) {
    for (int y = it->y; it->y == y && isnumber(grid[*it]); ++it)
        ;
}

int part1(Grid& grid) {
    int result = 0;
    for (Grid::iterator it = grid.begin(); it != grid.end();) {
        if (isdigit(grid[*it])) {
            if (isValid(grid, *it)) {
                result += readNumber(grid, it);
            } else {
                skipNumber(grid, it);
            }
        } else {
            ++it;
        }
    }
    return result;
}

int scanNumber(Grid& grid, Grid::iterator& it, std::set<int>& localGears) {
    std::string s;
    for (int y = it->y; it->y == y && isnumber(grid[*it]); ++it) {
        s.push_back(grid[*it]);
        for (Position adj : it->neighbors8()) {
            if (grid.inBounds(adj) && grid[adj] == '*') {
                localGears.insert(grid.index(adj));
            }
        }
    }
    return atoi(s.c_str());
}

std::map<int, std::vector<int>> makeGears(Grid& grid) {
    std::map<int, std::vector<int>> gears;
    for (Grid::iterator it = grid.begin(); it != grid.end();) {
        if (isdigit(grid[*it])) {
            std::set<int> localGears;
            int x = scanNumber(grid, it, localGears);
            for (int gear : localGears) {
                gears[gear].push_back(x);
            }
        } else {
            ++it;
        }
    }
    return gears;
}

int part2(Grid& grid) {
    auto gears = makeGears(grid);
    int result = 0;
    for (auto [_, nums] : gears) {
        if (nums.size() == 2) {
            result += nums[0] * nums[1];
        }
    }
    return result;
}

int main() {
    Grid input;
    std::cin >> input;
    std::cout << "Part 1: " << part1(input) << '\n'; // 512794
    std::cout << "Part 2: " << part2(input) << '\n'; // 67779080
}
