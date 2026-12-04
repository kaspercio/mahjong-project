#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;
    game_instance.setupRound();

    Game::Player& player_1_ref {game_instance.player_list_1[0]};
    Game::Player& player_2_ref {game_instance.player_list_1[1]};

    // TODO: discard some tiles from the hand to test call seung.
    Game::Tile tile_drawn_from_deck {(game_instance.drawFromDeck())};
    player_1_ref.addToHand(tile_drawn_from_deck);
    player_1_ref.discardFromHand(player_1_ref.players_hand.back());

    Game::Tile tile_drawn_from_deck_2 {(game_instance.drawFromDeck())};
    player_2_ref.addToHand(tile_drawn_from_deck_2);
    player_2_ref.discardFromHand(player_2_ref.players_hand.back());

    game_instance.printDeck(Game::DeckType::DISCARD_DECK);


    std::optional<Game::Tile> seunged_tile_optional = game_instance.call_seung();
    if (seunged_tile_optional) {
        std::cout << "Seung check" << '\n';
        Game::Tile seunged_tile {*seunged_tile_optional};
        player_1_ref.addToHand(seunged_tile);
        player_1_ref.printHand();
    }


    return 0;
}
