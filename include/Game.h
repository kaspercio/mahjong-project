#ifndef GAME_H
#pragma once
#include <compare>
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

        std::partial_ordering operator<=>(const Tile &) const = default;

        // face value constructor using enum Value
        Tile(Suit suit, std::variant<int, Honor> value, int id)
            : m_suit{suit}, m_value{value}, m_id{id} {};
    };

    struct Player {
      public:
        std::vector<Game::Tile> players_hand;
        int players_money;

        std::partial_ordering operator<=>(const Player &) const = default;

        Player(std::vector<Game::Tile> hand, int money)
            : players_hand{hand}, players_money{money} {};

        static void pick_up(std::vector<Tile> deck) {
            if (!deck.empty()) {
                Tile picked_tile{*(deck.begin())};
                deck.erase(deck.begin());
            }
        }

      private:
        static Tile call_pung(Tile target_tile) { return target_tile; }
        static Tile call_seung(Tile target_tile);
        static std::vector<Game::Tile> discard(Player player_object,
                                               Tile target_tile) {
            for (Tile tile : player_object.players_hand) {
                if (target_tile == tile) {
                    std::erase(player_object.players_hand, tile);
                    std::cout << "Target tile: " << target_tile.m_value
                              << " discarded." << '\n';
                    return player_object.players_hand;
                } else {
                    std::cout << "Target tile: " << target_tile.m_value
                              << " not found." << '\n';
                    return player_object.players_hand;
                }
            }
        }
        static std::vector<Game::Tile> add(Player player_object,
                                           Tile target_tile) {
            player_object.players_hand.push_back(target_tile);
            return player_object.players_hand;
        }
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
    std::vector<Tile> dealDeck(std::vector<Tile> deck, std::vector<Game::Player>& players_list);
    // TODO- Implement method that outputs deck/hand to console.

  protected:
  private:
};

#endif // GAME_H
