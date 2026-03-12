#include <gtest/gtest.h>

#include <thread>
#include <vector>

#include "counter.hpp"

TEST(CounterTest, HandlesConcurrentIncrements) {
    ThreadSafeCounter counter;
    const int num_threads{10};
    const int increments_per_thread{1000};
    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&counter]() -> void {
            for (int j = 0; j < increments_per_thread; ++j) {
                counter.increment();
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    EXPECT_EQ(counter.get(), num_threads * increments_per_thread);
}