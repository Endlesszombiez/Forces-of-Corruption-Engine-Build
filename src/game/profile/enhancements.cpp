#include "game/io/verbose_log.hpp"
#include "enhancements.hpp"
#include "game/events/imperial_unrest.hpp"
#include "hyper_jump_odds.hpp"
#include <Windows.h>
#include <fstream>
#include <charconv>
#include <string>

namespace engine::hyper_jump {
static std::filesystem::path Odds_File() {
    wchar_t path[32768];
    const auto n = GetModuleFileNameW(nullptr, path, std::size(path));
    if (!n || n >= std::size(path)) return {};
    return std::filesystem::path(path).parent_path() / L"HyperJumping.ini";
}

static void Prepare_Odds() {
    if (!enhancements::Enabled(enhancements::Feature::Hyper_Jumping)) return;
    // Optional, including for read-only installations. Never replace user settings.
    HANDLE file = CreateFileW(Odds_File().c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    constexpr char defaults[] =
        "; Whole percentages from 0 to 100. Arrival is 100 minus loss.\r\n"
        "; You can also specify ArrivalPercent instead of LossPercent.\r\n"
        "LossPercent=75\r\n"
        "; Each lost hero rolls again on every planet your faction conquers.\r\n"
        "HeroReturnPercent=5\r\n";
    DWORD written;
    WriteFile(file, defaults, sizeof(defaults)-1, &written, nullptr);
    CloseHandle(file);
}

Odds Read_Odds() {
    std::ifstream input(Odds_File());
    return Parse_Odds(input);
}
}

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
        if (key == "Anisotropy" || key == "Samples") {
            const auto raw=std::string_view(line).substr(pos+1);
            if (key=="Anisotropy") {
                if (raw=="4" || raw=="8" || raw=="16") applied.Filtering=raw=="4"?4:raw=="8"?8:16;
            } else if (raw=="0" || raw=="2" || raw=="4" || raw=="8") applied.Samples=raw[0]-'0';
        }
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
    hyper_jump::Prepare_Odds();
    unrest::Configure();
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
    output << "Anisotropy=" << next.Filtering << '\n' << "Samples=" << next.Samples << '\n';
    output.close();
    if (!output || !MoveFileExW(temporary.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(temporary.c_str());
        return false;
    }
    applied = next;
    hyper_jump::Prepare_Odds();
    unrest::Configure();
    verbose::Configure();
    return true;
}
}
