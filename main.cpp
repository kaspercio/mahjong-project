#include "Game.h"
#include <functional>
#include <iostream>
#include <vector>

int main() {
    Game game_instance;
    game_instance.setupRound();

    Game::Player& player_1_ref {game_instance.player_list_1[0]};
    Game::Player& player_2_ref {game_instance.player_list_1[1]};

    Game::Tile tile_drawn_from_deck {(game_instance.drawFromDeck())};
    player_1_ref.addToHand(tile_drawn_from_deck);
    player_1_ref.discardFromHand(player_1_ref.players_hand.back());

    Game::Tile tile_drawn_from_deck_2 {(game_instance.drawFromDeck())};
    player_2_ref.addToHand(tile_drawn_from_deck_2);
    player_2_ref.discardFromHand(player_2_ref.players_hand.back());

    Game::Tile tile_drawn_from_deck_3 {(game_instance.drawFromDeck())};
    player_2_ref.addToHand(tile_drawn_from_deck_3);
    player_2_ref.discardFromHand(player_2_ref.players_hand.back());

    player_1_ref.addToHand(game_instance.call_seung());
    player_1_ref.addToHand(game_instance.call_seung());

    return 0;
}
