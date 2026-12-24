#include "game/ai/perception_manager.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/memory.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/ime_reading.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
// Recovery group ox. Layout evidence and virtual targets are noted beside each use.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/collision/collision_common.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <d3d9.h>
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"

namespace {
// SpecialAbilityClass: mode restriction enum read by both entry points.
struct Ability_OX { void** VTable; std::uint8_t Padding[0x34]; std::uint32_t Mode; };
static_assert(offsetof(Ability_OX, VTable) == 0);
static_assert(offsetof(Ability_OX, Mode) == 0x3c);
bool Ability_Mode_Allowed_OX(Ability_OX* self) {
    auto* mode = game::Active_Game_Mode();
    if (!mode) return false;
    switch (self->Mode) {
    case 1: case 3: return true;
    case 2: return mode->Is_Tactical();
    case 4: return mode->Get_Sub_Mode_Type() == game::SubGameModeType::Space;
    case 5: return mode->Get_Sub_Mode_Type() == game::SubGameModeType::Land;
    case 12: return leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    default: return false;
    }
}
// TeamTargetingBehaviorClass inherits BehaviorClass; attached object at +0x28.
struct Team_Targeting_OX { std::uint8_t Padding[0x28]; void* Object; };
static_assert(offsetof(Team_Targeting_OX, Object) == 0x28);
struct Target_Object_OX { std::uint8_t Padding[0x348]; std::uint8_t Interface_Index; };
static_assert(offsetof(Target_Object_OX, Interface_Index) == 0x348);
}
namespace leaf {
std::uintptr_t SpecialAbilityClass_Apply_Mode_Checked_OX(void* object, void* source, void* target) {
    auto* self = static_cast<Ability_OX*>(object);
    if (!source || !target || !Ability_Mode_Allowed_OX(self)) return 0;
    // SpecialAbilityClass slot 30; BaseDestructionAbility 0x1406ef860 and
    // CombatBonusAbility 0x1406f42d0 consume (self, source, target), return AL.
    // Rule 5 preserves the complete RAX of the virtual tail forward.
    using Fn = std::uintptr_t (*)(void*, void*, void*);
    return reinterpret_cast<Fn>(self->VTable[30])(self, source, target);
}
REIMPL_REPLACE(0x14048e2d0, leaf::SpecialAbilityClass_Apply_Mode_Checked_OX);
std::uintptr_t SpecialAbilityClass_Remove_Mode_Checked_OX(void* object, void* source, void* target) {
    auto* self = static_cast<Ability_OX*>(object);
    if (!source || !target || !Ability_Mode_Allowed_OX(self)) return 0;
    // SpecialAbilityClass slot 31; CombatBonusAbility 0x1406f4cf0 consumes
    // all three pointers; base 0x14013b7d0 returns false. RAX tail forward.
    using Fn = std::uintptr_t (*)(void*, void*, void*);
    return reinterpret_cast<Fn>(self->VTable[31])(self, source, target);
}
REIMPL_REPLACE(0x14048e3e0, leaf::SpecialAbilityClass_Remove_Mode_Checked_OX);
bool TeamTargetingBehaviorClass_Member_Heading_Differs_OX(void* object, void* target) {
    auto* self = static_cast<Team_Targeting_OX*>(object);
    if (!self->Object) return false;
    // GameObjectClass primary slot 2, Get_Interface: 0x140395ac0,
    // (GameObjectClass*, int32 id) -> void*. Secondary subobjects are not used.
    using Fn = void* (*)(void*, std::int32_t);
    auto fn = (*reinterpret_cast<Fn* const*>(self->Object))[2];
    void* team = fn(self->Object, 0x16);
    if (!team) return false;
    if (static_cast<Target_Object_OX*>(target)->Interface_Index != 0xff) {
        if (void* resolved = Resolve_Transport_Target_NY(self, target)) target = resolved;
    }
    const auto count = collision::Interface_Member_Count(team);
    for (std::int32_t index = 0; index < count; ++index) {
        void* member = collision::Interface_Member_At(team, index);
        if (member && Objects_Heading_Differs_OQ(member, target)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x14062ed60, leaf::TeamTargetingBehaviorClass_Member_Heading_Differs_OX);

// Original name unknown. Keep fallback function pointers when an export is absent.
std::uintptr_t Load_Input_Method_Exports_OX() {
    return engine::ime::Initialize_IMM();
}
} // namespace leaf

namespace {
struct Dynamic_Vector_OX {
    void* VTable;
    void* Data;
    std::int32_t Count;
    std::uint32_t Capacity_Flags;
};
static_assert(sizeof(Dynamic_Vector_OX) == 0x18);
static_assert(offsetof(Dynamic_Vector_OX, VTable) == 0);
static_assert(offsetof(Dynamic_Vector_OX, Data) == 8);
static_assert(offsetof(Dynamic_Vector_OX, Count) == 0x10);
static_assert(offsetof(Dynamic_Vector_OX, Capacity_Flags) == 0x14);
// Original class name unknown: HUD state built by 0x140011f20. The embedded
// vectors' RTTI names were verified at engine::ui::HUD_Vector::Textures..engine::ui::HUD_Vector::Reticles.
#pragma pack(push, 1)
struct Targeting_HUD_OX {
    game_stl::Vector<void*> Objects;
    Dynamic_Vector_OX Draw_Text;
    void* Selected_Object;
    std::uint8_t Enabled;
    std::uint8_t Pad39[7];
    Dynamic_Vector_OX Game_Objects;
    std::int32_t Object_Id;
    std::uint8_t Pad5c[4];
    void* Owner;
    game_stl::Vector<void*> Lines;
    Dynamic_Vector_OX Line_Objects;
    void* Line_Owner;
    void* Line_Target;
    float Far_Position[3];
    std::uint8_t Padb4[4];
    void* State_Pointers[4];
    std::uint32_t State_Flags;
    std::uint64_t State_Value;
    std::uint64_t State_Pair;
    std::uint32_t State_Index;
    void* State_Object;
    std::uint32_t State_Count;
    std::uint8_t State_Enabled;
    std::uint8_t Padfd[3];
    void* Highlight_Objects[2];
    std::uint16_t Highlight_Flags;
    std::uint8_t Pad112[2];
    std::uint64_t Highlight_Value;
    std::uint32_t Highlight_Index;
    std::uint16_t Visible_Flags;
    std::uint8_t Pad122[6];
    void* Texture_Owner;
    Dynamic_Vector_OX Textures[65];
    void* Cached_Objects[26];
    std::int32_t Cached_Index;
    std::uint8_t Pad81c[4];
    void* Cached_State[5];
    std::uint8_t Cache_Enabled;
    std::uint8_t Pad849[7];
    void* Cached_Targets[3];
    Dynamic_Vector_OX Reticles;
    std::uint8_t Reticle_Enabled;
    std::uint8_t Pad881[3];
    std::uint32_t Reticle_Object_Id;
    void* Reticle_State[2];
    std::uint8_t Reticle_Flag;
    std::uint8_t Pad899[3];
    float Load_Factor;
    game_stl::List Reticle_List;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Bucket_Mask;
    std::uint64_t Bucket_Count;
    std::uint8_t List_Enabled;
    std::uint8_t Pad8d9[3];
    std::uint64_t List_State;
    std::uint8_t List_Flag;
    std::uint8_t Pad8e5[3];
    void* List_Objects[7];
    std::uint32_t List_Object_Count;
    std::uint8_t Pad924[4];
    std::uint32_t Selection_Count;
    std::int32_t Selection_Index;
    Dynamic_Vector_OX Selection;
    void* Selection_Objects[2];
    std::uint8_t Selection_Enabled;
    std::uint8_t Pad959[7];
    void* Selection_Target;
    std::uint8_t Pad968[0x10];
    std::uint32_t Selection_Flags;
};
#pragma pack(pop)
static_assert(offsetof(Targeting_HUD_OX, Objects) == 0x0);
static_assert(offsetof(Targeting_HUD_OX, Draw_Text) == 0x18);
static_assert(offsetof(Targeting_HUD_OX, Selected_Object) == 0x30);
static_assert(offsetof(Targeting_HUD_OX, Enabled) == 0x38);
static_assert(offsetof(Targeting_HUD_OX, Game_Objects) == 0x40);
static_assert(offsetof(Targeting_HUD_OX, Object_Id) == 0x58);
static_assert(offsetof(Targeting_HUD_OX, Owner) == 0x60);
static_assert(offsetof(Targeting_HUD_OX, Lines) == 0x68);
static_assert(offsetof(Targeting_HUD_OX, Line_Objects) == 0x80);
static_assert(offsetof(Targeting_HUD_OX, Line_Owner) == 0x98);
static_assert(offsetof(Targeting_HUD_OX, Line_Target) == 0xa0);
static_assert(offsetof(Targeting_HUD_OX, Far_Position) == 0xa8);
static_assert(offsetof(Targeting_HUD_OX, State_Pointers) == 0xb8);
static_assert(offsetof(Targeting_HUD_OX, State_Flags) == 0xd8);
static_assert(offsetof(Targeting_HUD_OX, State_Value) == 0xdc);
static_assert(offsetof(Targeting_HUD_OX, State_Pair) == 0xe4);
static_assert(offsetof(Targeting_HUD_OX, State_Index) == 0xec);
static_assert(offsetof(Targeting_HUD_OX, State_Object) == 0xf0);
static_assert(offsetof(Targeting_HUD_OX, State_Count) == 0xf8);
static_assert(offsetof(Targeting_HUD_OX, State_Enabled) == 0xfc);
static_assert(offsetof(Targeting_HUD_OX, Highlight_Objects) == 0x100);
static_assert(offsetof(Targeting_HUD_OX, Highlight_Flags) == 0x110);
static_assert(offsetof(Targeting_HUD_OX, Highlight_Value) == 0x114);
static_assert(offsetof(Targeting_HUD_OX, Highlight_Index) == 0x11c);
static_assert(offsetof(Targeting_HUD_OX, Visible_Flags) == 0x120);
static_assert(offsetof(Targeting_HUD_OX, Texture_Owner) == 0x128);
static_assert(offsetof(Targeting_HUD_OX, Textures) == 0x130);
static_assert(offsetof(Targeting_HUD_OX, Cached_Objects) == 0x748);
static_assert(offsetof(Targeting_HUD_OX, Cached_Index) == 0x818);
static_assert(offsetof(Targeting_HUD_OX, Cached_State) == 0x820);
static_assert(offsetof(Targeting_HUD_OX, Cache_Enabled) == 0x848);
static_assert(offsetof(Targeting_HUD_OX, Cached_Targets) == 0x850);
static_assert(offsetof(Targeting_HUD_OX, Reticles) == 0x868);
static_assert(offsetof(Targeting_HUD_OX, Reticle_Enabled) == 0x880);
static_assert(offsetof(Targeting_HUD_OX, Reticle_Object_Id) == 0x884);
static_assert(offsetof(Targeting_HUD_OX, Reticle_State) == 0x888);
static_assert(offsetof(Targeting_HUD_OX, Reticle_Flag) == 0x898);
static_assert(offsetof(Targeting_HUD_OX, Load_Factor) == 0x89c);
static_assert(offsetof(Targeting_HUD_OX, Reticle_List) == 0x8a0);
static_assert(offsetof(Targeting_HUD_OX, Buckets) == 0x8b0);
static_assert(offsetof(Targeting_HUD_OX, Bucket_Mask) == 0x8c8);
static_assert(offsetof(Targeting_HUD_OX, Bucket_Count) == 0x8d0);
static_assert(offsetof(Targeting_HUD_OX, List_Enabled) == 0x8d8);
static_assert(offsetof(Targeting_HUD_OX, List_State) == 0x8dc);
static_assert(offsetof(Targeting_HUD_OX, List_Flag) == 0x8e4);
static_assert(offsetof(Targeting_HUD_OX, List_Objects) == 0x8e8);
static_assert(offsetof(Targeting_HUD_OX, List_Object_Count) == 0x920);
static_assert(offsetof(Targeting_HUD_OX, Selection_Count) == 0x928);
static_assert(offsetof(Targeting_HUD_OX, Selection_Index) == 0x92c);
static_assert(offsetof(Targeting_HUD_OX, Selection) == 0x930);
static_assert(offsetof(Targeting_HUD_OX, Selection_Objects) == 0x948);
static_assert(offsetof(Targeting_HUD_OX, Selection_Enabled) == 0x958);
static_assert(offsetof(Targeting_HUD_OX, Selection_Target) == 0x960);
static_assert(offsetof(Targeting_HUD_OX, Selection_Flags) == 0x978);
void Initialize_Vector_OX(Dynamic_Vector_OX& vector, engine::ui::HUD_Vector kind, std::uint32_t capacity = 0) {
    engine::ui::Install_HUD_Vector(&vector, kind);
    vector.Data = nullptr;
    vector.Count = 0;
    vector.Capacity_Flags = capacity;
}
void Clear_Vector_OX(Dynamic_Vector_OX& vector, bool reticles = false) {
    void* data = vector.Data;
    if (!data) return;
    if ((vector.Capacity_Flags & 0x80000000) != 0) (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, data);
    else if (reticles) leaf::Delete_Targeting_Reticles_OQ(data, 3);
    else foundation::Deallocate(data);
    vector.Capacity_Flags &= 0x80000000;
    vector.Data = nullptr;
    vector.Count = 0;
}
} // namespace
namespace leaf {
void* Construct_Targeting_HUD_OX(void* object) {
    auto* self = static_cast<Targeting_HUD_OX*>(object);
    Initialize_Vector_OX(self->Draw_Text, engine::ui::HUD_Vector::Draw);
    self->Objects = {nullptr, nullptr, nullptr};
    Initialize_Vector_OX(self->Game_Objects, engine::ui::HUD_Vector::Objects);
    self->Selected_Object = nullptr;
    self->Object_Id = -1;
    self->Enabled = 1;
    self->Owner = nullptr;
    Initialize_Vector_OX(self->Line_Objects, engine::ui::HUD_Vector::Lines, 0x80000000);
    self->Lines = {nullptr, nullptr, nullptr};
    self->Line_Owner = nullptr;
    self->Line_Target = nullptr;
    for (float& position : self->Far_Position) position = 10000.0f; // 0x461c4000
    for (void*& pointer : self->State_Pointers) pointer = nullptr;
    self->State_Flags = 0;
    self->State_Pair = 0;
    self->State_Index = 0;
    self->State_Object = nullptr;
    self->State_Count = 0;
    self->State_Enabled = 0;
    self->Highlight_Objects[0] = self->Highlight_Objects[1] = nullptr;
    self->Highlight_Flags = 0;
    self->Highlight_Value = 0;
    self->Highlight_Index = 0;
    self->Visible_Flags = 1;
    self->Texture_Owner = nullptr;
    for (auto& vector : self->Textures) Initialize_Vector_OX(vector, engine::ui::HUD_Vector::Textures);
    for (void*& pointer : self->Cached_Objects) pointer = nullptr;
    self->Cached_Index = -1;
    for (void*& pointer : self->Cached_State) pointer = nullptr;
    self->Cache_Enabled = 0;
    for (void*& pointer : self->Cached_Targets) pointer = nullptr;
    Initialize_Vector_OX(self->Reticles, engine::ui::HUD_Vector::Reticles);
    self->Reticle_State[0] = self->Reticle_State[1] = nullptr;
    self->Reticle_Flag = 0;
    self->Load_Factor = 0.0f;
    self->Reticle_List = {nullptr, 0};
    auto* head = static_cast<game_stl::ListNode*>(foundation::Allocate(0x20));
    head->Next = head;
    head->Prev = head;
    self->Reticle_List.Head = head;
    self->Buckets = {nullptr, nullptr, nullptr};
    self->Bucket_Mask = 7;
    self->Bucket_Count = 8;
    self->Load_Factor = 1.0f;
    try { Assign_Qword_Storage_KO(&self->Buckets, 0x10, reinterpret_cast<std::uint64_t>(head)); }
    catch (...) { foundation::Deallocate_Sized(head,0x20);self->Reticle_List={nullptr,0};throw; }
    self->List_Enabled = 0;
    self->List_State = 0;
    self->List_Flag = 0;
    for (void*& pointer : self->List_Objects) pointer = nullptr;
    self->List_Object_Count = 0;
    Initialize_Vector_OX(self->Selection, engine::ui::HUD_Vector::Objects);
    self->Selection_Count = 0;
    self->Selection_Index = -1;
    Clear_Vector_OX(self->Selection);
    self->Selection_Objects[0] = self->Selection_Objects[1] = nullptr;
    self->Selection_Enabled = 1;
    self->Selection_Target = nullptr;
    self->Selection_Flags = 0;
    // Keep the post-allocation clears: allocator and assign helper may reenter.
    Clear_Vector_OX(self->Draw_Text);
    self->Reticle_Enabled = 0;
    self->Reticle_Object_Id = 0x3fffff;
    Clear_Vector_OX(self->Reticles, true);
    self->Selection_Count = 0;
    self->Selection_Index = -1;
    Clear_Vector_OX(self->Selection);
    self->Selection_Objects[0] = self->Selection_Objects[1] = nullptr;
    self->Selection_Enabled = 1;
    self->State_Value = 0;
    return self;
}
REIMPL_REPLACE(0x14002de90, leaf::Construct_Targeting_HUD_OX);
} // namespace leaf

namespace {
// BaseComponentClass virtuals verified against Base/Icon/BarComponentClass:
// slot 85 (0x14034bdb0, 0x14034c300, 0x14034c2a0) writes a pair of
// floats to the hidden result buffer and returns that buffer in RAX.
float* Component_Extent_OX(void* object, float* result) {
    using Fn = float* (*)(void*, float*);
    return (*reinterpret_cast<Fn* const*>(object))[85](object, result);
}
std::uintptr_t Hide_Component_OX(void* object) {
    // BaseComponentClass slot 15 (0x14034cda0), Shell override 0x14034cdb0:
    // self, uint8 hidden. Their incidental RAX differs; rule 5 applies.
    using Fn = std::uintptr_t (*)(void*, std::uint8_t);
    return (*reinterpret_cast<Fn* const*>(object))[15](object, 1);
}
const float* Component_Offset_OX(void* object) {
    // Private recovered Select_Subfield_300_Or_308, leaf_o.cpp.
    return static_cast<const float*>(leaf::Select_Subfield_300_Or_308_Entry(object));
}
const float* Component_Position_OX(void* object) {
    // Recovered statics::Field_Subobject_Or_Null<0x80,0x2f8>.
    return static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(object));
}
// Owner and component bundle used by 0x1403ea1b0. Components are created by
// its UI initialization and use the BaseComponentClass vtable family.
struct UI_Owner_OX {
    std::uint8_t Pad0[0xfc0];
    void* Camera;
    std::uint8_t Padfc8[0x40];
    float Scale_X;
    float Scale_Y;
    std::uint8_t Pad1010[0x11b4];
    std::uint32_t Layout_Flags;
};
static_assert(offsetof(UI_Owner_OX, Camera) == 0xfc0);
static_assert(offsetof(UI_Owner_OX, Scale_X) == 0x1008);
static_assert(offsetof(UI_Owner_OX, Scale_Y) == 0x100c);
static_assert(offsetof(UI_Owner_OX, Layout_Flags) == 0x21c4);
struct UI_Components_OX {
    std::uint8_t Pad0[0x50];
    void* Header;
    void* Border;
    void* First_Row[5];
    void* First_Decoration;
    void* Second_Decoration;
    void* Second_Row[9];
    void* Footer;
    void* Inline_Components[9];
    std::uint8_t Pad130[0x10];
    void* Extra;
    std::uint8_t Pad148[0x30];
    void* Last;
};
static_assert(offsetof(UI_Components_OX, Header) == 0x50);
static_assert(offsetof(UI_Components_OX, Border) == 0x58);
static_assert(offsetof(UI_Components_OX, First_Row) == 0x60);
static_assert(offsetof(UI_Components_OX, First_Decoration) == 0x88);
static_assert(offsetof(UI_Components_OX, Second_Decoration) == 0x90);
static_assert(offsetof(UI_Components_OX, Second_Row) == 0x98);
static_assert(offsetof(UI_Components_OX, Footer) == 0xe0);
static_assert(offsetof(UI_Components_OX, Inline_Components) == 0xe8);
static_assert(offsetof(UI_Components_OX, Extra) == 0x140);
static_assert(offsetof(UI_Components_OX, Last) == 0x178);
void Project_Component_OX(UI_Owner_OX* owner, void* component, float* point, float* screen) {
    leaf::Project_World_Point_BW(owner->Camera, point, &screen[0], &screen[1], nullptr);
    screen[0] = screen[0] * owner->Scale_X;
    screen[1] = screen[1] * owner->Scale_Y;
    leaf::Set_Component_Position_OQ(component, screen, nullptr, 1);
}
// DynamicVectorClass<void*> pointer storage. Reallocation copies capacity,
// including unused slots, as the inlined original does.
template <class Read>
void Append_Deferred_Pointer_OX(Dynamic_Vector_OX& vector, Read read) {
    auto capacity = static_cast<std::int32_t>(vector.Capacity_Flags & 0x7fffffff);
    auto count = vector.Count;
    if (capacity <= count) {
        auto increment = capacity / 10;
        if (increment < 10) increment = 10;
        auto new_capacity = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(increment);
        void* storage = vector.Data;
        const auto heap_flag = vector.Capacity_Flags & 0x80000000;
        if (new_capacity == 0) {
            if (storage) {
                Clear_Vector_OX(vector);
                count = 0;
            }
        } else {
            const auto length = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(new_capacity)));
            if (!storage) {
                if (heap_flag) storage = (*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, length * 8);
                else storage = reimpl::call<void*>(0x140769c9c, length > UINT64_MAX / 8 ? UINT64_MAX : length * 8);
                count = 0;
            } else {
                if (heap_flag) storage = (*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, storage, length * 8);
                else {
                    void* replacement = reimpl::call<void*>(0x140769c9c, length > UINT64_MAX / 8 ? UINT64_MAX : length * 8);
                    auto copied = capacity;
                    if (static_cast<std::int32_t>(new_capacity) < copied) copied = static_cast<std::int32_t>(new_capacity);
                    if (copied > 0) std::memcpy(replacement, storage, static_cast<std::size_t>(copied) * 8);
                    reimpl::call<void>(0x140769c94, storage);
                    storage = replacement;
                }
                if (static_cast<std::int32_t>(new_capacity) < count) count = static_cast<std::int32_t>(new_capacity);
            }
            vector.Data = storage;
            vector.Capacity_Flags = heap_flag | (new_capacity & 0x7fffffff);
            vector.Count = count;
        }
    }
    static_cast<void**>(vector.Data)[count] = read();
    ++vector.Count;
}
void Append_Pointer_OX(Dynamic_Vector_OX& vector, void* value) {
    Append_Deferred_Pointer_OX(vector, [value] { return value; });
}
} // namespace
namespace leaf {
std::uintptr_t Layout_Two_Component_Rows_OX(void* object, const float* position, void* bundle) {
    auto* owner = static_cast<UI_Owner_OX*>(object);
    auto* parts = static_cast<UI_Components_OX*>(bundle);
    std::uintptr_t result = Hide_Component_OX(parts->First_Decoration);
    result = Hide_Component_OX(parts->Footer);
    result = Hide_Component_OX(parts->Border);
    result = Hide_Component_OX(parts->Second_Decoration);
    if ((owner->Layout_Flags & 2) == 0) {
        for (void* component : parts->Second_Row) result = Hide_Component_OX(component);
        for (void* component : parts->First_Row) result = Hide_Component_OX(component);
        return result;
    }
    float height = 0;
    float screen[2] = {0, 0};
    if ((owner->Layout_Flags & 1) != 0) height = Component_Position_OX(parts->Header)[1];
    float extent[4]; // original result home area: rbp+0x48 through next save at +0x58
    auto layout = [&](void** components, std::size_t count) {
        const float* offset = Component_Offset_OX(components[0]);
        const float row_height = height + offset[1];
        float point[3] = {position[0] + offset[0], position[1] + row_height, position[2]};
        for (std::size_t i = 0; i < count; ++i) {
            void* component = components[i];
            Project_Component_OX(owner, component, point, screen);
            float* size = Component_Extent_OX(component, extent);
            result = reinterpret_cast<std::uintptr_t>(size);
            point[0] = point[0] + size[0];
        }
    };
    layout(parts->First_Row, 5);
    layout(parts->Second_Row, 9);
    return result;
}
REIMPL_REPLACE(0x1403db950, leaf::Layout_Two_Component_Rows_OX);
void Layout_Inline_Components_OX(void* object, const float* position, void* bundle) {
    auto* owner = static_cast<UI_Owner_OX*>(object);
    auto* parts = static_cast<UI_Components_OX*>(bundle);
    float point[3] = {position[0], position[1], position[2]};
    if ((owner->Layout_Flags & 1) != 0) point[1] = point[1] + Component_Position_OX(parts->Header)[1];
    if ((owner->Layout_Flags & 2) != 0) point[1] = point[1] + Component_Offset_OX(parts->Footer)[1];
    const float* offset = Component_Position_OX(parts->Inline_Components[0]);
    point[0] = point[0] + offset[0];
    point[1] = point[1] + offset[1];
    Dynamic_Vector_OX visible{nullptr, nullptr, 0, 0};
    auto add_visible = [&](void* component) {
        if (!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(component))) Append_Pointer_OX(visible, component);
    };
    for (std::size_t i = 0; i < 9; ++i) add_visible(parts->Inline_Components[i]);
    add_visible(parts->Extra);
    if (parts->Last) add_visible(parts->Last); // FoC corruption icon
    float screen[2] = {0, 0};
    float extent[2]; // rbp+0x67 through next local at +0x6f, exactly 8 bytes
    for (std::int32_t i = 0; i < visible.Count; ++i) {
        void* component = static_cast<void**>(visible.Data)[i];
        const float half_width = Component_Extent_OX(component, extent)[0] / 2.0f;
        point[0] = point[0] + half_width;
        Project_Component_OX(owner, component, point, screen);
        point[0] = point[0] + half_width;
    }
    if (visible.Data) reimpl::call<void>(0x140769c94, visible.Data);
}
REIMPL_REPLACE(0x1403dbc00, leaf::Layout_Inline_Components_OX);
} // namespace leaf

namespace {
// Unit ordering: GameObjectClass +0x298 is its type, whose +0x650
// selects one of the two formation categories (0/1).
struct Formation_Type_OX { std::uint8_t Padding[0x650]; std::int32_t Category; };
static_assert(offsetof(Formation_Type_OX, Category) == 0x650);
struct Formation_Unit_OX {
    std::uint8_t Pad0[0x110];
    void* Team_Data;
    std::uint8_t Pad118[0x180];
    Formation_Type_OX* Type;
    std::uint8_t Pad2a0[0xa8];
    std::uint8_t Team_Interface;
};
static_assert(offsetof(Formation_Unit_OX, Team_Data) == 0x110);
static_assert(offsetof(Formation_Unit_OX, Type) == 0x298);
static_assert(offsetof(Formation_Unit_OX, Team_Interface) == 0x348);
struct Formation_Owner_OX { std::uint8_t Pad0[0x78]; Dynamic_Vector_OX Units; };
static_assert(offsetof(Formation_Owner_OX, Units) == 0x78);
} // namespace
namespace leaf {
void Interleave_Formation_Categories_OX(void* object) {
    auto* self = static_cast<Formation_Owner_OX*>(object);
    const auto original_count = self->Units.Count;
    if (original_count <= 0) return;
    Dynamic_Vector_OX zero{nullptr, nullptr, 0, 0};
    Dynamic_Vector_OX one{nullptr, nullptr, 0, 0};
    for (std::int32_t i = 0; i < original_count; ++i) {
        auto* unit = static_cast<Formation_Unit_OX*>(static_cast<void**>(self->Units.Data)[i]);
        Formation_Unit_OX* representative = unit;
        if (unit->Team_Interface != 0xff) representative = static_cast<Formation_Unit_OX*>(Get_First_Node_Link(unit->Team_Data));
        const auto category = representative->Type->Category;
        if (category == 0) {
            // Capture the source buffer before an allocation, matching the original.
            auto** source = static_cast<void**>(self->Units.Data);
            Append_Deferred_Pointer_OX(zero, [&] { return source[i]; });
        } else if (category == 1) {
            auto** source = static_cast<void**>(self->Units.Data);
            Append_Deferred_Pointer_OX(one, [&] { return source[i]; });
        }
    }
    if (zero.Count != 0 && one.Count != 0) {
        Clear_Vector_OX(self->Units);
        auto** zeros = static_cast<void**>(zero.Data);
        auto** ones = static_cast<void**>(one.Data);
        if (zero.Count < one.Count) {
            const auto prefix = (one.Count - zero.Count) / 2;
            for (std::int32_t i = 0; i < prefix; ++i) Append_Deferred_Pointer_OX(self->Units, [&] { return ones[i]; });
            // Preserve the original's duplicate prefix: the paired ones restart
            // at index zero, while the suffix starts at prefix + zero.Count.
            for (std::int32_t i = 0; i < zero.Count; ++i) {
                Append_Deferred_Pointer_OX(self->Units, [&] { return ones[i]; });
                Append_Deferred_Pointer_OX(self->Units, [&] { return zeros[i]; });
            }
            for (std::int32_t i = zero.Count + prefix; i < one.Count; ++i) Append_Deferred_Pointer_OX(self->Units, [&] { return ones[i]; });
        } else {
            const auto prefix = one.Count / 2;
            for (std::int32_t i = 0; i < prefix; ++i) {
                Append_Deferred_Pointer_OX(self->Units, [&] { return ones[i]; });
                Append_Deferred_Pointer_OX(self->Units, [&] { return zeros[i]; });
            }
            const auto excess = zero.Count - one.Count;
            for (std::int32_t i = 0; i < excess; ++i) Append_Deferred_Pointer_OX(self->Units, [&] { return zeros[prefix + i]; });
            for (std::int32_t i = prefix; i < one.Count; ++i) {
                Append_Deferred_Pointer_OX(self->Units, [&] { return ones[i]; });
                Append_Deferred_Pointer_OX(self->Units, [&] { return zeros[excess + i]; });
            }
        }
    }
    if (zero.Data) reimpl::call<void>(0x140769c94, zero.Data);
    if (one.Data) reimpl::call<void>(0x140769c94, one.Data);
}
REIMPL_REPLACE(0x1404ff100, leaf::Interleave_Formation_Categories_OX);
} // namespace leaf

namespace {
// LandLocationPerceptualEvaluatorClass callback registered by 0x1406d5b70.
struct Perception_Player_OX { std::uint8_t Pad0[0x4c]; std::int32_t Id; };
static_assert(offsetof(Perception_Player_OX, Id) == 0x4c);
struct Perception_Context_Data_OX { std::uint8_t Pad0[0x50]; Perception_Player_OX* Player; };
static_assert(offsetof(Perception_Context_Data_OX, Player) == 0x50);
struct Perception_Context_OX { std::uint8_t Pad0[0x58]; Perception_Context_Data_OX* Data; };
static_assert(offsetof(Perception_Context_OX, Data) == 0x58);
struct Perception_Position_OX { std::uint8_t Pad0[0x78]; float Position[3]; };
static_assert(offsetof(Perception_Position_OX, Position) == 0x78);
struct Perception_Location_OX { std::uint8_t Pad0[0x30]; float Position[3]; };
static_assert(offsetof(Perception_Location_OX, Position) == 0x30);
struct Location_Evaluator_OX {
    void** VTable;
    std::uint8_t Pad8[0xa0];
    Perception_Position_OX* Object;
    std::uint8_t Padb0[0x40];
    Perception_Location_OX* Location;
};
static_assert(offsetof(Location_Evaluator_OX, VTable) == 0);
static_assert(offsetof(Location_Evaluator_OX, Object) == 0xa8);
static_assert(offsetof(Location_Evaluator_OX, Location) == 0xf0);
struct Land_Mode_OX { void** VTable; std::uint8_t Pad8[0x30]; void* Protection; };
static_assert(offsetof(Land_Mode_OX, VTable) == 0);
static_assert(offsetof(Land_Mode_OX, Protection) == 0x38);
} // namespace
namespace leaf {
bool Evaluate_Location_Protection_OX(void* object, void* context, double* result) {
    auto* self = static_cast<Location_Evaluator_OX*>(object);
    auto* mode = static_cast<Land_Mode_OX*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 1));
    if (!mode) return false;
    if (!mode->Protection) { *result = 0; return true; }
    auto* player = static_cast<Perception_Context_OX*>(context)->Data->Player;
    if (!player) { *result = 0; return true; }
    if (self->Object) {
        // LandModeClass slot 48, 0x1403b7f50: position pointer -> location.
        // The GameModeClass/SpaceModeClass folded implementation returns null.
        using Get = Perception_Location_OX* (*)(void*, const float*);
        auto* location = reinterpret_cast<Get>(mode->VTable[48])(mode, self->Object->Position);
        if (location && location != self->Location) {
            // LandLocationPerceptualEvaluatorClass slot 13, 0x1406d65d0;
            // inherited TacticalLocation implementation 0x140730470 agrees.
            using Set = void (*)(void*, Perception_Location_OX*);
            reinterpret_cast<Set>(self->VTable[13])(self, location);
        }
        if (!self->Location) { *result = 0; return true; }
    } else if (!self->Location) return false;
    *result = Position_Is_Outside_Protection_OR(mode->Protection, player->Id, self->Location->Position) ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x1406d5860, leaf::Evaluate_Location_Protection_OX);
} // namespace leaf

namespace {
struct Selection_Link_OX { void* VTable; void* Links; };
struct Selection_Object_OX {
    std::uint8_t Pad0[0x18];
    Selection_Link_OX Link;
    std::uint8_t Pad28[0x28];
    std::int32_t Id;
    std::uint8_t Pad54[0x24];
    float Position[2];
    std::uint8_t Pad80[0x230];
    Selection_Object_OX* Team;
    std::uint8_t Pad2b8[0x79];
    std::uint8_t Group;
    std::uint8_t Pad332[0x16];
    std::uint8_t Team_Interface;
    std::uint8_t Pad349[0x5e];
    std::uint8_t Disabled;
};
static_assert(offsetof(Selection_Object_OX, Link) == 0x18);
static_assert(offsetof(Selection_Object_OX, Id) == 0x50);
static_assert(offsetof(Selection_Object_OX, Position) == 0x78);
static_assert(offsetof(Selection_Object_OX, Team) == 0x2b0);
static_assert(offsetof(Selection_Object_OX, Group) == 0x331);
static_assert(offsetof(Selection_Object_OX, Team_Interface) == 0x348);
static_assert(offsetof(Selection_Object_OX, Disabled) == 0x3a7);
struct Selection_Node_OX {
    Selection_Node_OX* Previous;
    Selection_Node_OX* Next;
    void* Owner;
    Selection_Link_OX* Object_Link;
};
static_assert(offsetof(Selection_Node_OX, Next) == 8);
static_assert(offsetof(Selection_Node_OX, Object_Link) == 0x18);
struct Selection_Entry_OX { void* Owner; Selection_Node_OX Head; };
static_assert(offsetof(Selection_Entry_OX, Head) == 8);
struct Selection_Player_OX {
    std::uint8_t Pad0[0x4c];
    std::int32_t Id;
    std::uint8_t Pad50[0x40];
    Dynamic_Vector_OX Groups[10];
    std::uint8_t Pad180[0x228];
    std::int32_t Last_Group;
    std::int32_t Last_Tick;
};
static_assert(offsetof(Selection_Player_OX, Id) == 0x4c);
static_assert(offsetof(Selection_Player_OX, Groups) == 0x90);
static_assert(offsetof(Selection_Player_OX, Last_Group) == 0x3a8);
static_assert(offsetof(Selection_Player_OX, Last_Tick) == 0x3ac);
struct Selection_Mode_OX { void** VTable; std::uint8_t Pad8[0x10]; void* Registry; };
static_assert(offsetof(Selection_Mode_OX, VTable) == 0);
static_assert(offsetof(Selection_Mode_OX, Registry) == 0x18);
Selection_Mode_OX* Selection_Mode() { return *engine::modes::Manager_Field<Selection_Mode_OX*,0x38>(); }
std::int32_t Find_Selection_Id_OX(Dynamic_Vector_OX& group, std::int32_t id) {
    auto* data = static_cast<std::int32_t*>(group.Data);
    if (data) for (std::int32_t i = 0; i < group.Count; ++i) if (data[i] == id) return i;
    return -1;
}
} // namespace
namespace leaf {
std::uintptr_t Assign_Selection_Group_OX(void* object, std::int32_t group_index, std::uint8_t activate) {
    auto* self = static_cast<Selection_Player_OX*>(object);
    auto& group = self->Groups[group_index];
    auto* entry = reinterpret_cast<Selection_Entry_OX*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Selection_Mode()->Registry), self->Id));
    std::uintptr_t result = reinterpret_cast<std::uintptr_t>(entry);
    for (std::int32_t i = 0; i < group.Count; ++i) {
        auto* unit = static_cast<Selection_Object_OX*>(collision::Find_Object_By_Id(Selection_Mode()->Registry, static_cast<std::int32_t*>(group.Data)[i]));
        result = reinterpret_cast<std::uintptr_t>(unit);
        if (unit) unit->Group = 0xff;
    }
    if (!activate) group.Count = 0;
    if (!entry) return result;
    for (auto* node = entry->Head.Next; node != &entry->Head; node = node->Next) {
        result = reinterpret_cast<std::uintptr_t>(node->Object_Link);
        if (!node->Object_Link) continue;
        auto* unit = reinterpret_cast<Selection_Object_OX*>(reinterpret_cast<std::uint8_t*>(node->Object_Link) - offsetof(Selection_Object_OX, Link));
        if (unit->Team && unit->Team->Team_Interface != 0xff) unit = unit->Team;
        while (unit->Id != 0x3fffff) {
            std::int32_t existing_group = 0;
            for (; existing_group < 10; ++existing_group) if (Find_Selection_Id_OX(self->Groups[existing_group], unit->Id) >= 0) break;
            if (existing_group == 10) break;
            auto& old = self->Groups[existing_group];
            auto index = Find_Selection_Id_OX(old, unit->Id);
            if (index != -1) Erase_Dword_Vector_BP(&old, index);
        }
        const auto id = unit->Id;
        auto* scan = static_cast<std::int32_t*>(group.Data);
        std::int32_t found = -1;
        if (scan && group.Count > 0) {
            for (std::int32_t i = 0; i < group.Count; ++i, ++scan) {
                if (*scan == id) { found = i; break; }
            }
        }
        result = reinterpret_cast<std::uintptr_t>(scan);
        if (found != -1) continue;
        const auto capacity = static_cast<std::int32_t>(group.Capacity_Flags & 0x7fffffff);
        if (capacity <= group.Count) {
            auto increment = capacity / 10;
            if (increment < 10) increment = 10;
            foundation::set_dword_vector_capacity(&group, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(increment), 0, 1);
        }
        static_cast<std::int32_t*>(group.Data)[group.Count] = id;
        ++group.Count;
        auto* current = Current_Pointer(::players::Primary_Field<void>());
        result = reinterpret_cast<std::uintptr_t>(current);
        if (current == self) unit->Group = static_cast<std::uint8_t>(group_index);
    }
    auto* mode = Selection_Mode();
    if (!activate || !mode) return result;
    Drain_Player_Object_List_MP(mode->Registry, self->Id);
    float x = 0, y = 0;
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < group.Count; ++i) {
        auto* unit = static_cast<Selection_Object_OX*>(collision::Find_Object_By_Id(Selection_Mode()->Registry, static_cast<std::int32_t*>(group.Data)[i]));
        if (unit && unit->Disabled == 0) {
            Register_Object_And_Children_OR(Selection_Mode()->Registry, unit, self->Id);
            x = x + unit->Position[0];
            y = y + unit->Position[1];
            ++count;
        }
    }
    if (Current_Pointer(::players::Primary_Field<void>()) == self && self->Last_Group == group_index && count > 0) {
        const auto elapsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()) - static_cast<std::uint32_t>(self->Last_Tick));
        if (elapsed < *engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) {
            const float point[2] = {x / static_cast<float>(count), y / static_cast<float>(count)};
            // GameModeClass slot 61: Land/Space 0x1403b8190 returns Camera;
            // Galactic 0x14017d070 returns null.
            using Get = void* (*)(void*);
            void* camera = reinterpret_cast<Get>(mode->VTable[61])(mode);
            if (camera) reimpl::original<void (*)(void*, const float*)>(0x1402d03d0)(camera, point);
        }
    }
    self->Last_Group = group_index;
    self->Last_Tick = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    return static_cast<std::uint32_t>(self->Last_Tick);
}
REIMPL_REPLACE(0x14027fbf0, leaf::Assign_Selection_Group_OX);
} // namespace leaf

namespace {
// EnumConversionClass<T>, ObjectTypeClass<T>, and the exported
// ThePerceptionFunctionManagerClass: deleting destructor is slot 0.
// 0x14046ea70 establishes all globals through their typed factories.
struct Owned_Type_OX { void** VTable; };
static_assert(offsetof(Owned_Type_OX, VTable) == 0);
std::uintptr_t Delete_Type_Global_OX(Owned_Type_OX** global, std::uintptr_t previous) {
    auto* object = *global;
    if (!object) return previous;
    using Delete = void* (*)(void*, std::uint32_t);
    auto result = reinterpret_cast<Delete>(object->VTable[0])(object, 1);
    *global = nullptr;
    return reinterpret_cast<std::uintptr_t>(result);
}
}
namespace leaf {
std::uintptr_t Destroy_Type_Registries_OX() {
    std::uintptr_t result = 0;
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Movement_Class_Enum_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Weather_Category)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Surface_Enum_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Property)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_Application)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Force_Alignment)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_State)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Visibility)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Reachability)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Cell_Passability)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Occupation)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Ability_Activation)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Model_Animation)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Locomotor_State)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Formation_Formup_Wait)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Layer)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Light_Effect)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Damage)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Collision)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Formation_Grouping)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Move_Action)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Action_Relevance)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Clash_Type)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Difficulty)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Edge_Annotation)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Production_Queue)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Arrangement)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Emitter_Type)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Victory)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Corruption_Type)), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Proposal_Registry_Slot()), result);
    // Imported ThePerceptionFunctionManagerPtr points to the owning global.
    auto** manager = reinterpret_cast<Owned_Type_OX**>(&engine::ai::Perception_Manager_Slot());
    result = reinterpret_cast<std::uintptr_t>(manager);
    if (*manager) {
        Delete_Type_Global_OX(manager, result);
        // The original reloads the imported pointer after the destructor.
        manager = reinterpret_cast<Owned_Type_OX**>(&engine::ai::Perception_Manager_Slot());
        *manager = nullptr;
        result = reinterpret_cast<std::uintptr_t>(manager);
    }
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Goal_Registry_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Template_Registry_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Plan_Registry_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Evaluator_Registry_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Targeting_Priority_Registry_Slot()), result);
    result = Delete_Type_Global_OX(reinterpret_cast<Owned_Type_OX**>(&engine::ai::Difficulty_Registry_Slot()), result);
    foundation::Destroy_Fixed_Enum(foundation::Fixed_Enum::Sellable);
    return result;
}
REIMPL_REPLACE(0x14046f8a0, leaf::Destroy_Type_Registries_OX);
} // namespace leaf

namespace {
struct Object_Vector_Record_OX {
    std::uint8_t Uninitialized_Prefix[0x10];
    Dynamic_Vector_OX Objects;
    std::uint8_t Uninitialized_Tail[0x10];
};
static_assert(offsetof(Object_Vector_Record_OX, Objects) == 0x10);
static_assert(sizeof(Object_Vector_Record_OX) == 0x38);
Object_Vector_Record_OX* Allocate_Object_Records_OX(std::int32_t count, std::uintptr_t& result) {
    const auto length = static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    const auto limit = (UINT64_MAX - 8) / sizeof(Object_Vector_Record_OX);
    const auto bytes = length > limit ? UINT64_MAX : length * sizeof(Object_Vector_Record_OX) + 8;
    auto* allocation = reimpl::call<std::uint64_t*>(0x140769c9c, bytes);
    result = reinterpret_cast<std::uintptr_t>(allocation);
    if (!allocation) return nullptr;
    *allocation = length;
    auto* records = reinterpret_cast<Object_Vector_Record_OX*>(allocation + 1);
    for (std::uint64_t i = 0; i < length; ++i) {
        engine::ui::Install_HUD_Vector(&records[i].Objects, engine::ui::HUD_Vector::Objects);
        records[i].Objects.Data = nullptr;
        records[i].Objects.Count = 0;
        records[i].Objects.Capacity_Flags = 0;
    }
    // The original initializes with a cursor at record+0x20 and returns
    // that cursor after the loop; only the embedded vector is initialized.
    result = reinterpret_cast<std::uintptr_t>(records + length) + 0x20;
    return records;
}
}
namespace leaf {
std::uintptr_t Reserve_Object_Records_OX(void* object, std::int32_t capacity, std::uint8_t set_count, std::uint8_t copy) {
    auto* self = static_cast<Dynamic_Vector_OX*>(object);
    std::uintptr_t result = 0;
    if (!capacity) {
        // Private recovered clear routine; its null-storage path leaves RAX
        // untouched. Rule 5 permits zero for this path.
        if (self->Data) reimpl::original<void (*)(void*)>(0x1402e74a0)(self);
    } else {
        auto* old = static_cast<Object_Vector_Record_OX*>(self->Data);
        const auto length = static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        Object_Vector_Record_OX* storage;
        if (!old) {
            if (self->Capacity_Flags & 0x80000000) {
                storage = static_cast<Object_Vector_Record_OX*>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, length * sizeof(Object_Vector_Record_OX)));
                result = reinterpret_cast<std::uintptr_t>(storage);
            } else storage = Allocate_Object_Records_OX(capacity, result);
            self->Data = storage;
            self->Capacity_Flags = (self->Capacity_Flags & 0x80000000) | (static_cast<std::uint32_t>(capacity) & 0x7fffffff);
            self->Count = 0;
        } else {
            if (self->Capacity_Flags & 0x80000000) storage = static_cast<Object_Vector_Record_OX*>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))((*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(), 0, old, length * sizeof(Object_Vector_Record_OX)));
            else {
                storage = Allocate_Object_Records_OX(capacity, result);
                if (copy) {
                    auto copied = static_cast<std::int32_t>(self->Capacity_Flags & 0x7fffffff);
                    if (capacity < copied) copied = capacity;
                    for (std::int32_t i = 0; i < copied; ++i) Assign_Pointer_Vector_Record_KK(&storage[i], &static_cast<Object_Vector_Record_OX*>(self->Data)[i]);
                }
                if (self->Data) Delete_Object_Vector_Records_OQ(self->Data, 3);
            }
            self->Data = storage;
            result = static_cast<std::uint32_t>(capacity) & 0x7fffffff;
            self->Capacity_Flags = (self->Capacity_Flags & 0x80000000) | static_cast<std::uint32_t>(result);
            if (self->Count < capacity) capacity = self->Count;
            self->Count = capacity;
        }
    }
    if (set_count) {
        self->Count = static_cast<std::int32_t>(self->Capacity_Flags & 0x7fffffff);
        result = static_cast<std::uint32_t>(self->Count);
    }
    return result;
}
REIMPL_REPLACE(0x1403040e0, leaf::Reserve_Object_Records_OX);
} // namespace leaf
