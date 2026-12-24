#include <gtest/gtest.h>

#include <stdexcept>

#include "info_set.hpp"

TEST(InfoSetTest, ZeroActionsThrows) {
    EXPECT_THROW(InfoSet(0), std::invalid_argument);
}

TEST(InfoSetTest, ConstructorZeroInitializes) {
    const InfoSet one(1);
    ASSERT_EQ(one.regret_sum.size(), 1u);
    ASSERT_EQ(one.strategy_sum.size(), 1u);
    EXPECT_DOUBLE_EQ(one.regret_sum[0], 0.0);
    EXPECT_DOUBLE_EQ(one.strategy_sum[0], 0.0);

    const InfoSet two(2);
    ASSERT_EQ(two.regret_sum.size(), 2u);
    ASSERT_EQ(two.strategy_sum.size(), 2u);
    EXPECT_DOUBLE_EQ(two.regret_sum[0], 0.0);
    EXPECT_DOUBLE_EQ(two.regret_sum[1], 0.0);
    EXPECT_DOUBLE_EQ(two.strategy_sum[0], 0.0);
    EXPECT_DOUBLE_EQ(two.strategy_sum[1], 0.0);

    const InfoSet three(3);
    ASSERT_EQ(three.regret_sum.size(), 3u);
    ASSERT_EQ(three.strategy_sum.size(), 3u);
    EXPECT_DOUBLE_EQ(three.regret_sum[0], 0.0);
    EXPECT_DOUBLE_EQ(three.regret_sum[1], 0.0);
    EXPECT_DOUBLE_EQ(three.regret_sum[2], 0.0);
    EXPECT_DOUBLE_EQ(three.strategy_sum[0], 0.0);
    EXPECT_DOUBLE_EQ(three.strategy_sum[1], 0.0);
    EXPECT_DOUBLE_EQ(three.strategy_sum[2], 0.0);
}

TEST(InfoSetTest, SingleActionAlwaysPlaysOne) {
    InfoSet node(1);
    const auto empty_current = node.current_strategy();
    ASSERT_EQ(empty_current.size(), 1u);
    EXPECT_NEAR(empty_current[0], 1.0, 1e-9);

    const auto empty_avg = node.average_strategy();
    ASSERT_EQ(empty_avg.size(), 1u);
    EXPECT_NEAR(empty_avg[0], 1.0, 1e-9);

    node.regret_sum = {-5.0};
    const auto neg_current = node.current_strategy();
    ASSERT_EQ(neg_current.size(), 1u);
    EXPECT_NEAR(neg_current[0], 1.0, 1e-9);

    node.regret_sum = {3.0};
    node.strategy_sum = {7.0};
    const auto pos_current = node.current_strategy();
    ASSERT_EQ(pos_current.size(), 1u);
    EXPECT_NEAR(pos_current[0], 1.0, 1e-9);

    const auto pos_avg = node.average_strategy();
    ASSERT_EQ(pos_avg.size(), 1u);
    EXPECT_NEAR(pos_avg[0], 1.0, 1e-9);
}

TEST(InfoSetTest, ZeroRegretsFallBackToUniform) {
    const InfoSet two(2);
    const auto two_strategy = two.current_strategy();
    ASSERT_EQ(two_strategy.size(), 2u);
    EXPECT_NEAR(two_strategy[0], 0.5, 1e-9);
    EXPECT_NEAR(two_strategy[1], 0.5, 1e-9);

    const InfoSet three(3);
    const auto three_strategy = three.current_strategy();
    ASSERT_EQ(three_strategy.size(), 3u);
    EXPECT_NEAR(three_strategy[0], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_strategy[1], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_strategy[2], 1.0 / 3.0, 1e-9);
}

TEST(InfoSetTest, AllNegativeRegretsFallBackToUniform) {
    InfoSet two(2);
    two.regret_sum = {-2.0, -5.0};
    const auto two_strategy = two.current_strategy();
    ASSERT_EQ(two_strategy.size(), 2u);
    EXPECT_NEAR(two_strategy[0], 0.5, 1e-9);
    EXPECT_NEAR(two_strategy[1], 0.5, 1e-9);

    InfoSet three(3);
    three.regret_sum = {-1.0, -2.0, -5.0};
    const auto three_strategy = three.current_strategy();
    ASSERT_EQ(three_strategy.size(), 3u);
    EXPECT_NEAR(three_strategy[0], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_strategy[1], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_strategy[2], 1.0 / 3.0, 1e-9);
}

TEST(InfoSetTest, MixedRegretsClampNegativeToZero) {
    InfoSet two(2);
    two.regret_sum = {-1.0, 3.0};
    const auto two_strategy = two.current_strategy();
    ASSERT_EQ(two_strategy.size(), 2u);
    EXPECT_NEAR(two_strategy[0], 0.0, 1e-9);
    EXPECT_NEAR(two_strategy[1], 1.0, 1e-9);

    InfoSet two_non_positive(2);
    two_non_positive.regret_sum = {-2.0, 0.0};
    const auto np_strategy = two_non_positive.current_strategy();
    ASSERT_EQ(np_strategy.size(), 2u);
    EXPECT_NEAR(np_strategy[0], 0.5, 1e-9);
    EXPECT_NEAR(np_strategy[1], 0.5, 1e-9);

    InfoSet three(3);
    three.regret_sum = {-1.0, 2.0, 6.0};
    const auto three_strategy = three.current_strategy();
    ASSERT_EQ(three_strategy.size(), 3u);
    EXPECT_NEAR(three_strategy[0], 0.0, 1e-9);
    EXPECT_NEAR(three_strategy[1], 0.25, 1e-9);
    EXPECT_NEAR(three_strategy[2], 0.75, 1e-9);

    InfoSet three_non_positive(3);
    three_non_positive.regret_sum = {-1.0, -0.5, 0.0};
    const auto three_np_strategy = three_non_positive.current_strategy();
    ASSERT_EQ(three_np_strategy.size(), 3u);
    EXPECT_NEAR(three_np_strategy[0], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_np_strategy[1], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(three_np_strategy[2], 1.0 / 3.0, 1e-9);
}

TEST(InfoSetTest, PositiveRegretsNormalize) {
    InfoSet two(2);
    two.regret_sum = {1.0, 3.0};
    const auto two_strategy = two.current_strategy();
    ASSERT_EQ(two_strategy.size(), 2u);
    EXPECT_NEAR(two_strategy[0], 0.25, 1e-9);
    EXPECT_NEAR(two_strategy[1], 0.75, 1e-9);

    InfoSet three(3);
    three.regret_sum = {1.0, 2.0, 5.0};
    const auto three_strategy = three.current_strategy();
    ASSERT_EQ(three_strategy.size(), 3u);
    EXPECT_NEAR(three_strategy[0], 0.125, 1e-9);
    EXPECT_NEAR(three_strategy[1], 0.25, 1e-9);
    EXPECT_NEAR(three_strategy[2], 0.625, 1e-9);
}

TEST(InfoSetTest, AverageStrategyZeroAndPositive) {
    const InfoSet empty_two(2);
    const auto empty_two_avg = empty_two.average_strategy();
    ASSERT_EQ(empty_two_avg.size(), 2u);
    EXPECT_NEAR(empty_two_avg[0], 0.5, 1e-9);
    EXPECT_NEAR(empty_two_avg[1], 0.5, 1e-9);

    InfoSet filled_two(2);
    filled_two.strategy_sum = {1.0, 3.0};
    const auto filled_two_avg = filled_two.average_strategy();
    ASSERT_EQ(filled_two_avg.size(), 2u);
    EXPECT_NEAR(filled_two_avg[0], 0.25, 1e-9);
    EXPECT_NEAR(filled_two_avg[1], 0.75, 1e-9);

    const InfoSet empty_three(3);
    const auto empty_three_avg = empty_three.average_strategy();
    ASSERT_EQ(empty_three_avg.size(), 3u);
    EXPECT_NEAR(empty_three_avg[0], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(empty_three_avg[1], 1.0 / 3.0, 1e-9);
    EXPECT_NEAR(empty_three_avg[2], 1.0 / 3.0, 1e-9);

    InfoSet filled_three(3);
    filled_three.strategy_sum = {2.0, 3.0, 5.0};
    const auto filled_three_avg = filled_three.average_strategy();
    ASSERT_EQ(filled_three_avg.size(), 3u);
    EXPECT_NEAR(filled_three_avg[0], 0.2, 1e-9);
    EXPECT_NEAR(filled_three_avg[1], 0.3, 1e-9);
    EXPECT_NEAR(filled_three_avg[2], 0.5, 1e-9);
}

TEST(InfoSetTest, ClearedVectorsReturnEmpty) {
    InfoSet node(2);
    node.regret_sum.clear();
    node.strategy_sum.clear();
    EXPECT_TRUE(node.current_strategy().empty());
    EXPECT_TRUE(node.average_strategy().empty());
}