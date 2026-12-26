#include "game/io/verbose_log.hpp"
#include "enhancements.hpp"
#include <Windows.h>
#include <fstream>
#include <charconv>
#include <string>

namespace engine::enhancements {
namespace {
Preferences applied;
std::filesystem::path file;
}

const Preferences& Applied() noexcept { return applied; }

bool Enabled(Feature feature) noexcept {
    return applied.Enabled(feature);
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
        if (key == "UIScalePercent") {
            int scale = 0;
            const auto end = line.data() + line.size();
            const auto parsed = std::from_chars(line.data() + pos + 1, end, scale);
            if (parsed.ec == std::errc{} && parsed.ptr == end && scale >= Preferences::MinScale &&
                scale <= Preferences::MaxScale && scale % Preferences::ScaleStep == 0)
                applied.ScalePercent = scale;
        }
        for (const auto& entry : Catalog)
            if (entry.Available && key == entry.Key)
                applied.Selected[static_cast<size_t>(entry.Id)] = value;
    }
    if (input.bad()) applied = {};
    verbose::Configure();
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
    output << "UIScalePercent=" << next.ScalePercent << '\n';
    output.close();
    if (!output || !MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temporary.c_str());
        return false;
    }
    applied = next;
    verbose::Configure();
    return true;
}
}
