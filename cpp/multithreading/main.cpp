#include <cassert>
#include <iostream>
#include <mutex>
#include <thread>

constexpr int INC = 1000000;

static int count = 0;

static std::mutex m;

void increment() {
    for (int i = 0; i < INC; i++) {
        std::scoped_lock<std::mutex> lock(m);
        count += 1;
    }
}

int main() {
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();

    assert(count == 2*INC);

    std::cout << count;
}
