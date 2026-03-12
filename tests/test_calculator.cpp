#include <gtest/gtest.h>

#include "calculator.hpp"

// Test addition
TEST(AdditionTest, HandlesPositiveNumbers) { EXPECT_EQ(add(2, 1), 3); }

TEST(AdditionTest, HandlesNegativeNumbers) { EXPECT_EQ(add(-2, -1), -3); }

TEST(AdditionTest, HandlesPositiveNumbersFailing) { EXPECT_NE(add(2, 1), 2); }

TEST(AdditionTest, HandlesNegativeNumbersFailing) {
  EXPECT_NE(add(-2, -1), -2);
}

// Test subtraction
TEST(SubtractionTest, HandlesPositiveNumbers) { EXPECT_EQ(subtract(2, 1), 1); }

TEST(SubtractionTest, HandlesNegativeNumbers) {
  EXPECT_EQ(subtract(-2, -1), -1);
}

TEST(SubtractionTest, HandlesPositiveNumbersFailing) {
  EXPECT_NE(subtract(2, 1), 0);
}

TEST(SubtractionTest, HandlesNegativeNumbersFailing) {
  EXPECT_NE(subtract(-2, -1), 0);
}