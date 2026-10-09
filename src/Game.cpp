#include "Game.h"
#include <iostream>  // for std::cout and std::cin
#include <variant>
#include <vector>

enum class Suit {
    DRAGON,
    WIND,
    BAMBOO,
    CIRCLE,
    CHARACTER
};
enum class Value {
    red_dragon = 10,
    green_dragon,
    blue_dragon,
    north_wind,
    east_wind,
    west_wind,
    south_wind
};

const std::vector<Suit> all_suits = { Suit::DRAGON, Suit::WIND, Suit::BAMBOO, Suit::CIRCLE, Suit::CHARACTER };

struct Tile {
    Suit m_suit;
    std::variant<int, Value> m_value;

    // face value constructor using enum Value
    Tile(Suit suit, std::variant<int, Value> value)
        : m_suit { suit },
            m_value { value }
    {
    }
};

// implement this, how am I going to iterate over an enum?
std::vector<Tile> buildDeck() {
    std::vector<Tile> deck;
    for (size_t i = 2; i < static_cast<size_t>(all_suits.size()); i++) {
        for (size_t j = 1; j < 10; j++) {
            Suit current_suit { all_suits[i] };

            deck[i * j] = Tile{current_suit, static_cast<int>(j)};
        }
    }
}


