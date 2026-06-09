#include <iostream>
#include <iostream>

int main() {
    std::cerr << "[debug] program entered main" << std::endl;
    std::cerr.flush();

    std::cout << "[debug] hello world\n";
    std::cout.flush();

    return 0;
}