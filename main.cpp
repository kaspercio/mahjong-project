#include <iostream>
#include "Game.h"
#include <vector>

int main()
{
    Game game_instance;

    std::vector<Game::Tile> deck_1;

    deck_1 = game_instance.buildDeck(deck_1);
    deck_1 = game_instance.shuffleDeck(deck_1);

    return 0;
}
