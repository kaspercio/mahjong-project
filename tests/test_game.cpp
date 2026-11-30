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
        game_instance.setupRound();

        for (Game::Player player : game_instance.player_list_1) {
            CHECK(player.players_hand.size() == 13);
        }

    }
}

TEST_SUITE("Player actions") {
    TEST_CASE("Add to hand") {
        Game game_instance;
        game_instance.setupRound();

        Game::Player& player_1_ref {game_instance.player_list_1[0]};

        int tile_value {3};
        Game::Suit suit {2};
        int tile_id {150};
        Game::Tile test_tile = Game::Tile{ suit, tile_value,
                                      tile_id };

        player_1_ref.addToHand(test_tile);

        Game::Tile last_tile_in_players_hand {player_1_ref.players_hand.back()};

        CHECK(last_tile_in_players_hand == test_tile);
    }

    TEST_CASE("Call pung") {
        Game game_instance;
        Game& game_instance_ref {game_instance};
        game_instance.setupRound();

        std::vector<Game::Tile>& discard_deck_ref {Game::getDeck(Game::DeckType::DISCARD_DECK, game_instance_ref)};

        // build a test tile
        int tile_value {3};
        Game::Suit suit {2};
        int tile_id {150};
        Game::Tile test_tile = Game::Tile{ suit, tile_value, tile_id };

        discard_deck_ref.push_back(test_tile);

        Game::Tile recently_discarded_tile {discard_deck_ref.back()};

        std::optional<Game::Tile> punged_test_tile = game_instance.call_pung();

        //identify the tile that'll get punged and assert that call_pung() returns that tile.
        CHECK(punged_test_tile == recently_discarded_tile);


    }
}
