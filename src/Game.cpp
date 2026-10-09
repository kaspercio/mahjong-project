#include "Game.h"
#include <iostream>  // for std::cout and std::cin
#include <variant>
#include <vector>



// currently builds deck, 9 of each suit so 27
std::vector<Game::Tile> Game::buildDeck( std::vector<Game::Tile> deck )
{
    // to iterate over Suit enum
    const std::vector<Suit> all_suits = { Suit::DRAGONS, Suit::WINDS, Suit::BAMBOOS, Suit::CIRCLES, Suit::CHARACTERS };
    for (size_t i = 2; i < static_cast<size_t>(all_suits.size()); i++)
    {
        for (size_t j = 1; j < 10; j++)
        {
            Suit current_suit { all_suits[i] };

            Tile new_tile = Tile{current_suit, static_cast<int>(j)};
            deck.push_back(new_tile);

            std::cout << "number: " << j << " " << deck.back().m_suit << '\n';
            std::cout << deck.size();
        }
    }
    return deck;
}


