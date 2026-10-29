#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;

    std::vector<Game::Tile> deck_1;

    std::vector<Game::Player> player_list_1;

    player_list_1.reserve(4);

    for (size_t i = 0; i < 4; i++) {
        player_list_1.emplace_back();
    }

    Game::Player &player_1_ref{player_list_1[0]};
    //    Game::Player& player_2_ref{player_list_1[1]};
    //    Game::Player& player_3_ref{player_list_1[2]};
    //    Game::Player& player_4_ref{player_list_1[3]};

    deck_1 = game_instance.buildDeck(deck_1);
    deck_1 = game_instance.shuffleDeck(deck_1);

    deck_1 = game_instance.dealDeck(deck_1, player_list_1);

    if (deck_1.empty()) {
        return 1;
    }

    Game::Tile picked_up_tile{player_1_ref.pick_up(deck_1)};
    player_1_ref.add(picked_up_tile);

    return 0;
}
