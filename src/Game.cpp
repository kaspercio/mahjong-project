#include "Game.h"
#include <algorithm>
#include <iostream> // for std::cout and std::cin
#include <random>
#include <ranges>
#include <variant>
#include <vector>

// builds deck of 3 suits, 108 tiles.
std::vector<Game::Tile> Game::buildDeck(std::vector<Game::Tile> deck) {
    // suits making
    for (Suit suit : Tile::all_suits | std::views::drop(2)) {
        for (size_t copy_number = 0; copy_number < 4; copy_number++) {
            for (size_t tile_value = 1; tile_value < 10; tile_value++) {

                Tile new_tile = Tile{suit, static_cast<int>(tile_value),
                                     static_cast<int>(deck.size() + 1)};
                deck.push_back(new_tile);
            }
        }
    }
    // honor making
    for (Honor honor : Tile::all_honors) {
        for (int copy_number = 0; copy_number < 4; copy_number++) {
            Honor current_honor = honor;
            Suit current_suit{Suit::WINDS};

            if (honor == Honor::RED_DRAGON || honor == Honor::GREEN_DRAGON ||
                honor == Honor::WHITE_DRAGON) {
                current_suit = Suit::DRAGONS;
            }

            Tile new_tile = Tile{current_suit, current_honor,
                                 static_cast<int>(deck.size() + 1)};
            deck.push_back(new_tile);
        }
    }
    return deck;
}
std::vector<Game::Tile> Game::shuffleDeck(std::vector<Game::Tile> deck) {
    std::default_random_engine random_engine = std::default_random_engine{};
    std::ranges::shuffle(deck, random_engine);

    return deck;
}
std::vector<Game::Tile>
Game::dealDeck(std::vector<Game::Tile> deck,
               std::vector<Game::Player> &players_list) {
    int tiles_needed{13};
    if (!(players_list.size() == 4)) {
        std::cout << "Must pass a list of 4 players.";
        return deck;
    }
    for (Player &player_object : players_list) {
        player_object.players_hand =
            std::vector<Game::Tile>(deck.begin(), deck.begin() + tiles_needed);
        deck.erase(deck.begin(), deck.begin() + tiles_needed);
    }
    return deck;
}
