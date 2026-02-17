#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>

static void process_stream(std::istream& input) {
    // Keywords to track.
    const std::array<std::string, 3> keywords = {"delta", "sigma", "omega"};
    std::unordered_map<std::string, std::uintmax_t> counts = {
        {"delta", 0},
        {"sigma", 0},
        {"omega", 0}
    };

    std::uintmax_t total_words = 0;
    std::string line;
    std::string token;

    // Read line-by-line so large files are handled without loading all content.
    while (std::getline(input, line)) {
        token.clear();

        for (unsigned char ch : line) {
            if (std::isalnum(ch)) {
                // Build lowercase word tokens; punctuation acts as separator.
                token.push_back(static_cast<char>(std::tolower(ch)));
            } else if (!token.empty()) {
                ++total_words;
                if (counts.find(token) != counts.end()) {
                    ++counts[token];
                }
                token.clear();
            }
        }

        if (!token.empty()) {
            ++total_words;
            if (counts.find(token) != counts.end()) {
                ++counts[token];
            }
        }
    }

    std::cout << "Total words: " << total_words << "\n\n";
    std::cout << std::left << std::setw(10) << "Keyword"
              << std::setw(10) << "Count"
              << "Percentage\n";
    std::cout << std::string(36, '-') << '\n';

    // Report percentages against all parsed words.
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& kw : keywords) {
        const std::uintmax_t c = counts[kw];
        const double pct = (total_words == 0)
                               ? 0.0
                               : (static_cast<double>(c) * 100.0 / static_cast<double>(total_words));

        std::cout << std::left << std::setw(10) << kw
                  << std::setw(10) << c
                  << pct << "%\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        // File mode: read from a path passed via command line.
        std::ifstream file(argv[1]);
        if (!file) {
            std::cerr << "Error: failed to open file: " << argv[1] << '\n';
            return 1;
        }
        process_stream(file);
        return 0;
    }

    // Interactive mode: read from stdin until EOF.
    std::cout << "Reading from standard input. Press Ctrl+D (Linux/macOS) or Ctrl+Z then Enter (Windows) to finish.\n\n";
    process_stream(std::cin);
    return 0;
}
