#ifndef GAME_H
#pragma once
#include <iostream>
#include <vector>
#include <variant>
#define GAME_H

class Game
{
    public:
    enum class Suit
    {
        DRAGONS,
        WINDS,
        BAMBOOS,
        CIRCLES,
        CHARACTERS
    };
    enum class Value
    {
        red_dragon = 10,
        green_dragon,
        blue_dragon,
        north_wind,
        east_wind,
        west_wind,
        south_wind
    };

    struct Tile
    {
        Suit m_suit;
        std::variant<int, Value> m_value;

        // face value constructor using enum Value
        Tile(Suit suit, std::variant<int, Value> value)
            : m_suit { suit },
              m_value { value }
        {
        }
    };

    friend std::ostream& operator<<(std::ostream& os, const Suit& suit)
    {
        switch (suit)
        {
        case Suit::DRAGONS:    os << "Dragons "; break;
        case Suit::WINDS:      os << "Winds"; break;
        case Suit::BAMBOOS:    os << "Bamboos "; break;
        case Suit::CIRCLES:    os << "Circles "; break;
        case Suit::CHARACTERS: os << "Characters "; break;
        }
        return os;
    }
    std::vector<Tile> buildDeck( std::vector<Tile> deck );

    protected:

    private:
};

#endif // GAME_H
