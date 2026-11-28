#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;
    size_t mahjongPlayers {4};

    std::vector<Game::Player>& player_list_ref {game_instance.player_list_1};

    player_list_ref.reserve(mahjongPlayers);

    for (size_t playerCounter = 0; playerCounter < mahjongPlayers; playerCounter++) {
        player_list_ref.emplace_back();
    }

    game_instance.shuffleDeck();
    game_instance.dealDeck(player_list_ref);

    Game::Player& player_1_ref {player_list_ref[0]};

    player_1_ref.addToHand(game_instance.drawFromDeck());

    return 0;
}
