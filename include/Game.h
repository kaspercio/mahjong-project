#ifndef GAME_H
#pragma once
#include <iostream>
#include <variant>
#include <vector>
#define GAME_H

class Game {
  public:
    enum class Suit { DRAGONS = 0, WINDS, BAMBOOS, CIRCLES, CHARACTERS };
    enum class Honor {
        RED_DRAGON = 10,
        GREEN_DRAGON,
        WHITE_DRAGON,
        NORTH_WIND,
        EAST_WIND,
        WEST_WIND,
        SOUTH_WIND
    };

    struct Tile {
        Suit m_suit;
        std::variant<int, Honor> m_value;
        int m_id;
        // to iterate over Suit enum and Honor
        inline static const std::vector<Suit> all_suits = {
            Suit::DRAGONS, Suit::WINDS, Suit::BAMBOOS, Suit::CIRCLES,
            Suit::CHARACTERS};
        inline static const std::vector<Honor> all_honors = {
            Honor::RED_DRAGON, Honor::GREEN_DRAGON, Honor::WHITE_DRAGON,
            Honor::NORTH_WIND, Honor::EAST_WIND,    Honor::WEST_WIND,
            Honor::SOUTH_WIND};

        // face value constructor using enum Value
        Tile(Suit suit, std::variant<int, Honor> value, int id)
            : m_suit{suit}, m_value{value}, m_id{id} {}
    };

    friend std::ostream &operator<<(std::ostream &os, const Suit &suit) {
        switch (suit) {
        case Suit::DRAGONS:
            os << "Dragons ";
            break;
        case Suit::WINDS:
            os << "Winds ";
            break;
        case Suit::BAMBOOS:
            os << "Bamboos ";
            break;
        case Suit::CIRCLES:
            os << "Circles ";
            break;
        case Suit::CHARACTERS:
            os << "Characters ";
            break;
        }
        return os;
    }

    friend std::ostream &operator<<(std::ostream &os,
                                    const std::variant<int, Honor> &honor) {
        if (const Honor *honor_ptr = std::get_if<Honor>(&honor)) {
            switch (*honor_ptr) {
            case Honor::RED_DRAGON:
                os << "Red Dragon ";
                break;
            case Honor::GREEN_DRAGON:
                os << "Green Dragon ";
                break;
            case Honor::WHITE_DRAGON:
                os << "White Dragon ";
                break;
            case Honor::NORTH_WIND:
                os << "North Wind ";
                break;
            case Honor::EAST_WIND:
                os << "East Wind ";
                break;
            case Honor::WEST_WIND:
                os << "West Wind ";
                break;
            case Honor::SOUTH_WIND:
                os << "South Wind ";
                break;
            }
        } else if (const int *int_ptr = std::get_if<int>(&honor)) {
            // Handles the alternative case when the variant holds an int
            os << *int_ptr;
        }
        return os;
    }
    std::vector<Tile> buildDeck(std::vector<Tile> deck);
    std::vector<Tile> shuffleDeck(std::vector<Tile> deck);

  protected:
  private:
};

#endif // GAME_H
