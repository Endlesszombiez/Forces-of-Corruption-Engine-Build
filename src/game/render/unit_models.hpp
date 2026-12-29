#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace engine::graphics {
struct Asset_Load_Context;
namespace units {
enum class Preview_Blend { Opaque, Alpha, Additive };
struct Joint {
    std::string Name;
    unsigned Parent;
    std::array<float,12> Bind,Local;
    bool Enabled;
};
struct Part {
    std::string Name, Texture, Normal, Gloss;
    int JointIndex=-1, Detail=-1;
    bool Colorize=false;
    unsigned Slot = 0;
    size_t Target = 0;
    bool Hidden = false;
    Preview_Blend Blend = Preview_Blend::Opaque;
    std::array<float,12> Transform{1,0,0,0, 0,1,0,0, 0,0,1,0};
    std::vector<std::array<float,36>> Vertices;
    std::vector<std::uint32_t> Indices, Bones;
};
using Model = std::vector<Part>;
std::vector<std::string> Catalog();
bool Prepare_Folders() noexcept;
Model Read_Stock(const std::string& name, std::vector<Joint>* rig=nullptr, int requested=-1, int* highest=nullptr);
std::vector<std::string> Clips(const std::string& name);
Model Read_HD(const std::string& name, const std::vector<std::string_view>& slots, std::string* report=nullptr);
void Attach(const Asset_Load_Context& context) noexcept;
bool Draw_HD(void* mesh);
void Forget(void* mesh) noexcept;
}
}
