#include "game/anim/clip_storage.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/render_task.hpp"
#include "game/render/irradiance.hpp"
#include "game/render/render_state.hpp"
#include "game/render/effect_include.hpp"
#include "game/render/transform_state.hpp"
// Ready-retry leaf group ll. Descriptive names are original-name-unknown
// unless RTTI identifies the class; layouts follow the assigned disassemblies.
#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/anim/quantized_record.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"

#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace {
// Original 0x140a135e8: constant empty bytes; cleanup registration is separate.
constinit game_stl::String Last_List_Name_Fallback_LL{{}, 0, 0xf};
static_assert(std::is_trivial_v<game_stl::String>);
static_assert(std::is_trivially_destructible_v<game_stl::String>);

#define LL_FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)

// Plain 28-byte vector element: two words and six dwords, copied in that order.
struct Record28_LL { std::uint16_t First, Second; std::uint32_t Words[6]; };
LL_FIELD(Record28_LL, First, 0); LL_FIELD(Record28_LL, Second, 2);
LL_FIELD(Record28_LL, Words, 4); static_assert(sizeof(Record28_LL) == 28);
struct Render_Window_LL { std::uint8_t Unknown00[0x20]; std::uint32_t Left, Top, Right, Bottom; };
LL_FIELD(Render_Window_LL, Left, 0x20); LL_FIELD(Render_Window_LL, Top, 0x24);
LL_FIELD(Render_Window_LL, Right, 0x28); LL_FIELD(Render_Window_LL, Bottom, 0x2c);

// alD3dTextureEffectParam (RTTI 14081b340), base vtable 14081b250.
struct Texture_Param_LL {
    void* VTable; void* Parameter; std::uint32_t NameCrc;
    std::uint8_t Unknown14[4]; void* Texture; game_stl::String Name;
};
LL_FIELD(Texture_Param_LL, VTable, 0); LL_FIELD(Texture_Param_LL, Parameter, 8);
LL_FIELD(Texture_Param_LL, NameCrc, 0x10); LL_FIELD(Texture_Param_LL, Texture, 0x18);
LL_FIELD(Texture_Param_LL, Name, 0x20); static_assert(sizeof(Texture_Param_LL) == 0x40);
struct Vec4_LL { float Values[4]; };
static_assert(sizeof(Vec4_LL) == 16);
void Refresh_Basis_LL(bool inverse) {
    (void)engine::graphics::Transformed_Light_Basis(inverse,0);
}

struct Dynamic_Track_Vector_LL { void* VTable; void* Data; std::uint64_t Counts; };
LL_FIELD(Dynamic_Track_Vector_LL, VTable, 0); LL_FIELD(Dynamic_Track_Vector_LL, Data, 8);
LL_FIELD(Dynamic_Track_Vector_LL, Counts, 0x10); static_assert(sizeof(Dynamic_Track_Vector_LL) == 0x18);
// alRawJointAnim: three DynamicVectorClass members (RTTI at 81bde0/81bdf0).
struct Raw_Record_LL {
    game_stl::String Name; std::uint8_t Unknown20[8];
    Dynamic_Track_Vector_LL Translation, Scale, Rotation;
    AnimationBits Aux70, Aux80;
};
LL_FIELD(Raw_Record_LL, Name, 0); LL_FIELD(Raw_Record_LL, Translation, 0x28);
LL_FIELD(Raw_Record_LL, Scale, 0x40); LL_FIELD(Raw_Record_LL, Rotation, 0x58);
LL_FIELD(Raw_Record_LL, Aux70, 0x70); LL_FIELD(Raw_Record_LL, Aux80, 0x80);
static_assert(sizeof(Raw_Record_LL) == 0x90);
// Same record fields as QuantizedAnimationRecord, with allocator-neutral string storage.
struct Quantized_Record_LL {
    game_stl::String Name;
    std::uint64_t Flags20;
    float Offset28[3], Scale34[3];
    std::uint16_t TranslationIndex;
    std::uint8_t Unknown42[2];
    std::uint32_t Offset44[3];
    float Scale50[3];
    std::uint16_t ScaleIndex, DefaultRotation[4], RotationIndex;
    AnimationBits Aux68, Aux78;
};
LL_FIELD(Quantized_Record_LL, Name, 0); LL_FIELD(Quantized_Record_LL, Flags20, 0x20);
LL_FIELD(Quantized_Record_LL, Offset28, 0x28); LL_FIELD(Quantized_Record_LL, Scale34, 0x34);
LL_FIELD(Quantized_Record_LL, TranslationIndex, 0x40); LL_FIELD(Quantized_Record_LL, Offset44, 0x44);
LL_FIELD(Quantized_Record_LL, Scale50, 0x50); LL_FIELD(Quantized_Record_LL, ScaleIndex, 0x5c);
LL_FIELD(Quantized_Record_LL, RotationIndex, 0x66); LL_FIELD(Quantized_Record_LL, Aux68, 0x68);
LL_FIELD(Quantized_Record_LL, Aux78, 0x78); static_assert(sizeof(Quantized_Record_LL) == 0x88);
struct Three_Vectors_LL { std::uint64_t Words[9]; };
LL_FIELD(Three_Vectors_LL, Words, 0); static_assert(sizeof(Three_Vectors_LL) == 0x48);
struct Animation_Tables_LL {
    std::uint8_t Unknown00[0x18];
    game_stl::Vector<std::uint8_t> PackedRecords;
    game_stl::Vector<std::uint16_t> Words;
};
LL_FIELD(Animation_Tables_LL, PackedRecords, 0x18); LL_FIELD(Animation_Tables_LL, Words, 0x30);

// D3DLIGHT9 layout: constructor writes through the final attenuation fields.
struct Light_LL {
    std::uint32_t Type; float DiffuseRgb[3];
    std::uint64_t Zero10[4]; float Zero30;
    float Position[3]; float Direction[3]; float Range;
    std::uint64_t Zero50[3];
};
LL_FIELD(Light_LL, Type, 0); LL_FIELD(Light_LL, DiffuseRgb, 4);
LL_FIELD(Light_LL, Zero10, 0x10); LL_FIELD(Light_LL, Zero30, 0x30);
LL_FIELD(Light_LL, Position, 0x34); LL_FIELD(Light_LL, Direction, 0x40);
LL_FIELD(Light_LL, Range, 0x4c); LL_FIELD(Light_LL, Zero50, 0x50);
static_assert(sizeof(Light_LL) == 0x68);
// alD3dIncludeHandler (RTTI 14084e0c0), _makepath writes the directory at +8.

// Node teardown at 1401beb60: next at zero, 18 records starting at +0x18.
struct Text_Record88_LL {
    game_stl::WString Text;
    std::uint8_t Unknown20[0xc];
    std::uint32_t Color2c[4], Color3c[4];
    std::uint8_t Unknown4c[0xc];
};
LL_FIELD(Text_Record88_LL, Text, 0); LL_FIELD(Text_Record88_LL, Color2c, 0x2c);
LL_FIELD(Text_Record88_LL, Color3c, 0x3c); static_assert(sizeof(Text_Record88_LL) == 0x58);
struct Text_Node_LL { Text_Node_LL* Next; std::uint8_t Unknown08[0x10]; Text_Record88_LL Records[18]; };
LL_FIELD(Text_Node_LL, Next, 0); LL_FIELD(Text_Node_LL, Records, 0x18);
static_assert(sizeof(Text_Node_LL) == 0x648);
struct Text_Links_LL { Text_Node_LL* First; Text_Node_LL* Last; };
LL_FIELD(Text_Links_LL, First, 0); LL_FIELD(Text_Links_LL, Last, 8);
struct Named_Record64_LL {
    std::uint32_t Id; std::uint8_t Unknown04[4]; game_stl::String Name;
    std::uint64_t Value; std::uint32_t Count; std::uint8_t Flag;
    std::uint8_t Unknown35[3]; std::uint32_t Mode; std::uint8_t Unknown3c[4];
};
LL_FIELD(Named_Record64_LL, Id, 0); LL_FIELD(Named_Record64_LL, Name, 8);
LL_FIELD(Named_Record64_LL, Value, 0x28); LL_FIELD(Named_Record64_LL, Count, 0x30);
LL_FIELD(Named_Record64_LL, Flag, 0x34); LL_FIELD(Named_Record64_LL, Mode, 0x38);
static_assert(sizeof(Named_Record64_LL) == 0x40);
struct Text_Record_LL {
    game_stl::String Name; game_stl::WString Text; std::uint8_t Unknown40[0xc];
    std::uint32_t Color4c[4], Color5c[4];
};
LL_FIELD(Text_Record_LL, Name, 0); LL_FIELD(Text_Record_LL, Text, 0x20);
LL_FIELD(Text_Record_LL, Color4c, 0x4c); LL_FIELD(Text_Record_LL, Color5c, 0x5c);
struct List_Payload_LL { std::uint8_t Unknown00[8]; game_stl::String Name; };
LL_FIELD(List_Payload_LL, Name, 8);
struct List_Node_LL { List_Node_LL* Next; List_Node_LL* Prev; List_Payload_LL* Payload; };
LL_FIELD(List_Node_LL, Next, 0); LL_FIELD(List_Node_LL, Prev, 8); LL_FIELD(List_Node_LL, Payload, 0x10);
struct List_Owner_LL { std::uint8_t Unknown00[0x90]; List_Node_LL* Head; std::uint64_t Size; };
LL_FIELD(List_Owner_LL, Head, 0x90); LL_FIELD(List_Owner_LL, Size, 0x98);
struct Pointer_Owner_LL { std::uint8_t Unknown00[0xa8]; game_stl::Vector<void*> Values; };
LL_FIELD(Pointer_Owner_LL, Values, 0xa8);

// GUIGadgetClass (RTTI 1408502f0). Only fields written by 1401e3c30.
struct GUI_Gadget_LL {
    void* VTable; std::int32_t Id; std::uint8_t Unknown0c[4];
    game_stl::String Name; std::int32_t Index; std::uint8_t Unknown34[0x10];
    std::uint32_t Geometry[4]; std::uint8_t Unknown54[4];
    game_stl::WString Text; std::uint16_t Flags78; std::uint8_t Unknown7a[6];
    std::uint64_t Link80, Link88; std::uint16_t Flags90; std::uint8_t Flag92;
};
LL_FIELD(GUI_Gadget_LL, VTable, 0); LL_FIELD(GUI_Gadget_LL, Id, 8);
LL_FIELD(GUI_Gadget_LL, Name, 0x10); LL_FIELD(GUI_Gadget_LL, Index, 0x30);
LL_FIELD(GUI_Gadget_LL, Geometry, 0x44); LL_FIELD(GUI_Gadget_LL, Text, 0x58);
LL_FIELD(GUI_Gadget_LL, Flags78, 0x78); LL_FIELD(GUI_Gadget_LL, Link80, 0x80);
LL_FIELD(GUI_Gadget_LL, Link88, 0x88); LL_FIELD(GUI_Gadget_LL, Flags90, 0x90);
LL_FIELD(GUI_Gadget_LL, Flag92, 0x92);
#undef LL_FIELD
}  // namespace

namespace leaf {
void* Construct_Render_Task_LL(void* self,const void* state,void* task,void* context,void* argument) {return engine::graphics::Construct_Base_Render_Task(self,state,task,context,argument);}

void* Copy_Records28_LL(const void* first, const void* last, void* destination) {
    auto* source = static_cast<const Record28_LL*>(first);
    auto* end = static_cast<const Record28_LL*>(last);
    auto* out = static_cast<Record28_LL*>(destination);
    for (; source != end; ++source, ++out) {
        out->First = source->First; out->Second = source->Second;
        for (int i = 0; i != 6; ++i) out->Words[i] = source->Words[i];
    }
    return out;
}
REIMPL_REPLACE(0x14016ee00, leaf::Copy_Records28_LL);




void* Get_Transformed_Basis_LL(std::int32_t index) {
    return engine::graphics::Transformed_Light_Basis(false,index);
}
REIMPL_REPLACE(0x140197010, leaf::Get_Transformed_Basis_LL);
void* Get_Inverse_Transformed_Basis_LL(std::int32_t index) {
    return engine::graphics::Transformed_Light_Basis(true,index);
}
REIMPL_REPLACE(0x1401970b0, leaf::Get_Inverse_Transformed_Basis_LL);
void Refresh_Inverse_Transformed_Basis_LL() { Refresh_Basis_LL(true); }
REIMPL_REPLACE(0x140197cd0, leaf::Refresh_Inverse_Transformed_Basis_LL);
void Refresh_Transformed_Basis_LL() { Refresh_Basis_LL(false); }
REIMPL_REPLACE(0x140197d60, leaf::Refresh_Transformed_Basis_LL);

void* Construct_Raw_Animation_Record_LL(void* self) {return engine::animation::Construct_Raw_Record(self);}

void* Construct_Quantized_Animation_Record_LL(void* self) {return engine::animation::Construct_Quantized_Record(self);}

void Tidy_Quantized_Animation_Vector_LL(void* self) {engine::animation::Clear_Quantized_Records(self);}

void* Construct_Three_Vector_Range_LL(void* /*allocator*/, void* destination, std::uint64_t count) {
    auto* out = static_cast<Three_Vectors_LL*>(destination);
    for (; count != 0; --count, ++out) {
        // The compiled constructor zeros words 1..8, then 0, then 1..8 again.
        for (int i = 1; i != 9; ++i) out->Words[i] = 0;
        out->Words[0] = 0;
        for (int i = 1; i != 9; ++i) out->Words[i] = 0;
    }
    Destroy_Three_Vector_Range_KO(out, out);
    return out;
}
REIMPL_REPLACE(0x1401a1e00, leaf::Construct_Three_Vector_Range_LL);

void Tidy_Animation_Tables_LL(void* self) { engine::graphics::Clear_Mesh_Collision_Data(self); }

void* Allocate_Records10_LL(void* /*unused*/, std::uint64_t count) {
    if (count > 0x1999999999999999ull) Throw_Bad_Array_New_Length_Entry();
    return game_stl::Allocate_Bytes(count * 10);
}
REIMPL_REPLACE(0x1401a4ca0, leaf::Allocate_Records10_LL);

void* Construct_Directional_Light_LL(void* self, std::uint32_t type, float x, float y, float z) {
    auto* light = static_cast<Light_LL*>(self);
    for (auto& value : light->Zero10) value = 0;
    light->Zero30 = 0.0f;
    for (auto& value : light->Position) value = 0.0f;
    for (auto& value : light->Direction) value = 0.0f;
    light->Range = 0.0f;
    for (auto& value : light->Zero50) value = 0;
    light->Type = type;
    for (auto& value : light->DiffuseRgb) value = 1.0f;
    float direction[3] = {x, y, z};
    using Normalize = float* (*)(float*, const float*);
    void* result = (*reimpl::at<Normalize>(reimpl::Import::d3dx9_43_D3DXVec3Normalize))(light->Direction, direction);
    light->Position[0] = x; light->Position[1] = y; light->Position[2] = z;
    light->Range = 1000.0f;  // 0x447a0000
    return result;
}
REIMPL_REPLACE(0x1401aa0f0, leaf::Construct_Directional_Light_LL);

void* Construct_Include_Handler_LL(void* self, const char* path) {
    return engine::graphics::Construct_Effect_Include(self,path);
}

void Destroy_Text_Record_Nodes_LL(void* /*unused*/, void* links) {
    auto* list = static_cast<Text_Links_LL*>(links);
    list->Last->Next = nullptr;
    auto* node = list->First;
    while (node) {
        auto* next = node->Next;
        for (int i = 18; i != 0;) {
            auto* record = &node->Records[--i];
            tiny::Do_Nothing(); tiny::Do_Nothing(); // Color3c, Color2c destructors 1401f9440.
            Tidy_WString_Member_Entry(&record->Text);
        }
        game_stl::Game_Delete(node, 0x648);
        node = next;
    }
}
REIMPL_REPLACE(0x1401beb60, leaf::Destroy_Text_Record_Nodes_LL);

void* Move_Named_Records64_LL(void* first, void* last, void* destination) {
    auto* source = static_cast<Named_Record64_LL*>(first);
    auto* end = static_cast<Named_Record64_LL*>(last);
    auto* out = static_cast<Named_Record64_LL*>(destination);
    for (; source != end; ++source, ++out) {
        const auto id = source->Id;
        out->Name.Pointer = nullptr; out->Name.Size = 0; out->Name.Capacity = 0;
        out->Id = id;
        // Two 16-byte moves, then reset source before reading the remaining fields.
        std::memmove(&out->Name, &source->Name, 16);
        std::memmove(&out->Name.Size, &source->Name.Size, 16);
        game_stl::Construct_Empty(&source->Name);
        out->Value = source->Value; out->Count = source->Count;
        out->Flag = source->Flag; out->Mode = source->Mode;
    }
    return out;
}
REIMPL_REPLACE(0x1401bf1d0, leaf::Move_Named_Records64_LL);

void Destroy_Text_Record_LL(void* /*unused*/, void* record) {
    auto* value = static_cast<Text_Record_LL*>(record);
    tiny::Do_Nothing(); tiny::Do_Nothing(); // Color5c then Color4c, 1401f9440.
    Tidy_WString_Member_Entry(&value->Text);
    game_stl::Tidy(&value->Name);
}
REIMPL_REPLACE(0x1401bf270, leaf::Destroy_Text_Record_LL);

void Destroy_Last_List_Name_LL() {
    game_stl::Tidy(&Last_List_Name_Fallback_LL);
}

void* Get_Last_List_Name_LL(void* self) {
    struct Fallback_Lifetime {
        ~Fallback_Lifetime() { Destroy_Last_List_Name_LL(); }
    };
    static Fallback_Lifetime lifetime;
    (void)lifetime;
    auto* owner = static_cast<List_Owner_LL*>(self);
    if (owner->Size != 0) {
        auto* head = owner->Head;
        auto* last = head->Prev;
        if (last != head) return &last->Payload->Name;
    }
    return &Last_List_Name_Fallback_LL;
}
REIMPL_REPLACE(0x1401c35d0, leaf::Get_Last_List_Name_LL);

std::uintptr_t Ensure_Owner_Pointer_Capacity_LL(void* self, std::uint32_t capacity) {
    auto* vector = &static_cast<Pointer_Owner_LL*>(self)->Values;
    const auto bytes = reinterpret_cast<std::uintptr_t>(vector->End) - reinterpret_cast<std::uintptr_t>(vector->First);
    const auto available = static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes) >> 3);
    if (capacity > available) return reinterpret_cast<std::uintptr_t>(Reserve_Copy_Qword_Memcpy_LL_Entry(vector, capacity));
    return available;
}
REIMPL_REPLACE(0x1401d0fc0, leaf::Ensure_Owner_Pointer_Capacity_LL);

void* Allocate_Records144_LL(void* /*unused*/, std::uint64_t count) {
    if (count > 0x1c71c71c71c71c7ull) Throw_Bad_Array_New_Length_Entry();
    return game_stl::Allocate_Bytes(count * 144);
}
REIMPL_REPLACE(0x1401d1fa0, leaf::Allocate_Records144_LL);


}  // namespace leaf
