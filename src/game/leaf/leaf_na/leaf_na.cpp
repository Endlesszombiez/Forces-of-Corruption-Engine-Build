#include "game/ui/command_bar_runtime.hpp"
#include "game/visibility/grid.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/device_state.hpp"
// Recovery group na. Names describe behavior where original names are unknown.
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "leaf_api_na.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/ai/target_location_reference.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*reinterpret_cast<Fn* const*>(object))[index];
}
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
// GameModeClass, active at 140b15418; mode kind is the dword at +c.
struct ModeState { void* VTable; std::uint32_t Unknown8; std::int32_t Kind; };
FIELD(ModeState, Kind, 0xc);
// alD3dDepthBuffer; surface creation in 140198c00, device slot 29.
struct DepthBuffer {
    void* VTable; std::uint8_t Pad8[8]; std::uint8_t Links[0x10];
    std::uint8_t Resource[0x18]; IDirect3DSurface9* Surface;
};
FIELD(DepthBuffer, VTable, 0); FIELD(DepthBuffer, Links, 0x10);
FIELD(DepthBuffer, Resource, 0x20); FIELD(DepthBuffer, Surface, 0x38);
// alD3dTextureCube: native texture returned by 140199310.
struct CubeTexture {
    void* VTable; std::uint8_t Pad8[8]; std::uint8_t Links[0x10];
    std::uint8_t Pad20[0x58]; IDirect3DCubeTexture9* Texture;
};
FIELD(CubeTexture, VTable, 0); FIELD(CubeTexture, Links, 0x10); FIELD(CubeTexture, Texture, 0x78);
// alScene list, inserted by slot 27 (140199c50): values are alRenderable's
// MultiLinkedListMember subobject at +10, not the complete object pointer.
struct RenderableView { void* VTable; std::uint8_t Pad8[8]; std::uint8_t Links[0x10]; };
FIELD(RenderableView, Links, 0x10);
struct RenderLink { RenderLink* Previous; RenderLink* Next; std::uint8_t Pad10[8]; void* Member; };
FIELD(RenderLink, Next, 8); FIELD(RenderLink, Member, 0x18);
struct Scene { std::uint8_t Pad0[0x118]; RenderLink Sentinel; };
FIELD(Scene, Sentinel, 0x118); static_assert(offsetof(Scene, Sentinel) + offsetof(RenderLink, Next) == 0x120);
// GUIGadgetTextClass: 1401ee440 constructs DrawTextClass via 14025b070
// and inserts the returned complete pointer into this dynamic vector.
struct GadgetText { std::uint8_t Pad0[0xa0]; void** Texts; std::int32_t Count; };
FIELD(GadgetText, Texts, 0xa0); FIELD(GadgetText, Count, 0xa8);
struct ModeSelection {
    std::uint8_t Pad0[0x18]; std::uint32_t Value; std::uint8_t Pad1C[0xb074];
    std::int32_t Selected, Tactical, Galactic;
};
FIELD(ModeSelection, Value, 0x18); FIELD(ModeSelection, Selected, 0xb090);
FIELD(ModeSelection, Tactical, 0xb094); FIELD(ModeSelection, Galactic, 0xb098);
// GameModeClass slot 72 guards its tactical data and fog arrays.
struct IndexRange { std::int32_t* First; std::int32_t* Last; };
FIELD(IndexRange, First, 0); FIELD(IndexRange, Last, 8);
struct TacticalMode {
    std::uint8_t Pad0[0x190]; std::int32_t PlayerCount; std::uint8_t Pad194[4];
    void** Tables; void* Fog;
};
FIELD(TacticalMode, PlayerCount, 0x190); FIELD(TacticalMode, Tables, 0x198); FIELD(TacticalMode, Fog, 0x1a0);
// GameObjectClass's BehaviorClass pointer array, established by 140388720.
struct BehaviorOwner { std::uint8_t Pad0[0x278]; void** Behaviors; std::uint8_t Pad280[8]; std::int8_t Count; };
FIELD(BehaviorOwner, Behaviors, 0x278); FIELD(BehaviorOwner, Count, 0x288);
// GameObjectPerceptualEvaluatorClass context's game object (same query family
// as leaf_ig). The +98 object has GameObjectClass's primary IRootClass vptr.
struct QueryOwner { std::uint8_t Pad0[0x98]; void* Object; };
FIELD(QueryOwner, Object, 0x98);
// BombingBlockStatus +28 is the task force retained by 1407d9080 from
// 14073db90; TacticalUnitAITargetLocationClass +28 is a GameObjectClass.
struct BombingStatus { std::uint8_t Base[0x28]; void* TaskForce; std::uint8_t Listener[0x10]; };
FIELD(BombingStatus, TaskForce, 0x28); FIELD(BombingStatus, Listener, 0x30);
struct TargetLocation { void* VTable; std::uint8_t Pad8[0x10]; std::uint8_t Listener[0x10]; void* Object; };
FIELD(TargetLocation, VTable, 0); FIELD(TargetLocation, Listener, 0x18); FIELD(TargetLocation, Object, 0x28);
#undef FIELD
// IRefCountClass / LuaVar slot 0: 1401f92b0, AddRef(self)->uint32.
// Slot 1: 1401f92c0, or GameObjectClass thunk 140340890, Release(self)->uint32.
std::uint32_t Release(void* object) { return Slot<std::uint32_t (*)(void*)>(object, 1)(object); }
// GameModeClass slot 72: 14013b7d0 (base/galactic) and 14017dc70
// (land/space), both set AL and read no parameters.
bool IsTacticalMode(void* self) { return Slot<bool (*)(void*)>(self, 72)(self); }
}

namespace leaf {
std::uintptr_t End_Tactical_UI_Mode_NA() {
    if (engine::ui::Tech_Tree().Active == 0) return 0;
    leaf::Reset_Command_Counter_AA(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0, 0);
    // Native BP result view preserves sentinel/name-comparison/fade RAX;
    // Count0 alone normalizes an untouched incoming register under rule5.
    std::uintptr_t result = leaf::Disable_Entry_By_Id_Result_BP(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Tech_Tree().Dialog, 1);
    auto* mode = *engine::modes::Manager_Field<ModeState*,0x38>();
    engine::ui::Tech_Tree().Dialog = -1;
    engine::ui::Tech_Tree().Active = 0;
    if (mode->Kind != 0 || *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() != 1) return result;
    // GameModeClass slot 30, 14013b7d0 / 14017dc70, bool(self).
    result = Slot<std::uintptr_t (*)(void*)>(mode, 30)(mode);
    if (static_cast<std::uint8_t>(result) == 0 || *engine::ui::Command_Bar_At<std::int32_t,0x140b2a8c8>() != 0) {
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>() = 0;
        *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>() = 0;
    }
    return result;
}
REIMPL_REPLACE(0x14011e790, leaf::End_Tactical_UI_Mode_NA);

std::uint32_t Lock_2D_Texture_NA(void* self, const tagRECT* rectangle, void** out) {
    if (!self) return 0;
    // alD3dTexture slot 6: 14018d9d0 (2D = 0), 140199300 (cube = 1).
    const auto kind = Slot<std::uint32_t (*)(void*)>(self, 6)(self);
    if (kind != 0) return kind;
    return Lock_Texture_Level_Zero_MS(self, out, rectangle);
}
REIMPL_REPLACE(0x14013e3e0, leaf::Lock_2D_Texture_NA);






std::uintptr_t alScene_Update_Renderables_NA(void* self, float delta) {
    auto* scene = static_cast<Scene*>(self);
    auto* node = scene->Sentinel.Next;
    std::uintptr_t result = 0;
    while (node != &scene->Sentinel) {
        void* member = node->Member;
        node = node->Next; // Advance before the virtual update can unlink it.
        auto* object = member ? reinterpret_cast<RenderableView*>(static_cast<std::uint8_t*>(member) - offsetof(RenderableView, Links)) : nullptr;
        // alRenderable slot 7: 14001fa90 noop; alLightSource 14014ac20,
        // alParticleGroup 140171120, alLensFlare 1407abd10, al3DCable
        // 1407b1800, alLightningBolt 1407e07a0 all accept (self,float).
        // Their residual RAX passes through under CODEX_INDIRECT rule 5.
        result = Slot<std::uintptr_t (*)(void*, float)>(object, 7)(object, delta);
    }
    return result;
}
REIMPL_REPLACE(0x14019a020, leaf::alScene_Update_Renderables_NA);

std::uint32_t Query_Registry_Dword_NA(void* key, const char* name, void* out, std::uint32_t fallback) {
    using Query = LSTATUS (WINAPI*)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
    DWORD bytes = 4, type;
    const auto status = (*reimpl::at<Query>(reimpl::Import::ADVAPI32_RegQueryValueExA))(static_cast<HKEY>(key), name, nullptr, &type, static_cast<LPBYTE>(out), &bytes);
    // Preserve the original inverted status test and unconditional fallback
    // write on the error path, even when the returned type does not match.
    if (status != 0) { std::memcpy(out, &fallback, 4); if (type == REG_DWORD) return 0; }
    return 0x80004005U;
}
REIMPL_REPLACE(0x1401a7220, leaf::Query_Registry_Dword_NA);

std::uint32_t Query_Registry_Block16_NA(void* key, const char* name, void* out, const void* fallback) {
    using Query = LSTATUS (WINAPI*)(HKEY, LPCSTR, LPDWORD, LPDWORD, LPBYTE, LPDWORD);
    DWORD bytes = 16, type;
    const auto status = (*reimpl::at<Query>(reimpl::Import::ADVAPI32_RegQueryValueExA))(static_cast<HKEY>(key), name, nullptr, &type, static_cast<LPBYTE>(out), &bytes);
    if (status != 0) {
        std::uint8_t value[16]; std::memcpy(value, fallback, 16); std::memcpy(out, value, 16);
        if (type == REG_BINARY) return 0;
    }
    return 0x80004005U;
}
REIMPL_REPLACE(0x1401a7290, leaf::Query_Registry_Block16_NA);

std::uint32_t Query_Registry_Dword_Alternate_NA(void* key, const char* name, void* out, std::uint32_t fallback) {
    return Query_Registry_Dword_NA(key, name, out, fallback);
}
REIMPL_REPLACE(0x1401a7300, leaf::Query_Registry_Dword_Alternate_NA);







std::uint32_t Select_Mode_Value_NA(void* self) {
    auto* selection = static_cast<ModeSelection*>(self);
    auto* mode = game::Active_Game_Mode();
    if (!mode || *engine::modes::Manager_Field<std::uint8_t,0x1e4>()) return 0;
    // GameModeClass slot 28: galactic 14017d070, land 14018ceb0,
    // space 14018cec0; each returns a 32-bit enum and reads no arguments.
    const auto kind = mode->Get_Sub_Mode_Type();
    if (kind == game::SubGameModeType::Galactic) selection->Selected = selection->Galactic;
    else if (kind == game::SubGameModeType::Land || kind == game::SubGameModeType::Space) selection->Selected = selection->Tactical;
    selection->Value = engine::simulation::Game_Speed_Frequency(selection->Selected);
    return selection->Value;
}
REIMPL_REPLACE(0x14027bf80, leaf::Select_Mode_Value_NA);




float GameMode_Fog_Fraction_NA(void* self, void* point) {
    if (IsTacticalMode(self) && engine::graphics::Fog_Of_War_Rendering()) {
        const auto value = reimpl::original<std::uint8_t (*)(void*, void*)>(0x1407dac80)(static_cast<TacticalMode*>(self)->Fog, point);
        return static_cast<float>(value) / 255.0f; // 1408054e8.
    }
    return 1.0f; // 1407ffaf8.
}
REIMPL_REPLACE(0x14035e450, leaf::GameMode_Fog_Fraction_NA);

std::uintptr_t GameMode_Decay_Player_Table_NA(void* self, std::int32_t index, void* range) {
    // Capture the full residual RAX from the AL-returning slot (rule 5).
    const auto result = Slot<std::uintptr_t (*)(void*)>(self, 72)(self);
    const bool tactical = static_cast<std::uint8_t>(result) != 0;
    auto* mode = static_cast<TacticalMode*>(self);
    if (tactical && mode->Tables && index >= 0 && index < mode->PlayerCount) {
        if (void* table = mode->Tables[index]) {
            // Recovered leaf_eh function has no header declaration.
            engine::visibility::Decay_Table_At_Indices(table, range);
            // The recovered helper is typed void; original RAX is its final
            // range cursor, equal to Last on both its empty and loop paths.
            return reinterpret_cast<std::uintptr_t>(static_cast<IndexRange*>(range)->Last);
        }
        return result;
    }
    return result;
}
REIMPL_REPLACE(0x140365760, leaf::GameMode_Decay_Player_Table_NA);

std::int32_t Notify_Behaviors_NA(void* self, void* argument) {
    auto* object = static_cast<BehaviorOwner*>(self);
    if (object->Count <= 0) return 0;
    std::int32_t i = 0, count;
    do {
        void* behavior = object->Behaviors[static_cast<std::int8_t>(i)];
        // BehaviorClass slot 14: 14001fa90 noop, PlanetaryBehaviorClass
        // 1403f7490 reads (self,GameObjectClass*,argument). Neither has a
        // meaningful return; this wrapper returns its own reloaded count.
        Slot<void (*)(void*, void*, void*)>(behavior, 14)(behavior, self, argument);
        count = object->Count;
        ++i;
    } while (i < count);
    return count;
}
REIMPL_REPLACE(0x140390a70, leaf::Notify_Behaviors_NA);

void** Copy_Lua_References_NA(void*, void** first, void** last, void** destination) {
    // LuaTable's vector<LuaVar*> (140652040 -> 1406519b0).
    for (; first != last; ++first, ++destination) {
        void* value = *first;
        *destination = value;
        if (value) Slot<std::uint32_t (*)(void*)>(value, 0)(value); // LuaVar AddRef, 1401f92b0.
    }
    return destination;
}
REIMPL_REPLACE(0x1406523a0, leaf::Copy_Lua_References_NA);

bool Query_Planet_Count_A_NA(void* self, void*, double* out) {
    auto* query = static_cast<QueryOwner*>(self);
    if (!query->Object) return false;
    // GameObjectClass primary slot 2, 140395ac0: Get_Interface(int32)->pointer.
    void* behavior = Slot<void* (*)(void*, std::int32_t)>(query->Object, 2)(query->Object, 3);
    *out = static_cast<double>(static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x130>(behavior, query->Object)));
    return true;
}
REIMPL_REPLACE(0x14065c220, leaf::Query_Planet_Count_A_NA);

bool Query_Planet_Count_B_NA(void* self, void*, double* out) {
    auto* query = static_cast<QueryOwner*>(self);
    if (!query->Object) return false;
    // GameObjectClass primary slot 2, 140395ac0, as above.
    void* behavior = Slot<void* (*)(void*, std::int32_t)>(query->Object, 2)(query->Object, 3);
    *out = static_cast<double>(static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8, 0x148>(behavior, query->Object)));
    return true;
}
REIMPL_REPLACE(0x14065eab0, leaf::Query_Planet_Count_B_NA);

void* BombingBlockStatus_Delete_NA(void* self, std::uint32_t flags) {
    auto* status = static_cast<BombingStatus*>(self);
    reimpl::use_original_vtable(status->Listener, 0x140857a30);
    reinterpret_cast<MultiLinkedListMember*>(status->Listener)->Unlink_All();
    if (status->TaskForce) Release(status->TaskForce); // LandTaskForceClass / LuaVar slot 1, 1401f92c0.
    Destroy_Lua_User_Var_LT(self);
    if (flags & 1) reimpl::call<void>(0x140769c94, self, std::size_t{0x50});
    return self;
}
REIMPL_REPLACE(0x1406e9180, leaf::BombingBlockStatus_Delete_NA);

void* TacticalUnitAITargetLocationClass_Delete_NA(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Target_Location_Reference(self,flags);
}
// 724be0 registration is owned by the native TargetLocation reference.
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c220(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Query_Planet_Count_A_NA(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65eab0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Query_Planet_Count_B_NA(self,context,const_cast<double*>(output)))!=0;}
}
