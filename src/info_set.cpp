#include "info_set.hpp"

#include <algorithm>
#include <stdexcept>

// @todo Finish constructor 
InfoSet::InfoSet(std::size_t number_of_actions)
{
    if (number_of_actions < 1)
    {
        throw std::invalid_argument("InfoSet requries atleast 1 action");
    }

    regret_sum.assign(number_of_actions, 0.0);
    strategy_sum.assign(number_of_actions, 0.0);
}

std::vector<double> InfoSet::current_strategy() const
{
    const double total = std::max(0.0, regret_sum[0]) + std::max(0.0, regret_sum[1]);

    if (total > 0.0)
    {
        return {std::max(0.0, regret_sum[0]) / total, std::max(0.0, regret_sum[1]) / total};
    }
    return {0.5, 0.5};
}


std::vector<double> InfoSet::average_strategy() const
{

    const double total = strategy_sum[0] + strategy_sum[1];
    if (total > 0.0)
    {
        return {strategy_sum[0] / total, strategy_sum[1] / total};
    }
    return {0.5, 0.5};
}
