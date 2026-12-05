#include "Game.h"
#include <algorithm>
#include <iostream> // for std::cout and std::cin
#include <random>
#include <ranges>
#include <variant>
#include <vector>
#include <functional>

// ---------- Game methods ----------

void Game::buildDeck() {
    game_deck.clear();
    constexpr size_t total_possible_tiles{ 144 };
    game_deck.reserve(total_possible_tiles);

    // suits making
    for (Suit suit : Game::Tile::getAllSuits()) {
        if (suit == Suit::DRAGONS || suit == Suit::WINDS) {
            continue;
        }
        for (size_t copy_number = 0; copy_number < 4; copy_number++) {
            for (size_t tile_value = 1; tile_value < 10; tile_value++) {

                Tile new_tile = Tile{ suit, static_cast<int>(tile_value),
                                      static_cast<int>(game_deck.size() + 1) };
                game_deck.push_back(new_tile);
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
                                  static_cast<int>(game_deck.size() + 1) };
            game_deck.push_back(new_tile);
        }
    }
    if (game_deck.size() >= 136) {
        std::cout << "deck built successfully." << '\n';
    }
}

std::optional<Game::Tile> Game::call_pung() {
    if (discard_deck.size() < 1 || !can_jump_in) {
        return std::nullopt;
    }

    Tile punged_tile{ discard_deck.back() };
    discard_deck.erase(discard_deck.end() - 1);
    can_jump_in = false;
    return punged_tile;
}

std::optional<Game::Tile> Game::call_seung() {
    // This never actually check if its the callers turn.
    if ((discard_deck.size() < 1 && !isOpponentLeftOfPlayer()) || !can_jump_in) {
        std::cout << "Cannot seung yet. " << '\n';
        return std::nullopt;
    }

    Tile seunged_tile{ discard_deck.back() };
    discard_deck.erase(discard_deck.end() - 1);
    can_jump_in = false;
    return seunged_tile;
}

void Game::dealDeck(std::vector<Game::Player> &players_list) {
    constexpr int tiles_needed{ 13 };
    if (!(players_list.size() == 4)) {
        std::cout << "Must pass a list of 4 players.";
        return;
    }
    for (Player &player_object : players_list) {
        player_object.players_hand = std::vector<Game::Tile>(
            game_deck.begin(), game_deck.begin() + tiles_needed);
        game_deck.erase(game_deck.begin(), game_deck.begin() + tiles_needed);
    }
}

Game::Tile Game::drawFromDeck() {
    Tile picked_tile{ *(game_deck.begin()) };
    game_deck.erase(game_deck.begin());
    return picked_tile;
}

void Game::endTurn(){
    if (current_player > player_list_1.end() - 2) {
        previous_player = player_list_1.end() - 1;
        current_player = player_list_1.begin();
    }
    else {
        previous_player = current_player;
        current_player++;
    }

}

std::vector<Game::Tile>& Game::getDeck(Game::DeckType deck_type, Game& game_instance_ref) {
    switch (deck_type) {
        case Game::DeckType::GAME_DECK: return game_instance_ref.Game::game_deck;
        case Game::DeckType::DISCARD_DECK: return game_instance_ref.Game::discard_deck;
    }
    return game_instance_ref.Game::game_deck;
}

bool Game::isOpponentLeftOfPlayer(){
    std::ptrdiff_t current_player_number {(current_player - player_list_1.begin()) + 1};
    std::ptrdiff_t previous_player_number {(previous_player - player_list_1.begin())};
    std::ptrdiff_t player_number_difference { current_player_number - previous_player_number};

    std::cout << current_player_number << " " << previous_player_number << '\n';
    if (player_number_difference == 1 || current_player_number == 1) {
        return true;
    }
    return false;
}

void Game::printDeck(Game::DeckType deck_type){
    int new_line_count {0};
    constexpr int print_block_size {8};

    if (deck_type == Game::DeckType::GAME_DECK) {
        std::cout << "Deck size: " << game_deck.size() << '\n';
        for (Game::Tile tile : game_deck) {
            std::cout << "Unique Tile Id: " << tile.m_id << " Suit: " << tile.m_suit << "Value: " << tile.m_value << '\n';
            new_line_count++;

            if (new_line_count % print_block_size == 0) {
                std::cout << '\n';
            }
        }
    }
    else {
        std::cout << "Discard deck size: " << discard_deck.size() << '\n';
        for (Game::Tile tile : discard_deck) {
            std::cout << "Unique Tile Id: " << tile.m_id << " Suit: " << tile.m_suit << "Value: " << tile.m_value << '\n';
            new_line_count++;

            if (new_line_count % print_block_size == 0) {
                std::cout << '\n';
            }
        }
    }
    std::cout << " ----- " << '\n';
};

void Game::setupRound() {
    std::vector<Game::Player>& player_list_ref {game_instance_ref.player_list_1};

    player_list_ref.reserve(Game::mahjongPlayers);

    game_instance_ref.shuffleDeck();
    game_instance_ref.dealDeck(player_list_ref);
}

void Game::shuffleDeck() {
    std::default_random_engine random_engine = std::default_random_engine{};
    std::ranges::shuffle(game_deck, random_engine);
}

// -----Game::Tile methods -----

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

std::vector<Game::Tile> Game::Player::addToHand(std::optional<Game::Tile> target_tile) {
    if (target_tile) {
        players_hand.push_back(*target_tile);
        std::cout << (*target_tile).m_id << " was seunged." << '\n';
        return players_hand;
    }
    else {
        std::cout << "Nothing added since you cannot seung yet." << '\n';
        return players_hand;
    }
}


std::vector<Game::Tile> Game::Player::discardFromHand(Tile target_tile) {
    for (Tile& tile : players_hand) {
        std::cout << tile.m_id << " was traversed." << '\n';
        if (target_tile == tile) {

            game->discard_deck.push_back(tile);

            std::erase(players_hand, tile);
            std::cout << "Target tile: " << tile.m_id
                        << " discarded." << '\n';
            game->can_jump_in = true;
            game->endTurn();
            return players_hand;
        }
    }
    std::cout << "Target tile: " << target_tile.m_id
        << " not found." << '\n';
    return players_hand;
}

void Game::Player::printHand() {
    std::ptrdiff_t current_player_number {(game->current_player - game->player_list_1.begin()) + 1};

    std::cout << "----- Player: " << current_player_number << " hand -----" << '\n' << "hand size: " << players_hand.size() << '\n';
    for (Tile& tile : players_hand) {
        std::cout << "tile id: " << tile.m_id << " Suit: " << tile.m_suit << " Value: " << tile.m_value << '\n';
    }
}
Game::Game() : game_instance_ref{*this}, player_list_1{Player(this), Player(this), Player(this), Player(this)}, can_jump_in{false}, current_player{player_list_1.begin()}, previous_player{player_list_1.end()}, discard_deck{}, game_deck{} { buildDeck(); }
Game::~Game() { };
