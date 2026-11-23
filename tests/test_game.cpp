#include "Game.h"
#include "doctest.h"

TEST_SUITE("Deck") {
    // If it does have each required tile, then by definition there will be 136 tiles which isn't necessarily true the other way around.
    TEST_CASE("Build Deck: TODO refactor this to check that each tile that should exist, does.") {
        Game game_instance;

        CHECK(Game::getDeck(Game::DeckType::GAME_DECK,
                            game_instance.game_instance_ref)
                  .size() == 136);
    }

    TEST_CASE("Deal Deck: players get 13 tiles") {
        Game game_instance;

        std::vector<Game::Player>& player_list_ref {game_instance.player_list_1};

        player_list_ref.reserve(4);

        for (size_t i = 0; i < 4; i++) {
            player_list_ref.emplace_back();
        }

        game_instance.dealDeck(player_list_ref);

        for (Game::Player player : player_list_ref) {
            CHECK(player.players_hand.size() == 13);
        }

    }
}
