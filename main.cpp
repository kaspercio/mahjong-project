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

    player_1_ref.printHand();

    player_1_ref.addToHand(game_instance.drawFromDeck());

    player_1_ref.printHand();

    player_1_ref.discardFromHand(player_1_ref.players_hand[0]);

    player_1_ref.printHand();

    //Add and discard hand methods done
    // discard from hand signature has been changed no longer const and no player ref param. print hand

    return 0;
}
