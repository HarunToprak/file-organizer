#include <algorithm>
#include <iostream>
#include <filesystem>
#include <string>
#include <unordered_map>

namespace fs = std::filesystem;

std::string getCategory(const std::string &ext) {
    static const std::unordered_map<std::string, std::string> table = {
        {".jpg", "Images"}, {".jpeg", "Images"}, {".png", "Images"}, {".gif", "Images"}, {".bmp", "Images"},
        {".mp3", "Audio"}, {".wav", "Audio"}, {".flac", "Audio"},
        {".mp4", "Videos"}, {".mkv", "Videos"}, {".avi", "Videos"},
        {".zip", "Archives"}, {".rar", "Archives"}, {".7z", "Archives"},
        {".pdf", "Documents"}, {".docx", "Documents"}, {".doc", "Documents"}, {".txt", "Documents"}, {".csv", "Documents"}, {".xlsx", "Documents"},
    };
    auto it = table.find(ext);
    return it != table.end() ? it->second : "Others";
}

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
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            std::string category = getCategory(ext);
            std::cout << entry.path().filename().string() << " -> " << category << "\n";
            count++;
        }
    }

    std::cout << "\nFound " << count << " file(s).\n";
    return 0;
}