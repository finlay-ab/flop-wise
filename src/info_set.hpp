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
    std::vector<double> regret_sum; // [0] = Pass, [1] = Bet
    std::vector<double> strategy_sum;

    /**
     * @brief Initialised zero initialised regret and stratagy
     * @param number_of_actions represents the number of legal actions at this infoset
     * @throws std::invalid_argument If @p number_of_actions is less then 1
     */
    explicit InfoSet(std::size_t number_of_actions);

    /**
     * @brief turn positive regrets into probabilities by normalising them
     * @return noramalied regrets
     * @note if both regrets are negative, return 0.5 
     */
    std::vector<double> current_strategy() const;

    /**
     * @brief computes the normalised stratagy from given stragagy 
     * @return <double,2> normalised stratagy 
     * @note returns 0.5,0.5  when total stratagy is less then 0
     */
    std::vector<double> average_strategy() const;
};
