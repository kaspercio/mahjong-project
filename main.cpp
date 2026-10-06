#include <iostream>  // for std::cout and std::cin
#include <variant>
int main()
{
    enum class Suit {
        DRAGON,
        WIND,
        BAMBOO,
        CIRCLE,
        CHARACTER
    };
    enum class Value {
        red_dragon,
        green_dragon,
        blue_dragon,
        north_wind,
        east_wind,
        west_wind,
        south_wind
    };

    struct Tile {
        Suit m_suit;
        std::variant<int, Value> m_value;

        // face value constructor using enum Value
        Tile(Suit suit, Value value)
            : m_suit { suit },
              m_value { value }
        {
        }

        // regular value constructor
        Tile(Suit suit, int value)
            : m_suit { suit },
              m_value { value }
        {
        }
    };

    Tile first_tile { Tile(Suit::BAMBOO, 4) };

    return 0;
}
