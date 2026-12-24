#include "game/players/color_lookup.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/render/render_task.hpp"
#include "leaf_api_se.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_hz/leaf_api_hz.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include <cstddef>
#include <cstdint>
#include <emmintrin.h>

namespace {
// Original names unknown. Each layout follows the named field accesses in
// the corresponding tiny routine; offsets are checked below.
struct Sort_Record_SE {
    std::uint8_t Padding_0[0x4];
    std::uint32_t Key;
};
static_assert(offsetof(Sort_Record_SE, Key) == 0x4);
struct Texture_Owner_SE {
    std::uint8_t Padding_0[0xf0];
    void** Texture;
};
static_assert(offsetof(Texture_Owner_SE, Texture) == 0xf0);
struct Render_Task_SE {
    std::uint8_t Padding_0[0x10];
    void* Renderable;
};
static_assert(offsetof(Render_Task_SE, Renderable) == 0x10);
struct GUI_Link_Pair_SE {
    std::uint8_t Padding_0[0x80];
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(offsetof(GUI_Link_Pair_SE, First) == 0x80);
static_assert(offsetof(GUI_Link_Pair_SE, Second) == 0x88);
struct Float_Channels_SE {
    std::uint8_t Padding_0[0x220];
    float Channels[5];
};
static_assert(offsetof(Float_Channels_SE, Channels) == 0x220);
struct Word_Owner_SE {
    std::uint8_t Padding_0[0x8c];
    std::uint16_t Value;
};
static_assert(offsetof(Word_Owner_SE, Value) == 0x8c);
struct Table_Index_Owner_SE {
    std::uint8_t Padding_0[0x50];
    std::int32_t Index;
};
static_assert(offsetof(Table_Index_Owner_SE, Index) == 0x50);
struct Flag_Owner_SE {
    std::uint8_t Padding_0[0x271];
    std::uint8_t Flags;
};
static_assert(offsetof(Flag_Owner_SE, Flags) == 0x271);
struct Mask_Owner_SE {
    std::uint8_t Padding_0[0x518];
    std::uint64_t Mask;
};
static_assert(offsetof(Mask_Owner_SE, Mask) == 0x518);
struct Update_Owner_SE {
    std::uint8_t Padding_0[0x30];
    std::uint8_t Enabled;
};
static_assert(offsetof(Update_Owner_SE, Enabled) == 0x30);
struct Scale_Record_SE {
    std::uint8_t Padding_0[0x64];
    float Scale;
};
static_assert(offsetof(Scale_Record_SE, Scale) == 0x64);
struct Scale_Owner_SE {
    std::uint8_t Padding_0[0xc0];
    Scale_Record_SE* Record;
};
static_assert(offsetof(Scale_Owner_SE, Record) == 0xc0);
struct Dword_Value_SE {
    std::uint32_t Value;
};
static_assert(offsetof(Dword_Value_SE, Value) == 0x0);
struct List_Record_SE {
    std::uint8_t Padding_0[0x10];
    std::uint8_t List[1];
};
static_assert(offsetof(List_Record_SE, List) == 0x10);
struct List_Holder_SE {
    std::uint8_t Padding_0[0x1a0];
    List_Record_SE* Record;
};
static_assert(offsetof(List_Holder_SE, Record) == 0x1a0);
struct Wrapper_SE {
    std::uint8_t Padding_0[0x28];
    List_Holder_SE* Object;
};
static_assert(offsetof(Wrapper_SE, Object) == 0x28);
struct Double_Owner_SE {
    std::uint8_t Padding_0[0xc8];
    double Value;
};
static_assert(offsetof(Double_Owner_SE, Value) == 0xc8);
struct Linked_Owner_SE {
    void* Next;
    void* Owner;
};
static_assert(offsetof(Linked_Owner_SE, Next) == 0x0);
static_assert(offsetof(Linked_Owner_SE, Owner) == 0x8);
struct Float_Key_SE {
    std::uint8_t Padding_0[0x28];
    float Key;
};
static_assert(offsetof(Float_Key_SE, Key) == 0x28);
struct Count_Owner_SE {
    std::uint8_t Padding_0[0x48];
    std::int32_t Count;
};
static_assert(offsetof(Count_Owner_SE, Count) == 0x48);
struct Byte_Record_SE {
    std::uint8_t Padding_0[0xb8];
    std::uint8_t Value;
};
static_assert(offsetof(Byte_Record_SE, Value) == 0xb8);
struct Byte_Owner_SE {
    std::uint8_t Padding_0[0x50];
    Byte_Record_SE* Record;
};
static_assert(offsetof(Byte_Owner_SE, Record) == 0x50);
}  // namespace

namespace leaf {

// 0x1400225e0: Identity helper used by allocator wrappers.
void* Identity_SE(void* self) {
    return self;
}
REIMPL_REPLACE(0x1400225e0, leaf::Identity_SE);

// 0x1400f0e80: Descending dword comparator; subtraction wraps exactly as EAX.
std::uint32_t Compare_Descending_Dword_SE(const void* left, const void* right) {
    return static_cast<const Sort_Record_SE*>(right)->Key - static_cast<const Sort_Record_SE*>(left)->Key;
}
REIMPL_REPLACE(0x1400f0e80, leaf::Compare_Descending_Dword_SE);

// 0x14013f1c0: Effect compiler forward.
std::uintptr_t Compile_Effect_File_SE(const char* source, const char* destination) {
    return Compile_Effect_File_MW(source, destination);
}
REIMPL_REPLACE(0x14013f1c0, leaf::Compile_Effect_File_SE);

// 0x14014d2e0: Texture field at +0x20, with the target's null handling.

// 0x14015e0b0: alSimpleRenderTask -> alRenderable slot 9. Integer forwarding confirmed by
// 0x1407a8bc0, 0x1407b1bd0, 0x1407de530, 0x1407e0cf0; none returns a float.
std::uintptr_t Render_Task_Forward_SE(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9) {return engine::graphics::Draw_Simple_Render_Task(self,rdx,r8,r9);}

// 0x140196a40: Cache the byte and set render state 28.

// 0x1401e0000: GUIGadgetFrameClass slot 10, implementation 0x1401f91d0 reads DL.
// Keep all integer positions, including the upper bits left unchanged by mov dl,1.
std::uintptr_t GUI_Frame_Enable_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[10](self, (pass_rdx & ~std::uintptr_t{0xff}) | 1, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1401e0000, leaf::GUI_Frame_Enable_SE);

// 0x1401e3e90: Clear both qwords and preserve zero EAX.
std::uint32_t Clear_GUI_Links_SE(void* self) {
    auto* links = static_cast<GUI_Link_Pair_SE*>(self);
    links->Second = 0;
    links->First = 0;
    return 0;
}
REIMPL_REPLACE(0x1401e3e90, leaf::Clear_GUI_Links_SE);

// 0x140203c00: Float in XMM2; RAX retains the sign extended index.
std::int64_t Set_Float_Channel_SE(void* self, std::int32_t index, float value) {
    static_cast<Float_Channels_SE*>(self)->Channels[index] = value;
    return index;
}
REIMPL_REPLACE(0x140203c00, leaf::Set_Float_Channel_SE);

// 0x140227400: WS2_32!WSAGetLastError via the original import slot.



// 0x140271320: Word setter.
void Set_Word_Value_SE(void* self, std::uint16_t value) {
    static_cast<Word_Owner_SE*>(self)->Value = value;
}
REIMPL_REPLACE(0x140271320, leaf::Set_Word_Value_SE);

// 0x140281940: forward the owner index to the existing player-color lookup.
void* Lookup_Owner_Table_Element_SE(void* self) {
    return players::Lookup_Color(static_cast<Table_Index_Owner_SE*>(self)->Index);
}
REIMPL_REPLACE(0x140281940, leaf::Lookup_Owner_Table_Element_SE);

// 0x14034089c: Undo the secondary base adjustment before RefCount release.
std::uint32_t Release_Adjusted_Reference_SE(void* self) {
    return RefCount_Release_Hz(static_cast<std::uint8_t*>(self) - 8);
}
REIMPL_REPLACE(0x14034089c, leaf::Release_Adjusted_Reference_SE);

// 0x14034c370: MOVZX EAX followed by AND AL defines a full dword result.
std::uint32_t Get_Low_Flag_SE(const void* self) {
    return static_cast<const Flag_Owner_SE*>(self)->Flags & 1u;
}
REIMPL_REPLACE(0x14034c370, leaf::Get_Low_Flag_SE);

// 0x1403751e0: Test mask overlap.
bool Has_Mask_SE(const void* self, std::uint64_t mask) {
    return (static_cast<const Mask_Owner_SE*>(self)->Mask & mask) != 0;
}
REIMPL_REPLACE(0x1403751e0, leaf::Has_Mask_SE);

// 0x1403bc7b0: Conditional tail forward; 0x1403c01e0 has integer-only inputs and residual
// RAX exits. Rule 5 passes through its RAX; the untouched incoming RAX path returns zero.
std::uintptr_t Update_If_Enabled_SE(void* self) {
    if (static_cast<Update_Owner_SE*>(self)->Enabled != 0) {
        return reimpl::original<std::uintptr_t (*)(void*)>(0x1403c01e0)(self);
    }
    return 0;
}
REIMPL_REPLACE(0x1403bc7b0, leaf::Update_If_Enabled_SE);

// 0x14042d7a0: LocomotorCommonClass slot 27. All locomotor implementations in the slot
// table are 0x14001fa90 (ret); preserve all integer positions and residual RAX.
std::uintptr_t Locomotor_Forward_Slot27_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[27](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x14042d7a0, leaf::Locomotor_Forward_Slot27_SE);

// 0x140432790: Callers 0x140569bf9 and 0x14056a16c consume XMM0 as float.
float Get_Object_Scale_SE(void* unused, const void* object) {
    (void)unused;
    return static_cast<const Scale_Owner_SE*>(object)->Record->Scale;
}
REIMPL_REPLACE(0x140432790, leaf::Get_Object_Scale_SE);

// 0x140490460: Initialize a single dword.
void* Construct_Zero_Dword_SE(void* self) {
    static_cast<Dword_Value_SE*>(self)->Value = 0;
    return self;
}
REIMPL_REPLACE(0x140490460, leaf::Construct_Zero_Dword_SE);

// 0x1404dc5e0: Clear_Hash_Map<0x1404e0740,0x1404da170>, no header declaration.
void Clear_Global_Hash_Map_SE() {
    engine::ai::Clear_Hint_Sets();
}
REIMPL_REPLACE(0x1404dc5e0, leaf::Clear_Global_Hash_Map_SE);

// 0x1404e0180: Serviced AI schedule forward.
std::uint32_t Schedule_Serviced_AI_SE(void* self) {
    return ServicedAISystemClass_Schedule_MM(self);
}
REIMPL_REPLACE(0x1404e0180, leaf::Schedule_Serviced_AI_SE);

// 0x1405730e0: Lua guard target mode 1.
luascript::LuaTable* Guard_Target_Mode_One_SE(luascript::GameObjectWrapper* self, luascript::LuaScriptClass* script, luascript::LuaTable* parameters) {
    return GameObjectWrapper_Guard_Target(self, script, parameters, 1);
}
REIMPL_REPLACE(0x1405730e0, leaf::Guard_Target_Mode_One_SE);

// 0x14058bb90: Wrapped object member list at +0x10.
void* Get_Wrapped_List_SE(const void* self) {
    return static_cast<const Wrapper_SE*>(self)->Object->Record->List;
}
REIMPL_REPLACE(0x14058bb90, leaf::Get_Wrapped_List_SE);

// 0x1405f9604: TaskForceClass slot 41, 0x1405fff40 reads RCX/RDX/R8 and returns zero EAX.
// Binding installed at 0x1405f911b; preserve R9 as required for a virtual tail forward.
std::uintptr_t TaskForce_Forward_Slot41_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[41](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9604, leaf::TaskForce_Forward_Slot41_SE);

// 0x1405f9694: TaskForceClass slot 31, 0x1405fdc80 reads RCX/RDX/R8, returns RAX.
// Binding installed at 0x1405f8db5; integer-only Lua method arguments.
std::uintptr_t TaskForce_Forward_Slot31_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[31](self, pass_rdx, pass_r8, pass_r9);
}
REIMPL_REPLACE(0x1405f9694, leaf::TaskForce_Forward_Slot31_SE);

// 0x14065c110: Use CVTTSD2SI to retain the indefinite integer for NaN/overflow.
std::int64_t Truncate_Double_Value_SE(const void* self) {
    return _mm_cvttsd_si64(_mm_set_sd(static_cast<const Double_Owner_SE*>(self)->Value));
}
REIMPL_REPLACE(0x14065c110, leaf::Truncate_Double_Value_SE);

// 0x140688700: Initialize a link and its owner.
void* Construct_Linked_Owner_SE(void* self, void* owner) {
    auto* link = static_cast<Linked_Owner_SE*>(self);
    link->Next = nullptr;
    link->Owner = owner;
    return self;
}
REIMPL_REPLACE(0x140688700, leaf::Construct_Linked_Owner_SE);

// 0x1406b5f90: COMISS/SETA: strictly greater, false for unordered.
bool Compare_Descending_Float_SE(const void* left, const void* right) {
    return static_cast<const Float_Key_SE*>(right)->Key > static_cast<const Float_Key_SE*>(left)->Key;
}
REIMPL_REPLACE(0x1406b5f90, leaf::Compare_Descending_Float_SE);

// 0x1406cb910: Dword nonzero predicate.
bool Has_Nonzero_Count_SE(const void* self) {
    return static_cast<const Count_Owner_SE*>(self)->Count != 0;
}
REIMPL_REPLACE(0x1406cb910, leaf::Has_Nonzero_Count_SE);

// 0x1406cbbe0: MOVZX EAX returns a full dword.
std::uint32_t Get_Record_Byte_SE(const void* self) {
    return static_cast<const Byte_Owner_SE*>(self)->Record->Value;
}
REIMPL_REPLACE(0x1406cbbe0, leaf::Get_Record_Byte_SE);

// 0x1406d7f58: Secondary-base deleting destructor adjustment.
void* Delete_Adjusted_Perceptual_Evaluator_SE(void* self, std::uint32_t flags) {
    return GameObjectPerceptualEvaluatorClass_Delete(static_cast<std::uint8_t*>(self) - 0x18, flags);
}
REIMPL_REPLACE(0x1406d7f58, leaf::Delete_Adjusted_Perceptual_Evaluator_SE);

// 0x1406f0190: BasePowerAbilityClass slot 31, 0x1406eff70 saves RCX/RDX, integer-only.
// signature from call site 0x1406f0196: RCX/RDX/R9 passed through; R8D explicitly zero.
std::uintptr_t Ability_Forward_With_Zero_SE(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) {
    (void)pass_r8;
    using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uint32_t, std::uintptr_t);
    return (*static_cast<Fn**>(self))[31](self, pass_rdx, 0, pass_r9);
}
REIMPL_REPLACE(0x1406f0190, leaf::Ability_Forward_With_Zero_SE);

}  // namespace leaf
