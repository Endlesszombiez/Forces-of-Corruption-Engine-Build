#include "game/leaf/leaf_fk/leaf_api_fk.hpp"
#include "game/foundation/random_state.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/terrain_tree.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/device_state.hpp"
// Leaf group fk: random range, handle, flag, name table, buffer, effect,
// parameter and tree routines. Original names are unknown for all of them; the
// names describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"

// Recovered in leaf_a/slot_flags.cpp (0x14013d400). Called directly, not
// forwarded, so the original is not reached through reimpl::call.
void Set_Slot_Object_Flags(std::int32_t slot, void* object, std::uint8_t first,
                           std::uint8_t second);

namespace leaf_fk {
namespace {

// ---- 0x1401a5890 -----------------------------------------------------------
// Original name unknown. When the int at +0 is zero, returns the float at
// +0x38. Otherwise advances the LCG state at 0x140a13e20 (state = state *
// 0x41c64e6d + 0xbdf, the two constants read from .rdata at 0x140851168 and
// 0x14085116c) and returns a float in [min, max): the state's bits 10..24
// scaled by 3.051851e-05 (1/32767, bits 0x38000100), then mapped onto
// [+0x04, +0x10). The float operations run in the original order.
struct RandomRange {
    std::int32_t Enabled_00;
    float Min_04;
    std::uint8_t Unknown08[0x08];
    float Max_10;
    std::uint8_t Unknown14[0x24];
    float Fixed_38;
};
static_assert(offsetof(RandomRange, Min_04) == 0x04);
static_assert(offsetof(RandomRange, Max_10) == 0x10);
static_assert(offsetof(RandomRange, Fixed_38) == 0x38);

float Random_Between_Or_Fixed(void* self) {
    const auto* range = static_cast<const RandomRange*>(self);
    if (range->Enabled_00 == 0) {
        return range->Fixed_38;
    }
    std::uint32_t* state = foundation::Free_Random_State_Field<std::uint32_t>();
    const std::uint32_t multiplier = (std::uint32_t{0x41c64e6du});
    const std::uint32_t increment = (std::uint32_t{0xbdfu});
    *state = multiplier * *state + increment;
    const auto bits = static_cast<std::int32_t>((*state >> 10) & 0x7fff);
    const float unit = static_cast<float>(bits) * 3.051851e-05f;
    return unit * (range->Max_10 - range->Min_04) + range->Min_04;
}

// ---- 0x1401a5980 -----------------------------------------------------------
// Original name unknown. Runs only when the byte at +0x44 and the int at +0 are
// both nonzero and the second argument is nonzero. Then it takes a handle from
// 0x14013d460 (argument 0x18, out pointer), passes the handle to 0x1401a6390
// with self, and calls 0x14013d400(0, 0, 0, 0) and 0x14013d4e0(3, 0, 0, 0).
// The second argument is only tested; r8 and r9 are not read by any callee
// before they are overwritten.
struct EnabledOwner {
    std::int32_t Value_00;
    std::uint8_t Unknown04[0x40];
    std::uint8_t Enabled_44;
};
static_assert(offsetof(EnabledOwner, Enabled_44) == 0x44);

void Run_When_Enabled_With_Handle(void* self, std::uintptr_t argument) {
    const auto* owner = static_cast<const EnabledOwner*>(self);
    if (owner->Enabled_44 == 0 || owner->Value_00 == 0 || argument == 0) {
        return;
    }
    std::uint64_t handle = 0;
    static_cast<bool>(leaf::Add_Int_To_Indexed_Entry_And_Lock(std::uint32_t{0x18}, &handle));
    leaf::Write_Bounds_Edges_XR(self, reinterpret_cast<void*>(handle));
    Set_Slot_Object_Flags(0, nullptr, 0, 0);
    leaf::Bump_Slot_B_Then_Tail_14017fc70(3, 0, 0, 0);  // 0x14013d4e0
}

// ---- 0x1401ac5b0 -----------------------------------------------------------
// Original name unknown. Releases the buffer at +0x9a0 through 0x1407842e0 (an
// aligned free that reads its header) and clears the pointer, then calls
// 0x140140500 with the subobject at +0x0c. 0x140140500 is a bare ret, and the
// original reaches it by a tail jump, so this routine returns nothing.
struct BufferOwner {
    std::uint8_t Unknown00[0x0c];
    std::uint8_t Subobject_0C[0x988];
    std::uint8_t Unknown994[0x0c];
    void* Buffer_9A0;
};
static_assert(offsetof(BufferOwner, Subobject_0C) == 0x0c);
static_assert(offsetof(BufferOwner, Buffer_9A0) == 0x9a0);



// ---- 0x1401ae9c0 -----------------------------------------------------------
// Original name unknown. Creates the no-shader solid colour effect (a
// technique named TNoShader that outputs the colour m_solidColor through the
// fixed-function pipeline) on the device returned by 0x1401771a0. The source
// text is at 0x14084e0d0 with its length in the global dword at 0x140a134d8.
// The effect pointer is stored at +0x68. D3DXCreateEffect's result is
// returned; on failure the original calls DebugBreak through its import slot.
struct EffectOwner {
    std::uint8_t Unknown00[0x68];
    void* Effect_68;
};
static_assert(offsetof(EffectOwner, Effect_68) == 0x68);

std::int32_t Create_Solid_Color_Effect(void* self) {
    return engine::graphics::Create_Solid_Color_Effect(self);
}

// ---- 0x1401b3be0 -----------------------------------------------------------
// Original name unknown. Forwards the float (fifth argument, on the stack) and
// the three register arguments unchanged to 0x14020e530 on the two children at
// +0x270 and +0x278, each only when it is non-null.
struct TwoChildOwner {
    std::uint8_t Unknown00[0x270];
    void* Child_270;
    void* Child_278;
};
static_assert(offsetof(TwoChildOwner, Child_270) == 0x270);
static_assert(offsetof(TwoChildOwner, Child_278) == 0x278);

void Forward_Float_To_Children(void* self, std::uintptr_t rdx, std::uintptr_t r8,
                               std::uintptr_t r9, float value) {
    auto* owner = static_cast<TwoChildOwner*>(self);
    if (owner->Child_270 != nullptr) {
        leaf::Set_Spatial_Cell_Size_XK(owner->Child_270, rdx, r8, r9, value);
    }
    if (owner->Child_278 != nullptr) {
        leaf::Set_Spatial_Cell_Size_XK(owner->Child_278, rdx, r8, r9, value);
    }
}

// ---- 0x1401b4ec0 -----------------------------------------------------------
// Original name unknown. Frees the four pointers at +0x08, +0x10, +0x18 and
// +0x20 with the unsized operator delete 0x140769c94, clearing each one that
// was set (no destructors run).
void Free_Four_Buffers(void* self) {engine::graphics::Clear_Mesh_Snapshot(self);}

// ---- 0x1401b6210 -----------------------------------------------------------
// Original name unknown. Applies four stored parameters in order: 0x140177df0
// (0, qword at +0x28, 0, dword at +0x14), 0x140177db0 (dword at +0x18),
// 0x140177e50 (qword at [+0x08]+0x38), and 0x140177ee0 (4, 0, 0, dword at +0x10,
// 0, dword at [+0x08]+0x30).
struct ParamSub {
    std::uint8_t Unknown00[0x30];
    std::uint32_t Dword_30;
    std::uint8_t Unknown34[0x04];
    std::uint64_t Qword_38;
};
static_assert(offsetof(ParamSub, Dword_30) == 0x30);
static_assert(offsetof(ParamSub, Qword_38) == 0x38);

struct ParamOwner {
    std::uint8_t Unknown00[0x08];
    ParamSub* Sub_08;
    std::uint32_t Dword_10;
    std::uint32_t Dword_14;
    std::uint32_t Dword_18;
    std::uint8_t Unknown1C[0x0c];
    std::uint64_t Qword_28;
};
static_assert(offsetof(ParamOwner, Sub_08) == 0x08);
static_assert(offsetof(ParamOwner, Dword_10) == 0x10);
static_assert(offsetof(ParamOwner, Dword_14) == 0x14);
static_assert(offsetof(ParamOwner, Dword_18) == 0x18);
static_assert(offsetof(ParamOwner, Qword_28) == 0x28);

void Apply_Stored_Parameters(void* self) {engine::graphics::Draw_Terrain_Stored_Colors(self);}
// ---- 0x1401b9cf0 -----------------------------------------------------------
// Original name unknown. Returns true for a non-negative HRESULT. For a
// negative one it sends the text from 0x140001000 to OutputDebugStringA
// followed by a newline, and returns false.
using OutputDebugStringAFn = void (*)(const char*);

bool Report_Failed_HResult(std::int32_t hr) {
    if (hr >= 0) {
        return true;
    }
    const char* message = static_cast<const char*>(leaf::Error_Code_Name_YG(hr));
    (*reimpl::at<OutputDebugStringAFn>(reimpl::Import::KERNEL32_OutputDebugStringA))(message);
    (*reimpl::at<OutputDebugStringAFn>(reimpl::Import::KERNEL32_OutputDebugStringA))("\n");
    return false;
}

// ---- 0x1401b9ed0 -----------------------------------------------------------
// Original name unknown. The holder at +0x08 points at a 0x40-byte node whose
// children at +0x30 and +0x38 are released through 0x1401ba4b0 with flag 1.
// The node is then freed with the sized operator delete (size 0x40) and the
// holder's pointer is cleared. Nothing happens when the holder pointer is null.
struct TreeNode40 {
    std::uint8_t Unknown00[0x30];
    TreeNode40* Child_30;
    TreeNode40* Child_38;
};
static_assert(sizeof(TreeNode40) == 0x40);
static_assert(offsetof(TreeNode40, Child_30) == 0x30);
static_assert(offsetof(TreeNode40, Child_38) == 0x38);

struct NodeHolder {
    std::uint8_t Unknown00[0x08];
    TreeNode40* Node_08;
};
static_assert(offsetof(NodeHolder, Node_08) == 0x08);

void Destroy_Owned_Node(void* self) {
    engine::graphics::Destroy_Terrain_Tree_Root(self);
}

// ---- 0x1401ba240 -----------------------------------------------------------
// Original name unknown. Destroys the children of a 0x40-byte node: each child
// at +0x30 and +0x38 is first destroyed recursively, then freed with the sized
// operator delete (size 0x40) and its pointer is cleared. The node itself is
// not freed.
void Destroy_Tree_Children(void* self) {
    engine::graphics::Clear_Terrain_Tree_Children(self);
}

}  // namespace
}  // namespace leaf_fk

REIMPL_REPLACE(0x1401a5890, leaf_fk::Random_Between_Or_Fixed);
REIMPL_REPLACE(0x1401a5980, leaf_fk::Run_When_Enabled_With_Handle);
REIMPL_REPLACE(0x1401b3be0, leaf_fk::Forward_Float_To_Children);
REIMPL_REPLACE(0x1401b9cf0, leaf_fk::Report_Failed_HResult);

namespace leaf {
float Random_Between_Or_Fixed_FK(void* self) {
    return leaf_fk::Random_Between_Or_Fixed(self);
}
void Forward_Scene_Cell_Size_FK(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9,float value) {
    leaf_fk::Forward_Float_To_Children(self,rdx,r8,r9,value);
}
}
