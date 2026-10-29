#include "Game.h"
#include <iostream>
#include <vector>

int main() {
    Game game_instance;

    std::vector<Game::Tile> deck_1;
    Game::Player player_1{};
    Game::Player player_2{};
    Game::Player player_3{};
    Game::Player player_4{};

    std::vector<Game::Player> player_list_1{player_1, player_2, player_3,
                                            player_4};

    Game::Player *const player_1_ptr{&player_list_1[0]};

    deck_1 = game_instance.buildDeck(deck_1);
    deck_1 = game_instance.shuffleDeck(deck_1);

    deck_1 = game_instance.dealDeck(deck_1, player_list_1);

    if (deck_1.empty()) {
        return 1;
    }

    Game::Tile picked_up_tile { (*player_1_ptr).pick_up(deck_1) };
    player_1.add(picked_up_tile);

    return 0;
}
