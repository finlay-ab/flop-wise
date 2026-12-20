#include <gtest/gtest.h>

#include "info_set.hpp"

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
