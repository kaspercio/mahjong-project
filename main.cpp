#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;

    std::vector<Game::Player>& player_list_ref {game_instance.player_list_1};

    player_list_ref.reserve(4);

    for (size_t i = 0; i < 4; i++) {
        player_list_ref.emplace_back();
    }

    game_instance.shuffleDeck();
    game_instance.dealDeck(player_list_ref);

    Game::Player& player_1_ref { player_list_ref[0]};

    player_1_ref.addToHand(game_instance.drawFromDeck());
    //work through compilation errors

    return 0;
}
