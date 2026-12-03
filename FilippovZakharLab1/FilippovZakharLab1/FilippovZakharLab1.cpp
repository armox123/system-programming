#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <Windows.h>
#include <chrono> 
#include <format>
#include <io.h>
#include <fcntl.h>

namespace fs = std::filesystem;

std::vector<std::string> ReadConfig(const fs::path filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("не удалось открыть файл");
    }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

void ModifyConfig(std::vector<std::string>& lines) {
    const std::string target_prefix = "DEBUG_MODE=";
    const std::string replacement = "DEBUG_MODE=1";

    for (auto& line : lines) {
        if (line.starts_with(target_prefix)) {
            line = replacement;
            break;
        }
    }
}

void WriteConfig(const fs::path& filepath, const std::vector<std::string>& lines) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("не удалось открыть файл для записи");
    }
    for (const auto& line : lines) {
        file << line << "\n";
    }
}

void PrintData(const fs::path& original_path, const fs::path& modified_path) {
    std::uintmax_t orig_size = fs::file_size(original_path);
    std::uintmax_t mod_size = fs::file_size(modified_path);
    std::wcout << L"Размер исходного файла: " << orig_size << L" байт";
    std::wcout << L"Размер измененного файла: " << mod_size << L" байт";
    auto ftime = fs::last_write_time(modified_path);
    auto sctp = std::chrono::clock_cast<std::chrono::system_clock>(ftime);
    auto local_time = std::chrono::zoned_time{ std::chrono::current_zone(), sctp };
    std::wcout << L"Дата последнего изменения: " << modified_path.filename().wstring() << std::format(L"{:%Y-%m-%d %H:%M:%S}", local_time);
}
int main()
{
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stderr), _O_U16TEXT);

    const fs::path input_file = "config.ini";
    const fs::path output_file = "config_modified.ini";

    std::vector<std::string> config_lines = ReadConfig(input_file);
    ModifyConfig(config_lines);
    WriteConfig(output_file, config_lines);
    PrintData(input_file, output_file);
    return 0;
}

