#include "counter.hpp"

void ThreadSafeCounter::increment() {
    std::lock_guard<std::mutex> lock(m_mutex);
    ++m_value;
}

int ThreadSafeCounter::get() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_value;
}