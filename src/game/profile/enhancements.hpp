#pragma once
#include <array>
#include <filesystem>
#include <string_view>

namespace engine::enhancements {
// Stable keys belong to the profile, never to the serialized player or save ABI.
enum class Feature { Frame_Rate, Vulkan, Native_4K, UI_Scaling, Model_Viewer, HD_Art, Verbose_Logging, Enemy_AI, Hyper_Jumping, Count };
struct Entry {
    Feature Id;
    const char* Key;
    const wchar_t* Label;
    const wchar_t* Description;
    bool Available;
};
inline constexpr std::array<Entry, static_cast<size_t>(Feature::Count)> Catalog{{
    {Feature::Frame_Rate, "FrameRate", L"Frame rate counter", L"Show frames per second in the upper right corner.", true},
    {Feature::Vulkan, "Vulkan", L"Vulkan renderer", L"Off uses Direct3D 9. Restart the game to switch renderers.", true},
    {Feature::Native_4K, "Native4K", L"Native 4K", L"Use 3840 × 2160 on a 4K display after restart. Requires Vulkan.", true},
    {Feature::UI_Scaling, "UIScaling", L"HD UI scaling", L"Resize menus, text and HUD after restart. Requires Vulkan.", true},
    {Feature::Model_Viewer, "ModelViewer", L"Model Viewer", L"Rotate, move and zoom in on installed models.", true},
    {Feature::HD_Art, "HDArt", L"HD units", L"Load 32-bit meshes from HD3D after restart.", true},
    {Feature::Verbose_Logging, "VerboseLogging", L"Verbose logging", L"Record game activity and errors in a separate log for each launch.", true},
    {Feature::Enemy_AI, "EnhancedEnemyAI", L"Enhanced Enemy AI", L"Improved computer opponents.", false},
    {Feature::Hyper_Jumping, "HyperJumping", L"Hyper Jumping 1.o [Experimental]", L"Risk a fleet to bypass blocked routes in single-player campaigns.", true},
}};
static_assert([] {
    for (size_t i = 0; i < Catalog.size(); ++i) {
        if (static_cast<size_t>(Catalog[i].Id) != i || !Catalog[i].Key[0]) return false;
        for (size_t j = 0; j < i; ++j)
            if (std::string_view(Catalog[i].Key) == Catalog[j].Key) return false;
    }
    return true;
}());

struct Preferences {
    static constexpr int MinScale = 80, MaxScale = 115, ScaleStep = 5;
    int ScalePercent = 110;
    bool Master = false;
    std::array<bool, Catalog.size()> Selected{};
    bool Selectable(Feature feature) const noexcept {
        const auto i = static_cast<size_t>(feature);
        if (!Master || i >= Catalog.size() || !Catalog[i].Available) return false;
        return (feature != Feature::Native_4K && feature != Feature::UI_Scaling)
            || Selected[static_cast<size_t>(Feature::Vulkan)];
    }
    bool Enabled(Feature feature) const noexcept {
        return Selectable(feature) && Selected[static_cast<size_t>(feature)];
    }
    bool operator==(const Preferences&) const = default;
};
const Preferences& Applied() noexcept;
bool Enabled(Feature feature) noexcept;
void Load(const std::filesystem::path& root);
bool Apply(const Preferences& draft);
}
