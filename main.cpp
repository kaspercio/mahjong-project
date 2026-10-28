#include "Game.h"
#include <iostream>
#include <vector>

int main() {
    Game game_instance;

    std::vector<Game::Tile> deck_1;
    Game::Player player_1({}, 1000);
    Game::Player player_2({}, 1000);
    Game::Player player_3({}, 1000);
    Game::Player player_4({}, 1000);
    std::vector<Game::Player> player_list_1{ player_1, player_2, player_3, player_4 };

    deck_1 = game_instance.buildDeck(deck_1);
    deck_1 = game_instance.shuffleDeck(deck_1);

    deck_1 = game_instance.dealDeck(deck_1, player_list_1);

    return 0;
}
