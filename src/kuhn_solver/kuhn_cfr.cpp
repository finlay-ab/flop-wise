#include <stdexcept>
#include <iostream>
#include <string>
#include <array>
#include <utility>


enum class Card
{
    Jack,
    Queen,
    King
};

enum class Player
{
    one,
    two
};

const std::array<std::pair<Card, Card>, 6> AllHands{{
    {Card::Jack, Card::Queen}, {Card::Jack, Card::King},
    {Card::Queen, Card::Jack}, {Card::Queen, Card::King},
    {Card::King, Card::Jack}, {Card::King, Card::Queen},
}};


using History = std::string;

bool is_terminal(const History& history)
{
    return (history == "pp" || history == "pbp" || history == "pbb" || history == "bp" || history == "bb");
}

Player acting_player(const History& history)
{
    return (history.length() % 2 == 0) ? Player::one : Player::two;
} 

int payoff(const Card& p1, const Card& p2, const History& history, const Player& player){
    
    // check input is valid
    if (not is_terminal(history)){
        throw std::invalid_argument("payoff called on non-terminal history");
    }

    // get payoff from player ones perspective
    int player_one_payoff = 0;

    if (history == "bp")
    {
        player_one_payoff = 1;
    }
    else if (history == "pbp")
    {
        player_one_payoff = -1;
    }
    else{
        const int stake = (history == "pp") ? 1 : 2;
        player_one_payoff = (p1 > p2) ? stake : -stake;
    }


    // return payoff from given input 
    if (player == Player::one)
    {
        return player_one_payoff;
    }
    else
    {
        return -player_one_payoff;
    }

}

int main()
{
    std::cout << "Hello World!" << std::endl;
    return 0;
}