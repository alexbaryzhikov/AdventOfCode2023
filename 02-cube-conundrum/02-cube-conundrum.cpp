#include <algorithm>
#include <iostream>
#include <istream>
#include <sstream>
#include <string>
#include <vector>

struct Sample {
    int r, g, b;

    friend std::istream& operator>>(std::istream& is, Sample& sample) {
        std::string s;
        while (std::getline(is, s, ',')) {
            std::istringstream ss(s);
            std::string color;
            int num;
            ss >> num >> color;
            if (color == "red") {
                sample.r = num;
            } else if (color == "green") {
                sample.g = num;
            } else if (color == "blue") {
                sample.b = num;
            }
        }
        return is;
    }
};

struct Game {
    int id;
    std::vector<Sample> samples;

    friend std::istream& operator>>(std::istream& is, Game& game) {
        std::string s;
        char c;
        is >> s >> game.id >> c;
        while (std::getline(is, s, ';')) {
            std::istringstream ss(s);
            game.samples.emplace_back();
            ss >> game.samples.back();
        }
        return is;
    }
};

int part1(std::vector<Game> input) {
    int result = 0;
    for (Game& game : input) {
        bool valid = true;
        for (Sample sample : game.samples) {
            if (sample.r > 12 || sample.g > 13 || sample.b > 14) {
                valid = false;
                break;
            }
        }
        if (valid) result += game.id;
    }
    return result;
}

int part2(std::vector<Game> input) {
    int result = 0;
    for (Game& game : input) {
        Sample min = {0, 0, 0};
        for (Sample sample : game.samples) {
            min.r = std::max(min.r, sample.r);
            min.g = std::max(min.g, sample.g);
            min.b = std::max(min.b, sample.b);
        }
        result += min.r * min.g * min.b;
    }
    return result;
}

int main() {
    std::vector<Game> input;
    for (std::string s; std::getline(std::cin, s);) {
        std::istringstream ss(s);
        input.emplace_back();
        ss >> input.back();
    }
    std::cout << "Part 1: " << part1(input) << '\n'; // 1734
    std::cout << "Part 2: " << part2(input) << '\n'; // 70387
}
