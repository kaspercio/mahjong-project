#include "Game.h"
#include <iostream>  // for std::cout and std::cin
#include <variant>
#include <vector>
#include <algorithm>
#include <random>



// builds deck of 3 suits, 108 tiles. Now I need to build the honors.
std::vector<Game::Tile> Game::buildDeck( std::vector<Game::Tile> deck )
{
    // anything but a magic number
    Suit starting_suit {Suit::BAMBOOS};
    Suit final_suit {Suit::CHARACTERS};
//    Honor starting_honor {Honor::RED_DRAGON};
//    Honor final_honor (Honor::SOUTH_WIND);

    // suits making
    for (size_t i = static_cast<size_t>(starting_suit); i <= static_cast<size_t>(final_suit); i++){
        for (size_t j = 0; j < 4; j++) {
            for (size_t k = 1; k < 10; k++) {
                Suit current_suit { Tile::all_suits[i] };

                Tile new_tile = Tile{current_suit, static_cast<int>(k), static_cast<int>(deck.size() + 1)};
                deck.push_back(new_tile);

                std::cout << "Unique tile number: " << deck.back().m_id << "  Tile value: " << k << " " << deck.back().m_suit << '\n';
            }
        }
    }
    // honor making
    for (Honor honor : Tile::all_honors) {
        for (int j = 1; j < 5; j++) {
            Honor current_honor = honor;
            Suit current_suit {Suit::WINDS};

            if ( honor == Honor::RED_DRAGON || honor == Honor::GREEN_DRAGON || honor == Honor::WHITE_DRAGON ) {
                current_suit = Suit::DRAGONS;
            }

            Tile new_tile = Tile{current_suit, current_honor, static_cast<int>(deck.size() + 1)};
            deck.push_back(new_tile);

            std::cout << "Unique tile number: " << deck.back().m_id << "  Honor: " << deck.back().m_value << '\n';
        }
    }
    return deck;
}
std::vector<Game::Tile> Game::shuffleDeck( std::vector<Game::Tile> deck )
{
    std::default_random_engine random_engine = std::default_random_engine {};
    std::ranges::shuffle(deck, random_engine);

    return deck;
}

