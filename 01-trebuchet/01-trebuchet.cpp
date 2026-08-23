#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

int part1(std::vector<std::string>& input) {
    int result = 0;
    for (std::string& s : input) {
        auto a = std::find_if(s.begin(), s.end(), [](char c) { return isdigit(c); });
        auto b = std::find_if(s.rbegin(), s.rend(), [](char c) { return isdigit(c); });
        result += (*a - '0') * 10 + (*b - '0');
    }
    return result;
}

int get_digit(std::string_view sv) {
    static constexpr std::string_view words[] = {
        "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
    };
    for (int digit = 0; digit < 10; ++digit) {
        if (sv.starts_with(words[digit])) return digit;
    }
    return -1;
}

int digit_at(std::string_view sv, size_t i) {
    if (isdigit(sv[i])) return sv[i] - '0';
    return get_digit(sv.substr(i));
}

int part2(std::vector<std::string>& input) {
    int result = 0;
    for (std::string& s : input) {
        std::string_view sv(s);
        int a = 0;
        for (size_t i = 0; i < sv.size(); ++i) {
            if (int d = digit_at(sv, i); d != -1) {
                a = d;
                break;
            }
        }
        int b = 0;
        for (size_t i = sv.size(); i-- > 0;) {
            if (int d = digit_at(sv, i); d != -1) {
                b = d;
                break;
            }
        }
        result += a * 10 + b;
    }
    return result;
}

int main() {
    std::vector<std::string> input;
    for (std::string s; std::getline(std::cin, s);) {
        input.push_back(std::move(s));
    }
    std::cout << "Part 1: " << part1(input) << '\n'; // 55477
    std::cout << "Part 2: " << part2(input) << '\n'; // 54431
}
