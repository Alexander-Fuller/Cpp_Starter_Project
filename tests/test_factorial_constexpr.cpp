#include <gtest/gtest.h>

#include "factorial.hpp"

// Compile-time checks
TEST(FactorialConstexprTest, ComputesCorrectlyAtCompileTime) {
    static_assert(factorial_constexpr(0) == 1);
    static_assert(factorial_constexpr(1) == 1);
    static_assert(factorial_constexpr(2) == 2);
    static_assert(factorial_constexpr(3) == 6);
    static_assert(factorial_constexpr(10) == 3628800);
}

// Runtime checks (triggers code coverage)
TEST(FactorialConstexprTest, ComputesCorrectlyAtRunTime) {
    EXPECT_EQ(factorial_constexpr(0), 1);
    EXPECT_EQ(factorial_constexpr(1), 1);
    EXPECT_EQ(factorial_constexpr(2), 2);
    EXPECT_EQ(factorial_constexpr(3), 6);
    EXPECT_EQ(factorial_constexpr(10), 3628800);
}
