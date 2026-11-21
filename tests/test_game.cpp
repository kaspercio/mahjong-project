#include "Game.h"
#include "doctest.h"

TEST_SUITE("Deck") {
    TEST_CASE("Build Deck") {
        Game game_instance;

        CHECK(Game::getDeck(Game::DeckType::GAME_DECK,
                            game_instance.game_instance_ref)
                  .size() == 136);
    }
}
