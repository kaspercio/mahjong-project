#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;
    game_instance.setupRound();

    Game::Player& player_1_ref {game_instance.player_list_1[0]};

    Game::Tile target_tile {(game_instance.drawFromDeck())};
    player_1_ref.addToHand(target_tile);

    return 0;
}
