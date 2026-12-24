#include "game/ai/task_force.hpp"
#include "game/events/ev_d/set_marker_id_event.hpp"
#include "game/ability/force_telekinesis_runtime.hpp"
#include "game/ability/vehicle_thief_runtime.hpp"
// Leaf group gg: object constructors and scalar deleting destructors. Original
// names are unknown; the names describe what each routine does. Each routine has
// the same instruction shape as the recovered sibling named in ASSIGNMENT.txt; the
// differences (vtable addresses, field offsets, sizes, constants) come from the
// target's disassembly.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>

#include "core/hook.hpp"
#include "leaf_api_gg.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/events/event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"

namespace leaf_gg {
namespace {

// ---- Perceptual evaluators (leaf_db and leaf_cx siblings) -------------------

struct HeadNode {
    void* Left_0;
    void* Parent_8;
    void* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
};
static_assert(offsetof(HeadNode, Parent_8) == 0x8);
static_assert(offsetof(HeadNode, Right_10) == 0x10);
static_assert(offsetof(HeadNode, IsNil_19) == 0x19);

struct VisiblePerceptual {
    void* Vptr_0;
    std::uint8_t Pad8[0x10];
    void* Vptr2_18;
    std::uint8_t Pad20[0x88 - 0x20];
    std::uint32_t Words_88[4];
    std::uint32_t Int_98;
    std::uint32_t Int_9c;
    void* Head_a0;
    void* Zero_a8;
};
static_assert(offsetof(VisiblePerceptual, Vptr2_18) == 0x18);
static_assert(offsetof(VisiblePerceptual, Words_88) == 0x88);
static_assert(offsetof(VisiblePerceptual, Int_98) == 0x98);
static_assert(offsetof(VisiblePerceptual, Head_a0) == 0xa0);

// Shared body of the two VisiblePerceptualEvaluatorClass constructors: the base
// constructor, two vtables, the flag and four words, and a self-linked head node.
void* Construct_Visible_Perceptual(void* self, const std::uint32_t* words, std::uint32_t flag,
                                   std::uintptr_t vtable_primary, std::uintptr_t vtable_secondary) {
    auto* obj = static_cast<VisiblePerceptual*>(self);
    game::Construct_Perceptual_Evaluator(self);
    reimpl::use_original_vtable(self, vtable_primary);
    reimpl::use_original_vtable(&obj->Vptr2_18, vtable_secondary);
    obj->Int_98 = flag;
    obj->Int_9c = 0;
    for (std::size_t i = 0; i < 4; ++i) {
        obj->Words_88[i] = words[i];
    }
    obj->Head_a0 = nullptr;
    obj->Zero_a8 = nullptr;
    auto* head = static_cast<HeadNode*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x80}));
    head->Left_0 = head;
    head->Parent_8 = head;
    head->Right_10 = head;
    head->Color_18 = 1;
    head->IsNil_19 = 1;
    obj->Head_a0 = head;
    return self;
}

// Fogged evaluator tree: the planet-based variant (sibling leaf_cx
// Construct_Fogged_Planet_Force_Evaluator_CX, planet vtables).
struct FogTreeHeader {
    FogTreeHeader* Left;
    FogTreeHeader* Parent;
    FogTreeHeader* Right;
    std::uint16_t ColorNil;
};
static_assert(offsetof(FogTreeHeader, ColorNil) == 0x18);

struct FoggedEvaluator {
    void* Primary;
    std::uint8_t Gap8[0x10];
    void* Secondary;
    std::uint8_t Gap20[0x68];
    std::uint32_t Words[4];
    std::uint32_t Kind, Unused;
    FogTreeHeader* Head;
    std::uint64_t Size;
    void* Listener;
    std::uint64_t FieldB8;
    std::uint8_t Flag;
    std::uint8_t GapC1[7];
    std::uint64_t FieldC8;
    std::uint32_t Code;
    std::uint8_t GapD4[4];
    void* Object;
};
static_assert(offsetof(FoggedEvaluator, Words) == 0x88 && offsetof(FoggedEvaluator, Head) == 0xa0 &&
              offsetof(FoggedEvaluator, Listener) == 0xb0 && offsetof(FoggedEvaluator, Code) == 0xd0 &&
              offsetof(FoggedEvaluator, Object) == 0xd8);

// Five vtables in the original: the visible pair at the start and the fogged
// trio (primary, secondary, listener) after it.
void* Construct_Fogged_Planet_Evaluator(void* self, void* object, std::uint32_t code, void* source,
                                        const std::uint32_t* words, std::uint32_t kind) {
    std::array<std::uint32_t, 4> cached;
    std::memcpy(cached.data(), words, 16);
    game::Construct_Perceptual_Evaluator(self);
    auto* view = static_cast<FoggedEvaluator*>(self);
    view->Primary = reimpl::at<void>(0x1408b4550);
    view->Secondary = reimpl::at<void>(0x1408b45a0);
    view->Unused = 0;
    view->Kind = kind;
    std::memcpy(view->Words, cached.data(), 16);
    view->Head = nullptr;
    view->Size = 0;
    auto* head = reimpl::call<FogTreeHeader*>(0x140769c58, std::uint64_t{0x80});
    head->Left = head;
    head->Parent = head;
    head->Right = head;
    head->ColorNil = 0x101;
    view->Head = head;
    view->Primary = reimpl::at<void>(0x1408b4638);
    view->Secondary = reimpl::at<void>(0x1408b46a0);
    view->Listener = reimpl::at<void>(0x1408b46b8);
    view->FieldB8 = 0;
    view->Flag = 0;
    view->FieldC8 = 0;
    view->Code = code;
    view->Object = object;
    auto* manager = statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(manager, source, &view->Listener, std::int32_t{0xe});
    return self;
}

// ---- Scalar deleting destructors -------------------------------------------

// Object of 0x190 bytes (a ForceTelekinesis-style ability) with two vtables and
// the dwords the deleting destructor clears. Layout as in leaf_dp.
struct TelekinesisAbilityGg {
    void* Vptr_0;
    void* Vptr_8;
    std::uint8_t Pad10[0x178 - 0x10];
    std::uint32_t Dword_178;
    std::uint32_t Dword_17c;
    std::uint32_t Dword_180;
    std::uint32_t Dword_184;
    std::uint32_t Dword_188;
    std::uint32_t Dword_18c;
};
static_assert(offsetof(TelekinesisAbilityGg, Vptr_8) == 0x8);
static_assert(offsetof(TelekinesisAbilityGg, Dword_18c) == 0x18c);

}  // namespace

// ---- 0x14072c4d0 ------------------------------------------------------------
// Constructor of VisiblePerceptualEvaluatorClass<TacticalLocationPerceptualEvaluatorClass>.
// Sibling: the galactic constructor (leaf_db, 0x140665ec0), with other vtables.
void* Construct_Visible_Perceptual_Tactical_Location(void* self, const std::uint32_t* words,
                                                     std::uint32_t flag) {
    return Construct_Visible_Perceptual(self, words, flag, 0x1408ce8a8, 0x1408ce8f8);
}
REIMPL_REPLACE(0x14072c4d0, leaf_gg::Construct_Visible_Perceptual_Tactical_Location);

// ---- 0x140659bd0 ------------------------------------------------------------
// Constructor of VisiblePerceptualEvaluatorClass<PlanetPerceptualEvaluatorClass>.
// Sibling: the galactic constructor (leaf_db, 0x140665ec0), with other vtables.
void* Construct_Visible_Perceptual_Planet(void* self, const std::uint32_t* words, std::uint32_t flag) {
    return Construct_Visible_Perceptual(self, words, flag, 0x1408b4550, 0x1408b45a0);
}
REIMPL_REPLACE(0x140659bd0, leaf_gg::Construct_Visible_Perceptual_Planet);

// ---- 0x140659ab0 ------------------------------------------------------------
// Constructor of FoggedPerceptualUnitEvaluatorClass<PlanetPerceptualEvaluatorClass>
// (with its visible base). Sibling: leaf_cx Construct_Fogged_Planet_Force_Evaluator_CX
// (0x1406d83c0), with the planet vtables in place of the force ones.
void* Construct_Fogged_Planet_Evaluator_Entry(void* self, void* object, std::uint32_t code, void* source,
                                              const std::uint32_t* words, std::uint32_t kind) {
    return Construct_Fogged_Planet_Evaluator(self, object, code, source, words, kind);
}
REIMPL_REPLACE(0x140659ab0, leaf_gg::Construct_Fogged_Planet_Evaluator_Entry);

}  // namespace leaf_gg

namespace leaf {
// ---- 0x1405b05a0 ------------------------------------------------------------
// Constructor of SetMarkerIDEventClass (RTTI name), derived from ScheduledEventClass:
// runs the base constructor, replaces the vtable, sets the qword at +0x48 to -1 and
// the dword at +0x20 to 0x35. Sibling: Construct_SetGuiIndex_Event (0x1405b1170).
struct SetMarkerIdFieldsGg {
    void* Vtable_0;
    std::uint8_t Pad_8[0x18];
    std::int32_t Field_20;
    std::uint8_t Pad_24[0x24];
    std::int64_t Field_48;
};
static_assert(offsetof(SetMarkerIdFieldsGg, Field_20) == 0x20);
static_assert(offsetof(SetMarkerIdFieldsGg, Field_48) == 0x48);

void* Construct_SetMarkerID_Event(void* self) {
    return ::new (self) SetMarkerIDEventClass();
}
REIMPL_REPLACE(0x1405b05a0, leaf::Construct_SetMarkerID_Event);

}  // namespace leaf

namespace leaf_gg {

// ---- 0x1406fe140 ------------------------------------------------------------
// Scalar deleting destructor of a telekinesis-style ability (RTTI
// ForceTelekinesisAbilityClass): sets the two vtables, clears the dwords at
// +0x178..+0x18c, runs the special-ability destructor (0x14048c8d0) and, when bit 0
// of flags is set, frees the 0x190-byte object. Returns self. Sibling:
// EarthquakeAttackAbilityClass_Scalar_Deleting_Destructor (0x1406f71d0).
void* ForceTelekinesisAbility_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* ability = static_cast<TelekinesisAbilityGg*>(self);
    engine::abilities::Install_Telekinesis_Table(self);
    ability->Dword_178 = 0;
    ability->Dword_17c = 0;
    ability->Dword_180 = 0;
    ability->Dword_184 = 0;
    ability->Dword_188 = 0;
    ability->Dword_18c = 0;
    game::Destroy_Special_Ability(self);
    if ((flags & 1u) != 0) {
        game_stl::Game_Delete(self,0x190);
    }
    return self;
}
REIMPL_REPLACE(0x1406fe140, leaf_gg::ForceTelekinesisAbility_Scalar_Deleting_Destructor);

// ---- 0x140711290 ------------------------------------------------------------
// Scalar deleting destructor of a 0x188-byte special ability (RTTI
// VehicleThiefAbilityClass): two vtables, a zeroed qword at +0x17c and a zeroed
// dword at +0x178 (the qword is unaligned for 8 bytes, so the struct is packed to
// 4), the special-ability destructor, and the free of 0x188 bytes when bit 0 is set.
// Sibling: Scalar_Deleting_Destructor_Two_VTables_Clear (0x1406ee7e0), which clears
// a qword at +0x178 and a dword at +0x180.
#pragma pack(push, 4)
struct VehicleThiefAbilityGg {
    void* Vptr_0;
    void* Vptr_8;
    std::uint8_t Pad10[0x178 - 0x10];
    std::uint32_t Dword_178;
    std::uint64_t Qword_17c;
    std::uint8_t Pad184[0x188 - 0x184];
};
#pragma pack(pop)
static_assert(offsetof(VehicleThiefAbilityGg, Dword_178) == 0x178);
static_assert(offsetof(VehicleThiefAbilityGg, Qword_17c) == 0x17c);
static_assert(sizeof(VehicleThiefAbilityGg) == 0x188);

void* VehicleThiefAbility_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* ability = static_cast<VehicleThiefAbilityGg*>(self);
    engine::abilities::Install_Vehicle_Thief_Table(self);
    ability->Qword_17c = 0;
    ability->Dword_178 = 0;
    game::Destroy_Special_Ability(self);
    if ((flags & 1u) != 0) {
        game_stl::Game_Delete(self,0x188);
    }
    return self;
}
REIMPL_REPLACE(0x140711290, leaf_gg::VehicleThiefAbility_Scalar_Deleting_Destructor);

// ---- 0x1406e91e0 ------------------------------------------------------------
// Scalar deleting destructor of a 0x120-byte object with three vtables (RTTI
// LandTaskForceClass): primary vtable at +0, secondaries at +0x28 and +0x38, then
// the base destructor 0x1405f9440 and the free of 0x120 bytes when bit 0 is set.
// Returns self. Its sibling is the registered 0x1403c1960 (another class).
struct LandTaskForceGg {
    void* Vptr_0;
    std::uint8_t Pad8[0x28 - 0x8];
    void* Vptr_28;
    std::uint8_t Pad30[0x38 - 0x30];
    void* Vptr_38;
    std::uint8_t Pad40[0x120 - 0x40];
};
static_assert(offsetof(LandTaskForceGg, Vptr_28) == 0x28);
static_assert(offsetof(LandTaskForceGg, Vptr_38) == 0x38);

void* LandTaskForce_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Task_Force(self,flags);
}
REIMPL_REPLACE(0x1406e91e0, leaf_gg::LandTaskForce_Scalar_Deleting_Destructor);

}  // namespace leaf_gg
