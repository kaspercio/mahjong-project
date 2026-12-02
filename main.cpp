#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;
    game_instance.setupRound();

    Game::Player& player_1_ref {game_instance.player_list_1[0]};

    // TODO: discard some tiles from the hand to test call seung.
    Game::Tile tile_drawn_from_deck {(game_instance.drawFromDeck())};
    player_1_ref.addToHand(tile_drawn_from_deck);
    player_1_ref.discardFromHand(player_1_ref.players_hand.back());
    player_1_ref.discardFromHand(player_1_ref.players_hand.back());
    player_1_ref.discardFromHand(player_1_ref.players_hand.back());

    std::optional<Game::Tile> seunged_tile_optional = game_instance.call_seung();
    if (seunged_tile_optional) {
        Game::Tile seunged_tile {*seunged_tile_optional};
        player_1_ref.addToHand(seunged_tile);
    }
    player_1_ref.printHand();


    return 0;
}
