#include "enhancements.hpp"
#include <Windows.h>
#include <fstream>
#include <string>

namespace engine::enhancements {
namespace {
Preferences applied;
std::filesystem::path file;
}

const Preferences& Applied() noexcept { return applied; }

bool Enabled(Feature feature) noexcept {
    const auto i = static_cast<size_t>(feature);
    return applied.Master && i < Catalog.size() && Catalog[i].Available && applied.Selected[i];
}

void Load(const std::filesystem::path& root) {
    file = root / "enhancements.ini";
    applied = {};
    std::ifstream input(file);
    std::string line;
    while (std::getline(input, line)) {
        const auto pos = line.find('=');
        if (pos == std::string::npos) continue;
        const auto key = std::string_view(line).substr(0, pos);
        const bool value = std::string_view(line).substr(pos + 1) == "1";
        if (key == "Enabled") applied.Master = value;
        for (const auto& entry : Catalog)
            if (entry.Available && key == entry.Key)
                applied.Selected[static_cast<size_t>(entry.Id)] = value;
    }
    if (input.bad()) applied = {};
}

bool Apply(const Preferences& draft) {
    if (file.empty()) return false;
    Preferences next = draft;
    // Session ownership serializes writers. Keep the last working profile on failure.
    const auto temporary = std::filesystem::path(file).concat(L".tmp");
    std::ofstream output(temporary, std::ios::trunc);
    if (!output) return false;
    output << "Enabled=" << next.Master << '\n';
    for (const auto& entry : Catalog) {
        auto& value = next.Selected[static_cast<size_t>(entry.Id)];
        if (entry.Available) output << entry.Key << '=' << value << '\n';
        else value = false;
    }
    output.close();
    if (!output || !MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temporary.c_str());
        return false;
    }
    applied = next;
    return true;
}
}
