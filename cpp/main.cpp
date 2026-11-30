#include <cstring>
#include <iostream>
#include "my_shit.hpp"


int main(int argc, char* argv[]) {
    std::cout << "hello world" << std::endl;
    my_shit::vector<int> vec;

    for (int i=0; i < 10; i++) {
        vec.push_back(i);
    }

    vec[3] = 79;

    vec.pop_back();
    std::cout << vec << std::endl;

    return 0;
}
