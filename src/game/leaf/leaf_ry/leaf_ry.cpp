#include "game/ai/property_lists.hpp"
#include "game/config/game_constants.hpp"
#include "game/render/teletype_text.hpp"
#include "game/input/ime_locale.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/model/vertex_declarations.hpp"
#include "game/render/device_state.hpp"
#include "game/net/float_quantizer.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_pw/leaf_api_pw.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <cstddef>

namespace {
// Local layouts from the assigned accessors; original names unknown.
struct Shader_Owner_RY {
    std::uint8_t Padding_0[0x68];
    void* Shader;
};
static_assert(offsetof(Shader_Owner_RY, Shader) == 0x68);
struct Free_Node_RY {
    std::uint8_t Padding_0[0x8];
    Free_Node_RY* Next;
};
static_assert(offsetof(Free_Node_RY, Next) == 0x8);
struct Free_Owner_RY {
    std::uint8_t Padding_0[0x18];
    Free_Node_RY* Head;
};
static_assert(offsetof(Free_Owner_RY, Head) == 0x18);
struct Key_RY {
    std::uint32_t Low;
    std::uint16_t High;
};
static_assert(offsetof(Key_RY, Low) == 0x0);
static_assert(offsetof(Key_RY, High) == 0x4);
struct Range_RY { std::uint8_t Data[16]; };
static_assert(sizeof(Range_RY) == 16);
struct Camera_Owner_RY {
    std::uint8_t Padding_0[0x40];
    void* Camera;
};
static_assert(offsetof(Camera_Owner_RY, Camera) == 0x40);
struct Cursor_RY {
    std::uint8_t Padding_0[0x80];
    void* Current;
    std::uint8_t Padding_88[0x88];
    void* End;
};
static_assert(offsetof(Cursor_RY, Current) == 0x80);
static_assert(offsetof(Cursor_RY, End) == 0x110);
struct Ids_RY {
    std::uint8_t Padding_0[0x1f4];
    std::uint32_t First;
    std::uint32_t Second;
    float Weight;
};
static_assert(offsetof(Ids_RY, First) == 0x1f4);
static_assert(offsetof(Ids_RY, Second) == 0x1f8);
static_assert(offsetof(Ids_RY, Weight) == 0x1fc);
struct Value_RY {
    std::uint8_t Padding_0[0xb4];
    std::uint32_t Value;
};
static_assert(offsetof(Value_RY, Value) == 0xb4);
struct Behavior_RY {
    std::uint8_t Padding_0[0x168];
    std::uint8_t Record;
};
static_assert(offsetof(Behavior_RY, Record) == 0x168);
struct Behavior_Owner_RY {
    std::uint8_t Padding_0[0xb8];
    Behavior_RY* Behavior;
};
static_assert(offsetof(Behavior_Owner_RY, Behavior) == 0xb8);
struct Triple_RY {
    std::uint8_t Padding_0[0x48];
    std::uint32_t X;
    std::uint32_t Y;
    std::uint32_t Z;
};
static_assert(offsetof(Triple_RY, X) == 0x48);
static_assert(offsetof(Triple_RY, Y) == 0x4c);
static_assert(offsetof(Triple_RY, Z) == 0x50);
struct Pending_RY {
    std::uint8_t Padding_0[0x1c8];
    std::uint32_t Count;
    std::uint8_t Padding_1cc[0x4];
    std::uint8_t Pending;
};
static_assert(offsetof(Pending_RY, Count) == 0x1c8);
static_assert(offsetof(Pending_RY, Pending) == 0x1d0);
struct Random_RY {
    std::uint8_t Padding_0[0x54];
    float Minimum;
    float Maximum;
};
static_assert(offsetof(Random_RY, Minimum) == 0x54);
static_assert(offsetof(Random_RY, Maximum) == 0x58);
struct Order_RY {
    std::uint8_t Padding_0[0x50];
    std::int32_t Order;
};
static_assert(offsetof(Order_RY, Order) == 0x50);
struct Cell_Owner_RY {
    std::uint8_t Padding_0[0x38];
    std::uint8_t Cell;
};
static_assert(offsetof(Cell_Owner_RY, Cell) == 0x38);
struct Generation_RY {
    std::uint8_t Padding_0[0x13c];
    std::uint32_t Generation;
};
static_assert(offsetof(Generation_RY, Generation) == 0x13c);
} // namespace

namespace leaf {

// 0x140025860: Noreturn std::_Xout_of_range; original name unknown.
void Throw_Invalid_Vector_Subscript_RY() { reimpl::original<void (*)(const char*)>(0x140740900)(reimpl::at<const char>(0x1407ffc68)); __assume(0); }
REIMPL_REPLACE(0x140025860, leaf::Throw_Invalid_Vector_Subscript_RY);

// 0x14013d890: Original name unknown; exact tiny accessor/forward.
void Stage_Light_Context_RY(const void* self) { Stage_Light_Context_LJ(self); }
REIMPL_REPLACE(0x14013d890, leaf::Stage_Light_Context_RY);

// 0x140177ff0: signature from call site 140177ffc: rcx global receiver, edx incoming ecx; caller 1401ae4c6 ignores rax; tail preserves rax.
std::uintptr_t Set_Render_Option_RY(std::uint32_t value) { void* renderer = *engine::graphics::Device_Field<void*>(); using Fn = std::uintptr_t (*)(void*, std::uint32_t); return (*static_cast<Fn**>(renderer))[77](renderer, value); }
REIMPL_REPLACE(0x140177ff0, leaf::Set_Render_Option_RY);

// 0x14017c4f0: Original name unknown; exact tiny accessor/forward.

// 0x14018d9d0: Original name unknown; exact tiny accessor/forward.
std::uint32_t Return_Zero_RY() { return 0; }
REIMPL_REPLACE(0x14018d9d0, leaf::Return_Zero_RY);

// 0x1401b0220: signature from call site 1401b0227: rcx member receiver, rdx name and xmm2 value established by callers 140181bf2, 140183ad1; tail rax forwarded.
std::uintptr_t Set_Shader_Float_RY(void* self, const char* name, float value) { void* shader = static_cast<Shader_Owner_RY*>(self)->Shader; using Fn = std::uintptr_t (*)(void*, const char*, float); return (*static_cast<Fn**>(shader))[30](shader, name, value); }
REIMPL_REPLACE(0x1401b0220, leaf::Set_Shader_Float_RY);

// 0x1401b4940: Original name unknown; exact tiny accessor/forward.
void* Pop_Free_Node_RY(void* self) {return static_cast<engine::graphics::Scene_Object_Iterator*>(self)->Next();}

// 0x1401d2fc0: Original name unknown; exact tiny accessor/forward.
void* Get_Optional_Global_Text_RY() {
    return engine::ime::Shared_Locale_Label();
}

// 0x140202500: Original name unknown; exact tiny accessor/forward.
std::uint32_t Hash_Six_Byte_Key_RY(const void* self) { const auto* key = static_cast<const Key_RY*>(self); return (std::uint32_t{key->High} << 16) ^ key->Low; }
REIMPL_REPLACE(0x140202500, leaf::Hash_Six_Byte_Key_RY);

// 0x14023bbd0: Original name unknown; exact tiny accessor/forward.
std::int64_t Float_Range_Array_Index_RY(void* self, float value, std::int32_t index) { return net::Encode_Float_Range(static_cast<std::byte*>(self) + static_cast<std::ptrdiff_t>(index) * 16, value); }
REIMPL_REPLACE(0x14023bbd0, leaf::Float_Range_Array_Index_RY);

// 0x140254a14: LuaCreateThread slot 10; implementation 140255080; Lua callback installed by 1402545ec, integer/pointer parameters rcx, rdx, r8.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Invoke_Create_Thread_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9) { using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t); return (*static_cast<Fn**>(self))[10](self, script, arguments, pass_r9); }
REIMPL_REPLACE(0x140254a14, leaf::Invoke_Create_Thread_RY);

// 0x140254b20: Original only spills r8/r9 into home space.
void Ignore_Callback_Arguments_RY(const char*, const char*, const char*) {  }
REIMPL_REPLACE(0x140254b20, leaf::Ignore_Callback_Arguments_RY);

// 0x140261a70: Original name unknown; exact tiny accessor/forward.
bool Camera_Pixel_Ray_RY(void* self, std::int32_t x, std::int32_t y, float* origin, float* direction) { return Camera_Pixel_Ray_KU(static_cast<Camera_Owner_RY*>(self)->Camera, x, y, origin, direction); }
REIMPL_REPLACE(0x140261a70, leaf::Camera_Pixel_Ray_RY);

// 0x1402787c0: Original name unknown; exact tiny accessor/forward.
bool Is_Current_At_End_RY(const void* self) {return engine::graphics::Teletype_Text_Complete(self);}
REIMPL_REPLACE(0x1402787c0, leaf::Is_Current_At_End_RY);

// 0x14028bbf0: Original name unknown; exact tiny accessor/forward.
void Set_Two_Ids_And_Weight_RY(void* self, std::uint32_t first, std::uint32_t second, float weight) { auto* value = static_cast<Ids_RY*>(self); value->Weight = weight; value->First = first; value->Second = second; }
REIMPL_REPLACE(0x14028bbf0, leaf::Set_Two_Ids_And_Weight_RY);

// 0x14028d930: Original name unknown; exact tiny accessor/forward.
void Set_Changed_Value_RY(void* self, std::uint32_t value) { auto* object = static_cast<Value_RY*>(self); if (object->Value != value) object->Value = value; }
REIMPL_REPLACE(0x14028d930, leaf::Set_Changed_Value_RY);

// 0x1402cd860: Original name unknown; exact tiny accessor/forward.
std::uint32_t Set_Camera_Track_Destination_RY(void* self, float* target, float speed, void* object) { return Set_Camera_Track_Destination_PW(self, target, speed, object); }
REIMPL_REPLACE(0x1402cd860, leaf::Set_Camera_Track_Destination_RY);

// 0x1403f94e0: Original name unknown; exact tiny accessor/forward.
void* Get_Behavior_Record_RY(void*, void* object) { return &static_cast<Behavior_Owner_RY*>(object)->Behavior->Record; }
REIMPL_REPLACE(0x1403f94e0, leaf::Get_Behavior_Record_RY);

// 0x140430910: Original name unknown; exact tiny accessor/forward.
void Set_Triple_RY(void* self, std::uint32_t x, std::uint32_t y, std::uint32_t z) { auto* value = static_cast<Triple_RY*>(self); value->X = x; value->Y = y; value->Z = z; }
REIMPL_REPLACE(0x140430910, leaf::Set_Triple_RY);

// 0x14044aed0: Original name unknown; exact tiny accessor/forward.
void Reset_Pending_State_RY(void* self) { auto* value = static_cast<Pending_RY*>(self); value->Pending = 0; value->Count = 0; }
REIMPL_REPLACE(0x14044aed0, leaf::Reset_Pending_State_RY);

// 0x14048d310: Original name unknown; exact tiny accessor/forward.
float Random_Stored_Range_RY(const void* self) { const auto* range = static_cast<const Random_RY*>(self); return leaf_h::Random_Float_Between(range->Minimum, range->Maximum); }
REIMPL_REPLACE(0x14048d310, leaf::Random_Stored_Range_RY);

// 0x1404d2940: Original name unknown; exact tiny accessor/forward.
bool Compare_Record_Order_RY(void*, const void* first, const void* second) { return static_cast<const Order_RY*>(first)->Order < static_cast<const Order_RY*>(second)->Order; }
REIMPL_REPLACE(0x1404d2940, leaf::Compare_Record_Order_RY);

// 0x1404f9d40: Target returns void; only direct caller of 1404f9d50 is this wrapper (leaf_jm REPORT).
void Detach_Embedded_Cell_RY(void* self, void* owner) { Detach_Cell_Element_JM(&static_cast<Cell_Owner_RY*>(self)->Cell, owner); }
REIMPL_REPLACE(0x1404f9d40, leaf::Detach_Embedded_Cell_RY);

// 0x140569ee0: Original name unknown; exact tiny accessor/forward.
void Ensure_Object_Subrecord_RY(void*, void* object) { Ensure_Sub_A8(object); }
REIMPL_REPLACE(0x140569ee0, leaf::Ensure_Object_Subrecord_RY);

// 0x140584860: Original name unknown; exact tiny accessor/forward.
void Flush_Deferred_Maps_RY(void* self) { Flush_Deferred_Maps_RS(self); }
REIMPL_REPLACE(0x140584860, leaf::Flush_Deferred_Maps_RY);

// 0x1405f95bc: TaskForceClass slot 35; implementations 1405f9dc0 / 1405fdbd0 read rcx, rdx, r8 and return rax; callback installed by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Command_35_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9) { using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t); return (*static_cast<Fn**>(self))[35](self, script, arguments, pass_r9); }
REIMPL_REPLACE(0x1405f95bc, leaf::TaskForce_Command_35_RY);

// 0x1405f964c: TaskForceClass slot 25; implementations 1405f9dc0 / 1405fdbd0 read rcx, rdx, r8 and return rax; callback installed by 1405f8760.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t TaskForce_Command_25_RY(void* self, void* script, void* arguments, std::uintptr_t pass_r9) { using Fn = std::uintptr_t (*)(void*, void*, void*, std::uintptr_t); return (*static_cast<Fn**>(self))[25](self, script, arguments, pass_r9); }
REIMPL_REPLACE(0x1405f964c, leaf::TaskForce_Command_25_RY);

// 0x140679740: Original name unknown; exact tiny accessor/forward.
bool Is_Before_Global_Generation_RY(const void* self) { return static_cast<const Generation_RY*>(self)->Generation < *engine::config::Game_Constants_Field<std::uint32_t,0x14f4>(); }
REIMPL_REPLACE(0x140679740, leaf::Is_Before_Global_Generation_RY);

// 0x1406b6960: 1406b6970 reads only rcx/rdx; returns no defined value (null path bare ret).
void Parse_Text_Crawl_If_Present_RY(void* self, void* entry) { if (entry) leaf::Parse_Text_Crawl_Entry_VM(self, entry); }
REIMPL_REPLACE(0x1406b6960, leaf::Parse_Text_Crawl_If_Present_RY);

// 0x1406fcbb4: Original name unknown; exact tiny accessor/forward.
void* Destroy_Force_Lightning_Subobject_RY(void* self, std::uint32_t flags) { return ForceLightningAbilityClass_Deleting_Destroy(static_cast<std::uint8_t*>(self) - 8, flags); }
REIMPL_REPLACE(0x1406fcbb4, leaf::Destroy_Force_Lightning_Subobject_RY);

// 0x14072aa70: InstantiationMarshallerClass RTTI; rax retains vtable address at ret.
void* Reset_Instantiation_Marshaller_RY(void* self) { engine::ai::Contrast_Marshaller_Instance_Storage()=nullptr; *static_cast<const void**>(self)=engine::ai::Instantiation_Marshaller_Base_Table(); return const_cast<void*>(engine::ai::Instantiation_Marshaller_Base_Table()); }
REIMPL_REPLACE(0x14072aa70, leaf::Reset_Instantiation_Marshaller_RY);

// 0x14072c2f0: signature from call site 14072c2f3: rcx receiver; callback registered at 14072fa20 with 1401ff040. Pointer fixup supplies receiver only; tail rax forwarded.
// Unused argument registers pass through: a narrower signature lets the compiler use them as scratch.
std::uintptr_t Fixup_Virtual_Pointer_RY(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9) { using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t); return (*static_cast<Fn**>(self))[14](self, pass_rdx, pass_r8, pass_r9); }
REIMPL_REPLACE(0x14072c2f0, leaf::Fixup_Virtual_Pointer_RY);

// 0x14072de70: Space/TacticalLocationPerceptualEvaluatorClass slot 17, 14072ebc0: rcx/rdx/r8 and byte r9, integer rax return.
std::uintptr_t Evaluate_Location_Enabled_RY(void* self, void* context, void* result) { using Fn = std::uintptr_t (*)(void*, void*, void*, std::uint8_t); return (*static_cast<Fn**>(self))[17](self, context, result, 1); }
REIMPL_REPLACE(0x14072de70, leaf::Evaluate_Location_Enabled_RY);
} // namespace leaf
