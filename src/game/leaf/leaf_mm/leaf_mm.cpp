#include "game/modes/fogged_models.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/text/mutable_text.hpp"
#include "game/render/terrain_ribbon.hpp"
// Recovery group mm. Original names are unknown except the RTTI class names.
#include "core/hook.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

namespace {
// Fields tested by 0x140039380; original owner class unknown.
struct ActivationFlags { std::uint8_t Padding[0x110]; std::uint8_t Enabled; std::uint8_t Activated; };
static_assert(offsetof(ActivationFlags, Enabled) == 0x110);
static_assert(offsetof(ActivationFlags, Activated) == 0x111);
// SteamClass constructor 0x14006a000 and initialization 0x14006a250:
// the reference at +8 is the SteamAsyncSocketImpl made by 0x14006b370.
struct SteamFields { void* VTable; void* Socket; };
static_assert(offsetof(SteamFields, Socket) == 8);
// Intrusive object header and list owners, from the two insertion routines.
struct MemberObject { void* VTable; std::uint64_t Count; std::uint8_t Membership[0x38]; };
static_assert(offsetof(MemberObject, Membership) == 0x10);
struct RenderPassOwner { std::uint8_t Padding[0x1b0]; std::uint8_t PassList[8]; std::uint8_t TrackList[8]; };
static_assert(offsetof(RenderPassOwner, PassList) == 0x1b0);
static_assert(offsetof(RenderPassOwner, TrackList) == 0x1b8);
// DrawTextClass +0xc0 receives TextureRectClass from 0x14025ff10 in ctor 0x14025b070.
struct DrawTextFields { std::uint8_t Padding[0xc0]; void* Rectangle; };
static_assert(offsetof(DrawTextFields, Rectangle) == 0xc0);
// TacticalSuperWeaponBehaviorClass owner -> weapon state, read by 0x14042b450.
struct WeaponState { std::uint8_t Padding[0x30]; std::uint32_t Remaining; };
static_assert(offsetof(WeaponState, Remaining) == 0x30);
struct WeaponOwner { std::uint8_t Padding[0x148]; WeaponState* State; };
static_assert(offsetof(WeaponOwner, State) == 0x148);
struct WeaponBehavior { void* VTable; std::uint8_t Padding[0x20]; WeaponOwner* Owner; };
static_assert(offsetof(WeaponBehavior, Owner) == 0x28);
// ScheduledEventClass: EventClass/RefCountClass header and intrusive queue links.
struct ScheduledEvent { void* VTable; std::uint8_t Padding[8]; ScheduledEvent* Next; ScheduledEvent* Previous; };
static_assert(offsetof(ScheduledEvent, Next) == 0x10);
static_assert(offsetof(ScheduledEvent, Previous) == 0x18);
struct EventQueue { void* VTable; ScheduledEvent* First; ScheduledEvent* Last; std::uint32_t Count; };
static_assert(offsetof(EventQueue, First) == 8);
static_assert(offsetof(EventQueue, Last) == 0x10);
static_assert(offsetof(EventQueue, Count) == 0x18);
// BehaviorClass owner -> type record; 0x1404c36b0 selects the nonzero override.
struct TypeRecord { std::uint8_t Padding[0x1690]; std::uint32_t Override; };
static_assert(offsetof(TypeRecord, Override) == 0x1690);
struct BehaviorOwner { std::uint8_t Padding[0x298]; TypeRecord* Type; };
static_assert(offsetof(BehaviorOwner, Type) == 0x298);
struct BehaviorFields { void* VTable; std::uint8_t Padding[0x20]; BehaviorOwner* Owner; };
static_assert(offsetof(BehaviorFields, Owner) == 0x28);
// DatabaseObjectManagerClass<T> hash list: sentinel at +0x10, value +0x30.
// Constructors 0x1404e8920 / 0x1404e6f80 identify the manager family.
struct DatabaseNode { DatabaseNode* Next; std::uint8_t Padding[0x28]; void* Object; };
static_assert(offsetof(DatabaseNode, Next) == 0);
static_assert(offsetof(DatabaseNode, Object) == 0x30);
struct DatabaseManager { void* VTable; std::uint8_t HashTable[8]; DatabaseNode* Head; };
static_assert(offsetof(DatabaseManager, HashTable) == 8);
static_assert(offsetof(DatabaseManager, Head) == 0x10);
struct ModeHolder { std::uint8_t Padding[0x10]; void* Object; game::GameModeClass* Mode; };
static_assert(offsetof(ModeHolder, Object) == 0x10);
static_assert(offsetof(ModeHolder, Mode) == 0x18);
struct FloatOwner { std::uint8_t Padding[0xf0]; float Value; };
static_assert(offsetof(FloatOwner, Value) == 0xf0);
struct ServicedAIFields { std::uint8_t Padding[0x30]; std::uint32_t NextServiceFrame; };
static_assert(offsetof(ServicedAIFields, NextServiceFrame) == 0x30);
}

namespace leaf {
void Activate_When_Tactical_MM(void* self) {
    auto* flags = static_cast<ActivationFlags*>(self);
    if (*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a012>() != 1 && flags->Enabled != 0 && flags->Activated == 0) {
        auto* mode = game::Active_Game_Mode();
        // GameModeClass slot 30, shared declaration; 0x14013b7d0 / 0x14017dc70.
        if (mode && mode->Is_Tactical()) flags->Activated = 1;
    }
}
REIMPL_REPLACE(0x140039380, leaf::Activate_When_Tactical_MM);


std::uintptr_t Attach_Occlusion_Pass_MM(void* self, void* object) {
    auto* member = static_cast<MemberObject*>(object);
    auto* owner = static_cast<RenderPassOwner*>(self);
    if (Attach_Intrusive_Membership_BP(owner->PassList, member ? member->Membership : nullptr, 1)) {
        // OcclusionRenderPassClass slot 0, 0x1401f92b0. Its residual rax
        // passes through this tail forward (CODEX_INDIRECT rule 5).
        using AddRef = std::uintptr_t (*)(void*);
        return (*static_cast<AddRef**>(object))[0](object);
    }
    return 0;
}
REIMPL_REPLACE(0x14012dbf0, leaf::Attach_Occlusion_Pass_MM);

std::uintptr_t Attach_Terrain_Track_MM(void* self, void* object) {auto* track=static_cast<engine::graphics::Terrain_Ribbon*>(object);engine::graphics::Attach_Terrain_Ribbon(self,track);return track->RefCount;}

REIMPL_REPLACE(0x140137300, leaf::Attach_Terrain_Track_MM);


std::int32_t Unload_Render_Library_MM() {
    return engine::text::Unload();
}

std::uintptr_t DrawTextClass_Offset_Position_MM(void* self, float x, float y) {
    engine::graphics::Offset_Draw_Text_Position(self,x,y);return reinterpret_cast<std::uintptr_t>(self);
}
REIMPL_REPLACE(0x14025ba60, leaf::DrawTextClass_Offset_Position_MM);

bool DrawTextClass_Queue_MM(void* self) {
    return engine::graphics::Queue_Draw_Text(self);
}
REIMPL_REPLACE(0x14025bb00, leaf::DrawTextClass_Queue_MM);

std::uintptr_t DrawTextClass_Set_Extent_MM(void* self, float width, float height) {
    engine::graphics::Set_Draw_Text_Extent(self,width,height);return reinterpret_cast<std::uintptr_t>(self);
}
REIMPL_REPLACE(0x14025bc70, leaf::DrawTextClass_Set_Extent_MM);

bool TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM(void* self) {
    auto* behavior = static_cast<WeaponBehavior*>(self);
    auto* state = behavior->Owner->State;
    // TacticalSuperWeaponBehaviorClass slot 5, 0x14018ceb0 returns eax=1.
    using Period = std::uint32_t (*)(void*);
    const auto period = (*static_cast<Period**>(self))[5](self);
    state->Remaining -= period;
    if (static_cast<std::int32_t>(state->Remaining) > 0) return false;
    state->Remaining = 0;
    return true;
}
REIMPL_REPLACE(0x14042b450, leaf::TacticalSuperWeaponBehaviorClass_Tick_Countdown_MM);

bool ScheduledEventQueueClass_Append_MM(void* self, void* object) {
    return events::Append_Event(self,object);
}
// Registration lives in events/queue.cpp.

std::uint32_t BehaviorClass_Get_Override_MM(void* self) {
    // BehaviorClass slot 25, shared behavior.hpp: self only, int32/eax.
    using Get = std::uint32_t (*)(void*);
    const auto value = (*static_cast<Get**>(self))[25](self);
    auto* owner = static_cast<BehaviorFields*>(self)->Owner;
    if (owner && owner->Type && owner->Type->Override) return owner->Type->Override;
    return value;
}
REIMPL_REPLACE(0x1404c36b0, leaf::BehaviorClass_Get_Override_MM);

void DatabaseObjectManagerClass_Clear_MM(void* self) {
    if(engine::ai::Is_Evaluator_Manager(self)){engine::ai::Clear_Evaluator_Registry(self);return;}
    if((engine::ai::Is_Proposal_Manager(self)||engine::ai::Is_Goal_Manager(self)||engine::ai::Is_Template_Manager(self)||engine::ai::Is_Plan_Manager(self)||engine::ai::Is_Targeting_Priority_Manager(self)||engine::ai::Is_Difficulty_Manager(self))){engine::ai::Clear_Proposal_Manager(self);return;}
    auto* manager = static_cast<DatabaseManager*>(self);
    for (auto* node = manager->Head->Next; node != manager->Head; node = node->Next) {
        if (node->Object) {
            // DatabaseObjectManagerClass<T> slot 3, Delete_Object(self, object).
            // Implementations 0x140483e80, 0x140484dc0, 0x1404e7150,
            // 0x1404e9080, 0x1405e5e00, 0x1405e6860, 0x1405e79b0,
            // 0x1406b7570 agree on the two pointer parameters (void return).
            using Destroy = void (*)(void*, void*);
            (*static_cast<Destroy**>(self))[3](self, node->Object);
        }
    }
    // Recovered static hash-clear instantiation has no declaring header.
    reimpl::original<void (*)(void*)>(0x140145610)(manager->HashTable);
}
REIMPL_REPLACE(0x1404e88d0, leaf::DatabaseObjectManagerClass_Clear_MM);

bool Capture_Active_Mode_Object_MM(void* self) {return engine::modes::fog::Capture(self);}
REIMPL_REPLACE(0x1404eb4e0, leaf::Capture_Active_Mode_Object_MM);

float Get_Space_Override_Float_MM(void* self) {
    // GameModeClass slot 28: declared enum return, self only.
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Space)
        return static_cast<FloatOwner*>(self)->Value;
    if (*engine::config::Game_Constants_Field<std::uint8_t,0x1551>()) return *engine::config::Game_Constants_Field<float,0x1554>();
    return 0.0f;
}
REIMPL_REPLACE(0x14059c170, leaf::Get_Space_Override_Float_MM);

std::uint32_t ServicedAISystemClass_Schedule_MM(void* self) {
    const auto frame = *engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    // ServicedAISystemClass slot 3: purecall base does not return;
    // derived 0x140526110, 0x14035deb0, 0x1404de260 all return float xmm0.
    using Interval = float (*)(void*);
    float interval = (*static_cast<Interval**>(self))[3](self);
    interval *= static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    if ((0x1p+0) > static_cast<double>(interval))
        interval = (0x1p+0f);
    const auto ticks = _mm_cvttss_si64(_mm_set_ss(interval));
    const auto next = static_cast<std::uint32_t>(ticks) + frame;
    static_cast<ServicedAIFields*>(self)->NextServiceFrame = next;
    return next;
}
REIMPL_REPLACE(0x14064c4d0, leaf::ServicedAISystemClass_Schedule_MM);

bool ForceLightningAbilityClass_Check_Target_MM(void*, void* object) {
    if (!object) return false;
    // GameModeClass slot 28, 0x14018ceb0 (land) / 0x14018cec0 (space).
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Land) return false;
    return gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object)) == 0x28;
}
REIMPL_REPLACE(0x1406fd6b0, leaf::ForceLightningAbilityClass_Check_Target_MM);

std::uintptr_t PlanetIncomeGamblingAbilityClass_Notify_MM(void* self, void* object) {
    if (!object) return 0;
    auto* linked = gameobject::Find_Chain_Object_With_Marker(static_cast<GameObjectClass*>(object));
    if (!linked) return 0;
    // PlanetIncomeGamblingAbilityClass slot 31, 0x140708330: self,
    // object, linked object; bool al, with residual upper rax passed through.
    using Notify = std::uintptr_t (*)(void*, void*, GameObjectClass*);
    return (*static_cast<Notify**>(self))[31](self, object, linked);
}
REIMPL_REPLACE(0x140708840, leaf::PlanetIncomeGamblingAbilityClass_Notify_MM);
}
