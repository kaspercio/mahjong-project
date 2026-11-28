#include "Game.h"
#include "doctest.h"

TEST_SUITE("Deck") {
    TEST_CASE("Build Deck") {
        Game game_instance;

        CHECK(Game::getDeck(Game::DeckType::GAME_DECK,
                            game_instance.game_instance_ref)
                  .size() == 136);
    }

    TEST_CASE("Deal Deck: players get 13 tiles") {
        Game game_instance;
        size_t mahjongPlayers;

        std::vector<Game::Player>& player_list_ref {game_instance.player_list_1};

        player_list_ref.reserve(4);

        for (size_t playerCounter = 0; playerCounter < mahjongPlayers; playerCounter++) {
            player_list_ref.emplace_back();
        }

        game_instance.dealDeck(player_list_ref);

        for (Game::Player player : player_list_ref) {
            CHECK(player.players_hand.size() == 13);
        }

    }
}

TEST_SUITE("Player actions") {
    TEST_CASE("Call pung") {
        Game game_instance;
    }
}
