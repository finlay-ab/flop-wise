#include "info_set.hpp"

#include <algorithm>
#include <stdexcept>


std::array<double, 2> InfoSet::current_strategy() const
{
    const double total = std::max(0.0, regret_sum[0]) + std::max(0.0, regret_sum[1]);

    if (total > 0.0)
    {
        return {std::max(0.0, regret_sum[0]) / total, std::max(0.0, regret_sum[1]) / total};
    }
    return {0.5, 0.5};
}


std::array<double, 2> InfoSet::average_strategy() const
{

    const double total = strategy_sum[0] + strategy_sum[1];
    if (total > 0.0)
    {
        return {strategy_sum[0] / total, strategy_sum[1] / total};
    }
    return {0.5, 0.5};
}
