#ifndef GAME_H

#pragma once
#include <compare>
#include <iostream>
#include <variant>
#include <vector>
#include <optional>
#include <functional>

class Game {
  public:
    enum class DeckType { GAME_DECK, DISCARD_DECK };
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
    static constexpr size_t mahjongPlayers {4};

    struct Tile {
        Suit m_suit;
        std::variant<int, Honor> m_value;
        int m_id;

        Tile() = default;

        // ----- Tile Getters -----
        static const std::vector<Suit> &getAllSuits();
        static const std::vector<Honor> &getAllHonors();

        std::partial_ordering operator<=>(const Tile &) const = default;

        // face value constructor using enum Value
        Tile(Suit suit, std::variant<int, Honor> value, int id)
            : m_suit{ suit }, m_value{ value }, m_id{ id } {};
    };

    Game& game_instance_ref {*this};

    struct Player {
      public:
        Game* game;
        std::vector<Game::Tile> players_hand;
        int players_money;

        Player(Game* game_ptr, std::vector<Game::Tile> hand = {}, int money = 1000)
            : game{game_ptr}, players_hand{ hand }, players_money{ money } {};
        ~Player() = default;
        Player(const Player& player_ref) = default;
        Player& operator=(const Player& player_ref) = default;

        std::vector<Game::Tile> addToHand(Tile target_tile);
        std::vector<Game::Tile> addToHand(std::optional<Game::Tile> target_tile);
        std::vector<Game::Tile> discardFromHand(Tile target_tile);
        void printHand();

      private:
    };

    std::vector<Player> player_list_1;
    bool can_jump_in;
    std::vector<Player>::iterator current_player;
    std::vector<Player>::iterator previous_player;

    Game();
    ~Game();
    Game(const Game& game_ref);
    Game& operator=(const Game& game_ref);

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

    void buildDeck();
    std::optional<Game::Tile> call_pung();
    std::optional<Game::Tile> call_seung();
    void dealDeck(std::vector<Game::Player> &players_list);
    Tile drawFromDeck();
    void printDeck(Game::DeckType deck_type);
    void setupRound();
    void shuffleDeck();

    static std::vector<Game::Tile>& getDeck(Game::DeckType deck_type, Game& game_instance_ref);

  protected:
  private:
    std::vector<Game::Tile> discard_deck;
    void endTurn();
    std::vector<Game::Tile> game_deck;
    bool isOpponentLeftOfPlayer();
};
#endif // GAME_H
