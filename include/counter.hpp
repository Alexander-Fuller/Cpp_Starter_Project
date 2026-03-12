#ifndef COUNTER_HPP
#define COUNTER_HPP

#include <mutex>

class ThreadSafeCounter {
   public:
    void increment();
    [[nodiscard]] int get() const;

   private:
    mutable std::mutex m_mutex;
    int m_value{0};
};

#endif  // COUNTER_HPP