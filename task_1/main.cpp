#include <algorithm>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

namespace fs = std::filesystem;

// Convert extension to lowercase so ".TXT" and ".txt" are counted together.
// Files without an extension are grouped under "<no_extension>".
static std::string normalize_extension(const fs::path& path) {
    std::string ext = path.extension().string();
    if (ext.empty()) {
        return "<no_extension>";
    }

    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return ext;
}

int main(int argc, char* argv[]) {
    // Optional CLI argument: directory to scan. Default = current directory.
    fs::path root = (argc > 1) ? fs::path(argv[1]) : fs::current_path();

    std::error_code ec;
    if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        std::cerr << "Error: path is not a readable directory: " << root << '\n';
        return 1;
    }

    std::map<std::string, std::uintmax_t> extension_counts;
    std::uintmax_t total_files = 0;

    // Recursively walk the directory tree and skip entries we cannot access.
    fs::recursive_directory_iterator it(
        root,
        fs::directory_options::skip_permission_denied,
        ec
    );

    if (ec) {
        std::cerr << "Warning: could not start traversal at " << root << ": " << ec.message() << '\n';
    }

    for (; it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (ec) {
            std::cerr << "Warning: traversal error: " << ec.message() << '\n';
            ec.clear();
            continue;
        }

        const fs::directory_entry& entry = *it;
        // Only count regular files; ignore directories, symlinks, etc.
        if (!entry.is_regular_file(ec)) {
            ec.clear();
            continue;
        }

        const std::string ext = normalize_extension(entry.path());
        ++extension_counts[ext];
        ++total_files;
    }

    // Final summary table.
    std::cout << "Summary for: " << fs::absolute(root).string() << "\n\n";
    std::cout << std::left << std::setw(20) << "Extension" << "Count\n";
    std::cout << std::string(30, '-') << "\n";

    for (const auto& [ext, count] : extension_counts) {
        std::cout << std::left << std::setw(20) << ext << count << '\n';
    }

    std::cout << std::string(30, '-') << "\n";
    std::cout << std::left << std::setw(20) << "Total files" << total_files << '\n';

    return 0;
}
