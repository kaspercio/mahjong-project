#include "Game.h"
#include <algorithm>
#include <iostream> // for std::cout and std::cin
#include <random>
#include <ranges>
#include <variant>
#include <vector>

// ---------- Game methods ----------
void Game::buildDeck() {
    games_deck.clear();
    constexpr size_t total_possible_tiles{ 144 };
    games_deck.reserve(total_possible_tiles);

    // suits making
    for (Suit suit : Game::Tile::getAllSuits()) {
        if (suit == Suit::DRAGONS || suit == Suit::WINDS) {
            continue;
        }
        for (size_t copy_number = 0; copy_number < 4; copy_number++) {
            for (size_t tile_value = 1; tile_value < 10; tile_value++) {

                Tile new_tile = Tile{ suit, static_cast<int>(tile_value),
                                      static_cast<int>(games_deck.size() + 1) };
                games_deck.push_back(new_tile);
            }
        }
    }
    // honor making
    for (Honor honor : Game::Tile::getAllHonors()) {
        for (int copy_number = 0; copy_number < 4; copy_number++) {
            Honor current_honor = honor;
            Suit current_suit{ Suit::WINDS };

            if (honor == Honor::RED_DRAGON || honor == Honor::GREEN_DRAGON ||
                honor == Honor::WHITE_DRAGON) {
                current_suit = Suit::DRAGONS;
            }

            Tile new_tile = Tile{ current_suit, current_honor,
                                  static_cast<int>(games_deck.size() + 1) };
            games_deck.push_back(new_tile);
        }
    }
    if (games_deck.size() >= 136) {
        std::cout << "deck built successfully." << '\n';
    }
}

void Game::dealDeck(std::vector<Game::Player> &players_list) {
    constexpr int tiles_needed{ 13 };
    if (!(players_list.size() == 4)) {
        std::cout << "Must pass a list of 4 players.";
        return;
    }
    for (Player &player_object : players_list) {
        player_object.players_hand = std::vector<Game::Tile>(
            games_deck.begin(), games_deck.begin() + tiles_needed);
        games_deck.erase(games_deck.begin(), games_deck.begin() + tiles_needed);
    }
}

Game::Tile Game::drawFromDeck() {
    Tile picked_tile{ *(games_deck.begin()) };
    games_deck.erase(games_deck.begin());
    return picked_tile;
}

void Game::printDeck(){
    int new_line_count {0};
    constexpr int print_block_size {8};
    std::cout << "Deck size: " << games_deck.size() << '\n';
    for (Game::Tile tile : games_deck) {
        std::cout << "Unique Tile Id: " << tile.m_id << " Suit: " << tile.m_suit << "Value: " << tile.m_value << '\n';
        new_line_count++;

        if (new_line_count % print_block_size == 0) {
            std::cout << '\n';
        }
    }
};

void Game::shuffleDeck() {
    std::default_random_engine random_engine = std::default_random_engine{};
    std::ranges::shuffle(games_deck, random_engine);
}


const std::vector<Game::Suit> &Game::Tile::getAllSuits() {
    static const std::vector<Suit> all_suits = { Suit::DRAGONS, Suit::WINDS,
                                                 Suit::BAMBOOS, Suit::CIRCLES,
                                                 Suit::CHARACTERS };
    return all_suits;
}

const std::vector<Game::Honor> &Game::Tile::getAllHonors() {
    static const std::vector<Honor> all_honors = {
        Honor::RED_DRAGON, Honor::GREEN_DRAGON, Honor::WHITE_DRAGON,
        Honor::NORTH_WIND, Honor::EAST_WIND,    Honor::WEST_WIND,
        Honor::SOUTH_WIND
    };
    return all_honors;
}

// ---------- Game::Player methods ----------

std::vector<Game::Tile> Game::Player::addToHand(Tile target_tile) {
    players_hand.push_back(target_tile);
    return players_hand;
}

std::vector<Game::Tile> Game::Player::discardFromHand(Tile target_tile) {
    for (Tile& tile : players_hand) {
        if (target_tile == tile) {

            std::erase(players_hand, tile);
            std::cout << "Target tile: " << tile.m_id
                        << " discarded." << '\n';
            return players_hand;
        } else {
            std::cout << "Target tile: " << tile.m_id
                        << " not found." << '\n';
            return players_hand;
        }
    }
    std::cout << "No change made.";
    return players_hand;
}

void Game::Player::printHand() {
    std::cout << "----- Player's hand -----" << '\n' << "hand size: " << players_hand.size() << '\n';
    for (Tile& tile : players_hand) {
        std::cout << "tile id: " << tile.m_id << " Suit: " << tile.m_suit << " Value: " << tile.m_value << '\n';
    }
}

Game::Game() : games_deck{} { buildDeck(); }
