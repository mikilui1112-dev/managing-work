#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::size_t character_count(const std::vector<std::string>& lines) {
    std::size_t count = 0;
    for (const auto& line : lines) {
        count += line.size();
    }
    return count;
}

std::string to_lower(std::string text) {
    for (char& character : text) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character - 'A' + 'a');
        }
    }
    return text;
}

std::string trimmed(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }

    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

bool save_file(const std::filesystem::path& path,
               const std::vector<std::string>& lines) {
    std::error_code error;
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, error);
        if (error) {
            std::cerr << "Could not create the output directory: "
                      << error.message() << '\n';
            return false;
        }
    }

    std::ofstream output(path, std::ios::binary);
    if (!output) {
        std::cerr << "Could not open " << path.string() << " for writing.\n";
        return false;
    }

    for (const auto& line : lines) {
        output << line << '\n';
    }

    if (!output) {
        std::cerr << "Could not write " << path.string() << ".\n";
        return false;
    }

    std::cout << "Saved " << path.string() << '\n';
    return true;
}

} // namespace

int main() {
    std::vector<std::string> lines;
    std::string output_name = "index.html";

    std::cout << "HTML editor\n";
    std::cout << "Output file name (press Enter for index.html): ";
    std::string input;
    std::getline(std::cin, input);
    if (!trimmed(input).empty()) {
        output_name = trimmed(input);
    }

    std::filesystem::path output_path(output_name);
    if (output_path.extension().empty()) {
        output_path += ".html";
    }

    std::cout << "\nType HTML one line at a time.\n";
    std::cout << ".save  save\n";
    std::cout << ".clear clear all lines\n";
    std::cout << ".cancel cancel\n";
    std::cout << ".help  show commands\n\n";

    while (true) {
        std::cout << "HTML [" << lines.size() << " lines, "
                  << character_count(lines) << " chars]> ";

        if (!std::getline(std::cin, input)) {
            std::cout << "\nCanceled. No file was saved.\n";
            return 0;
        }

        const std::string command = to_lower(trimmed(input));
        if (command == ".save") {
            return save_file(output_path, lines) ? 0 : 1;
        }
        if (command == ".clear") {
            lines.clear();
            std::cout << "Cleared typed HTML.\n";
            continue;
        }
        if (command == ".cancel") {
            std::cout << "Canceled. No file was saved.\n";
            return 0;
        }
        if (command == ".help") {
            std::cout << ".save = save | .clear = clear\n";
            std::cout << ".cancel = cancel | .help = commands\n";
            continue;
        }

        lines.push_back(input);
    }
}
