#include "Game.h"
#include <iostream>  // for std::cout and std::cin
#include <variant>
#include <vector>



// builds deck of 3 suits, 108 tiles.
std::vector<Game::Tile> Game::buildDeck( std::vector<Game::Tile> deck )
{
    // to iterate over Suit enum
    const std::vector<Suit> all_suits = { Suit::DRAGONS, Suit::WINDS, Suit::BAMBOOS, Suit::CIRCLES, Suit::CHARACTERS };
    for (size_t i = 2; i < static_cast<size_t>(all_suits.size()); i++)
    {
        for (size_t j = 0; j < 4; j++) {
            for (size_t k = 1; k < 10; k++) {
                Suit current_suit { all_suits[i] };

                Tile new_tile = Tile{current_suit, static_cast<int>(k)};
                deck.push_back(new_tile);

                std::cout << "Tile number: " << deck.size() << "  Tile: " << k << " " << deck.back().m_suit << '\n';
            }
        }
    }
    return deck;
}


