#include <iostream>
#include <istream>
#include <set>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

struct Card {
    std::set<int> winning;
    std::vector<int> available;

    friend std::istream& operator>>(std::istream& is, Card& card) {
        if (std::string s; std::getline(is, s)) {
            size_t start = s.find(':') + 1;
            size_t split = s.find('|');
            std::string s0 = s.substr(start, split);
            std::string s1 = s.substr(split + 1);
            std::stringstream ss0(s0);
            std::stringstream ss1(s1);
            int x;
            while (ss0 >> x) card.winning.insert(x);
            while (ss1 >> x) card.available.push_back(x);
        }
        return is;
    }
};

int matchCount(Card& card) {
    int count = 0;
    for (int i : card.available) {
        count += card.winning.count(i);
    }
    return count;
}

int cardWorth(Card& card) {
    int n = matchCount(card);
    return n == 0 ? 0 : 1 << (n - 1);
}

int part1(std::vector<Card> cards) {
    int result = 0;
    for (Card& card : cards) {
        result += cardWorth(card);
    }
    return result;
}

int part2(std::vector<Card> cards) {
    std::vector<int> cardCount(cards.size(), 1);
    for (int i = 0; i < cards.size(); ++i) {
        int n = matchCount(cards[i]);
        int begin = i + 1;
        int end = std::min(int(cards.size()), i + 1 + n);
        for (int j = begin; j < end; ++j) {
            cardCount[j] += cardCount[i];
        }
    }
    
    int result = 0;
    for (int n : cardCount) {
        result += n;
    }
    return result;
}

int main() {
    std::vector<Card> cards;
    for (Card card; std::cin >> card;) cards.push_back(std::move(card));
    std::cout << "Part 1: " << part1(cards) << '\n'; // 20667
    std::cout << "Part 2: " << part2(cards) << '\n'; // 5833065
}
