#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::cout <<"Setup complete.\n";
    std::cout <<"Working directory: " << fs::current_path() << "\n";
    return 0;
}