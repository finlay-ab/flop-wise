#include <stdexcept>
#include <iostream>
#include <string>
#include <array>
#include <utility>
#include <map>
#include <algorithm>
#include <iomanip>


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
const std::array<std::pair<Card, Card>, 6> AllHands{{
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
bool is_terminal(const History &history)
{
    return (history == "pp" || history == "pbp" || history == "pbb" || history == "bp" || history == "bb");
}

/**
 * @brief Computes which player is next to play from a given history
 * @param history   Action sequence so far
 * @return The next player, Player::one or Player::two
 */
Player acting_player(const History &history)
{
    return (history.length() % 2 == 0) ? Player::one : Player::two;
}

/**
 * @brief Computres the chip payoff at a terminal kuhn poker state
 * 
 * @param player_one_card player 1s private card
 * @param player_two_card player 2s private card
 * @param history Action sequence so far 
 * @param player Players whose gain or loss is returned
 * 
 * @return Net chip gain or loss for @p player 
 * @throws std::invalid_argument if @p hisotry is not terminal
 * 
 */
int payoff(const Card &player_one_card, const Card &player_two_card, const History &history, const Player &player)
{

    // check input is valid
    if (not is_terminal(history))
    {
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
    else
    {
        const int stake = (history == "pp") ? 1 : 2;
        player_one_payoff = (player_one_card > player_two_card) ? stake : -stake;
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

/**
 * @brief concatanates the given card with the history
 * @param card A given users card 
 * @param history  Action sequence so far
 * @return a string containing the infoset card + history 
 */
std::string make_infoset_key(const Card &card, const History &history)
{

    std::string key;
    switch (card)
    {
    case Card::Jack:
        key += 'J';
        break;
    case Card::Queen:
        key += 'Q';
        break;
    case Card::King:
        key += 'K';
        break;
    }
    key += history;
    return key;
}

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
    std::array<double, 2> current_strategy() const
    {
        const double total = std::max(0.0, regret_sum[0]) + std::max(0.0, regret_sum[1]);

        if (total > 0.0)
        {
            return {std::max(0.0, regret_sum[0]) / total, std::max(0.0, regret_sum[1]) / total};
        }
        return {0.5, 0.5};
    }

    /**
     * @brief computes the normalised stratagy from given stragagy 
     * @return <double,2> normalised stratagy 
     * @note returns 0.5,0.5  when total stratagy is less then 0
     */
    std::array<double, 2> average_strategy() const
    {

        const double total = strategy_sum[0] + strategy_sum[1];
        if (total > 0.0)
        {
            return {strategy_sum[0] / total, strategy_sum[1] / total};
        }
        return {0.5, 0.5};
    }
};


/**
 * @brief A Vannila CFR solver that when called itteratevely attempts to compute nashs equilibrim 
 * 
 * @param[in/out] nodes map of infosets for for past calcuations of regret and stratagy  
 * @param player_one_card player 1's private card
 * @param player_two_card player 2's private card
 * @param history Action sequence so far
 * @param player_one_reach Probablity of reaching @p history due to player 1's action alone [0, 1]
 * @param player_two_reach Probablity of reaching @p history due to player 2's action alone [0, 1]
 * 
 * @return double representing the expected payoff/ return of the current stratagies from player 1's perspective
 */
double cfr(std::map<std::string, InfoSet> &nodes, const Card &player_one_card, const Card &player_two_card, const History &history, double player_one_reach, double player_two_reach)
{
    // check if terminal node

    if (is_terminal(history))
    {
        // gets the payoff from player ones perspective and returns it
        return static_cast<double>(payoff(player_one_card, player_two_card, history, Player::one));
    }

    // set up
    Player player = acting_player(history);
    Card active_card = (player == Player::one) ? player_one_card : player_two_card;
    InfoSet &node = nodes[make_infoset_key(active_card, history)];

    std::array<double, 2> strategy = node.current_strategy();
    std::array<double, 2> action_values{0.0, 0.0};

    // recurse actions
    for (int action = 0; action < 2; action++)
    {
        const char move = (action == 0) ? 'p' : 'b';
        const History next_history = history + move;

        if (player == Player::one)
        {
            action_values[action] = cfr(nodes, player_one_card, player_two_card, next_history, player_one_reach * strategy[action], player_two_reach);
        }
        else
        {
            action_values[action] = cfr(nodes, player_one_card, player_two_card, next_history, player_one_reach, player_two_reach * strategy[action]);
        }
    }

    const double node_value = strategy[0] * action_values[0] + strategy[1] * action_values[1];
    const double player_sign = (player == Player::one) ? 1.0 : -1.0;
    const double opp_reach = (1.0 / 6.0) * ((player == Player::one) ? player_two_reach : player_one_reach);
    const double my_reach = (player == Player::one) ? player_one_reach : player_two_reach;

    for (int action = 0; action < 2; ++action)
    {
        const double regret = player_sign * (action_values[action] - node_value);
        node.regret_sum[action] += opp_reach * regret;
        node.strategy_sum[action] += my_reach * strategy[action];
    }

    return node_value;
}


/**
 * @brief small procidure to test and run the cfr 
 * @todo make the running and set up of the cfr its own procudure that can be called
 */
int main()
{
    std::cout << "Kuhn Poker" << std::endl;

    std::map<std::string, InfoSet> nodes;

    for (int i = 1; i <= 100'000; i++)
    {
        for (const std::pair<Card, Card>& hand : AllHands) {
            cfr(nodes, hand.first, hand.second, "", 1.0, 1.0);
        }
    }
        
    std::cout << "Nodes: " << nodes.size() << '\n';
    std::cout << std::fixed << std::setprecision(4);
    for (const auto& [key, node] : nodes) {
        const auto [pass_p, bet_p] = node.average_strategy();
        std::cout << key << ' ' << pass_p << ' ' << bet_p << '\n';
    }


    return 0;
}