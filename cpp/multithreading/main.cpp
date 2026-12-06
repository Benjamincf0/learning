#include <cassert>
#include <iostream>
#include <thread>

constexpr int INC = 2000;

static int count = 0;

void increment() {
    for (int i = 0; i < INC; i++) {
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
