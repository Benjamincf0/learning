#include <functional>
#include <gtest/gtest.h>
#include <mutex>
#include <thread>
#include "../multithreading/scoped_mutex.hpp"

constexpr int numba = 1000000;
static int shared_counter = 0;
static std::mutex m = std::mutex();

void increment(std::mutex& m) {
    for (int i = 0; i < numba; i++) {
        my_std::lock_guard<std::mutex> lock(m);
        shared_counter++;
    }
}

TEST(ScopedMutex, a) {
    std::thread t1(increment, std::ref(m));
    std::thread t2(increment, std::ref(m));

    t1.join();
    t2.join();

    ASSERT_EQ(shared_counter, 2*numba);
}
