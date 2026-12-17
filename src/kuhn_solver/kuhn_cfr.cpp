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

const std::array<std::pair<Card, Card>, 6> AllHands{{
    {Card::Jack, Card::Queen},
    {Card::Jack, Card::King},
    {Card::Queen, Card::Jack},
    {Card::Queen, Card::King},
    {Card::King, Card::Jack},
    {Card::King, Card::Queen},
}};

using History = std::string;

bool is_terminal(const History &history)
{
    return (history == "pp" || history == "pbp" || history == "pbb" || history == "bp" || history == "bb");
}

Player acting_player(const History &history)
{
    return (history.length() % 2 == 0) ? Player::one : Player::two;
}

int payoff(const Card &p1, const Card &p2, const History &history, const Player &player)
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

struct InfoSet
{
    std::array<double, 2> regret_sum{0.0, 0.0}; // [0] = Pass, [1] = Bet
    std::array<double, 2> strategy_sum{0.0, 0.0};

    // turn positive regrets into probabilities
    // i.e if both are negative return 0.5 else return noramalied posatives
    std::array<double, 2> current_strategy() const
    {
        const double total = std::max(0.0, regret_sum[0]) + std::max(0.0, regret_sum[1]);

        if (total > 0.0)
        {
            return {std::max(0.0, regret_sum[0]) / total, std::max(0.0, regret_sum[1]) / total};
        }
        return {0.5, 0.5};
    }

    // normalise strategy to sum to 1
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

double cfr(std::map<std::string, InfoSet> &nodes, const Card &player_one_card, const Card &player_two_card, const History &history, double p1_reach, double p2_reach)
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
            action_values[action] = cfr(nodes, player_one_card, player_two_card, next_history, p1_reach * strategy[action], p2_reach);
        }
        else
        {
            action_values[action] = cfr(nodes, player_one_card, player_two_card, next_history, p1_reach, p2_reach * strategy[action]);
        }
    }

    const double node_value = strategy[0] * action_values[0] + strategy[1] * action_values[1];
    const double player_sign = (player == Player::one) ? 1.0 : -1.0;
    const double opp_reach = (1.0 / 6.0) * ((player == Player::one) ? p2_reach : p1_reach);
    const double my_reach = (player == Player::one) ? p1_reach : p2_reach;

    for (int action = 0; action < 2; ++action)
    {
        const double regret = player_sign * (action_values[action] - node_value);
        node.regret_sum[action] += opp_reach * regret;
        node.strategy_sum[action] += my_reach * strategy[action];
    }

    return node_value;
}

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
    // sets dp to 4
    std::cout << std::fixed << std::setprecision(4);
    
    std::cout << "Nodes: " << nodes.size() << '\n';
    std::cout << std::fixed << std::setprecision(4);
    for (const auto& [key, node] : nodes) {
        const auto [pass_p, bet_p] = node.average_strategy();
        std::cout << key << ' ' << pass_p << ' ' << bet_p << '\n';
    }


    return 0;
}