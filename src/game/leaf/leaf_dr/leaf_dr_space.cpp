#include "game/statics/msvc_stl.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "core/hook.hpp"
#include "game/statics/singletons.hpp"

#include <cstdint>
#include <cstring>

#include "game/leaf/leaf_dr/leaf_dr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"

// Virtual group leaf_dr: ModelComponentClass, PlanetAITargetLocationClass and
// SpaceLocationPerceptualEvaluatorClass methods. Original names are unknown; the
// names describe what each function does.

namespace leaf_dr {
namespace {

// The unset-location sentinel: the dword 0x5d5e0b6b, which is also the float bit
// pattern at .rdata 0x140800804 (about 1e18).
constexpr std::uint32_t kUnsetBits = 0x5d5e0b6b;

float Unset_Float() {
    float value;
    std::memcpy(&value, &kUnsetBits, sizeof value);
    return value;
}

}  // namespace

// 0x140354e80: ModelComponentClass slot 0 (22 instructions). Destroys the child
// object at +0xc8 (0x140271360, then the game's sized delete with size 0x20) and
// clears the pointer. The pointer is cleared on both paths. `this` is not freed,
// so this is not a deleting destructor.
void ModelComponentClass_Release_Child(void* self) {
    auto* component = static_cast<ModelComponentClass*>(self);
    void* child = component->Child_c8;
    if (child != nullptr) {
        leaf::Destroy_Preview_Scene_PE(child);
        game_stl::Game_Delete(child,0x20);
    }
    component->Child_c8 = nullptr;
}
REIMPL_REPLACE(0x140354e80, leaf_dr::ModelComponentClass_Release_Child);
extern "C" void* Owned_Component_Method_140354e80() noexcept { return reinterpret_cast<void*>(&leaf_dr::ModelComponentClass_Release_Child); }

// 0x140665770: PlanetAITargetLocationClass slot 14 (5 instructions). Zeroes the
// 16-byte result at rdx and returns that pointer in rax (the struct is returned
// through the hidden pointer). rcx (this) is not read.
Qword2* PlanetAITargetLocationClass_Clear_Pair(void* /*self*/, Qword2* out) {
    out->q[0] = 0;
    out->q[1] = 0;
    return out;
}
REIMPL_REPLACE(0x140665770, leaf_dr::PlanetAITargetLocationClass_Clear_Pair);

// 0x14072e3c0: SpaceLocationPerceptualEvaluatorClass slot 9 (20 instructions).
// Calls slot 10 of this with rdx and r8 unchanged (r8 is `out`), then scales
// *out by the int at 0x140b0a340 and divides by the int at +0x10 of the object at
// 0x140b15418. The original does not skip the divide when that object is null:
// ecx stays 0, so the result is the product divided by 0.0 (inf or NaN). That
// quirk is kept.
void SpaceLocationPerceptualEvaluatorClass_Scale_Result(void* self, std::uintptr_t source, double* out) {
    Call_Virtual_Slot<void>(self, 0x50, source, out);
    const double factor = static_cast<double>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    *out = factor * *out;
    std::int32_t divisor = 0;
    DivisorHolder* holder = *engine::modes::Manager_Field<DivisorHolder*,0x38>();
    if (holder != nullptr) {
        divisor = holder->Value_10;
    }
    *out = *out / static_cast<double>(divisor);
}
REIMPL_REPLACE(0x14072e3c0, leaf_dr::SpaceLocationPerceptualEvaluatorClass_Scale_Result);

// 0x1407302a0: SpaceLocationPerceptualEvaluatorClass secondary vtable slot 1
// (23 instructions). If the listener at +0x20 is set, unregisters this from the
// signal manager with flags 0x10, then clears the pointer on both paths.
void SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary(void* self) {
    auto* evaluator = static_cast<SpaceLocationPerceptualEvaluatorSecondary*>(self);
    ListenerObject* owner = evaluator->Owner_20;
    if (owner != nullptr) {
        void* manager = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, &owner->Key_38, self, std::uint64_t{0x10});
    }
    evaluator->Owner_20 = nullptr;
}
REIMPL_REPLACE(0x1407302a0, leaf_dr::SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary);

// 0x140730470: SpaceLocationPerceptualEvaluatorClass slot 13 (15 instructions).
// Stores the source pointer. A non-null source copies its int, int and float
// fields. A null source sets the two dwords and the float to the unset sentinel.
// The original leaves a temporary in eax on the copy path. That is not a return
// value, so the function is void.
void SpaceLocationPerceptualEvaluatorClass_Set_Source(void* self, const void* source) {
    auto* location = static_cast<SpaceLocationPerceptualEvaluatorClass*>(self);
    location->Source_f0 = const_cast<void*>(source);
    if (source != nullptr) {
        const auto* record = static_cast<const LocationSource*>(source);
        location->Value_f8 = record->Value_30;
        location->Value_fc = record->Value_34;
        location->Value_100 = record->Value_38;
        return;
    }
    const auto unset = static_cast<std::int32_t>(kUnsetBits);
    location->Value_f8 = unset;
    location->Value_fc = unset;
    location->Value_100 = Unset_Float();
}
REIMPL_REPLACE(0x140730470, leaf_dr::SpaceLocationPerceptualEvaluatorClass_Set_Source);

}  // namespace leaf_dr
