#ifndef GRID_HPP
#define GRID_HPP

#include <iostream>
#include <vector>

#include "position.hpp"

struct Grid {
    std::vector<std::string> data;

    size_t width() const {
        return data.size() ? data[0].size() : 0;
    }

    size_t height() const {
        return data.size();
    }

    char operator[](Position p) const {
        return data[p.y][p.x];
    }

    char& operator[](Position p) {
        return data[p.y][p.x];
    }

    bool inBounds(Position p) const {
        return p.x >= 0 && p.x < width() && p.y >= 0 && p.y < height();
    }

    int index(Position p) const {
        return p.x + p.y * width();
    }

    class iterator {
        size_t width;
        size_t height;
        Position pos;

    public:
        using difference_type = Position;
        using value_type = Position;
        using pointer = const Position*;
        using reference = const Position&;
        using iterator_category = std::forward_iterator_tag;

        iterator(size_t _width = 0, size_t _height = 0, Position _pos = {0, 0})
            : width(_width)
            , height(_height)
            , pos(_pos) {}

        iterator& operator++() {
            if (++pos.x == width) {
                pos.x = 0;
                ++pos.y;
            }
            return *this;
        }

        iterator operator++(int) {
            iterator it = *this;
            ++(*this);
            return it;
        }

        bool operator==(const iterator o) const {
            return pos == o.pos && width == o.width && height == o.height;
        }

        bool operator!=(const iterator o) const {
            return !(*this == o);
        }

        reference operator*() const {
            return pos;
        }

        pointer operator->() const {
            return &pos;
        }
    };

    iterator begin() const {
        return iterator(width(), height());
    }

    iterator end() const {
        Position posEnd = {0, static_cast<int>(height())};
        return iterator(width(), height(), posEnd);
    }

    iterator find(char c) const {
        iterator it = begin();
        while (it != end() && (*this)[*it] != c)
            ++it;
        return it;
    }

    friend std::istream& operator>>(std::istream& is, Grid& grid) {
        grid.data.clear();
        for (std::string s; std::getline(is, s);) {
            grid.data.push_back(std::move(s));
        }
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Grid& grid) {
        for (Position pos : grid) {
            if (pos.x)
                os << ' ';
            else if (pos.y)
                os << '\n';
            os << grid[pos];
        }
        os << '\n';
        return os;
    }
};

#endif /* GRID_HPP */
