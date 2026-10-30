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

    game_instance.shuffleDeck();
    game_instance.dealDeck(player_list_1);

    Game::Player& player_1_ref { player_list_1[0]};

    for (Game::Tile tile : player_1_ref.players_hand) {
        std::cout << "Unqiue id: " << tile.m_id << '\n';
    }

    return 0;
}
