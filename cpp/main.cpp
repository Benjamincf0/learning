#include <iostream>

void Log(const char* message) {
    std::cout << message << std::endl;
}

int main(int argc, char* argv[]) {
    Log("hey");
    return 0;
}
