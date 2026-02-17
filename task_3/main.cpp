#include <algorithm>
#include <array>
#include <chrono>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

namespace fs = std::filesystem;

// Human-readable timestamp for log entries.
static std::string now_timestamp_for_log() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif

    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

// Millisecond stamp used in relocated filenames to avoid collisions.
static std::string now_stamp_for_name() {
    const auto now = std::chrono::system_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    return std::to_string(ms);
}

static std::set<std::string> find_keywords_in_file(const fs::path& file_path) {
    static const std::array<std::string, 3> keywords = {"delta", "sigma", "omega"};
    std::set<std::string> found;

    // Stream the file line-by-line for memory efficiency on large files.
    std::ifstream input(file_path);
    if (!input) {
        return found;
    }

    std::string line;
    std::string token;
    while (std::getline(input, line)) {
        token.clear();

        for (unsigned char ch : line) {
            if (std::isalnum(ch)) {
                token.push_back(static_cast<char>(std::tolower(ch)));
            } else if (!token.empty()) {
                // Record keyword matches; stop early if all keywords are found.
                if (std::find(keywords.begin(), keywords.end(), token) != keywords.end()) {
                    found.insert(token);
                    if (found.size() == keywords.size()) {
                        return found;
                    }
                }
                token.clear();
            }
        }

        if (!token.empty()) {
            if (std::find(keywords.begin(), keywords.end(), token) != keywords.end()) {
                found.insert(token);
                if (found.size() == keywords.size()) {
                    return found;
                }
            }
        }
    }

    return found;
}

static std::string join_keywords(const std::set<std::string>& words) {
    std::ostringstream out;
    bool first = true;
    for (const auto& w : words) {
        if (!first) {
            out << ", ";
        }
        out << w;
        first = false;
    }
    return out.str();
}

static bool move_file_safely(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    // Fast path: rename in the same filesystem.
    fs::rename(from, to, ec);
    if (!ec) {
        return true;
    }

    // Fallback: copy + delete when rename fails (e.g., cross-device move).
    ec.clear();
    fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
    if (ec) {
        return false;
    }

    ec.clear();
    fs::remove(from, ec);
    return !ec;
}

int main(int argc, char* argv[]) {
    // Optional CLI argument: root directory to scan. Default = current directory.
    fs::path root = (argc > 1) ? fs::path(argv[1]) : fs::current_path();
    std::error_code ec;

    if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        std::cerr << "Error: invalid root directory: " << root << '\n';
        return 1;
    }

    // Target folder for relocated files and log output.
    const fs::path processed_dir = root / "processed";
    fs::create_directories(processed_dir, ec);
    if (ec) {
        std::cerr << "Error: failed to create processed directory: " << ec.message() << '\n';
        return 1;
    }

    std::ofstream log_file(processed_dir / "log.txt", std::ios::app);
    if (!log_file) {
        std::cerr << "Error: could not open log file in processed directory.\n";
        return 1;
    }

    std::uintmax_t moved_count = 0;

    fs::recursive_directory_iterator it(
        root,
        fs::directory_options::skip_permission_denied,
        ec
    );

    for (; it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (ec) {
            std::cerr << "Warning: traversal error: " << ec.message() << '\n';
            ec.clear();
            continue;
        }

        const fs::directory_entry entry = *it;

        std::error_code rel_ec;
        const fs::path rel = fs::relative(entry.path(), root, rel_ec);
        // Skip files already under processed/ to prevent reprocessing loops.
        if (!rel_ec && !rel.empty() && *rel.begin() == processed_dir.filename()) {
            continue;
        }

        if (!entry.is_regular_file(ec)) {
            ec.clear();
            continue;
        }

        const std::set<std::string> found = find_keywords_in_file(entry.path());
        if (found.empty()) {
            continue;
        }

        const std::string stamp = now_stamp_for_name();
        const fs::path original_name = entry.path().filename();
        fs::path target = processed_dir / (stamp + "_" + original_name.string());

        // Add numeric suffix if a generated name already exists.
        int suffix = 1;
        while (fs::exists(target, ec)) {
            target = processed_dir / (stamp + "_" + std::to_string(suffix++) + "_" + original_name.string());
        }

        if (!move_file_safely(entry.path(), target)) {
            std::cerr << "Failed to relocate: " << entry.path() << '\n';
            continue;
        }

        const std::string keywords_joined = join_keywords(found);
        const std::string ts = now_timestamp_for_log();

        std::cout << "Relocated: " << entry.path().filename().string() << " -> " << target.filename().string()
                  << " | Keywords: " << keywords_joined << '\n';

        log_file << "Filename -> " << entry.path().filename().string() << '\n';
        log_file << "Status -> Relocated\n";
        log_file << "Keywords found -> " << keywords_joined << '\n';
        log_file << "Timestamp -> " << ts << "\n";
        log_file << "---\n";

        ++moved_count;
    }

    std::cout << "\nTotal relocated files: " << moved_count << '\n';
    std::cout << "Log: " << (processed_dir / "log.txt").string() << '\n';

    return 0;
}
