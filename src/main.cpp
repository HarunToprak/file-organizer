#include <iostream>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Usage: organizer <folder-path>\n";
        return 1;
    }

    fs::path target = argv[1];

    if (!fs::exists(target))
    {
        std::cout << "Error: path does not exist: " << target.string() << "\n";
        return 1;
    }

    if (!fs::is_directory(target))
    {
        std::cout << "Error: path is not a directory: " << target.string() << "\n";
        return 1;
    }

    std::cout << "Scanning: " << target.string() << "\n\n";

    int count = 0;

    for (const auto &entry : fs::directory_iterator(target))
    {
        if (entry.is_regular_file())
        {
            std::cout << entry.path().filename().string() << "\n";
            count++;
        }
    }

    std::cout << "\nFound " << count << " file(s).\n";
    return 0;
}