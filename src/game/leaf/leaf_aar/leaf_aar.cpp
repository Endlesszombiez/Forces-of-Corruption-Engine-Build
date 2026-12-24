#include "game/modes/fighter_cells.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_aar/leaf_api_aar.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include <cstddef>
#include <cstdint>
#include <algorithm>
#include <limits>

namespace {
// Original class name unknown. Formation manager layout from 0x1404fbb10:
// anchors, {object, anchor index} entries, and six category vectors.
struct Ship_Vector_AAR { void* VTable; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Ship_Vector_AAR, Data) == 8);
static_assert(offsetof(Ship_Vector_AAR, Count) == 0x10);
static_assert(offsetof(Ship_Vector_AAR, CapacityFlags) == 0x14);
static_assert(sizeof(Ship_Vector_AAR) == 0x18);
struct Ship_Entry_AAR { void* Object; std::int32_t AnchorIndex; std::uint32_t Padding; };
static_assert(offsetof(Ship_Entry_AAR, Object) == 0);
static_assert(offsetof(Ship_Entry_AAR, AnchorIndex) == 8);
static_assert(sizeof(Ship_Entry_AAR) == 0x10);
struct Formation_Manager_AAR {
    void* VTable;
    void** Anchors;
    std::int32_t AnchorCount;
    std::uint8_t Unknown14[0xc];
    Ship_Entry_AAR* Ships;
    std::int32_t ShipCount;
    std::uint8_t Unknown2C[4];
    Ship_Vector_AAR Categories[6];
};
static_assert(offsetof(Formation_Manager_AAR, Anchors) == 8);
static_assert(offsetof(Formation_Manager_AAR, AnchorCount) == 0x10);
static_assert(offsetof(Formation_Manager_AAR, Ships) == 0x20);
static_assert(offsetof(Formation_Manager_AAR, ShipCount) == 0x28);
static_assert(offsetof(Formation_Manager_AAR, Categories) == 0x30);
struct Ship_Type_AAR { std::uint8_t Unknown0[0x650]; std::uint32_t Category; };
static_assert(offsetof(Ship_Type_AAR, Category) == 0x650);
struct Ship_AAR {
    void** VTable;
    std::uint8_t Unknown08[0x108];
    void* Squadron;
    std::uint8_t Unknown118[0x180];
    Ship_Type_AAR* Type;
    std::uint8_t Unknown2A0[0xa8];
    std::uint8_t SquadronMarker;
};
static_assert(offsetof(Ship_AAR, VTable) == 0);
static_assert(offsetof(Ship_AAR, Squadron) == 0x110);
static_assert(offsetof(Ship_AAR, Type) == 0x298);
static_assert(offsetof(Ship_AAR, SquadronMarker) == 0x348);
struct Registry_AAR { void** Begin; void** End; void** Limit; };
static_assert(offsetof(Registry_AAR, End) == 8);
static_assert(offsetof(Registry_AAR, Limit) == 0x10);

void Free_Category_AAR(Ship_Vector_AAR& vector) {
    if (!vector.Data) return;
    if (vector.CapacityFlags & 0x80000000u) {
        // GetProcessHeap / HeapFree import slots, computed from 0x1404fbbf1/ff.
        void* heap = (*reimpl::at<void* (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<int (*)(void*, std::uint32_t, void*)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, vector.Data);
    } else reimpl::original<void (*)(void*, std::uint64_t)>(0x140769c94)(vector.Data, 0);
    vector.CapacityFlags &= 0x80000000u;
    vector.Data = nullptr;
    vector.Count = 0;
}
void* Grid_AAR() {return engine::modes::fighter_cells::Get();}
void Append_Category_AAR(Ship_Vector_AAR& vector, void* object) {
    const auto capacity = static_cast<std::int32_t>(vector.CapacityFlags << 1) >> 1;
    if (vector.Count >= capacity) leaf::Resize_Pointer_Vector_BV(&vector, static_cast<std::uint32_t>(capacity + (std::max)(capacity / 10, 10)), 0, 1);
    vector.Data[vector.Count++] = object;
}
}

namespace leaf {
// Original name unknown. Six ship categories are regrouped for each anchor.
void Arrange_Ship_Formations_AAR(void* self, std::uint8_t update) {
    auto& manager = *static_cast<Formation_Manager_AAR*>(self);
    void** selected = nullptr;
    std::int32_t selectedCount = 0, selectedCapacity = 0;
    auto enabled = [&]() { return *engine::config::Game_Constants_Field<std::uint8_t,0x15d2>() && update && *engine::camera::Motion_Field<std::uint8_t,0x34e>(); };
    if (enabled()) {
        *engine::camera::Motion_Field<float,0x1ac>() = (std::numeric_limits<float>::max)(); // .rdata 0x140819830
        *engine::camera::Motion_Field<std::uint32_t,0x1b0>() = 0;
    }
    const std::int64_t anchorCount = manager.AnchorCount;
    const std::int64_t shipCount = manager.ShipCount;
    for (std::int64_t anchorIndex = 0; anchorIndex < anchorCount; ++anchorIndex) {
        for (auto& category : manager.Categories) Free_Category_AAR(category);
        if (selected) {
            reimpl::original<void (*)(void*, std::uint64_t)>(0x140769c94)(selected, 0);
            selected = nullptr; selectedCount = selectedCapacity = 0;
        }
        for (std::int64_t i = 0; i < shipCount; ++i) {
            if (manager.Ships[i].AnchorIndex != anchorIndex) continue;
            if (selectedCount >= selectedCapacity) {
                const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(selectedCapacity) + static_cast<std::uint32_t>((std::max)(selectedCapacity / 10, 10)));
                const auto elements = static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
                const auto bytes = elements > UINT64_MAX / 8 ? UINT64_MAX : elements * 8;
                auto** storage = static_cast<void**>(reimpl::original<void* (*)(std::uint64_t)>(0x140769c9c)(bytes));
                if (selected) {
                    for (std::int32_t j = 0; j < (std::min)(next, selectedCapacity); ++j) storage[j] = selected[j];
                    reimpl::original<void (*)(void*, std::uint64_t)>(0x140769c94)(selected, 0);
                    selectedCount = (std::min)(selectedCount, next);
                } else selectedCount = 0;
                selected = storage; selectedCapacity = next & 0x7fffffff;
            }
            selected[selectedCount++] = manager.Ships[i].Object;
        }
        if (!selectedCount) continue;
        for (std::int32_t i = 0; i < selectedCount; ++i) {
            auto* object = static_cast<Ship_AAR*>(selected[i]);
            if (gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) continue;
            std::uint32_t category = object->Type->Category;
            if (object->SquadronMarker != 0xff) {
                auto* first = static_cast<Ship_AAR*>(leaf::Get_First_Node_Link(object->Squadron));
                category = first->Type->Category;
                leaf::Detach_Embedded_Cell_RY(Grid_AAR(), object);
            }
            // Image-relative switch table at 0x1404fc3a8: 0,1->3; 2->4;
            // 3,4->1; 5->0; 6->5. Out-of-range categories are ignored.
            switch (category) {
            case 0: case 1: Append_Category_AAR(manager.Categories[3], object); break;
            case 2: Append_Category_AAR(manager.Categories[4], object); break;
            case 3: case 4: Append_Category_AAR(manager.Categories[1], object); break;
            case 5: Append_Category_AAR(manager.Categories[0], object); break;
            case 6: Append_Category_AAR(manager.Categories[5], object); break;
            default: break;
            }
        }
        leaf::Interleave_Formation_Categories_OX(self);
        void* anchor = manager.Anchors[anchorIndex];
        float bounds[3] = {0, 0, 0};
        if (!anchor) continue;
        // Recovered formation helper; signature declared by leaf_api_abd.hpp.
        leaf::Set_Capital_Ship_Formation_ABD(self, 5, manager.Categories[5].Count, bounds, anchor);
        bounds[0] = bounds[1] = bounds[2] = 0;
        std::int32_t category = 0;
        for (; category < 4; ++category) {
            const auto count = manager.Categories[category].Count;
            if (!count) continue;
            leaf::Squad_Bounds_Size_OW(self, category, bounds);
            leaf::Set_Capital_Ship_Formation_ABD(self, category, count, bounds, anchor);
            break;
        }
        if (category == 4) {
            leaf::Squad_Bounds_Size_OW(self, 4, bounds);
            leaf::Set_Capital_Ship_Formation_ABD(self, 4, manager.Categories[4].Count, bounds, anchor);
        } else {
            const float squared = (bounds[1] * bounds[1] + bounds[0] * bounds[0]) + bounds[2] * bounds[2];
            float radius = foundation::Square_Root(squared);
            ++category;
            if (category < 4) {
                radius = leaf::Set_Screen_Formation_VA(self, category, manager.Categories[category].Count, radius, anchor);
                ++category;
                for (; category < 4; ++category) radius = leaf::Set_Lead_Formation_ZQ(self, category, manager.Categories[category].Count, radius, anchor);
            }
            if (category == 4) leaf::Set_Transport_Ship_Formation_VA(self, 4, manager.Categories[4].Count, bounds, anchor);
        }
    }
    if (enabled()) {
        for (std::int64_t i = 0; i < shipCount; ++i) {
            auto* object = static_cast<Ship_AAR*>(manager.Ships[i].Object);
            // GameObjectClass slot 2, signature from call site 0x1404fc334:
            // RCX is the object, EDX=1; R8 contains the call target only.
            auto* behavior = reinterpret_cast<void* (*)(void*, std::uint32_t)>(object->VTable[2])(object, 1);
            if (behavior) {
                // Signature from call site 0x1404fc344: RCX=behavior, EDX=0;
                // R8 is the vtable scratch, and the result is ignored.
                auto** table = *static_cast<void***>(behavior);
                reinterpret_cast<void (*)(void*, std::uint32_t)>(table[82])(behavior, 0);
            }
        }
    }
    if (selected) reimpl::original<void (*)(void*, std::uint64_t)>(0x140769c94)(selected, 0);
}
REIMPL_REPLACE(0x1404fbb10, Arrange_Ship_Formations_AAR);
}
