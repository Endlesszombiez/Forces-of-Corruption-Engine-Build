#include "game/application/space_restore_trace.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/object_extents.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/config/modal.hpp"
#include "game/text/raster_font.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// leaf_pi: recovered from the original x64 instruction streams.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
using Word = std::uintptr_t;
// Original names unknown unless RTTI is stated. Fields below follow the named
// routine's loads/stores; every used member has its instruction-derived offset.
struct Vec3 { float X, Y, Z; };
static_assert(sizeof(Vec3)==12);
static_assert(offsetof(Vec3,X)==0);
static_assert(offsetof(Vec3,Y)==4);
static_assert(offsetof(Vec3,Z)==8);
struct Matrix { float Row[3][4]; };
static_assert(sizeof(Matrix)==0x30);
struct Bounds { Vec3 Center; Vec3 Extent; };
static_assert(offsetof(Bounds, Center)==0);
static_assert(offsetof(Bounds, Extent)==12);
struct Blob24 { std::uint8_t Bytes[24]; };
struct Blob32 { std::uint8_t Bytes[32]; };
struct Blob104 { std::uint8_t Bytes[104]; };
struct Glyph { std::uint16_t Width; std::uint8_t Unspecified[6]; void* Pixels; };
static_assert(sizeof(Glyph)==16);
static_assert(offsetof(Glyph, Width)==0);
static_assert(offsetof(Glyph, Pixels)==8);
struct SaveNode { SaveNode* Next; SaveNode* Previous; std::int32_t Key; std::int32_t Second; std::int32_t Third; std::int32_t Pad; Blob24 Value; };
static_assert(offsetof(SaveNode, Next)==0);
static_assert(offsetof(SaveNode, Key)==0x10);
static_assert(offsetof(SaveNode, Second)==0x14);
static_assert(offsetof(SaveNode, Third)==0x18);
static_assert(offsetof(SaveNode, Value)==0x20);
struct ChildNode { ChildNode* Next; ChildNode* Previous; std::int32_t Key; std::int32_t Pad; void* Child; };
static_assert(offsetof(ChildNode, Next)==0);
static_assert(offsetof(ChildNode, Key)==0x10);
static_assert(offsetof(ChildNode, Child)==0x18);
struct RawList { game_stl::ListNode* Head; std::uint64_t Size; };
static_assert(offsetof(RawList, Head)==0);
struct BucketArray { void** First; void** Capacity; void** Last; };
static_assert(sizeof(BucketArray)==24);
static_assert(offsetof(BucketArray, First)==0);
static_assert(offsetof(BucketArray, Capacity)==8);
static_assert(offsetof(BucketArray, Last)==16);

// Game object: position, angles, type and render component in 3ad880/41a5c0/67eb90.
struct Object {
    std::uint8_t Pad_0[0x50];
    std::uint32_t Id;
    std::uint8_t Pad_54[0x24];
    Vec3 Position;
    Vec3 Angles;
    std::uint8_t Pad_90[0x208];
    void* Type;
    void* Render;
};
static_assert(offsetof(Object, Id)==0x50);
static_assert(offsetof(Object, Position)==0x78);
static_assert(offsetof(Object, Angles)==0x84);
static_assert(offsetof(Object, Type)==0x298);
static_assert(offsetof(Object, Render)==0x2a0);

// Type fields read by approach-point selection and firing arc checks.
struct Type {
    std::uint8_t Pad_0[0xb3];
    std::uint8_t IgnorePitch;
    std::uint8_t Pad_b4[0x4ec];
    float YawLimit;
    float PitchLimit;
    std::uint8_t Pad_5a8[0x28];
    float MobileYawLimit;
    float MobilePitchLimit;
    std::uint8_t Pad_5d8[0x1d90];
    float ApproachOffset;
    std::uint8_t Pad_236c[0x24];
    std::int32_t* Bones;
    std::int32_t BoneCount;
};
static_assert(offsetof(Type, IgnorePitch)==0xb3);
static_assert(offsetof(Type, YawLimit)==0x5a0);
static_assert(offsetof(Type, PitchLimit)==0x5a4);
static_assert(offsetof(Type, MobileYawLimit)==0x5d0);
static_assert(offsetof(Type, MobilePitchLimit)==0x5d4);
static_assert(offsetof(Type, ApproachOffset)==0x2368);
static_assert(offsetof(Type, Bones)==0x2390);
static_assert(offsetof(Type, BoneCount)==0x2398);

// 3ad880 output record.
struct Approach {
    std::uint8_t Pad_0[0x48];
    Vec3 Position;
    std::uint32_t Mode;
    std::uint32_t TargetId;
    std::uint32_t SourceId;
    std::int32_t BoneIndex;
};
static_assert(offsetof(Approach, Position)==0x48);
static_assert(offsetof(Approach, Mode)==0x54);
static_assert(offsetof(Approach, TargetId)==0x58);
static_assert(offsetof(Approach, SourceId)==0x5c);
static_assert(offsetof(Approach, BoneIndex)==0x60);

// 270100 extracts one channel of the current RGB glyph bitmap.
struct Font {
    std::uint8_t Pad_0[0xc];
    std::int32_t Height;
    std::uint8_t Pad_10[0x10];
    void* Source;
    std::uint8_t Pad_28[0x10];
    std::int32_t Width;
    std::uint8_t Pad_3c[0x4];
    std::uint8_t* RGB;
    std::int32_t Pitch;
    std::uint8_t Pad_4c[0x4];
    void* GlyphVtable;
    Glyph* Glyphs;
    std::int32_t Count;
    std::int32_t CapacityFlags;
};
static_assert(offsetof(Font, Height)==0xc);
static_assert(offsetof(Font, Source)==0x20);
static_assert(offsetof(Font, Width)==0x38);
static_assert(offsetof(Font, RGB)==0x40);
static_assert(offsetof(Font, Pitch)==0x48);
static_assert(offsetof(Font, GlyphVtable)==0x50);
static_assert(offsetof(Font, Glyphs)==0x58);
static_assert(offsetof(Font, Count)==0x60);
static_assert(offsetof(Font, CapacityFlags)==0x64);

// 44ce30 modal rectangles initialized through FillRectClass.
struct Modal {
    std::uint8_t Active;
    std::uint8_t Flag;
    std::uint8_t Pad_2[0x26];
    void* Context;
    void* Pending;
    void* Background;
    void* Lower;
    void* Upper;
};
static_assert(offsetof(Modal, Active)==0x0);
static_assert(offsetof(Modal, Flag)==0x1);
static_assert(offsetof(Modal, Context)==0x28);
static_assert(offsetof(Modal, Pending)==0x30);
static_assert(offsetof(Modal, Background)==0x38);
static_assert(offsetof(Modal, Lower)==0x40);
static_assert(offsetof(Modal, Upper)==0x48);

// 424ef0 compares 104-byte records and the first objects bounds.
struct PathGroup {
    std::uint8_t Pad_0[0x10];
    game_stl::Vector<Object*> Objects;
    std::uint8_t Pad_28[0xd0];
    game_stl::Vector<Blob104> Records;
};
static_assert(offsetof(PathGroup, Objects)==0x10);
static_assert(offsetof(PathGroup, Records)==0xf8);

// 67eb90 holds the pair of objects.
struct PairOwner {
    std::uint8_t Pad_0[0x40];
    Object** Objects;
};
static_assert(offsetof(PairOwner, Objects)==0x40);

// 5a51f0 path mask key and threat flag.
struct PathQuery {
    std::uint8_t Pad_0[0x128];
    std::uint32_t MaskKey;
    std::uint8_t Pad_12c[0x1c];
    std::uint8_t CheckThreat;
};
static_assert(offsetof(PathQuery, MaskKey)==0x128);
static_assert(offsetof(PathQuery, CheckThreat)==0x148);

// 28-byte path cell, flags at +14 read by 5a51f0.
struct Cell {
    std::uint8_t Pad_0[0x14];
    std::uint32_t Flags;
    std::uint32_t Other;
};
static_assert(offsetof(Cell, Flags)==0x14);
static_assert(offsetof(Cell, Other)==0x18);

// 584290 fixed record microchunks.
struct SaveRecord {
    Vec3 First;
    Vec3 Second;
    Vec3 Third;
    std::uint32_t Mode;
    std::uint64_t Identity;
    std::uint64_t Target;
    std::uint32_t Value38;
    std::uint32_t Value3c;
    std::uint32_t Value40;
    std::uint32_t Value44;
    std::uint32_t Value48;
    std::uint32_t Value4c;
    std::uint32_t Value50;
    std::uint32_t Value54;
    std::uint32_t Value58;
    std::uint8_t Flag5c;
    std::uint8_t Flag5d;
    std::uint8_t Pad_5e[0x1];
    std::uint8_t Flag5f;
    std::uint8_t Flag60;
    std::uint8_t Flag61;
    std::uint8_t Flag62;
    std::uint8_t Flag63;
};
static_assert(offsetof(SaveRecord, First)==0x0);
static_assert(offsetof(SaveRecord, Second)==0xc);
static_assert(offsetof(SaveRecord, Third)==0x18);
static_assert(offsetof(SaveRecord, Mode)==0x24);
static_assert(offsetof(SaveRecord, Identity)==0x28);
static_assert(offsetof(SaveRecord, Target)==0x30);
static_assert(offsetof(SaveRecord, Value38)==0x38);
static_assert(offsetof(SaveRecord, Value3c)==0x3c);
static_assert(offsetof(SaveRecord, Value40)==0x40);
static_assert(offsetof(SaveRecord, Value44)==0x44);
static_assert(offsetof(SaveRecord, Value48)==0x48);
static_assert(offsetof(SaveRecord, Value4c)==0x4c);
static_assert(offsetof(SaveRecord, Value50)==0x50);
static_assert(offsetof(SaveRecord, Value54)==0x54);
static_assert(offsetof(SaveRecord, Value58)==0x58);
static_assert(offsetof(SaveRecord, Flag5c)==0x5c);
static_assert(offsetof(SaveRecord, Flag5d)==0x5d);
static_assert(offsetof(SaveRecord, Flag5f)==0x5f);
static_assert(offsetof(SaveRecord, Flag60)==0x60);
static_assert(offsetof(SaveRecord, Flag61)==0x61);
static_assert(offsetof(SaveRecord, Flag62)==0x62);
static_assert(offsetof(SaveRecord, Flag63)==0x63);

// 614ac0 saved identity, scalar fields and child list.
struct ChildOwner {
    std::uint8_t Pad_0[0x30];
    ChildNode* Head;
    std::uint8_t Pad_38[0x30];
    std::uint32_t Value68;
    std::uint8_t Pad_6c[0x4];
    std::uint32_t Value70;
    std::uint8_t Flag74;
    std::uint8_t Pad_75[0xb];
    std::uint32_t Value80;
    std::uint8_t Flag84;
    std::uint8_t Pad_85[0x3];
    std::uint32_t Value88;
    std::uint32_t Value8c;
};
static_assert(offsetof(ChildOwner, Head)==0x30);
static_assert(offsetof(ChildOwner, Value68)==0x68);
static_assert(offsetof(ChildOwner, Value70)==0x70);
static_assert(offsetof(ChildOwner, Flag74)==0x74);
static_assert(offsetof(ChildOwner, Value80)==0x80);
static_assert(offsetof(ChildOwner, Flag84)==0x84);
static_assert(offsetof(ChildOwner, Value88)==0x88);
static_assert(offsetof(ChildOwner, Value8c)==0x8c);

// 5278a0 timed map/list serialization fields.
struct TimedOwner {
    std::uint8_t Pad_0[0x160];
    Blob32 Map160;
    RawList List180;
    std::uint8_t Pad_190[0x8];
    RawList List198;
    std::uint8_t Pad_1a8[0x8];
    RawList List1b0;
    std::uint8_t Pad_1c0[0x8];
    RawList List1c8;
    std::uint8_t Pad_1d8[0x8];
    RawList List1e0;
    std::uint8_t Pad_1f0[0x8];
    Blob32 Map1f8;
    RawList List218;
    std::uint8_t Pad_228[0x8];
    SaveNode* Head;
    std::uint64_t Size;
    std::uint8_t Pad_240[0x10];
    RawList List250;
    std::uint8_t Pad_260[0x8];
    Blob32 Map268;
    Blob32 Map288;
    Blob32 Map2a8;
    RawList List2c8;
    std::uint8_t Pad_2d8[0x18];
    std::uint8_t Flag;
};
static_assert(offsetof(TimedOwner, Map160)==0x160);
static_assert(offsetof(TimedOwner, List180)==0x180);
static_assert(offsetof(TimedOwner, List198)==0x198);
static_assert(offsetof(TimedOwner, List1b0)==0x1b0);
static_assert(offsetof(TimedOwner, List1c8)==0x1c8);
static_assert(offsetof(TimedOwner, List1e0)==0x1e0);
static_assert(offsetof(TimedOwner, Map1f8)==0x1f8);
static_assert(offsetof(TimedOwner, List218)==0x218);
static_assert(offsetof(TimedOwner, Head)==0x230);
static_assert(offsetof(TimedOwner, Size)==0x238);
static_assert(offsetof(TimedOwner, List250)==0x250);
static_assert(offsetof(TimedOwner, Map268)==0x268);
static_assert(offsetof(TimedOwner, Map288)==0x288);
static_assert(offsetof(TimedOwner, Map2a8)==0x2a8);
static_assert(offsetof(TimedOwner, List2c8)==0x2c8);
static_assert(offsetof(TimedOwner, Flag)==0x2f0);

// 445e10 teardown member order; loop tidies text1a0 then text178 (stride 28).
struct NamedOwner {
    std::uint8_t Pad_0[0x10];
    Blob24 Vector10;
    Blob24 Vector28;
    std::uint8_t Pad_40[0x50];
    Blob24 Vector90;
    Blob24 VectorA8;
    Blob24 VectorC0;
    std::uint8_t Pad_d8[0x8];
    game_stl::String TextE0;
    game_stl::String Text100;
    std::uint8_t Pad_120[0x8];
    game_stl::String Text128;
    std::uint8_t Pad_148[0x8];
    game_stl::String Text150;
    std::uint8_t Pad_170[0x8];
    game_stl::String Text178;
    std::uint8_t Pad_198[0x8];
    game_stl::String Text1a0;
    std::uint8_t Pad_1c0[0x38];
    game_stl::String Text1f8;
    std::uint8_t Pad_218[0x50];
    Blob24 Strings268;
    Blob24 Vector280;
    std::uint8_t Pad_298[0x8];
    Blob24 Vector2a0;
    Blob24 Vector2b8;
    Blob24 Vector2d0;
    Blob24 Vector2e8;
    Blob24 Vector300;
};
static_assert(offsetof(NamedOwner, Vector10)==0x10);
static_assert(offsetof(NamedOwner, Vector28)==0x28);
static_assert(offsetof(NamedOwner, Vector90)==0x90);
static_assert(offsetof(NamedOwner, VectorA8)==0xa8);
static_assert(offsetof(NamedOwner, VectorC0)==0xc0);
static_assert(offsetof(NamedOwner, TextE0)==0xe0);
static_assert(offsetof(NamedOwner, Text100)==0x100);
static_assert(offsetof(NamedOwner, Text128)==0x128);
static_assert(offsetof(NamedOwner, Text150)==0x150);
static_assert(offsetof(NamedOwner, Text178)==0x178);
static_assert(offsetof(NamedOwner, Text1a0)==0x1a0);
static_assert(offsetof(NamedOwner, Text1f8)==0x1f8);
static_assert(offsetof(NamedOwner, Strings268)==0x268);
static_assert(offsetof(NamedOwner, Vector280)==0x280);
static_assert(offsetof(NamedOwner, Vector2a0)==0x2a0);
static_assert(offsetof(NamedOwner, Vector2b8)==0x2b8);
static_assert(offsetof(NamedOwner, Vector2d0)==0x2d0);
static_assert(offsetof(NamedOwner, Vector2e8)==0x2e8);
static_assert(offsetof(NamedOwner, Vector300)==0x300);

// Draw3DTextCrawlDataClass (RTTI 1408bdf68); base RefCountClass 1407ff8b8.
struct Crawl {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    std::uint8_t BaseText[0x58];
    Blob24 Strings68;
    game_stl::String Text80;
    std::uint8_t Pad_a0[0x10];
    Blob24 StringsB0;
    game_stl::String TextC8;
    std::uint8_t Pad_e8[0x10];
    game_stl::String TextF8;
    game_stl::String Text118;
    game_stl::String Text138;
    game_stl::String Text158;
};
static_assert(offsetof(Crawl, Vtable)==0x0);
static_assert(offsetof(Crawl, BaseText)==0x10);
static_assert(offsetof(Crawl, Strings68)==0x68);
static_assert(offsetof(Crawl, Text80)==0x80);
static_assert(offsetof(Crawl, StringsB0)==0xb0);
static_assert(offsetof(Crawl, TextC8)==0xc8);
static_assert(offsetof(Crawl, TextF8)==0xf8);
static_assert(offsetof(Crawl, Text118)==0x118);
static_assert(offsetof(Crawl, Text138)==0x138);
static_assert(offsetof(Crawl, Text158)==0x158);

// 4e8a20 member containers: trivial vectors, buckets and lists; no element destructors.
struct ContainerOwner {
    game_stl::String Name;
    std::uint8_t Pad_20[0x10];
    RawList List30;
    BucketArray Buckets40;
    std::uint8_t Pad_58[0x28];
    RawList List80;
    BucketArray Buckets90;
    std::uint8_t Pad_a8[0x18];
    RawList ListC0;
    BucketArray BucketsD0;
    std::uint8_t Pad_e8[0x10];
    game_stl::Vector<std::uint32_t> VectorF8;
    game_stl::Vector<std::uint64_t> Vector110;
    game_stl::Vector<std::uint64_t> Vector128;
    game_stl::Vector<std::uint64_t> Vector140;
    game_stl::Vector<std::uint32_t> Vector158;
    game_stl::Vector<std::uint32_t> Vector170;
    game_stl::Vector<std::uint64_t> Vector188;
    game_stl::Vector<std::uint64_t> Vector1A0;
    game_stl::Vector<std::uint64_t> Vector1B8;
    game_stl::Vector<std::uint32_t> Vector1D0;
};
static_assert(offsetof(ContainerOwner, Name)==0x0);
static_assert(offsetof(ContainerOwner, List30)==0x30);
static_assert(offsetof(ContainerOwner, Buckets40)==0x40);
static_assert(offsetof(ContainerOwner, List80)==0x80);
static_assert(offsetof(ContainerOwner, Buckets90)==0x90);
static_assert(offsetof(ContainerOwner, ListC0)==0xc0);
static_assert(offsetof(ContainerOwner, BucketsD0)==0xd0);
static_assert(offsetof(ContainerOwner, VectorF8)==0xf8);
static_assert(offsetof(ContainerOwner, Vector110)==0x110);
static_assert(offsetof(ContainerOwner, Vector128)==0x128);
static_assert(offsetof(ContainerOwner, Vector140)==0x140);
static_assert(offsetof(ContainerOwner, Vector158)==0x158);
static_assert(offsetof(ContainerOwner, Vector170)==0x170);
static_assert(offsetof(ContainerOwner, Vector188)==0x188);
static_assert(offsetof(ContainerOwner, Vector1A0)==0x1a0);
static_assert(offsetof(ContainerOwner, Vector1B8)==0x1b8);
static_assert(offsetof(ContainerOwner, Vector1D0)==0x1d0);

float Sqrt(float x) { return foundation::Square_Root(x); }
float AbsDouble(float x) { return static_cast<float>(foundation::Absolute(static_cast<double>(x))); }
void SinCos(float angle,float& sine,float& cosine) {
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    const bool large=(bits&0x7f800000)>0x1d000000;
    sine=large?foundation::Sine(angle):angle;
    cosine=large?foundation::Cosine(angle):1.0f;
}
// The original computes 2*pi/360 in single precision before multiplying.
float Radians(float angle) { return ((2.0f*3.1415927410125732f)/360.0f)*angle; }
void Micro(ChunkWriterClass* writer,std::uint8_t id,const void* data,int bytes,std::uint8_t& ok) {
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
    ok &= static_cast<std::uint8_t>(writer->Write(data,bytes,nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
}
void FreeBuckets(BucketArray& array) {
    const auto bytes=(reinterpret_cast<Word>(array.Capacity)-reinterpret_cast<Word>(array.First))&~Word{7};
    game_stl::Deallocate_Bytes(array.First,bytes);
    array.First=nullptr; array.Capacity=nullptr; array.Last=nullptr;
}
void FreeList(RawList& list,std::uint64_t bytes) {
    if(!list.Head)return;
    list.Head->Prev->Next=nullptr;
    auto* node=list.Head->Next;
    while(node) { auto* next=node->Next; game_stl::Game_Delete(node,bytes); node=next; }
    game_stl::Game_Delete(list.Head,bytes);list.Head=nullptr;list.Size=0;
}
} // namespace

namespace leaf {
void Configure_Preview_Camera_PI(void* key) {
    void*& scene=*reimpl::at<void*>(0x140a622f0);
    void* value;
    if(scene) { Clear_Preview_Scene_PC(scene); value=scene; }
    else { value=game_stl::Game_New(0x20); if(value) value=reimpl::original<void*(*)(void*)>(0x140271330)(value); }
    scene=value;
    reimpl::original<void(*)(void*,const void*,std::uint8_t)>(0x1402716c0)(scene,key,0);
    float offset[2],extent[2];
    game_stl::String name;
    std::memcpy(name.Buffer,"IDC_IMAGE",9); name.Buffer[9]=0; name.Size=9; name.Capacity=15;
    Find_Placed_Offset_JK(engine::ui::Primary_GUI_Field<void,0>(),offset,*reimpl::at<std::int32_t>(0x140a121f0),&name);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    std::memcpy(name.Buffer,"IDC_IMAGE",9); name.Buffer[9]=0; name.Size=9; name.Capacity=15;
    engine::ui::Query_Named_Control_Extent(engine::ui::Primary_GUI_Field<void,0>(),extent,*reimpl::at<std::int32_t>(0x140a121f0),&name);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    std::uint32_t width[2],height[2];
    ::leaf::Get_Render_Dimensions_LL(width,height,nullptr);
    const float top=1.0f-offset[1];
    reimpl::original<void(*)(void*,float,float,float,float)>(0x140271a00)(scene,offset[0],(extent[0]+offset[0])+1.0f/static_cast<float>(static_cast<std::int32_t>(width[0])),top,(top-extent[1])-1.0f/static_cast<float>(static_cast<std::int32_t>(height[0])));
    const float ratio=((static_cast<float>(static_cast<std::int32_t>(width[0]))*extent[0])*0.1875f)/(static_cast<float>(static_cast<std::int32_t>(height[0]))*extent[1]);
    reimpl::original<void(*)(void*,float,float,float,float,float,float)>(0x1402719f0)(scene,-ratio,ratio,0.1875f,-0.1875f,1.0f,10000.0f);
}
REIMPL_REPLACE(0x140106e60,leaf::Configure_Preview_Camera_PI);

void Capture_Glyph_Channel_PI(void* self,std::uint16_t index) {
 engine::text::Capture_Glyph(self,index);
}
REIMPL_REPLACE(0x140270100,leaf::Capture_Glyph_Channel_PI);

void Select_Approach_Point_PI(void* self,void* source,void* target,std::uint32_t mode) {
    if(!source || !target) return;
    auto* from=static_cast<Object*>(source); auto* to=static_cast<Object*>(target);
    auto* output=static_cast<Approach*>(self);
    auto* type=static_cast<Type*>(from->Type);
    Vec3 point=from->Position;
    int best=-1;
    float distance=1.0e18f;
    bool lastCopy=false;
    for(int i=0;i<type->BoneCount;++i) {
        const int bone=type->Bones[i];
        void* model=game::Get_Hierarchy_Model(from->Render);
        Matrix matrix;
        lastCopy=alHModel_Copy_Matrix_NF(model,bone,&matrix);
        if(lastCopy) {
            Vec3 candidate{matrix.Row[0][3],matrix.Row[1][3],matrix.Row[2][3]};
            const float dx=to->Position.X-candidate.X,dy=to->Position.Y-candidate.Y,dz=to->Position.Z-candidate.Z;
            const float squared=(dx*dx+dy*dy)+dz*dz;
            if(squared<distance) {
                point=candidate;
                if(static_cast<Type*>(from->Type)->ApproachOffset>0.0f) {
                    Vec3 angles;
                    Direction_To_Euler_BV(&angles,&from->Position,&candidate);
                    float sine,cosine; SinCos(Radians(angles.Z),sine,cosine);
                    const float offset=static_cast<Type*>(from->Type)->ApproachOffset;
                    point.X=point.X+cosine*offset; point.Y=point.Y+sine*offset; point.Z=point.Z+offset*0.0f;
                }
                if(Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(&engine::modes::Collision_Grid(),target,reinterpret_cast<float*>(&point))) { distance=squared; best=i; }
            }
        }
    }
    // The original retains the most recently tested point even if rejected,
    // and requires the LAST bone copy to succeed before suppressing fallback.
    if(distance==1.0e18f || !lastCopy) {
        float sine,cosine; SinCos(Radians(from->Angles.Z),sine,cosine);
        auto* box=static_cast<Bounds*>(GameObject_Get_Bounds_PA(source));
        const Vec3 e=box->Extent;
        float offset=Sqrt((e.X*e.X+e.Y*e.Y)+e.Z*e.Z)*0.5f;
        const float configured=static_cast<Type*>(from->Type)->ApproachOffset;
        if(configured>0.0f) offset=configured;
        point.X=point.X+cosine*offset; point.Y=point.Y+sine*offset; point.Z=point.Z+offset*0.0f;
    }
    output->Mode=mode; output->Position=point; output->TargetId=to->Id; output->BoneIndex=best; output->SourceId=from->Id;
}
REIMPL_REPLACE(0x1403ad880,leaf::Select_Approach_Point_PI);

float Formation_Clearance_PI(void* self) {
    auto* objects=static_cast<game_stl::Vector<Object*>*>(self);
    auto* first=objects->First; auto* last=objects->Last;
    float maximum=0.0f;
    auto count=[&] { return (static_cast<std::int64_t>(reinterpret_cast<Word>(last)-reinterpret_cast<Word>(first)))>>3; };
    if(static_cast<std::int32_t>(count())!=0) {
        std::uint32_t i=0;
        do {
            if(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(count()) && first[i]) {
                Object* object=first[i]; float extent;
                if(!object->Type) extent=0.0f;
                else {
                    const float width=collision::Collision_Object_Width(object);
                    extent=::tiny::Get_Float_Field<0x16d4>(object->Type);
                    last=objects->Last; first=objects->First;
                    extent=extent+(width*2.0f)/20.0f;
                }
                maximum=extent>maximum?extent:maximum; // MAXSS selects second operand on NaN.
            }
            ++i;
        } while(i<static_cast<std::uint32_t>(count()));
    }
    const auto n=static_cast<std::uint32_t>(count());
    const auto root=static_cast<std::int64_t>(Sqrt(static_cast<float>(static_cast<std::uint64_t>(n))));
    const auto r=static_cast<std::uint32_t>(root);
    const std::uint32_t side=r*r==n?r:r+1;
    const float sum=Sum_Object_Footprints_PA(self)*1.8f;
    const float minimum=1.0f>sum?1.0f:sum;
    const float clearance=static_cast<float>(static_cast<std::uint64_t>(side))*maximum+0.25f;
    const float floor=Sqrt(minimum);
    return clearance>floor?clearance:floor;
}
REIMPL_REPLACE(0x14041a5c0,leaf::Formation_Clearance_PI);

bool Compatible_Path_Groups_PI(void* first,void* second) {
    auto* a=static_cast<PathGroup*>(first); auto* b=static_cast<PathGroup*>(second);
    const auto count=static_cast<std::uint32_t>(a->Records.Last-a->Records.First);
    if(count!=static_cast<std::uint32_t>(b->Records.Last-b->Records.First)) return false;
    for(std::uint32_t i=0;i<count;++i) {
        const void* right=i<b->Records.size()?b->Records.First+i:foundation::Movement_Order_Fallback();
        const void* left=i<a->Records.size()?a->Records.First+i:foundation::Movement_Order_Fallback();
        if(!Equal_Path_Records_KY(left,right)) return false;
    }
    if(static_cast<std::int32_t>(a->Objects.size())==0 || static_cast<std::int32_t>(b->Objects.size())==0 || a->Objects.size()==0) return false;
    Object* object=*a->Objects.First;
    if(!object || static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)))!=0) return false;
    const float speed=collision::Collision_Type_Speed(object->Type,nullptr);
    const float scale=Object_Type_Mode_Scale_OQ(object->Type,nullptr);
    if(0.0001f>speed) return false;
    const Bounds bounds=*static_cast<Bounds*>(GameObject_Get_Bounds_PA(object));
    const Vec3 extents{bounds.Extent.X*2.0f,bounds.Extent.Y*2.0f,bounds.Extent.Z*2.0f};
    if(b->Objects.size()==0) return false;
    object=*b->Objects.First;
    if(!object || static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)))!=0) return false;
    void* type=object->Type;
    if(0.0001f>collision::Collision_Type_Speed(type,nullptr)) return false;
    if(Object_Type_Mode_Scale_OQ(type,nullptr)/speed>0.9f) return false;
    if(scale/collision::Collision_Type_Speed(type,nullptr)>0.9f) return false;
    const auto* other=static_cast<Bounds*>(GameObject_Get_Bounds_PA(object));
    if(std::fabs(other->Center.X-bounds.Center.X)>other->Extent.X*2.0f+extents.X) return false;
    if(std::fabs(other->Center.Y-bounds.Center.Y)>other->Extent.Y*2.0f+extents.Y) return false;
    if(std::fabs(other->Center.Z-bounds.Center.Z)>other->Extent.Z*2.0f+extents.Z) return false;
    return true;
}
REIMPL_REPLACE(0x140424ef0,leaf::Compatible_Path_Groups_PI);

// Native tutorial lifetime/dispatch: game/story/tutorial_state.cpp.

bool Initialize_Modal_Rectangles_PI(void* self,void* context) {
    auto* modal=static_cast<Modal*>(self);
    Reset_Modal_Rectangles_PA(self);
    if(!context) return false;
    modal->Flag=0; modal->Context=context;
    if(self==engine::ui::Modal_State())engine::ui::Bind_UI_Modal_Borrower(context,engine::ui::Reset_Modal_State);
    const auto height=engine::config::Current_Modal_Configuration().Letterbox_Height;
    float color[8]; // original temporary is 0x20 bytes up to the saved registers.
    auto make=[&](int which)->void* {
        void* rectangle=game_stl::Game_New(0x50);
        if(!rectangle) return nullptr;
        auto* value=engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,0,0,0,255);
        return FillRect_Construct_JK(rectangle,0.0f,which==2?0.9f:0.0f,1.0f,which==0?1.0f:height,value);
    };
    modal->Background=make(0); if(!modal->Background) return false;
    modal->Lower=make(1); if(!modal->Lower) return false;
    modal->Upper=make(2); if(!modal->Upper) return false;
    modal->Pending=nullptr; modal->Active=1; return true;
}
REIMPL_REPLACE(0x14044ce30,leaf::Initialize_Modal_Rectangles_PI);

void Destroy_Container_Owner_PI(void* self) {
    auto* owner=static_cast<ContainerOwner*>(self);
    if(owner->Vector1D0.First) game_stl::Free_Storage(&owner->Vector1D0);
    if(owner->Vector1B8.First) game_stl::Free_Storage(&owner->Vector1B8);
    if(owner->Vector1A0.First) game_stl::Free_Storage(&owner->Vector1A0);
    if(owner->Vector188.First) game_stl::Free_Storage(&owner->Vector188);
    if(owner->Vector170.First) game_stl::Free_Storage(&owner->Vector170);
    if(owner->Vector158.First) game_stl::Free_Storage(&owner->Vector158);
    if(owner->Vector140.First) game_stl::Free_Storage(&owner->Vector140);
    if(owner->Vector128.First) game_stl::Free_Storage(&owner->Vector128);
    if(owner->Vector110.First) game_stl::Free_Storage(&owner->Vector110);
    if(owner->VectorF8.First) game_stl::Free_Storage(&owner->VectorF8);
    FreeBuckets(owner->BucketsD0); FreeList(owner->ListC0,0x18);
    FreeBuckets(owner->Buckets90); FreeList(owner->List80,0x20);
    FreeBuckets(owner->Buckets40); FreeList(owner->List30,0x20);
    game_stl::Tidy(&owner->Name);
}
REIMPL_REPLACE(0x1404e8a20,leaf::Destroy_Container_Owner_PI);

bool Save_Timed_Collections_PI(void* self,ChunkWriterClass* writer) {
    if(!writer) return false;
    auto* owner=static_cast<TimedOwner*>(self);
    std::uint8_t ok=1;
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(15));
    Micro(writer,0,&owner->Flag,1,ok);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    ok &= static_cast<std::uint8_t>(Save_Timed_Maps_MV(self,writer));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    auto map=[&](void* value,std::uint32_t chunk) {
        if(!reimpl::original<bool(*)(void*)>(0x140282450)(value)) {
            ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(chunk)); ok &= static_cast<std::uint8_t>(Save_Timed_Record_Map_KX(value,writer)); ok &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
    };
    auto list=[&](RawList& value,std::uint32_t chunk) {
        if(value.Size) { ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(chunk)); ok &= static_cast<std::uint8_t>(Save_Flag_Key_List_KX(&value,writer)); ok &= static_cast<std::uint8_t>(writer->End_Chunk()); }
    };
    map(&owner->Map160,1);
    list(owner->List180,2); list(owner->List198,3); list(owner->List1b0,7); list(owner->List1c8,8); list(owner->List1e0,9);
    map(&owner->Map1f8,4); list(owner->List218,5);
    if(owner->Size) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(6));
        std::uint8_t inner=1;
        inner &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
        for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
            inner &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
            inner &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
            Micro(writer,0,&node->Key,4,inner); Micro(writer,1,&node->Second,4,inner); Micro(writer,2,&node->Third,4,inner);
            inner &= static_cast<std::uint8_t>(writer->End_Chunk());
            inner &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
            inner &= static_cast<std::uint8_t>(Save_Timed_Type_CA(&node->Value,writer));
            inner &= static_cast<std::uint8_t>(writer->End_Chunk()); inner &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        inner &= static_cast<std::uint8_t>(writer->End_Chunk());
        const bool end=writer->End_Chunk();
        ok &= static_cast<std::uint8_t>(inner); ok &= static_cast<std::uint8_t>(end);
    }
    list(owner->List250,10); map(&owner->Map268,11); map(&owner->Map288,12); map(&owner->Map2a8,13); list(owner->List2c8,14);
    return ok!=0;
}
REIMPL_REPLACE(0x1405278a0,leaf::Save_Timed_Collections_PI);

bool Within_Firing_Arc_PI(void* self,const void* transform,const float* target) {
    auto* object=static_cast<Object*>(self);
    const auto* input=static_cast<const Matrix*>(transform);
    const float yaw=object->Angles.Z, pitch=object->Angles.Y, roll=object->Angles.X;
    Matrix matrix{{{1.0f,0.0f,0.0f,input->Row[0][3]}, {0.0f,1.0f,0.0f,input->Row[1][3]}, {0.0f,0.0f,1.0f,input->Row[2][3]}}};
    float sine,cosine;
    SinCos(Radians(yaw),sine,cosine);
    for(auto& row:matrix.Row) { const float first=row[0],second=row[1]; row[0]=first*cosine+second*sine; row[1]=second*cosine-first*sine; }
    SinCos(Radians(pitch),sine,cosine);
    for(auto& row:matrix.Row) { const float first=row[0],third=row[2]; row[0]=first*cosine-third*sine; row[2]=third*cosine+first*sine; }
    SinCos(Radians(roll),sine,cosine);
    for(auto& row:matrix.Row) { const float second=row[1],third=row[2]; row[1]=third*sine+second*cosine; row[2]=third*cosine-second*sine; }
    Matrix inverse;
    Invert_Uniform_Scale_Transform_BW(&matrix,&inverse);
    Vec3 point;
    point.X=((inverse.Row[0][0]*target[0]+inverse.Row[0][1]*target[1])+inverse.Row[0][2]*target[2])+inverse.Row[0][3];
    point.Y=((inverse.Row[1][0]*target[0]+inverse.Row[1][1]*target[1])+inverse.Row[1][2]*target[2])+inverse.Row[1][3];
    point.Z=((inverse.Row[2][0]*target[0]+inverse.Row[2][1]*target[1])+inverse.Row[2][2]*target[2])+inverse.Row[2][3];
    Vec3 zero{0,0,0}, angles;
    Direction_To_Euler_BV(&angles,&zero,&point);
    if(angles.Z>180.0f) angles.Z=angles.Z-360.0f;
    float limit=static_cast<Type*>(object->Type)->YawLimit;
    if(GameObject_Can_Move_OT(self)) limit=static_cast<Type*>(object->Type)->MobileYawLimit;
    const float yawLimit=limit;
    const auto decision=[&](const char* outcome,bool accepted,bool testedPitch) {
        namespace trace=engine::application::space_trace;
        if(trace::hardpoints)
            std::fprintf(stderr,"Fork ion direct arc: frame=%u actor=%u facing=%.9g,%.9g,%.9g local=%.9g,%.9g,%.9g yaw=%.9g yawLimit=%.9g pitch=%.9g pitchLimit=%.9g testedPitch=%d outcome=%s\n",
                trace::frame,trace::Id(self),roll,pitch,yaw,point.X,point.Y,point.Z,angles.Z,yawLimit,angles.Y,
                testedPitch?limit:0.0f,int(testedPitch),outcome);
        return accepted;
    };
    if(AbsDouble(angles.Z)>limit) return decision("yaw",false,false);
    auto* type=static_cast<Type*>(object->Type);
    if(type->IgnorePitch==0) {
        limit=type->PitchLimit;
        if(GameObject_Can_Move_OT(self)) limit=static_cast<Type*>(object->Type)->MobilePitchLimit;
        if(AbsDouble(angles.Y)>limit) return decision("pitch",false,true);
        return decision("accept",true,true);
    }
    return decision("accept",true,false);
}
REIMPL_REPLACE(0x14054c2f0,leaf::Within_Firing_Arc_PI);

bool Save_Fixed_Record_PI(void* self,ChunkWriterClass* writer) {
    auto* record=static_cast<SaveRecord*>(self);
    std::uint8_t ok=1;
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    ok &= static_cast<std::uint8_t>(writer->Write(&record->First.X,4,nullptr)); ok &= static_cast<std::uint8_t>(writer->Write(&record->First.Y,4,nullptr)); ok &= static_cast<std::uint8_t>(writer->Write(&record->First.Z,4,nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    Micro(writer,1,&record->Identity,8,ok);
    Micro(writer,2,&record->Target,8,ok);
    Micro(writer,3,&record->Mode,4,ok);
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(4));
    ok &= static_cast<std::uint8_t>(writer->Write(&record->Second.X,4,nullptr)); ok &= static_cast<std::uint8_t>(writer->Write(&record->Second.Y,4,nullptr)); ok &= static_cast<std::uint8_t>(writer->Write(&record->Second.Z,4,nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    Micro(writer,5,&record->Value44,4,ok);
    Micro(writer,6,&record->Flag5c,1,ok);
    Micro(writer,7,&record->Flag5d,1,ok);
    Micro(writer,8,&record->Value48,4,ok);
    Micro(writer,9,&record->Value54,4,ok);
    Micro(writer,10,&record->Value3c,4,ok);
    Micro(writer,11,&record->Value40,4,ok);
    Micro(writer,12,&record->Value38,4,ok);
    Micro(writer,13,&record->Value4c,4,ok);
    Micro(writer,14,&record->Third,12,ok);
    Micro(writer,15,&record->Flag5f,1,ok);
    Micro(writer,16,&record->Value50,4,ok);
    Micro(writer,17,&record->Flag60,1,ok);
    Micro(writer,18,&record->Flag61,1,ok);
    Micro(writer,19,&record->Flag62,1,ok);
    Micro(writer,20,&record->Value58,4,ok);
    Micro(writer,21,&record->Flag63,1,ok);
    return ok!=0;
}
REIMPL_REPLACE(0x140584290,leaf::Save_Fixed_Record_PI);

bool Check_Grid_Path_PI(void* self,const float* start,const float* end,float threat,float* distance) {
    *distance=0.0f;
    if(start[0]==end[0] && start[1]==end[1]) return true;
    Vec3 direction{end[0]-start[0],end[1]-start[1],0.0f};
    Normalize_Vector3_Fast_BP(&direction);
    const int stepX=direction.X<0.0f?-1:(direction.X>0.0f?1:0);
    const int stepY=direction.Y<0.0f?-1:(direction.Y>0.0f?1:0);
    const float offset=engine::modes::Terrain_Grid().Offset_X,scale=engine::modes::Terrain_Grid().Cell_Width;
    const float endX=(offset+end[0])/scale,endY=(offset+end[1])/scale;
    const float startX=(offset+start[0])/scale,startY=(offset+start[1])/scale;
    const float deltaX=endX-startX,deltaY=endY-startY;
    const float inverseX=1.0f/deltaX,inverseY=1.0f/deltaY;
    int gridX=_mm_cvttss_si32(_mm_set_ss(startX)),gridY=_mm_cvttss_si32(_mm_set_ss(startY));
    if(stepX<0) { if(startX-static_cast<float>(gridX)==0.0f) --gridX; } else if(stepX>0) ++gridX;
    if(stepY<0) { if(startY-static_cast<float>(gridY)==0.0f) --gridY; } else if(stepY>0) ++gridY;
    float lastX=startX,lastY=startY;
    float timeX=0.0f,timeY=0.0f;
    auto failed=[&] {
        const float dy=(lastY * engine::modes::Terrain_Grid().Cell_Width-engine::modes::Terrain_Grid().Offset_X)-start[1];
        const float dx=(lastX * engine::modes::Terrain_Grid().Cell_Width-engine::modes::Terrain_Grid().Offset_X)-start[0];
        *distance=Sqrt(dy*dy+dx*dx); return false;
    };
    auto cellAt=[](float x,float y)->Cell* {
        const auto ix=_mm_cvttss_si64(_mm_set_ss(x)),iy=_mm_cvttss_si64(_mm_set_ss(y));
        const auto width=static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Width);
        if(static_cast<std::uint32_t>(ix)>=width || static_cast<std::uint32_t>(iy)>=static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Height)) return nullptr;
        const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(iy)*width+static_cast<std::uint32_t>(ix));
        return reinterpret_cast<Cell*>(reinterpret_cast<Word>(engine::modes::Terrain_Grid().Cells)+static_cast<std::int64_t>(index)*28);
    };
    auto* query=static_cast<PathQuery*>(self);
    // JAE/JB on COMISD: unordered times do not satisfy the <= comparisons.
    while(timeX<=1.0f || timeY<=1.0f) {
        timeX=deltaX!=0.0f?(static_cast<float>(gridX)-startX)*inverseX:1.1f;
        timeY=deltaY!=0.0f?(static_cast<float>(gridY)-startY)*inverseY:1.1f;
        if(timeX>=1.0f && timeY>=1.0f) break;
        float nextX,nextY;
        if(1.0e-7f>AbsDouble(timeX-timeY)) {
            nextX=static_cast<float>(gridX); gridX+=stepX;
            nextY=static_cast<float>(gridY); gridY+=stepY;
        } else if(timeY>timeX) {
            nextX=static_cast<float>(gridX); gridX+=stepX;
            nextY=timeX*deltaY+startY;
        } else if(timeX>timeY) {
            nextX=timeY*deltaX+startX;
            nextY=static_cast<float>(gridY); gridY+=stepY;
        } else return false;
        if(lastX!=nextX || lastY!=nextY) {
            const auto ix=_mm_cvttss_si64(_mm_set_ss((lastX+nextX)*0.5f));
            const auto iy=_mm_cvttss_si64(_mm_set_ss((lastY+nextY)*0.5f));
            Cell* cell=cellAt(static_cast<float>(ix),static_cast<float>(iy));
            if(!cell) return failed();
            void* singleton=foundation::Get_Movement_Class_Manager();
            const std::uint32_t mask=Find_I32_Value_By_Key_JL(singleton,query->MaskKey);
            if((cell->Flags&mask)!=cell->Flags) return failed();
            if(query->CheckThreat && threat>=0.0f) {
                const std::int32_t coords[2]={static_cast<std::int32_t>(ix),static_cast<std::int32_t>(iy)};
                if(Path_Cell_Threat_Multiplier_CM(self,coords)>threat) return failed();
            }
            lastX=nextX; lastY=nextY;
        }
    }
    if(lastX!=endX || lastY!=endY) {
        Cell* cell=cellAt((lastX+endX)*0.5f,(lastY+endY)*0.5f);
        if(!cell || !reimpl::original<bool(*)(void*,void*)>(0x1405a3b60)(self,cell)) return failed();
    }
    const float dy=start[1]-end[1],dx=start[0]-end[0],dz=start[2]-end[2];
    *distance=Sqrt((dy*dy+dx*dx)+dz*dz); return true;
}
REIMPL_REPLACE(0x1405a51f0,leaf::Check_Grid_Path_PI);

bool Save_Child_Owner_PI(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<ChildOwner*>(self);
    std::uint8_t ok=writer->Begin_Chunk(0);
    void* identity=self;
    Micro(writer,1,&identity,8,ok);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    Micro(writer,3,&owner->Value68,4,ok);
    Micro(writer,6,&owner->Value70,4,ok);
    Micro(writer,7,&owner->Flag74,1,ok);
    Micro(writer,8,&owner->Value80,4,ok);
    Micro(writer,10,&owner->Value88,4,ok);
    Micro(writer,11,&owner->Value8c,4,ok);
    Micro(writer,12,&owner->Flag84,1,ok);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(13));
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(14)); ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(15));
        Micro(writer,16,&node->Key,4,ok);
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
        ok &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(Save_Named_Children_OL(node->Child,writer)));
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok!=0;
}
REIMPL_REPLACE(0x140614ac0,leaf::Save_Child_Owner_PI);

bool Pair_Faces_Away_PI(void* self) {
    auto** pair=static_cast<PairOwner*>(self)->Objects;
    Object* first=pair[0]; Object* second=pair[1];
    const float x1=first->Position.X,x2=second->Position.X,y1=first->Position.Y,y2=second->Position.Y;
    const float radius1=GameObject_Get_Bounds_Radius_OV(first);
    const float radius2=GameObject_Get_Bounds_Radius_OV(second);
    const float threshold=(radius2+radius1)*1.3f;
    float sine1,cosine1,sine2,cosine2;
    SinCos(Radians(first->Angles.Z),sine1,cosine1);
    SinCos(Radians(second->Angles.Z),sine2,cosine2);
    float length=Sqrt(cosine1*cosine1+sine1*sine1);
    if(length>0.0f) { const float inverse=1.0f/length; sine1=inverse*sine1; cosine1=inverse*cosine1; }
    length=Sqrt(cosine2*cosine2+sine2*sine2);
    if(length>0.0f) { const float inverse=1.0f/length; sine2=inverse*sine2; cosine2=inverse*cosine2; }
    return -threshold>((x2-x1)*cosine1+sine1*(y2-y1)) || -threshold>((x1-x2)*cosine2+sine2*(y1-y2));
}
REIMPL_REPLACE(0x14067eb90,leaf::Pair_Faces_Away_PI);

std::uintptr_t Destroy_Text_Crawl_PI(void* self) {return engine::text::Destroy_Crawl_Data(self);}
REIMPL_REPLACE(0x1406b6370,leaf::Destroy_Text_Crawl_PI);
} // namespace leaf
