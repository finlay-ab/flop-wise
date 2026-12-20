# pragma once

#include <cstddef>
#include <vector>
#include <array>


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
