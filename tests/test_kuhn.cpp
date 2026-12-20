#include <gtest/gtest.h>

#include <cmath>
#include <map>
#include <stdexcept>
#include <string>

#include "kuhn_cfr.hpp"

TEST(KuhnRulesTest, TerminalHistories) {
    EXPECT_TRUE(is_terminal("pp"));
    EXPECT_TRUE(is_terminal("pbp"));
    EXPECT_TRUE(is_terminal("pbb"));
    EXPECT_TRUE(is_terminal("bp"));
    EXPECT_TRUE(is_terminal("bb"));
}

TEST(KuhnRulesTest, NonTerminalHistories) {
    EXPECT_FALSE(is_terminal(""));
    EXPECT_FALSE(is_terminal("p"));
    EXPECT_FALSE(is_terminal("b"));
    EXPECT_FALSE(is_terminal("pb"));
}

TEST(KuhnRulesTest, ActingPlayer) {
    EXPECT_EQ(Player::one, acting_player(""));
    EXPECT_EQ(Player::two, acting_player("p"));
    EXPECT_EQ(Player::two, acting_player("b"));
    EXPECT_EQ(Player::one, acting_player("pb"));
}

TEST(KuhnRulesTest, PayoffThrowsOnNonTerminal) {
    for (const char* history : {"", "p", "b", "pb"}) {
        EXPECT_THROW(
            payoff(Card::Jack, Card::Queen, history, Player::one),
            std::invalid_argument
        );
    }
}

TEST(KuhnRulesTest, FoldPayoffsIgnoreCardsAndAreZeroSum) {
    for (const auto& [p1_card, p2_card] : AllHands) {
        EXPECT_EQ(1, payoff(p1_card, p2_card, "bp", Player::one));
        EXPECT_EQ(-1, payoff(p1_card, p2_card, "bp", Player::two));

        EXPECT_EQ(-1, payoff(p1_card, p2_card, "pbp", Player::one));
        EXPECT_EQ(1, payoff(p1_card, p2_card, "pbp", Player::two));
    }
}

TEST(KuhnRulesTest, ShowdownPayoffsAndZeroSum) {
    for (const auto& [p1_card, p2_card] : AllHands) {
        const int sign = (p1_card > p2_card) ? 1 : -1;

        EXPECT_EQ(sign * 1, payoff(p1_card, p2_card, "pp", Player::one));
        EXPECT_EQ(-sign * 1, payoff(p1_card, p2_card, "pp", Player::two));

        EXPECT_EQ(sign * 2, payoff(p1_card, p2_card, "bb", Player::one));
        EXPECT_EQ(-sign * 2, payoff(p1_card, p2_card, "bb", Player::two));

        EXPECT_EQ(sign * 2, payoff(p1_card, p2_card, "pbb", Player::one));
        EXPECT_EQ(-sign * 2, payoff(p1_card, p2_card, "pbb", Player::two));
    }
}

TEST(KuhnRulesTest, MakeInfosetKey) {
    EXPECT_EQ("J", make_infoset_key(Card::Jack, ""));
    EXPECT_EQ("Qpb", make_infoset_key(Card::Queen, "pb"));
    EXPECT_EQ("Kb", make_infoset_key(Card::King, "b"));
}

TEST(InfoSetTest, ZeroRegretsFallBackToUniform) {
    const InfoSet node{};
    const auto [pass_p, bet_p] = node.current_strategy();
    EXPECT_NEAR(pass_p, 0.5, 1e-9);
    EXPECT_NEAR(bet_p, 0.5, 1e-9);
}

TEST(InfoSetTest, AllNegativeRegretsFallBackToUniform) {
    const InfoSet node{{-2.0, -5.0}, {0.0, 0.0}};
    const auto [pass_p, bet_p] = node.current_strategy();
    EXPECT_NEAR(pass_p, 0.5, 1e-9);
    EXPECT_NEAR(bet_p, 0.5, 1e-9);
}

TEST(InfoSetTest, MixedRegretsClampNegativeToZero) {
    const InfoSet node{{-1.0, 3.0}, {0.0, 0.0}};
    const auto [pass_p, bet_p] = node.current_strategy();
    EXPECT_NEAR(pass_p, 0.0, 1e-9);
    EXPECT_NEAR(bet_p, 1.0, 1e-9);

    const InfoSet non_positive{{-2.0, 0.0}, {0.0, 0.0}};
    const auto [np_pass, np_bet] = non_positive.current_strategy();
    EXPECT_NEAR(np_pass, 0.5, 1e-9);
    EXPECT_NEAR(np_bet, 0.5, 1e-9);
}

TEST(InfoSetTest, PositiveRegretsNormalize) {
    const InfoSet node{{1.0, 3.0}, {0.0, 0.0}};
    const auto [pass_p, bet_p] = node.current_strategy();
    EXPECT_NEAR(pass_p, 0.25, 1e-9);
    EXPECT_NEAR(bet_p, 0.75, 1e-9);
}

TEST(InfoSetTest, AverageStrategyZeroAndPositive) {
    const InfoSet empty{};
    const auto [empty_pass, empty_bet] = empty.average_strategy();
    EXPECT_NEAR(empty_pass, 0.5, 1e-9);
    EXPECT_NEAR(empty_bet, 0.5, 1e-9);

    const InfoSet filled{{0.0, 0.0}, {1.0, 3.0}};
    const auto [pass_p, bet_p] = filled.average_strategy();
    EXPECT_NEAR(pass_p, 0.25, 1e-9);
    EXPECT_NEAR(bet_p, 0.75, 1e-9);
}

TEST(KuhnSolverTest, ConvergesToNashEquilibrium) {
    constexpr int kIterations = 100'000;
    std::map<std::string, InfoSet> nodes;

    for (int i = 0; i < kIterations; ++i) {
        for (const auto& [p1_card, p2_card] : AllHands) {
            cfr(nodes, p1_card, p2_card, "", 1.0, 1.0);
        }
    }

    ASSERT_EQ(12u, nodes.size());

    // Every info set must yield a valid, NaN-free probability distribution.
    for (const auto& [key, node] : nodes) {
        const auto [pass_p, bet_p] = node.average_strategy();
        EXPECT_FALSE(std::isnan(pass_p)) << "NaN pass probability at " << key;
        EXPECT_FALSE(std::isnan(bet_p)) << "NaN bet probability at " << key;
        EXPECT_NEAR(1.0, pass_p + bet_p, 1e-9) << "Does not sum to 1 at " << key;
    }

    constexpr double kTol = 0.02;
    constexpr double kCoupledTol = 0.03;

    // Forced Pass spots (~1.0 Pass)
    EXPECT_NEAR(1.0, nodes.at("Q").average_strategy()[0], kTol);
    EXPECT_NEAR(1.0, nodes.at("Qp").average_strategy()[0], kTol);
    EXPECT_NEAR(1.0, nodes.at("Jb").average_strategy()[0], kTol);
    EXPECT_NEAR(1.0, nodes.at("Jpb").average_strategy()[0], kTol);

    // Forced Bet spots (~1.0 Bet)
    EXPECT_NEAR(1.0, nodes.at("Kp").average_strategy()[1], kTol);
    EXPECT_NEAR(1.0, nodes.at("Kb").average_strategy()[1], kTol);
    EXPECT_NEAR(1.0, nodes.at("Kpb").average_strategy()[1], kTol);

    // Fixed mixed spots (~1/3 Bet)
    EXPECT_NEAR(1.0 / 3.0, nodes.at("Jp").average_strategy()[1], kTol);
    EXPECT_NEAR(1.0 / 3.0, nodes.at("Qb").average_strategy()[1], kTol);

    // Player 1 coupled Nash family: alpha in [0, 1/3]
    const double alpha = nodes.at("J").average_strategy()[1];
    EXPECT_GE(alpha, 0.0);
    EXPECT_LE(alpha, (1.0 / 3.0) + kTol);
    EXPECT_NEAR(3.0 * alpha, nodes.at("K").average_strategy()[1], kCoupledTol);
    EXPECT_NEAR(alpha + (1.0 / 3.0), nodes.at("Qpb").average_strategy()[1], kCoupledTol);
}