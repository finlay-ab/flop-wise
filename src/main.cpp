# include "kuhn_cfr.hpp"

#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector> 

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
        if (node.average_strategy().empty()) {
            continue;
        }   
        const auto bet = node.average_strategy();
        std::cout << key << ' ' << bet[0] << ' ' << bet[1] << '\n';
    }


    return 0;
}