#include "game/render/link_emitters.hpp"
#include "game/modes/retreat_coordinator.hpp"
// Leaf group hz: one- to three-instruction thunks that tail-jump to a recovered
// routine. Each function takes the thunk's own parameters, applies the same
// `this` adjustment as the thunk (add/sub of rcx, or the pointer loaded from a
// field), and returns the target's result. Argument registers the thunk leaves
// alone are passed through unchanged.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_dd/leaf_api_dd.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_hz/leaf_api_hz.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/static_templates.hpp"

namespace {

// `this` moved by a constant (add rcx, N / sub rcx, N).
template <std::ptrdiff_t Delta>
void* Adjust(void* self) {
    return static_cast<std::uint8_t*>(self) + Delta;
}

// `this` replaced by the pointer stored at +Offset (mov rcx, [rcx+N]).
template <std::size_t Offset>
void* Load_Pointer(void* self) {
    return *reinterpret_cast<void**>(static_cast<std::uint8_t*>(self) + Offset);
}

// ---- 0x14013c040 -----------------------------------------------------------
// Thunk: mov rcx, [rcx+0xd0]; jmp 0x140173100. The sub-object at +0xd0 is the
// receiver. dl (the byte value) passes through.
void Set_Byte_414_Through_D0(void* self, std::uint8_t value) {
    leaf::Set_Byte_414_On_Entries(Load_Pointer<0xd0>(self), value);
}
REIMPL_REPLACE(0x14013c040, Set_Byte_414_Through_D0);

// ---- 0x14013da80 -----------------------------------------------------------
// Thunk into statics::Set_Two_Global_Float4 (one const float* argument).
void Set_Two_Global_Float4_12b70_701e0(const float* value) {
    statics::Set_Two_Global_Float4<0x140a12b70, 0x140a701e0>(value);
}
REIMPL_REPLACE(0x14013da80, Set_Two_Global_Float4_12b70_701e0);

// ---- 0x14013ebc0 -----------------------------------------------------------
// Thunk: jmp 0x140181c20 (no arguments). The target's body is in leaf_hp.cpp.
bool Global_Probe_Clear_Thunk() {
    return leaf::Global_Probe_Clear_Entry();
}
REIMPL_REPLACE(0x14013ebc0, Global_Probe_Clear_Thunk);

// ---- 0x1401fe5e0 -----------------------------------------------------------
// Thunk: jmp 0x1401fe4a0 with the same four arguments; returns the int32.
std::int32_t Enqueue_Reference_Fixup_Thunk(std::uint64_t destination, std::uint64_t saved,
                                           std::uint64_t auxiliary, std::uint32_t flags) {
    return leaf::Enqueue_Reference_Fixup_Entry(destination, saved, auxiliary, flags);
}
REIMPL_REPLACE(0x1401fe5e0, Enqueue_Reference_Fixup_Thunk);

// ---- 0x140281950 -----------------------------------------------------------
// Thunk: add rcx, 0x378; jmp 0x1404c5d50. Key registers and out pass through.
bool Find_Record_Flag2C_Thunk(void* self, std::uintptr_t key_a, std::uintptr_t key_b, std::uint8_t* out) {
    return leaf::Find_Record_Flag2C_Entry(Adjust<0x378>(self), key_a, key_b, out);
}
REIMPL_REPLACE(0x140281950, Find_Record_Flag2C_Thunk);

// ---- 0x140288880 -----------------------------------------------------------
// Thunk: add rcx, 0x2a8; jmp 0x140046b30. The source argument (rdx) passes through.
void* Assign_Pointer_Vector_Thunk(void* self, void* source) {
    return leaf::Assign_Pointer_Vector_BP(Adjust<0x2a8>(self), source);
}
REIMPL_REPLACE(0x140288880, Assign_Pointer_Vector_Thunk);

// ---- 0x14029e730 -----------------------------------------------------------
// Thunk: mov rcx, [rcx+8]; jmp 0x140135140. x and y (xmm1, xmm2) pass through.
float Terrain_Bilinear_Height_Thunk(void* self, float x, float y) {
    return leaf::Terrain_Bilinear_Height_CE(Load_Pointer<0x8>(self), x, y);
}
REIMPL_REPLACE(0x14029e730, Terrain_Bilinear_Height_Thunk);

// ---- 0x1402b6f90 -----------------------------------------------------------
// Thunk: add rcx, 0x498; jmp 0x1404f2fb0.
void Reset_Two_Sub_Objects_Thunk(void* self) {
    leaf::Reset_Two_Sub_Objects_Entry(Adjust<0x498>(self));
}
REIMPL_REPLACE(0x1402b6f90, Reset_Two_Sub_Objects_Thunk);

// ---- 0x140340890 -----------------------------------------------------------
// Thunk: add rcx, 8; jmp RefCountClass::Release (0x1401f92c0, returns the new
// count). The call is non-virtual, as the thunk's direct jump is.
}  // namespace

namespace leaf {
std::uint32_t RefCount_Release_Hz(void* self) {
    return engine::modes::Release_Retreat(self);
}
}  // namespace leaf
REIMPL_REPLACE(0x140340890, leaf::RefCount_Release_Hz);

namespace {

// ---- 0x1403bbcc0 / 0x1404d9770 / 0x1404d9780 -------------------------------
// Thunks: add rcx, N; jmp Set_Box_From_Corners_BY (0x14016f660). first and
// second (rdx, r8) pass through.
void Set_Box_From_Corners_Thunk_418(void* self, const float* first, const float* second) {
    leaf::Set_Box_From_Corners_BY(static_cast<float*>(Adjust<0x418>(self)), first, second);
}
REIMPL_REPLACE(0x1403bbcc0, Set_Box_From_Corners_Thunk_418);

void Set_Box_From_Corners_Thunk_390(void* self, const float* first, const float* second) {
    leaf::Set_Box_From_Corners_BY(static_cast<float*>(Adjust<0x390>(self)), first, second);
}
REIMPL_REPLACE(0x1404d9770, Set_Box_From_Corners_Thunk_390);

void Set_Box_From_Corners_Thunk_3a8(void* self, const float* first, const float* second) {
    leaf::Set_Box_From_Corners_BY(static_cast<float*>(Adjust<0x3a8>(self)), first, second);
}
REIMPL_REPLACE(0x1404d9780, Set_Box_From_Corners_Thunk_3a8);

// ---- 0x1403c1c44 / 0x1403c1d6c ---------------------------------------------
// Thunks: sub rcx, 8; jmp BehaviorClass::AddRef (0x1404c2ee0) and
// BehaviorClass::Release (0x1404c2f00). The receiver is the BehaviorClass
// subobject 8 bytes before the entry `this`.
std::uint32_t Behavior_AddRef_Thunk(void* self) {
    return static_cast<BehaviorClass*>(Adjust<-8>(self))->BehaviorClass::AddRef();
}
REIMPL_REPLACE(0x1403c1c44, Behavior_AddRef_Thunk);

std::uint32_t Behavior_Release_Thunk(void* self) {
    return static_cast<BehaviorClass*>(Adjust<-8>(self))->BehaviorClass::Release();
}
REIMPL_REPLACE(0x1403c1d6c, Behavior_Release_Thunk);

// ---- 0x1404d9750 -----------------------------------------------------------
// Thunk: mov rcx, [rcx+0x328]; jmp 0x140276ff0. index (edx) passes through.
std::uint64_t RtsScene_Select_Environment_Thunk(void* self, std::int32_t index) {
    return leaf::RtsScene_Select_Environment(Load_Pointer<0x328>(self), index);
}
REIMPL_REPLACE(0x1404d9750, RtsScene_Select_Environment_Thunk);

// ---- 0x1404d9790 -----------------------------------------------------------
// Thunk: mov rcx, [rcx+0x328]; jmp 0x140277030.
void Select_Random_Environment_Thunk(void* self) {
    leaf::Select_Random_Environment_CO(Load_Pointer<0x328>(self));
}
REIMPL_REPLACE(0x1404d9790, Select_Random_Environment_Thunk);

// ---- 0x14054dbf0 -----------------------------------------------------------
// Thunk: add rcx, 0x28; jmp 0x1404c4e30.
void Refresh_Key_Values_Thunk(void* self) {
    leaf::Refresh_Key_Values(Adjust<0x28>(self));
}
REIMPL_REPLACE(0x14054dbf0, Refresh_Key_Values_Thunk);

// ---- 0x1405ad4c0 -----------------------------------------------------------
// Thunk: jmp 0x14042cfc0 with the same arguments (force in edx).
void Clear_Queued_If_Marker_Matches_Thunk(void* self, std::int32_t force) {
    leaf_dd::LocomotorCommonClass_Clear_Queued_If_Marker_Matches(self, force);
}
REIMPL_REPLACE(0x1405ad4c0, Clear_Queued_If_Marker_Matches_Thunk);

// ---- 0x1406950e0 -----------------------------------------------------------
// Thunk: add rcx, 0x90; jmp 0x140695440 (statics::Clear_Tree instantiation).
void Clear_Tree_Thunk_90(void* self) {
    statics::Clear_Tree<0x1401b9a80, 0x20>(static_cast<void**>(Adjust<0x90>(self)));
}
REIMPL_REPLACE(0x1406950e0, Clear_Tree_Thunk_90);

}  // namespace

namespace leaf {
bool Find_Record_Flag2C_HZ(void* self, void* type, const void* name, std::uint8_t* out) {
    return Find_Record_Flag2C_Thunk(self, reinterpret_cast<std::uintptr_t>(type),
                                    reinterpret_cast<std::uintptr_t>(name), out);
}
}  // namespace leaf

namespace engine::graphics {void Set_Link_Emitter_Enabled(void* emitter,std::uint8_t value){::Set_Byte_414_Through_D0(emitter,value);}}
