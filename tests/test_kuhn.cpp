#include <gtest/gtest.h>
#include <stdexcept>
#include "kuhn_cfr.hpp"

TEST(KuhnRulesTest, TerminalHistories) {
    EXPECT_TRUE(is_terminal("pp"));
    EXPECT_TRUE(is_terminal("pbp"));
    EXPECT_TRUE(is_terminal("pbb"));
}

TEST(KuhnRulesTest, NonTerminalHistories) {
    EXPECT_FALSE(is_terminal("pb"));
    EXPECT_FALSE(is_terminal(""));
    EXPECT_FALSE(is_terminal("p"));
    EXPECT_FALSE(is_terminal("b"));
}


TEST(KuhnRulesTest, PayoffThrowsOnNonTerminal) {
    EXPECT_THROW(
        payoff(Card::Jack, Card::Queen, "pb", Player::one),
        std::invalid_argument
    );
}

TEST(InfoSetTest, ZeroRegretsFallBackToUniform) {
    const InfoSet node{};
    const auto [pass_p, bet_p] = node.current_strategy();
    EXPECT_NEAR(pass_p, 0.5, 1e-9);
    EXPECT_NEAR(bet_p,  0.5, 1e-9);
} 