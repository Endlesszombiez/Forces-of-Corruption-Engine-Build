#pragma once
#include <array>
#include <filesystem>
#include <string_view>

namespace engine::enhancements {
// Stable keys belong to the profile, never to the serialized player or save ABI.
enum class Feature { Frame_Rate, Native_4K, UI_Scaling, Model_Viewer, Model_Import, HD_Art, Count };
struct Entry {
    Feature Id;
    const char* Key;
    const wchar_t* Label;
    const wchar_t* Description;
    bool Available;
};
inline constexpr std::array<Entry, static_cast<size_t>(Feature::Count)> Catalog{{
    {Feature::Frame_Rate, "FrameRate", L"Frame rate counter", L"Show frames per second in the upper right corner.", true},
    {Feature::Native_4K, "Native4K", L"Native 4K", L"Render the scene at 3840 × 2160 on supported displays.", false},
    {Feature::UI_Scaling, "UIScaling", L"Interface scaling", L"Resize menus and the HUD independently of resolution.", false},
    {Feature::Model_Viewer, "ModelViewer", L"Model Viewer", L"Inspect installed units and animations from the main menu.", false},
    {Feature::Model_Import, "ModelImport", L"Model imports", L"Use imported models as reversible unit replacements.", false},
    {Feature::HD_Art, "HDArt", L"HD unit art", L"Use higher-detail models and textures from optional packs.", false},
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
    bool Master = false;
    std::array<bool, Catalog.size()> Selected{};
    bool operator==(const Preferences&) const = default;
};
const Preferences& Applied() noexcept;
bool Enabled(Feature feature) noexcept;
void Load(const std::filesystem::path& root);
bool Apply(const Preferences& draft);
}
