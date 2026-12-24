#include "game/modes/tactical_display.hpp"
#include "core/hook.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/collision/collision_common.hpp"
#include "game/players/registry_access.hpp"
#include "game/render/atlas_index.hpp"
#include "game/render/radar_database.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/leaf/leaf_in/tactical_display.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace engine::modes {
namespace {
template<class T> T& At(void* p, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + offset);
}
template<class F> F Slot(void* p, unsigned index) {
    return reinterpret_cast<F>((*static_cast<void***>(p))[index]);
}
#pragma pack(push, 4)
struct Shape {
    std::uint32_t Kind;
    float Position[3], Center[3], Extent[3];
    std::uint32_t Payload[4], Color;
    std::uint8_t Mode, Enabled, Padding[2];
    float Scale[2], Rotation[3];
};
#pragma pack(pop)
static_assert(sizeof(Shape) == 0x54 && offsetof(Shape, Payload) == 0x28);
static_assert(offsetof(Shape, Enabled) == 0x3d && offsetof(Shape, Scale) == 0x40);
void Reset_Group(void* minimap, unsigned index) {
    const auto offset = index * 0x18;
    auto* first = At<unsigned char*>(minimap, offset);
    auto*& last = At<unsigned char*>(minimap, offset + 8);
    // Avoid null subtraction. Valid vectors have integral 84-byte records;
    // retain the original signed, truncating count test (including zero).
    if (last == first) return;
    const auto bytes = static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(last)
                     - reinterpret_cast<std::uintptr_t>(first));
    if (bytes / 0x54 != 0) last = first;
}
void Reference(void* p, unsigned slot) {
    Slot<void(*)(void*)>(p, slot)(p);
}
class Display_Lease {
    void* Resource;
public:
    explicit Display_Lease(void* resource) : Resource(resource) { Reference(Resource, 0); }
    // Unsupported/fault paths release the captured outer resource. A cleanup
    // failure must not replace the original exception. Normal release propagates.
    ~Display_Lease() noexcept { if (Resource) try { Reference(Resource, 1); } catch (...) {} }
    void Close() { auto* resource = Resource; Resource = nullptr; Reference(resource, 1); }
};
void Camera_Inverse(void* self, void* camera, float (&inverse)[12]) {
    std::uint32_t saved[3];
    std::memcpy(saved, &At<float>(camera, 0x18), sizeof saved);
    float scratch[6];
    auto* position = Slot<const float*(*)(void*, void*)>(self, 63)(self, scratch);
    std::memcpy(&At<float>(camera, 0x18), position, sizeof saved);
    try {
        leaf::TacticalCameraControllerClass_Update_Transform_NX(camera);
        float matrix[12];
        std::memcpy(matrix, &At<float>(camera, 0xc8), sizeof matrix);
        leaf::Invert_Affine_Matrix_RC(matrix, inverse);
    } catch (...) {
        // Explicit recovery policy for native exceptions, not an equivalence
        // claim for the original's unwritten-bounds behavior.
        std::memcpy(&At<float>(camera, 0x18), saved, sizeof saved);
        try { leaf::TacticalCameraControllerClass_Update_Transform_NX(camera); } catch (...) {}
        throw;
    }
    std::memcpy(&At<float>(camera, 0x18), saved, sizeof saved);
    leaf::TacticalCameraControllerClass_Update_Transform_NX(camera);
}
}
void Update_Tactical_Display(void* self) {
    auto* camera = Slot<void*(*)(void*)>(self, 61)(self);
    const auto count = At<std::int32_t>(At<void*>(self, 0x18), 0x68);
    Reset_Group(graphics::Radar_Database().Minimap, 0);
    Reset_Group(graphics::Radar_Database().Minimap, 3);
    auto* display = atlas::Command_Bar_Texture();
    if (!display) return;
    Display_Lease lease(display);
    auto* minimap = graphics::Radar_Database().Minimap;
    auto* replacement = At<void*>(display, 0x10);
    auto* old = At<void*>(minimap, 0xe0);
    if (old != replacement) {
        if (old) Reference(old, 1);
        At<void*>(minimap, 0xe0) = replacement;
        if (replacement) Reference(replacement, 0);
    }
    float inverse[12];
    Camera_Inverse(self, camera, inverse);
    Shape record;
    leaf::Construct_Shape_Record_KL(&record);
    record.Enabled = 0;
    float total = 0.0f;
    std::int32_t contributors = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        auto* object = leaf::Cached_List_Element_At_Entry(At<void*>(self, 0x18), i);
        if (!object) continue;
        auto* type = At<void*>(object, 0x298);
        if (!type) continue;
        if (auto* side_effect = At<void*>(object, 0x200))
            leaf::Forward_Count_To_Sub78_IN(side_effect, object);
        auto* render = At<void*>(object, 0x2a0);
        // The original consumes an unwritten buffer for these known non-writers.
        // Reject them if a shape consumes bounds. Other callbacks retain the output
        // contract; unknown callbacks/thunks are not universally write-detected.
        using Bounds = std::uintptr_t(*)(void*, void*);
        const auto bounds_writer = render ? Slot<Bounds>(render, 12) : nullptr;
        const bool bounds_available = render && !(bounds_writer == &leaf::ModelClass_Get_Render_Bounds_LY && !At<void*>(render, 0x48));
        float bounds[6];
        if (render) bounds_writer(render, bounds);
        // Some objects intentionally have no world model (e.g. squadron
        // containers). Bounds are observable only in appended shapes. Keep
        // callbacks in their original position and inspect flags afterward;
        // do not consume a missing writer's buffer on average/discard paths.
        const auto copy_bounds = [&] {
            if (!render) {
                if (development::Current().Enabled) {
                    std::fprintf(stderr, "Tactical display missing writer: index=%d count=%d object=%p type=%p name=%.96s owner=%d flags52=%u 54=%u 57=%u 56=%u 3e=%u dd=%u radarIconSize=%llu position=(%.9g,%.9g,%.9g)\n",
                        i, count, object, type, At<game_stl::String>(type, 0xf8).c_str(), At<std::int32_t>(object, 0x58),
                        unsigned(At<std::uint8_t>(type, 0x52)), unsigned(At<std::uint8_t>(type, 0x54)), unsigned(At<std::uint8_t>(type, 0x57)),
                        unsigned(At<std::uint8_t>(type, 0x56)), unsigned(At<std::uint8_t>(type, 0x3e)), unsigned(At<std::uint8_t>(type, 0xdd)), static_cast<unsigned long long>(At<std::uint64_t>(type, 0x1708)),
                        double(At<float>(object, 0x78)), double(At<float>(object, 0x7c)), double(At<float>(object, 0x80)));
                }
                throw std::runtime_error("Tactical display: missing render bounds writer (RVA362580)");
            }
            if (!bounds_available)
                throw std::runtime_error("Tactical display: missing ModelClass inner bounds writer (RVA362580)");
            std::memcpy(record.Center, bounds, sizeof bounds);
        };
        for (unsigned j = 0; j < 3; ++j) record.Position[j] = At<float>(object, 0x78 + 4*j);
        std::memcpy(record.Payload, &At<std::uint32_t>(type, 0x1718), sizeof record.Payload);
        if (At<std::uint8_t>(type, 0x54) || At<std::uint8_t>(type, 0x57) || At<std::uint8_t>(type, 0x56)) {
            copy_bounds();
            record.Kind = 3;
            leaf::Append_Grouped_Shape_SW(graphics::Radar_Field<void>(), &record);
        } else if (At<std::uint8_t>(type, 0x52)) {
            if (At<std::uint8_t>(type, 0x3e)) {
                if (At<std::uint8_t>(type, 0xdd)) continue;
                if (At<std::uint64_t>(type, 0x1708)) {
                    copy_bounds();
                    const float scale = At<float>(type, 0x658);
                    record.Extent[0] = bounds[5] * scale;
                    record.Extent[1] = bounds[5] * scale;
                    record.Extent[2] = bounds[5] * scale;
                    for (unsigned row = 0; row < 3; ++row) {
                        record.Position[row] = ((inverse[4*row+1] * At<float>(object, 0x7c)
                                              + inverse[4*row] * At<float>(object, 0x78))
                                              + inverse[4*row+2] * At<float>(object, 0x80)) + inverse[4*row+3];
                    }
                    record.Kind = 0;
                    leaf::Append_Grouped_Shape_SW(graphics::Radar_Field<void>(), &record);
                    continue;
                }
            }
            auto* owner = collision::Find_Owner_By_Index(players::Primary_Field<void>(), At<std::int32_t>(object, 0x58));
            if (owner && At<void*>(owner, 0x68) && At<std::uint8_t>(At<void*>(owner, 0x68), 0x20a8)) {
                total = total + At<float>(object, 0x80);
                ++contributors;
            }
        }
    }
    if (contributors) total = total / static_cast<float>(contributors);
    graphics::Radar_Database().State = std::bit_cast<std::uint32_t>(total);
    leaf::Forward_Inner_Then_Tail_BA_Entry(graphics::Radar_Field<void*>(), 0, 0, 0);
    lease.Close();
}
REIMPL_REPLACE(0x140362580, engine::modes::Update_Tactical_Display);
}
