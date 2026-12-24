#include "game/render/blob.hpp"
#include "game/ui/video_options_text.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/render/renderable.hpp"
#include "game/foundation/memory.hpp"
#include "game/text/mutable_text.hpp"
#include "game/render/terrain_patch.hpp"
#include "game/render/mesh_object.hpp"
// Ready-retry leaf_kj. Names without RTTI are descriptive; original names unknown.
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_kj.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/anim/quantized_record.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

float normalize_constraint_vector(float* vector);

namespace {
#define FIELD(Type, Member, Offset) static_assert(offsetof(Type, Member) == Offset)

// String-owning staging record, from 1400f4ff0's clear and destructor sequence.
struct StagingRecord {
    std::int32_t Id; std::uint8_t Pad04[4];
    game_stl::String Name;
    std::uint8_t Flag; std::uint8_t Pad29[3];
    std::uint32_t Values[4];
    std::uint8_t Pad3c[4];
    game_stl::WString Text;
    std::uint64_t Tail60, Tail68;
};
FIELD(StagingRecord, Id, 0);
FIELD(StagingRecord, Name, 8);
FIELD(StagingRecord, Flag, 0x28);
FIELD(StagingRecord, Values, 0x2c);
FIELD(StagingRecord, Text, 0x40);
FIELD(StagingRecord, Tail60, 0x60);
FIELD(StagingRecord, Tail68, 0x68);

// RTTI MultiLinkedListClass<alTerrainShadowBlob> at +20; sentinel links
// point to the five-qword node at +28. Owner name unknown.
struct ShadowBlobOwner {
    void* Data; std::int32_t Count, Index, State, OtherIndex, Value;
    std::uint8_t Pad1c[4];
    void* ListVtable; MultiLinkedListNode Sentinel;
    std::int32_t ListCount, Increment, ListStamp;
    std::uint8_t Pad5c[4];
    void* Storage; void* First; void* Last; void* End;
};
FIELD(ShadowBlobOwner, Data, 0);
FIELD(ShadowBlobOwner, Count, 8);
FIELD(ShadowBlobOwner, Index, 0xc);
FIELD(ShadowBlobOwner, State, 0x10);
FIELD(ShadowBlobOwner, OtherIndex, 0x14);
FIELD(ShadowBlobOwner, Value, 0x18);
FIELD(ShadowBlobOwner, ListVtable, 0x20);
FIELD(ShadowBlobOwner, Sentinel, 0x28);
FIELD(ShadowBlobOwner, ListCount, 0x50);
FIELD(ShadowBlobOwner, Increment, 0x54);
FIELD(ShadowBlobOwner, ListStamp, 0x58);
FIELD(ShadowBlobOwner, Storage, 0x60);
FIELD(ShadowBlobOwner, First, 0x68);
FIELD(ShadowBlobOwner, Last, 0x70);
FIELD(ShadowBlobOwner, End, 0x78);

// Four colored/UV vertices emitted by 14013b4e0.
struct Vertex {
    std::uint32_t Position[3], Color;
    float U, V;
};
static_assert(sizeof(Vertex) == 0x18);
FIELD(Vertex, Position, 0);
FIELD(Vertex, Color, 0xc);
FIELD(Vertex, U, 0x10);
FIELD(Vertex, V, 0x14);
struct QuadOwner {
    std::uint8_t Pad00[0xcc]; std::uint8_t Enabled;
    std::uint8_t Padcd[0x63]; std::uint32_t Color;
    std::uint8_t Pad134[8]; std::uint32_t Corners[4][3];
};
FIELD(QuadOwner, Enabled, 0xcc);
FIELD(QuadOwner, Color, 0x130);
FIELD(QuadOwner, Corners, 0x13c);

// RTTI alRenderable, three vptrs; copied dwords form the transform,
// bounds and trailing render state. +68..97 is deliberately not copied.
struct Renderable {
    void* Vtable; std::uint32_t References; std::uint8_t Pad0c[4];
    MultiLinkedListMember Membership;
    void* CullVtable; void* CullLink;
    std::uint16_t Flags; std::uint8_t Kind, Pad33;
    std::uint32_t Transform[13];
    std::uint8_t Pad68[0x30]; std::uint32_t Bounds[6];
    void* LinkB0; void* LinkB8; std::uint32_t StateC0, StateC4;
};
FIELD(Renderable, Vtable, 0);
FIELD(Renderable, References, 8);
FIELD(Renderable, Membership, 0x10);
FIELD(Renderable, CullVtable, 0x20);
FIELD(Renderable, CullLink, 0x28);
FIELD(Renderable, Flags, 0x30);
FIELD(Renderable, Kind, 0x32);
FIELD(Renderable, Transform, 0x34);
FIELD(Renderable, Bounds, 0x98);
FIELD(Renderable, LinkB0, 0xb0);
FIELD(Renderable, LinkB8, 0xb8);
FIELD(Renderable, StateC0, 0xc0);
FIELD(Renderable, StateC4, 0xc4);
static_assert(sizeof(Renderable) == 0xc8);

// Float-only defaults object: axis/vector groups and the exact untouched gap
// are inferred from the stores and the normalize call at +64.
struct FloatDefaults {
    float Axis0[5], Axis14[5], Axis28[3];
    float FarDistance, Zero38, Minus3c, Minus40, Zero44;
    std::uint32_t AngleBits, AspectBits;
    float Minus50, One54, Minus58, One5c;
    std::uint8_t Enabled, Pad61[3];
    float Normal[3], PlaneDistance;
    float Pair74[2], One7c, One80;
    float Axis84[5], Axis98[5], Pairac[2];
    float Axisb4[5], Axisc8[5], Axisdc[5], Onef0;
    std::uint8_t Padf4[0x210], TailFlag;
};
FIELD(FloatDefaults, Axis0, 0);
FIELD(FloatDefaults, Axis14, 0x14);
FIELD(FloatDefaults, Axis28, 0x28);
FIELD(FloatDefaults, FarDistance, 0x34);
FIELD(FloatDefaults, Zero38, 0x38);
FIELD(FloatDefaults, Minus3c, 0x3c);
FIELD(FloatDefaults, Minus40, 0x40);
FIELD(FloatDefaults, Zero44, 0x44);
FIELD(FloatDefaults, AngleBits, 0x48);
FIELD(FloatDefaults, AspectBits, 0x4c);
FIELD(FloatDefaults, Minus50, 0x50);
FIELD(FloatDefaults, One54, 0x54);
FIELD(FloatDefaults, Minus58, 0x58);
FIELD(FloatDefaults, One5c, 0x5c);
FIELD(FloatDefaults, Enabled, 0x60);
FIELD(FloatDefaults, Normal, 0x64);
FIELD(FloatDefaults, PlaneDistance, 0x70);
FIELD(FloatDefaults, Pair74, 0x74);
FIELD(FloatDefaults, One7c, 0x7c);
FIELD(FloatDefaults, One80, 0x80);
FIELD(FloatDefaults, Axis84, 0x84);
FIELD(FloatDefaults, Axis98, 0x98);
FIELD(FloatDefaults, Pairac, 0xac);
FIELD(FloatDefaults, Axisb4, 0xb4);
FIELD(FloatDefaults, Axisc8, 0xc8);
FIELD(FloatDefaults, Axisdc, 0xdc);
FIELD(FloatDefaults, Onef0, 0xf0);
FIELD(FloatDefaults, TailFlag, 0x304);

struct ParticleContext {
    std::uint8_t Pad00[0x1107]; std::uint8_t Linked;
    std::uint64_t Pair1108, Pair1110;
};
FIELD(ParticleContext, Linked, 0x1107);
FIELD(ParticleContext, Pair1108, 0x1108);
FIELD(ParticleContext, Pair1110, 0x1110);
struct ParticleSnapshot {
    std::uint8_t Pad00[0x100]; void* Owner;
    std::uint8_t Pad108[0x10]; ParticleContext* Context;
    std::uint8_t Pad120[0x108]; std::uint8_t Linked, OtherLinked;
    std::uint8_t Pad22a[6]; ParticleSnapshot* Other;
    std::uint64_t Other1108, Other1110, Saved1110, Saved1108;
};
FIELD(ParticleSnapshot, Owner, 0x100);
FIELD(ParticleSnapshot, Context, 0x118);
FIELD(ParticleSnapshot, Linked, 0x228);
FIELD(ParticleSnapshot, OtherLinked, 0x229);
FIELD(ParticleSnapshot, Other, 0x230);
FIELD(ParticleSnapshot, Other1108, 0x238);
FIELD(ParticleSnapshot, Other1110, 0x240);
FIELD(ParticleSnapshot, Saved1110, 0x248);
FIELD(ParticleSnapshot, Saved1108, 0x250);

// RTTI alD3dTexture, membership base at +10; two owned names.
struct D3dTexture {
    void* Vtable; std::uint8_t Pad08[8]; MultiLinkedListMember Membership;
    game_stl::String Name; std::uint8_t Pad40[8]; game_stl::String Path;
};
FIELD(D3dTexture, Vtable, 0);
FIELD(D3dTexture, Membership, 0x10);
FIELD(D3dTexture, Name, 0x20);
FIELD(D3dTexture, Path, 0x48);

// RTTI alD3dMesh, as written by 140186730. Untouched +38..3f is retained.
struct D3dMesh {
    void* Vtable; std::uint32_t References; std::uint8_t Pad0c[4];
    MultiLinkedListMember Membership; void* Resource;
    std::int32_t Index; std::uint32_t Pair2c[2], Mode;
    std::uint8_t Pad38[8]; std::uint64_t Resources[8];
    DynamicVectorClass<int> Indices;
    std::uint64_t Pair98[3]; std::uint32_t State;
    float HalfExtent[3]; std::uint64_t Tail[10];
};
FIELD(D3dMesh, Vtable, 0);
FIELD(D3dMesh, References, 8);
FIELD(D3dMesh, Membership, 0x10);
FIELD(D3dMesh, Resource, 0x20);
FIELD(D3dMesh, Index, 0x28);
FIELD(D3dMesh, Pair2c, 0x2c);
FIELD(D3dMesh, Mode, 0x34);
FIELD(D3dMesh, Resources, 0x40);
FIELD(D3dMesh, Indices, 0x80);
FIELD(D3dMesh, Pair98, 0x98);
FIELD(D3dMesh, State, 0xb0);
FIELD(D3dMesh, HalfExtent, 0xb4);
FIELD(D3dMesh, Tail, 0xc0);
static_assert(sizeof(D3dMesh) == 0x110);

struct Triple { float Values[3]; };
static_assert(sizeof(Triple) == 12);
struct VectorPair { game_stl::Vector<Triple> First, Second; };
FIELD(VectorPair, First, 0);
FIELD(VectorPair, Second, 0x18);
static_assert(sizeof(VectorPair) == 0x30);

// QuantizedAnimationRecord with a game-owned string layout instead of DLL STL.
struct QuantizedRecord {
    game_stl::String Name; std::uint64_t Word20;
    float Offset[3], Scale[3]; std::uint16_t TranslationIndex;
    std::uint8_t Pad42[2]; std::uint32_t Zero44[3];
    float Scale50[3]; std::uint16_t ScaleIndex;
    std::uint16_t DefaultRotation[4], RotationIndex;
    AnimationBits Aux68, Aux78;
};
FIELD(QuantizedRecord, Name, 0);
FIELD(QuantizedRecord, Word20, 0x20);
FIELD(QuantizedRecord, Offset, 0x28);
FIELD(QuantizedRecord, Scale, 0x34);
FIELD(QuantizedRecord, TranslationIndex, 0x40);
FIELD(QuantizedRecord, Zero44, 0x44);
FIELD(QuantizedRecord, Scale50, 0x50);
FIELD(QuantizedRecord, ScaleIndex, 0x5c);
FIELD(QuantizedRecord, RotationIndex, 0x66);
FIELD(QuantizedRecord, Aux68, 0x68);
FIELD(QuantizedRecord, Aux78, 0x78);
static_assert(sizeof(QuantizedRecord) == 0x88);

// alD3dTerrainPatch record, constructed from terrain and owning renderer.
// RTTI on the three DynamicVectorClass subobjects confirms their element types.
struct TerrainPatch {
    void* Terrain; void* Owner; std::uint64_t Value10; std::uint32_t Value18;
    std::uint8_t Pad1c[4]; std::uint64_t Resources[7]; float Scale[2];
    std::uint16_t Flags; std::uint8_t Pad62[6];
    DynamicVectorClass<void*> Passes, DualPasses;
    std::uint64_t Values98[2]; float Center[3], HalfExtent[3];
    DynamicVectorClass<std::uint64_t> Zbounds; std::uint8_t Dirty;
};
FIELD(TerrainPatch, Terrain, 0);
FIELD(TerrainPatch, Owner, 8);
FIELD(TerrainPatch, Value10, 0x10);
FIELD(TerrainPatch, Value18, 0x18);
FIELD(TerrainPatch, Resources, 0x20);
FIELD(TerrainPatch, Scale, 0x58);
FIELD(TerrainPatch, Flags, 0x60);
FIELD(TerrainPatch, Passes, 0x68);
FIELD(TerrainPatch, DualPasses, 0x80);
FIELD(TerrainPatch, Values98, 0x98);
FIELD(TerrainPatch, Center, 0xa8);
FIELD(TerrainPatch, HalfExtent, 0xb4);
FIELD(TerrainPatch, Zbounds, 0xc0);
FIELD(TerrainPatch, Dirty, 0xd8);

// GUI manager list nodes carry a pointer at +10; nested dialog list at +c8.
struct LookupNode { LookupNode* Next; LookupNode* Prev; void* Value; };
FIELD(LookupNode, Next, 0);
FIELD(LookupNode, Value, 0x10);
struct GuiManager { std::uint8_t Pad00[0x90]; LookupNode* Head; std::uint64_t Count; };
FIELD(GuiManager, Head, 0x90);
FIELD(GuiManager, Count, 0x98);
struct Dialog {
    std::int32_t Id; std::uint8_t Pad04[0xc4]; LookupNode* Head;
    std::uint8_t Padd0[0x10]; std::uint8_t Disabled;
};
FIELD(Dialog, Id, 0);
FIELD(Dialog, Head, 0xc8);
FIELD(Dialog, Disabled, 0xe0);
struct GadgetLookup {
    std::uint8_t Pad00[0x10]; game_stl::String Name;
    std::uint8_t Pad30[0x62]; std::uint8_t Flag;
};
FIELD(GadgetLookup, Name, 0x10);
FIELD(GadgetLookup, Flag, 0x92);

struct WideBuffer { wchar_t* Data; std::int32_t Capacity, Length; };
FIELD(WideBuffer, Data, 0);
FIELD(WideBuffer, Capacity, 8);
FIELD(WideBuffer, Length, 0xc);

// RTTI GUIGadgetClass. This is the destructor body: strings already exist.
struct GuiGadget {
    void* Vtable; std::int32_t Id; std::uint8_t Pad0c[4];
    game_stl::String Name; std::int32_t Index; std::uint8_t Pad34[0x24];
    game_stl::WString Text; std::uint16_t Flags; std::uint8_t Pad7a[6];
    void* Link80; void* Link88; std::uint16_t State; std::uint8_t Flag;
};
FIELD(GuiGadget, Vtable, 0);
FIELD(GuiGadget, Id, 8);
FIELD(GuiGadget, Name, 0x10);
FIELD(GuiGadget, Index, 0x30);
FIELD(GuiGadget, Text, 0x58);
FIELD(GuiGadget, Flags, 0x78);
FIELD(GuiGadget, Link80, 0x80);
FIELD(GuiGadget, Link88, 0x88);
FIELD(GuiGadget, State, 0x90);
FIELD(GuiGadget, Flag, 0x92);

float Read_Slider(std::uintptr_t textAddress, std::uint64_t size, std::uintptr_t idAddress) {
    game_stl::String key;
    key.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    key.Size = size;
    key.Capacity = 0x1f;
    std::memcpy(key.Pointer, reimpl::at<const char>(textAddress), static_cast<std::size_t>(size));
    key.Pointer[size] = 0;
    const float result = leaf::Find_Float_Field_By_Id_And_Key(
        engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(idAddress),
        reinterpret_cast<const std::string*>(&key));
    if (key.Capacity >= 16) game_stl::Deallocate_Bytes(key.Pointer, key.Capacity + 1);
    return result;
}
float Read_Slider(std::uintptr_t textAddress, std::uint64_t size, const std::int32_t* idAddress) {
    game_stl::String key;
    key.Pointer = static_cast<char*>(game_stl::Game_New(0x20));
    key.Size = size;
    key.Capacity = 0x1f;
    std::memcpy(key.Pointer, engine::ui::Video_Options_Text(textAddress), static_cast<std::size_t>(size));
    key.Pointer[size] = 0;
    const float result = leaf::Find_Float_Field_By_Id_And_Key(
        engine::ui::Primary_GUI_Field<void,0>(), *idAddress,
        reinterpret_cast<const std::string*>(&key));
    if (key.Capacity >= 16) game_stl::Deallocate_Bytes(key.Pointer, key.Capacity + 1);
    return result;
}
#undef FIELD
} // namespace

namespace leaf {
std::int32_t Skirmish_Timer_From_Slider_KJ() {
    const float value = Read_Slider(0x1408171f8, 0x1e, 0x140a11d60);
    const auto rounded = _mm_cvttss_si32(_mm_set_ss(value * 250.0f + 0.5f));
    const auto numerator = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(rounded) + 5U);
    return (numerator / 10) * 10;
}
REIMPL_REPLACE(0x1400eceb0, leaf::Skirmish_Timer_From_Slider_KJ);

void Clear_Staging_Record_KJ(void* self) {
    auto* object = static_cast<StagingRecord*>(self);
    object->Id = -1;
    object->Name.Size = 0;
    const_cast<char*>(object->Name.c_str())[0] = 0;
    object->Flag = 0;
    for (auto& value : object->Values) value = 0;
    object->Tail60 = 0; object->Tail68 = 0;
    object->Text.Size = 0;
    (object->Text.Capacity >= 8 ? object->Text.Pointer : object->Text.Buffer)[0] = 0;
    Tidy_WString_Member_Entry(&object->Text);
    game_stl::Tidy(&object->Name);
}
REIMPL_REPLACE(0x1400f4ff0, leaf::Clear_Staging_Record_KJ);

std::int32_t Detail_Level_From_Slider_KJ() {
    const float value = Read_Slider(0x140818bc0, 0x17, &engine::ui::Video_Options().Id);
    return _mm_cvttss_si32(_mm_set_ss(value * 3.0f + 0.5f));
}
REIMPL_REPLACE(0x140127c30, leaf::Detail_Level_From_Slider_KJ);

void* Construct_Shadow_Blob_Owner_KJ(void* self) {
    auto* object = static_cast<ShadowBlobOwner*>(self);
    object->Index = -1;
    object->Sentinel.RingNext = nullptr;
    object->Sentinel.RingNext = &object->Sentinel;
    object->Sentinel.ChainNext = nullptr;
    object->Sentinel.Reserved18 = nullptr;
    object->Sentinel.Owner = nullptr;
    object->Sentinel.RingPrev = &object->Sentinel;
    reimpl::use_original_vtable(&object->ListVtable, 0x140818ef0);
    object->Data = nullptr; object->Count = 0; object->State = 0;
    object->OtherIndex = -1; object->Value = 0;
    object->ListCount = 0; object->Increment = 1; object->ListStamp = -999;
    object->Storage = nullptr;
    object->Sentinel.Reserved18 = nullptr; object->Sentinel.ChainNext = nullptr;
    object->First = nullptr; object->Last = nullptr; object->End = nullptr;
    if (statics::List_First_Or_Null<8, 0x10>(reinterpret_cast<std::uint8_t*>(&object->ListVtable)) == nullptr) {
        object->Last = nullptr;
        return self;
    }
    do {
        void* out;
        Take_First_Membership(&object->ListVtable, &out);
    } while (statics::List_First_Or_Null<8, 0x10>(reinterpret_cast<std::uint8_t*>(&object->ListVtable)) != nullptr);
    object->Last = object->First;
    return self;
}
REIMPL_REPLACE(0x140138110, leaf::Construct_Shadow_Blob_Owner_KJ);

void Emit_Colored_Quad_KJ(void* self, void** cursor) {
    auto* object = static_cast<QuadOwner*>(self);
    if (!object->Enabled) return;
    auto* vertex = static_cast<Vertex*>(*cursor);
    // Reload color before each vertex, as in the original (cursor may alias owner).
    for (std::size_t i = 0; i < 4; ++i) {
        const std::uint32_t color = object->Color;
        vertex[i].Position[0] = object->Corners[i][0];
        vertex[i].Position[1] = object->Corners[i][1];
        vertex[i].Position[2] = object->Corners[i][2];
        vertex[i].Color = color;
        vertex[i].U = engine::graphics::Blob_Quad_UV[i * 2];
        vertex[i].V = engine::graphics::Blob_Quad_UV[i * 2 + 1];
    }
    *cursor = vertex + 4;
}
REIMPL_REPLACE(0x14013b4e0, leaf::Emit_Colored_Quad_KJ);

void* Copy_Construct_Renderable_KJ(void* self, const void* source) {
    auto* object = static_cast<Renderable*>(self);
    auto* from = static_cast<const Renderable*>(source);
    object->Vtable = engine::graphics::Base_Renderable_Table();
    *reinterpret_cast<void***>(&object->Membership) = engine::graphics::Base_Renderable_Member_Table();
    *reinterpret_cast<void***>(&object->CullVtable) = engine::graphics::Base_Renderable_Cull_Table();
    object->References = 0;
    object->Membership.Chain = nullptr; object->CullLink = nullptr;
    object->Flags = from->Flags; object->Kind = from->Kind;
    for (std::size_t i = 0; i < 13; ++i) object->Transform[i] = from->Transform[i];
    for (std::size_t i = 0; i < 6; ++i) object->Bounds[i] = from->Bounds[i];
    object->LinkB0 = nullptr; object->LinkB8 = nullptr;
    object->StateC0 = from->StateC0;
    const auto state = from->StateC4;
    object->Flags |= 0x10;
    object->StateC4 = state;
    return self;
}
REIMPL_REPLACE(0x14013f660, leaf::Copy_Construct_Renderable_KJ);


std::uint64_t Save_Particle_Linked_Context_KJ(void* self) {
    auto* object = static_cast<ParticleSnapshot*>(self);
    object->Linked = object->Context->Linked;
    if (object->Linked) {
        object->Other = static_cast<ParticleSnapshot*>(
            Find_Particle_Linked_Definition_CN(object->Owner, object->Context));
        if (!object->Other) {
            object->Linked = 0; object->Context->Linked = 0;
        } else {
            object->OtherLinked = object->Other->Context->Linked;
            object->Other1108 = object->Other->Context->Pair1108;
            object->Other1110 = object->Other->Context->Pair1110;
        }
    }
    object->Saved1110 = object->Context->Pair1110;
    const auto result = object->Context->Pair1108;
    object->Saved1108 = result;
    return result;
}
REIMPL_REPLACE(0x14016aa70, leaf::Save_Particle_Linked_Context_KJ);


void* Construct_D3d_Mesh_KJ(void* self) { return engine::graphics::Construct_Mesh_Object(self); }

void* Construct_Vector_Pairs_KJ(void*, void* destination, std::uint64_t count) {
    auto* record = static_cast<VectorPair*>(destination);
    for (; count != 0; --count, ++record) {
        record->First = {nullptr, nullptr, nullptr};
        record->Second = {nullptr, nullptr, nullptr};
        Reserve_Copy_Vector12_KJ_Entry(&record->First, 0x20);
        if (record->Second.capacity() < 0x20)
            Reserve_Copy_Vector12_KJ_Entry(&record->Second, 0x20);
    }
    return record;
}
REIMPL_REPLACE(0x14019d070, leaf::Construct_Vector_Pairs_KJ);

void* Construct_Quantized_Records_KJ(void*, void* destination, std::uint64_t count) {
    auto* record = static_cast<QuantizedRecord*>(destination);
    for (; count != 0; --count, ++record) {
        record->Name.Pointer = nullptr; record->Name.Size = 0; record->Name.Capacity = 0xf;
        record->Word20 = 0;
        for (auto& value : record->Offset) value = 0.0f;
        for (auto& value : record->Scale) value = 1.0f;
        record->TranslationIndex = 0xffff;
        for (auto& value : record->Zero44) value = 0;
        for (auto& value : record->Scale50) value = 1.0f;
        record->ScaleIndex = 0xffff; record->RotationIndex = 0xffff;
        construct_animation_bits(&record->Aux68, 0);
        construct_animation_bits(&record->Aux78, 0);
    }
    // Original calls the destructor on this empty range, even for count zero.
    auto* end = reinterpret_cast<QuantizedAnimationRecord*>(record);
    destroy_quantized_animation_range(end, end);
    return record;
}
REIMPL_REPLACE(0x1401a1d00, leaf::Construct_Quantized_Records_KJ);

void* Construct_Terrain_Patch_KJ(void* self, void* terrain, void* owner) {
    return engine::graphics::Construct_Terrain_Patch(self,terrain,owner);
}

// Only AL is defined on every path (failure uses XOR AL,AL); callers test AL.
// Success zero-extends the stored byte into EAX; keep all eight flag bits.
std::uint8_t Find_Gadget_Flag_KJ(void* self, std::int32_t id, const void* key) {
    auto* manager = static_cast<GuiManager*>(self);
    if (!manager->Count) return 0;
    for (auto* node = manager->Head->Next; node != manager->Head; node = node->Next) {
        auto* dialog = static_cast<Dialog*>(node->Value);
        if (dialog->Disabled || dialog->Id != id) continue;
        if (!dialog) return 0;
        auto* head = dialog->Head;
        if (head->Next == head) return 0;
        const auto* name = static_cast<const game_stl::String*>(key);
        const auto capacity = name->Capacity;
        for (auto* child = head->Next; child != head; child = child->Next) {
            auto* gadget = static_cast<GadgetLookup*>(child->Value);
            const char* wanted = capacity >= 16 ? name->Pointer : name->Buffer;
            const char* found = gadget->Name.c_str();
            while (*found == *wanted && *wanted != 0) { ++found; ++wanted; }
            if (*found == *wanted) return gadget->Flag;
        }
        return 0;
    }
    return 0;
}
REIMPL_REPLACE(0x1401c2b10, leaf::Find_Gadget_Flag_KJ);

bool Grow_Wide_Buffer_KJ(void* self, std::int32_t requested) {
    return engine::text::Grow(self,requested);
}



char* Tokenize_In_Place_KJ(std::int32_t* offset, char* text, const char* delimiters) {
    char* cursor = text + *offset;
    if (*cursor == 0) return nullptr;
    // The leading delimiters are overwritten too; an all-delimiter suffix
    // returns null without updating the caller's offset.
    while (*cursor != 0) {
        const char* delimiter = delimiters;
        while (*delimiter != 0 && *delimiter != *cursor) ++delimiter;
        if (*delimiter == 0) break;
        *cursor++ = 0;
    }
    if (*cursor == 0) return nullptr;
    char* token = cursor;
    const char firstDelimiter = *delimiters;
    do {
        if (firstDelimiter != 0) {
            const char* delimiter = delimiters;
            while (*delimiter != 0 && *delimiter != *cursor) ++delimiter;
            if (*delimiter != 0) break;
        }
        ++cursor;
    } while (*cursor != 0);
    *offset = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(cursor) - reinterpret_cast<std::uintptr_t>(text)));
    if (*cursor != 0) {
        *cursor = 0;
        *offset = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(*offset) + 1U);
    }
    return token;
}
REIMPL_REPLACE(0x1402010e0, leaf::Tokenize_In_Place_KJ);
} // namespace leaf
