#include "info_set.hpp"

#include <algorithm>
#include <stdexcept>

InfoSet::InfoSet(std::size_t number_of_actions)
{
    if (number_of_actions == 0)
    {
        throw std::invalid_argument("InfoSet requries atleast 1 action");
    }

    regret_sum.assign(number_of_actions, 0.0);
    strategy_sum.assign(number_of_actions, 0.0);
}

std::vector<double> InfoSet::current_strategy() const
{
    // check that regret_sum is not empty
    const std::size_t n = regret_sum.size();
    if (n == 0)
    {
        return {};
    }
    std::vector<double> strategy(n, 0.0);
    double total = 0.0;

    for (std::size_t i = 0; i < n; i++)
    {
        strategy[i] = std::max(0.0, regret_sum[i]);
        total += strategy[i];
    }

    if (total > 0.0)
    {
        for (double &p : strategy)
        {
            p /= total;
        }
        return strategy;
    }

    return std::vector<double>(n, 1.0 / static_cast<double>(n));
}

std::vector<double> InfoSet::average_strategy() const
{
    const std::size_t n = strategy_sum.size();
    if (n == 0)
    {
        return {};
    }

    double total = 0.0;
    for (double weight : strategy_sum)
    {
        total += weight;
    }

    if (total > 0.0)
    {
        std::vector<double> strategy(n, 0.0);
        for (std::size_t i = 0; i < n; ++i)
        {
            strategy[i] = strategy_sum[i] / total;
        }
        return strategy;
    }

    return std::vector<double>(n, 1.0 / static_cast<double>(n));
}
