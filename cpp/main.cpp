#include <cstring>
#include <iostream>
#include "my_std.hpp"


int main(int argc, char* argv[]) {
    std::cout << "hello world" << std::endl;
    my_std::vector<int> vec;

    for (int i=0; i < 10; i++) {
        vec.push_back(i);
    }

    vec[3] = 79;

    vec.pop_back();
    std::cout << vec << std::endl;

    my_std::unordered_map<int, int> map;


    map[67] = 12;
    map[32] = 23;

    std::cout << map[67] << ' ' << map[32] << ' ' << map[2] << std::endl;

    return 0;
}
