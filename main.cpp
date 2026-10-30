#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;

    std::vector<Game::Player> player_list_1;

    player_list_1.reserve(4);

    for (size_t i = 0; i < 4; i++) {
        player_list_1.emplace_back();
    }

    return 0;
}
