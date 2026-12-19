#pragma once

#include <array>
#include <map>
#include <string>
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

/**
 * @brief Stores each hand varation
 */
inline constexpr std::array<std::pair<Card, Card>, 6> AllHands{{
    {Card::Jack, Card::Queen},
    {Card::Jack, Card::King},
    {Card::Queen, Card::Jack},
    {Card::Queen, Card::King},
    {Card::King, Card::Jack},
    {Card::King, Card::Queen},
}};

using History = std::string;

/**
 * @brief Computes if a given history is Terminal i.e there is no more valid moves left to make. 
 * @param history   Action sequence so far
 * @return True/ False: True when history is terminal. 
 */
bool is_terminal(const History &history);

/**
 * @brief Computes which player is next to play from a given history
 * @param history   Action sequence so far
 * @return The next player, Player::one or Player::two
 */
Player acting_player(const History &history);

/**
 * @brief Computres the chip payoff at a terminal kuhn poker state
 * 
 * @param player_one_card player 1s private card
 * @param player_two_card player 2s private card
 * @param history Action sequence so far 
 * @param player Players whose gain or loss is returned
 * 
 * @return Net chip gain or loss for @p player 
 * @throws std::invalid_argument if @p history is not terminal
 * 
 */
int payoff(const Card &player_one_card, const Card &player_two_card, const History &history, const Player &player);

/**
 * @brief concatanates the given card with the history
 * @param card A given users card 
 * @param history  Action sequence so far
 * @return a string containing the infoset card + history 
 */
std::string make_infoset_key(const Card &card, const History &history);

/**
 * @brief a record of past regret and weighted past stragagies
 * 
 * @note Action indicies: [0] = Pass, [1] = Bet 
 */
struct InfoSet
{
    std::array<double, 2> regret_sum{0.0, 0.0}; // [0] = Pass, [1] = Bet
    std::array<double, 2> strategy_sum{0.0, 0.0};

    /**
     * @brief turn positive regrets into probabilities by normalising them
     * @return noramalied regrets
     * @note if both regrets are negative, return 0.5 
     */
    std::array<double, 2> current_strategy() const;

    /**
     * @brief computes the normalised stratagy from given stragagy 
     * @return <double,2> normalised stratagy 
     * @note returns 0.5,0.5  when total stratagy is less then 0
     */
    std::array<double, 2> average_strategy() const;
};


/**
 * @brief A Vannila CFR solver that when called itteratevely attempts to compute nashs equilibrim 
 * 
 * @param[in,out] nodes map of infosets for for past calcuations of regret and stratagy  
 * @param player_one_card player 1's private card
 * @param player_two_card player 2's private card
 * @param history Action sequence so far
 * @param player_one_reach Probablity of reaching @p history due to player 1's action alone [0, 1]
 * @param player_two_reach Probablity of reaching @p history due to player 2's action alone [0, 1]
 * 
 * @return double representing the expected payoff/ return of the current stratagies from player 1's perspective
 */
double cfr(std::map<std::string, InfoSet> &nodes, const Card &player_one_card, const Card &player_two_card, const History &history, double player_one_reach, double player_two_reach);
