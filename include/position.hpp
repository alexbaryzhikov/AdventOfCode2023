#ifndef POSITION_HPP
#define POSITION_HPP

#include <iostream>
#include <vector>

struct Position {
    int64_t x;
    int64_t y;

    bool operator==(Position o) const {
        return x == o.x && y == o.y;
    }

    bool operator!=(Position o) const {
        return !(*this == o);
    }

    bool operator<(Position o) const {
        return y == o.y ? x < o.x : y < o.y;
    }

    bool operator>(Position o) const {
        return y == o.y ? x > o.x : y > o.y;
    }

    Position operator+(Position o) const {
        return {x + o.x, y + o.y};
    }

    Position operator-(Position o) const {
        return {x - o.x, y - o.y};
    }

    Position operator*(int64_t k) const {
        return {x * k, y * k};
    }

    void operator+=(Position o) {
        x += o.x;
        y += o.y;
    }

    void operator-=(Position o) {
        x -= o.x;
        y -= o.y;
    }

    void operator*=(int64_t k) {
        x *= k;
        y *= k;
    }

    std::vector<Position> neighbors4() const {
        return {
            {x + 1, y},
            {x, y + 1},
            {x - 1, y},
            {x, y - 1},
        };
    }

    std::vector<Position> neighbors8() const {
        return {
            {x + 1, y},
            {x + 1, y + 1},
            {x, y + 1},
            {x - 1, y + 1},
            {x - 1, y},
            {x - 1, y - 1},
            {x, y - 1},
            {x + 1, y - 1},
        };
    }

    friend std::istream& operator>>(std::istream& is, Position& pos) {
        char c;
        is >> pos.x >> c >> pos.y;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, Position pos) {
        os << pos.x << ',' << pos.y;
        return os;
    }
};

#endif /* POSITION_HPP */
