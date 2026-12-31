#include "game/render/overlay_snapshot.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/audio/music_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/atlas_index.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>
#include <xmmintrin.h>

namespace leaf { bool Add_Int_To_Current_Float_Then_Forward_KY_Entry(std::int32_t, void*, std::int32_t, void*); }
void Set_Slot_Object_Flags(std::int32_t, void*, std::uint8_t, std::uint8_t);

namespace {
// Original names unknown except the RTTI camera. Layouts below are established
// by the field accesses in the assigned functions; padding remains untouched.
struct FloatPair { float Key, Value; };
static_assert(sizeof(FloatPair)==8);
static_assert(offsetof(FloatPair,Key)==0);
static_assert(offsetof(FloatPair,Value)==4);
void Sort_Three(FloatPair* a, FloatPair* b, FloatPair* c) {
    if(a->Key >= b->Key) { const auto t=*b; *b=*a; *a=t; }
    if(b->Key >= c->Key) {
        const auto t=*c; *c=*b; *b=t;
        if(a->Key >= b->Key) { *b=*a; *a=t; }
    }
}
std::uint64_t Hash_Key(std::uint32_t key) {
    const std::uint32_t value=(key^0xdeadbeefU)&0x7fffffffU;
    const std::int32_t h=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(h<0 ? h+0x7fffffff : h));
}
struct Node {
    Node* Next; Node* Prev;
    union { std::uint64_t Key64; struct { std::uint32_t Low, High; } Keys; };
    union { void* Payload; std::uint32_t Value; };
};
static_assert(sizeof(Node)==0x20);
static_assert(offsetof(Node,Next)==0);
static_assert(offsetof(Node,Prev)==8);
static_assert(offsetof(Node,Keys)==0x10);
static_assert(offsetof(Node,Key64)==0x10);
static_assert(offsetof(Node,Payload)==0x18);
static_assert(offsetof(Node,Value)==0x18);
struct Bucket { Node* First; Node* Last; };
static_assert(sizeof(Bucket)==0x10);
static_assert(offsetof(Bucket,First)==0);
static_assert(offsetof(Bucket,Last)==8);
struct Map {
    std::uint8_t Traits; std::uint8_t Pad01[3]; float MaxLoad;
    Node* Head; std::uint64_t Count;
    game_stl::Vector<Bucket> Buckets; std::uint64_t Mask, BucketCount;
};
static_assert(sizeof(Map)==0x40);
static_assert(offsetof(Map,Traits)==0);
static_assert(offsetof(Map,MaxLoad)==4);
static_assert(offsetof(Map,Head)==8);
static_assert(offsetof(Map,Count)==0x10);
static_assert(offsetof(Map,Buckets)==0x18);
static_assert(offsetof(Map,Mask)==0x30);
static_assert(offsetof(Map,BucketCount)==0x38);
void Init_Map(Map* map, std::uint64_t node_size) {
    map->Traits=0; map->MaxLoad=0; map->Head=nullptr; map->Count=0;
    auto* head=static_cast<Node*>(game_stl::Game_New(node_size));
    head->Next=head; head->Prev=head; map->Head=head;
    map->Buckets.First=nullptr; map->Buckets.Last=nullptr; map->Buckets.End=nullptr;
    map->Mask=7; map->BucketCount=8; map->MaxLoad=1;
    try { leaf::Assign_Qword_Storage_KO(&map->Buckets,16,reinterpret_cast<std::uint64_t>(head)); }
    catch(...) { game_stl::Game_Delete(head,node_size); map->Head=nullptr; throw; }
}
void Remove_Bucket_Node(Map* map, Node* node) {
    auto& b=map->Buckets.First[Hash_Key(node->Keys.Low)&map->Mask];
    if(b.Last==node) {
        if(b.First==node) { b.First=map->Head; b.Last=map->Head; }
        else b.Last=node->Prev;
    } else if(b.First==node) b.First=node->Next;
}
void Splice_Before(Node* node, Node* next, Node* position) {
    Node* previous=node->Prev; previous->Next=next;
    Node* tail=next->Prev; tail->Next=position;
    Node* before=position->Prev; before->Next=node;
    position->Prev=tail; next->Prev=previous; node->Prev=before;
}
struct InsertResult { Node* Element; std::uint8_t Inserted; };
static_assert(offsetof(InsertResult,Element)==0);
static_assert(offsetof(InsertResult,Inserted)==8);
struct InputPair { std::uint64_t Key; std::uint32_t Value; };
static_assert(offsetof(InputPair,Key)==0);
static_assert(offsetof(InputPair,Value)==8);
float Unsigned_To_Float(std::uint64_t value) {
    if(static_cast<std::int64_t>(value)>=0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
struct Vertex { float X,Y,Z; std::uint32_t Color; float U,V; };
static_assert(sizeof(Vertex)==0x18);
static_assert(offsetof(Vertex,X)==0);
static_assert(offsetof(Vertex,Y)==4);
static_assert(offsetof(Vertex,Z)==8);
static_assert(offsetof(Vertex,Color)==0xc);
static_assert(offsetof(Vertex,U)==0x10);
static_assert(offsetof(Vertex,V)==0x14);
struct Quad {
    std::uint8_t Pad00[8]; float X,Y,Z,Width,Height,U0,V0,U1,V1;
    std::int32_t Percent; float Scale; std::uint32_t Alpha;
    std::uint8_t A,R,G,B; std::uint8_t Pad3c[0xc]; std::uint8_t PixelSnap;
};
static_assert(offsetof(Quad,X)==0x8);
static_assert(offsetof(Quad,Y)==0xc);
static_assert(offsetof(Quad,Z)==0x10);
static_assert(offsetof(Quad,Width)==0x14);
static_assert(offsetof(Quad,Height)==0x18);
static_assert(offsetof(Quad,U0)==0x1c);
static_assert(offsetof(Quad,V0)==0x20);
static_assert(offsetof(Quad,U1)==0x24);
static_assert(offsetof(Quad,V1)==0x28);
static_assert(offsetof(Quad,Percent)==0x2c);
static_assert(offsetof(Quad,Scale)==0x30);
static_assert(offsetof(Quad,Alpha)==0x34);
static_assert(offsetof(Quad,A)==0x38);
static_assert(offsetof(Quad,R)==0x39);
static_assert(offsetof(Quad,G)==0x3a);
static_assert(offsetof(Quad,B)==0x3b);
static_assert(offsetof(Quad,PixelSnap)==0x48);
struct DrawObject { std::uint8_t Pad00[0x10]; void* Texture; };
static_assert(offsetof(DrawObject,Texture)==0x10);
std::uint8_t Color_Byte(float value) { return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value*255.0f))); } // 0x1408054e8
struct NamedRecord { game_stl::String Name; std::uint32_t Value; std::uint8_t Pad24[4]; };
static_assert(sizeof(NamedRecord)==0x28);
static_assert(offsetof(NamedRecord,Name)==0);
static_assert(offsetof(NamedRecord,Value)==0x20);
struct NamedOwner { std::uint8_t Pad00[0x28]; game_stl::Vector<NamedRecord> Records; };
static_assert(offsetof(NamedOwner,Records)==0x28);
struct GridAction {
    std::uint8_t Pad00[0x10]; GridAction* Up; std::uint8_t Pad18[8]; GridAction* Right;
    std::uint8_t Pad28[0x80]; std::int32_t Id;
};
static_assert(offsetof(GridAction,Up)==0x10);
static_assert(offsetof(GridAction,Right)==0x20);
static_assert(offsetof(GridAction,Id)==0xa8);
struct ResetRecord {
    std::uint64_t A,B,C; std::int32_t Index; std::uint8_t Pad1c[4];
    std::uint64_t D; std::int32_t OtherIndex; std::uint8_t Pad2c[4];
};
static_assert(sizeof(ResetRecord)==0x30);
static_assert(offsetof(ResetRecord,A)==0);
static_assert(offsetof(ResetRecord,B)==8);
static_assert(offsetof(ResetRecord,C)==0x10);
static_assert(offsetof(ResetRecord,Index)==0x18);
static_assert(offsetof(ResetRecord,D)==0x20);
static_assert(offsetof(ResetRecord,OtherIndex)==0x28);
struct StreamRegistry {
    std::uint8_t Active; std::uint8_t Pad01[3]; std::int32_t State;
    std::uint8_t Pad08[4]; std::int32_t Index; std::uint8_t Pad10[8];
    Node* Head; std::uint64_t Count; game_stl::Vector<Bucket> Buckets;
    std::uint64_t Mask; std::uint8_t Pad48[8];
    game_stl::Vector<void*> FirstItems; game_stl::Vector<ResetRecord*> Records;
    std::uint8_t Flag; std::uint8_t Pad81[7]; game_stl::Vector<void*> LastItems;
};
static_assert(offsetof(StreamRegistry,Active)==0x0);
static_assert(offsetof(StreamRegistry,State)==0x4);
static_assert(offsetof(StreamRegistry,Index)==0xc);
static_assert(offsetof(StreamRegistry,Head)==0x18);
static_assert(offsetof(StreamRegistry,Count)==0x20);
static_assert(offsetof(StreamRegistry,Buckets)==0x28);
static_assert(offsetof(StreamRegistry,Mask)==0x40);
static_assert(offsetof(StreamRegistry,FirstItems)==0x50);
static_assert(offsetof(StreamRegistry,Records)==0x68);
static_assert(offsetof(StreamRegistry,Flag)==0x80);
static_assert(offsetof(StreamRegistry,LastItems)==0x88);
// TacticalCameraControllerClass, RTTI at vtable 0x14085c3b0.
// Scalar groups and bounds follow the constructor's stores, not a guessed
// complete class interface. The embedded vertex vector has its own RTTI.
struct CameraSettings {
    std::uint32_t Mode; std::uint8_t Pad04[0x18]; float Value1c;
    std::uint8_t Pad20[0xc]; float Value2c;
    std::uint8_t Pad30[0x10]; float Value40;
};
static_assert(offsetof(CameraSettings,Mode)==0);
static_assert(offsetof(CameraSettings,Value1c)==0x1c);
static_assert(offsetof(CameraSettings,Value2c)==0x2c);
static_assert(offsetof(CameraSettings,Value40)==0x40);
struct Camera {
    void* VTable; std::uint32_t State; std::uint8_t Pad0c[4];
    std::uint32_t Mode; float Setting14;
    float Angle18, Angle1c, Zero20, Zero24, Zero28, Zero2c;
    float Value30, Value34, Zero38, Rate3c, Step40;
    float Value44, Value48, Zero4c, Rate50, Step54;
    float Zero58, Zero5c, Zero60, Rate64, Step68;
    float Angle6c, Zero70, Distance74, Value78, Angle7c, Angle80, Zero84, Zero88;
    std::uint8_t Flag8c; std::uint8_t Pad8d[3];
    game_stl::Vector<void*> Items90;
    std::uint64_t Zeroa8, Zerob0; std::uint32_t Zerob8;
    std::uint8_t Padbc[0x3c];
    float Unitf8, Unitfc, Zero100, Rate104, Step108, Zero10c;
    float CenterA[3], ExtentA[3], CenterB[3], ExtentB[3];
    std::uint8_t Flag140; std::uint8_t Pad141[7];
    CameraSettings* Settings;
    struct VertexVector { void* VTable; void* Data; std::uint64_t CountAndCapacity; } Vertices;
};
static_assert(offsetof(Camera,VTable)==0x0);
static_assert(offsetof(Camera,State)==0x8);
static_assert(offsetof(Camera,Mode)==0x10);
static_assert(offsetof(Camera,Setting14)==0x14);
static_assert(offsetof(Camera,Angle18)==0x18);
static_assert(offsetof(Camera,Angle1c)==0x1c);
static_assert(offsetof(Camera,Zero20)==0x20);
static_assert(offsetof(Camera,Zero24)==0x24);
static_assert(offsetof(Camera,Zero28)==0x28);
static_assert(offsetof(Camera,Zero2c)==0x2c);
static_assert(offsetof(Camera,Value30)==0x30);
static_assert(offsetof(Camera,Value34)==0x34);
static_assert(offsetof(Camera,Zero38)==0x38);
static_assert(offsetof(Camera,Rate3c)==0x3c);
static_assert(offsetof(Camera,Step40)==0x40);
static_assert(offsetof(Camera,Value44)==0x44);
static_assert(offsetof(Camera,Value48)==0x48);
static_assert(offsetof(Camera,Zero4c)==0x4c);
static_assert(offsetof(Camera,Rate50)==0x50);
static_assert(offsetof(Camera,Step54)==0x54);
static_assert(offsetof(Camera,Zero58)==0x58);
static_assert(offsetof(Camera,Zero5c)==0x5c);
static_assert(offsetof(Camera,Zero60)==0x60);
static_assert(offsetof(Camera,Rate64)==0x64);
static_assert(offsetof(Camera,Step68)==0x68);
static_assert(offsetof(Camera,Angle6c)==0x6c);
static_assert(offsetof(Camera,Zero70)==0x70);
static_assert(offsetof(Camera,Distance74)==0x74);
static_assert(offsetof(Camera,Value78)==0x78);
static_assert(offsetof(Camera,Angle7c)==0x7c);
static_assert(offsetof(Camera,Angle80)==0x80);
static_assert(offsetof(Camera,Zero84)==0x84);
static_assert(offsetof(Camera,Zero88)==0x88);
static_assert(offsetof(Camera,Flag8c)==0x8c);
static_assert(offsetof(Camera,Items90)==0x90);
static_assert(offsetof(Camera,Zeroa8)==0xa8);
static_assert(offsetof(Camera,Zerob0)==0xb0);
static_assert(offsetof(Camera,Zerob8)==0xb8);
static_assert(offsetof(Camera,Unitf8)==0xf8);
static_assert(offsetof(Camera,Unitfc)==0xfc);
static_assert(offsetof(Camera,Zero100)==0x100);
static_assert(offsetof(Camera,Rate104)==0x104);
static_assert(offsetof(Camera,Step108)==0x108);
static_assert(offsetof(Camera,Zero10c)==0x10c);
static_assert(offsetof(Camera,CenterA)==0x110);
static_assert(offsetof(Camera,ExtentA)==0x11c);
static_assert(offsetof(Camera,CenterB)==0x128);
static_assert(offsetof(Camera,ExtentB)==0x134);
static_assert(offsetof(Camera,Flag140)==0x140);
static_assert(offsetof(Camera,Settings)==0x148);
static_assert(offsetof(Camera,Vertices)==0x150);
static_assert(sizeof(Camera)==0x168);
static_assert(offsetof(Camera::VertexVector,VTable)==0);
static_assert(offsetof(Camera::VertexVector,Data)==8);
static_assert(offsetof(Camera::VertexVector,CountAndCapacity)==0x10);
struct RadiusType { std::uint8_t Pad00[0x298]; void* RadiusObject; };
static_assert(offsetof(RadiusType,RadiusObject)==0x298);
struct RadiusData {
    std::uint8_t Pad00[0x10]; RadiusType** Type;
    std::uint8_t Pad18[0x60]; struct Point { float X,Y,Z; }* Points;
    std::int32_t Count;
};
static_assert(offsetof(RadiusData,Type)==0x10);
static_assert(offsetof(RadiusData,Points)==0x78);
static_assert(offsetof(RadiusData,Count)==0x80);
static_assert(sizeof(RadiusData::Point)==0xc);
static_assert(offsetof(RadiusData::Point,X)==0);
static_assert(offsetof(RadiusData::Point,Y)==4);
static_assert(offsetof(RadiusData::Point,Z)==8);
struct RadiusLink { std::uint8_t Pad00[0x110]; RadiusData* Data; };
static_assert(offsetof(RadiusLink,Data)==0x110);
struct RadiusOwner { std::uint8_t Pad00[0x28]; RadiusLink* Link; };
static_assert(offsetof(RadiusOwner,Link)==0x28);
float Squared_Length(const RadiusData::Point& p) { return (p.X*p.X+p.Y*p.Y)+p.Z*p.Z; }
struct PathRecord {
    float Position[3], Target[3]; std::uint8_t Pad18[0xc]; std::uint32_t Kind;
    std::uint64_t FirstKey, SecondKey; std::uint32_t Mode;
    float FirstValue, SecondValue, Radius;
    std::uint32_t Flags, Value4c, Value50; float Value54;
    std::uint8_t Pad58[6]; std::uint8_t Flag5e; std::uint8_t Pad5f;
    std::uint8_t Flags60[4];
};
static_assert(offsetof(PathRecord,Position)==0x0);
static_assert(offsetof(PathRecord,Target)==0xc);
static_assert(offsetof(PathRecord,Kind)==0x24);
static_assert(offsetof(PathRecord,FirstKey)==0x28);
static_assert(offsetof(PathRecord,SecondKey)==0x30);
static_assert(offsetof(PathRecord,Mode)==0x38);
static_assert(offsetof(PathRecord,FirstValue)==0x3c);
static_assert(offsetof(PathRecord,SecondValue)==0x40);
static_assert(offsetof(PathRecord,Radius)==0x44);
static_assert(offsetof(PathRecord,Flags)==0x48);
static_assert(offsetof(PathRecord,Value4c)==0x4c);
static_assert(offsetof(PathRecord,Value50)==0x50);
static_assert(offsetof(PathRecord,Value54)==0x54);
static_assert(offsetof(PathRecord,Flag5e)==0x5e);
static_assert(offsetof(PathRecord,Flags60)==0x60);
struct SampleOwner { std::uint8_t Pad00[0xe0]; game_stl::Vector<std::uint32_t> Indices; };
static_assert(offsetof(SampleOwner,Indices)==0xe0);
struct SampleObject { std::uint8_t Pad00[0xa8]; void* Samples; };
static_assert(offsetof(SampleObject,Samples)==0xa8);
struct PathNode {
    PathNode* Next; PathNode* Prev; std::int32_t Key; std::uint8_t Pad14[4];
    game_stl::Vector<void*> Objects;
};
static_assert(sizeof(PathNode)==0x30);
static_assert(offsetof(PathNode,Next)==0);
static_assert(offsetof(PathNode,Prev)==8);
static_assert(offsetof(PathNode,Key)==0x10);
static_assert(offsetof(PathNode,Objects)==0x18);
struct PathObjectKey { std::uint8_t Pad00[0x50]; std::int32_t Key; };
static_assert(offsetof(PathObjectKey,Key)==0x50);
struct EraseOwner { game_stl::Vector<void*> Objects; Map Paths; };
static_assert(offsetof(EraseOwner,Objects)==0);
static_assert(offsetof(EraseOwner,Paths)==0x18);
bool Erase_Pointer(game_stl::Vector<void*>* vector, void* pointer) {
    for(auto** p=vector->First;p!=vector->Last;++p) {
        if(*p==pointer) {
            std::memmove(p,p+1,static_cast<std::size_t>(vector->Last-(p+1))*8);
            --vector->Last; return true;
        }
    }
    return false;
}
// Registry owner at 0x1403ef010: the three short records have a trailing
// dword, and padding after that dword must not be zeroed.
struct ShortStorage { game_stl::Vector<void*> Items; std::uint32_t Count; std::uint8_t Pad1c[4]; };
static_assert(sizeof(ShortStorage)==0x20);
static_assert(offsetof(ShortStorage,Items)==0);
static_assert(offsetof(ShortStorage,Count)==0x18);
struct RegistryOwner {
    Map Registry;
    game_stl::Vector<void*> Items40;
    ShortStorage Items58, Items78, Items98;
    std::uint64_t StateWords[13];
    std::uint8_t Enabled[6]; std::uint8_t Pad126[2]; std::uint32_t State128;
    std::uint8_t Flag12c; std::uint8_t Pad12d[3]; float Scale;
};
static_assert(offsetof(RegistryOwner,Registry)==0x0);
static_assert(offsetof(RegistryOwner,Items40)==0x40);
static_assert(offsetof(RegistryOwner,Items58)==0x58);
static_assert(offsetof(RegistryOwner,Items78)==0x78);
static_assert(offsetof(RegistryOwner,Items98)==0x98);
static_assert(offsetof(RegistryOwner,StateWords)==0xb8);
static_assert(offsetof(RegistryOwner,Enabled)==0x120);
static_assert(offsetof(RegistryOwner,State128)==0x128);
static_assert(offsetof(RegistryOwner,Flag12c)==0x12c);
static_assert(offsetof(RegistryOwner,Scale)==0x130);
struct PathOwner {
    game_stl::Vector<void*> Objects;
    Map Paths;
    std::uint8_t Defaults[0x48];
    game_stl::Vector<void*> Buffers[4];
    Map Map100, Map140, Map180;
    std::uint32_t State1c0; std::int32_t Index1c4;
    game_stl::Vector<void*> Items1c8;
    std::uint64_t Zero1e0,Zero1e8,Zero1f0,Zero1f8,Zero200;
    std::uint32_t State208; float Value20c; std::uint64_t Zero210;
    std::int32_t Index218; std::uint8_t Pad21c[4]; std::uint64_t Zero220;
    std::int32_t Index228; std::uint32_t State22c; std::uint8_t Flag230; std::uint8_t Pad231[3];
    std::uint32_t PackedZero234[4]; std::uint8_t Pad244[4];
    std::uint64_t Zero248,Zero250;
    std::uint8_t Bounds[0x20];
};
static_assert(offsetof(PathOwner,Objects)==0x0);
static_assert(offsetof(PathOwner,Paths)==0x18);
static_assert(offsetof(PathOwner,Defaults)==0x58);
static_assert(offsetof(PathOwner,Buffers)==0xa0);
static_assert(offsetof(PathOwner,Map100)==0x100);
static_assert(offsetof(PathOwner,Map140)==0x140);
static_assert(offsetof(PathOwner,Map180)==0x180);
static_assert(offsetof(PathOwner,State1c0)==0x1c0);
static_assert(offsetof(PathOwner,Index1c4)==0x1c4);
static_assert(offsetof(PathOwner,Items1c8)==0x1c8);
static_assert(offsetof(PathOwner,Zero1e0)==0x1e0);
static_assert(offsetof(PathOwner,Zero1e8)==0x1e8);
static_assert(offsetof(PathOwner,Zero1f0)==0x1f0);
static_assert(offsetof(PathOwner,Zero1f8)==0x1f8);
static_assert(offsetof(PathOwner,Zero200)==0x200);
static_assert(offsetof(PathOwner,State208)==0x208);
static_assert(offsetof(PathOwner,Value20c)==0x20c);
static_assert(offsetof(PathOwner,Zero210)==0x210);
static_assert(offsetof(PathOwner,Index218)==0x218);
static_assert(offsetof(PathOwner,Zero220)==0x220);
static_assert(offsetof(PathOwner,Index228)==0x228);
static_assert(offsetof(PathOwner,State22c)==0x22c);
static_assert(offsetof(PathOwner,Flag230)==0x230);
static_assert(offsetof(PathOwner,PackedZero234)==0x234);
static_assert(offsetof(PathOwner,Zero248)==0x248);
static_assert(offsetof(PathOwner,Zero250)==0x250);
static_assert(offsetof(PathOwner,Bounds)==0x258);
} // namespace

namespace leaf {
void Sort_Float_Pair_Median_KY(void* first, void* middle, void* last) {
    auto* a=static_cast<FloatPair*>(first); auto* b=static_cast<FloatPair*>(middle); auto* c=static_cast<FloatPair*>(last);
    const auto span=c-a;
    if(span<=40) { Sort_Three(a,b,c); return; }
    const auto step=(span+1)>>3;
    Sort_Three(a,a+step,a+2*step);
    Sort_Three(b-step,b,b+step);
    Sort_Three(c-2*step,c-step,c);
    Sort_Three(a+step,b,c-step);
}
REIMPL_REPLACE(0x1402c3010,leaf::Sort_Float_Pair_Median_KY);

void* Construct_Tactical_Camera_KY(void* self) {
    auto* c=static_cast<Camera*>(self);
    engine::camera::Install_Tactical_Controller(c);
    c->State=0;
    // Immediate defaults: float bit patterns 43e01000, 43f4ba5e, 443b8000.
    c->Angle18=448.125f;
    const std::uint32_t angle_bits=0x43f4ba5e;
    std::memcpy(&c->Angle1c,&angle_bits,4); c->Zero20=0;
    c->Zero24=0; c->Zero28=0; c->Zero2c=0;
    c->Value30=750; c->Value34=750; c->Zero38=0; c->Rate3c=0.1f;
    c->Value44=25; c->Value48=25; c->Zero4c=0; c->Rate50=0.1f;
    c->Zero58=0; c->Zero5c=0; c->Zero60=0; c->Rate64=0.1f;
    c->Angle6c=45; c->Zero70=0; c->Distance74=2894; c->Value78=25;
    c->Angle7c=448.125f; std::memcpy(&c->Angle80,&angle_bits,4); c->Zero84=0; c->Zero88=0;
    c->Flag8c=0; c->Items90={nullptr,nullptr,nullptr}; c->Zeroa8=0; c->Zerob0=0; c->Zerob8=0;
    c->Unitf8=1; c->Unitfc=1; c->Zero100=0; c->Rate104=0.1f; c->Zero10c=0;
    c->Step40=1.0f/0.1f; c->Step54=1.0f/0.1f; c->Step68=1.0f/0.1f; c->Step108=1.0f/0.1f;
    // .rdata 1408007fc=10000, 14085b160=-10000, 1408007c0=0.5.
    c->CenterA[0]=(10000.0f-10000.0f)*0.5f;
    c->CenterA[1]=(10000.0f-10000.0f)*0.5f;
    c->ExtentA[0]=std::fabs(10000.0f-(-10000.0f));
    c->CenterA[2]=(10000.0f-10000.0f)*0.5f;
    c->ExtentA[1]=std::fabs(10000.0f-(-10000.0f));
    c->ExtentA[2]=std::fabs(10000.0f-(-10000.0f));
    c->Flag140=0;
    c->ExtentA[0]*=0.5f; c->ExtentA[1]*=0.5f; c->ExtentA[2]*=0.5f;
    c->CenterB[0]=0; c->CenterB[1]=0; c->ExtentB[0]=20000; c->CenterB[2]=0;
    c->ExtentB[0]*=0.5f; c->ExtentB[1]=20000; c->ExtentB[1]*=0.5f; c->ExtentB[2]=20000; c->ExtentB[2]*=0.5f;
    c->Settings=engine::camera::Tactical_Settings_As<CameraSettings>(engine::camera::Tactical_Kind::Land);
    engine::camera::Install_Tactical_Vertices(&c->Vertices);
    c->Vertices.Data=nullptr; c->Vertices.CountAndCapacity=0;
    auto* settings=c->Settings;
    c->Mode=settings->Mode; c->Setting14=settings->Value1c;
    c->Value44=settings->Value2c; c->Value48=settings->Value2c; c->Zero4c=0;
    c->Value30=settings->Value40; c->Value34=settings->Value40; c->Zero38=0;
    return self;
}
REIMPL_REPLACE(0x1402cdfe0,leaf::Construct_Tactical_Camera_KY);

void Reset_Stream_Registry_KY(void* self) {
    audio::Reset_Music_Manager(*static_cast<audio::Music_Manager*>(self));
}
REIMPL_REPLACE(0x1402d2900,leaf::Reset_Stream_Registry_KY);


void Draw_Centered_Quad_KY(void*,const float* position,const float* size,void* object,const float* uv0,const float* uv1,std::uint32_t mode,const float* color) {
    if(!object) return;
    std::uint8_t r=255,g=255,b=255,a=255;
    if(color) { r=Color_Byte(color[0]); b=Color_Byte(color[2]); g=Color_Byte(color[1]); a=Color_Byte(color[3]); }
    float half_x=size[0]/2.0f,half_y=size[1]/2.0f; // .rdata 1408007d4
    void *vout,*iout;
    if(!engine::graphics::overlay::Map_Stream(*engine::graphics::Primitive_Vertex_24(),
          *engine::graphics::Primitive_Indices(),4,6,vout,iout)) return;
    auto* vertices=static_cast<Vertex*>(vout);
    auto* indices=static_cast<std::uint16_t*>(iout);
    const std::uint32_t packed=(((static_cast<std::uint32_t>(a)<<8|r)<<8|g)<<8)|b;
    // Keep loads before stores within each vertex, as the original does.
    float z=position[2]+0.0f, v=uv0[1], y=half_y+position[1], x=-half_x+position[0], u=uv0[0];
    vertices[0].U=u; vertices[0].V=v; vertices[0].Y=y; vertices[0].Color=packed; vertices[0].X=x; vertices[0].Z=z;
    z=position[2]+0.0f; y=half_y+position[1]; x=half_x+position[0]; v=uv0[1]; u=uv1[0];
    vertices[1].Z=z; vertices[1].V=v; vertices[1].Y=y; vertices[1].X=x; vertices[1].U=u; vertices[1].Color=packed;
    y=-half_y+position[1]; z=position[2]+0.0f; u=uv0[0]; v=uv1[1]; x=-half_x+position[0];
    vertices[2].Y=y; vertices[2].Z=z; vertices[2].U=u; vertices[2].V=v; vertices[2].X=x; vertices[2].Color=packed;
    z=position[2]+0.0f; y=-half_y+position[1]; x=half_x+position[0]; u=uv1[0]; v=uv1[1];
    vertices[3].X=x; vertices[3].Z=z; vertices[3].Y=y; vertices[3].Color=packed; vertices[3].U=u; vertices[3].V=v;
    indices[0]=0; indices[1]=1; indices[2]=2; indices[3]=1; indices[4]=2; indices[5]=3;
    Set_Slot_Object_Flags(0,static_cast<DrawObject*>(object)->Texture,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(0,mode,1,0);
}
REIMPL_REPLACE(0x140300df0,leaf::Draw_Centered_Quad_KY);

void Build_Quad_KY(void*,void* self,void* output,std::uint16_t* indices,std::uint16_t base,std::uint8_t modulate) {
    auto* q=static_cast<Quad*>(self); auto* vertices=static_cast<Vertex*>(output);
    std::uint8_t a=q->A,r=q->R,g=q->G,b=q->B;
    if(q->Alpha<=255) {
        if(modulate) {
            const float factor=static_cast<float>(static_cast<std::int32_t>(q->Alpha))/255.0f;
            r=static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(r)*factor)));
            g=static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(g)*factor)));
            b=static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(b)*factor)));
        } else if(q->Alpha<a) a=static_cast<std::uint8_t>(q->Alpha);
    }
    float hx=(q->Width/2.0f)*q->Scale,hy=(q->Height/2.0f)*q->Scale;
    float x=q->X,y=q->Y,z=q->Z;
    if(q->PixelSnap) {
        x=std::floor(x-hx); x=(x+0.5f)+hx;
        y=std::floor(y+hy); y=(y-0.5f)-hy;
    }
    const std::uint32_t packed=(((static_cast<std::uint32_t>(a)<<8|r)<<8|g)<<8)|b;
    float u=q->U0,v=q->V0;
    vertices[0].U=u; vertices[0].Z=z+0.0f; vertices[0].Y=y+hy; vertices[0].X=x+(-hx); vertices[0].V=v; vertices[0].Color=packed;
    u=q->U1; v=q->V0;
    vertices[1].Z=z+0.0f; vertices[1].X=x+hx; vertices[1].Y=y+hy; vertices[1].Color=packed; vertices[1].U=u; vertices[1].V=v;
    v=q->V1; u=q->U0;
    vertices[2].Color=packed; vertices[2].X=x+(-hx); vertices[2].U=u; vertices[2].Z=z+0.0f; vertices[2].V=v; vertices[2].Y=y+(-hy);
    u=q->U1; v=q->V1;
    vertices[3].Color=packed; vertices[3].U=u; vertices[3].V=v; vertices[3].X=x+hx; vertices[3].Y=y+(-hy); vertices[3].Z=z+0.0f;
    indices[0]=base; indices[5]=static_cast<std::uint16_t>(base+3);
    indices[1]=static_cast<std::uint16_t>(base+1); indices[2]=static_cast<std::uint16_t>(base+2);
    indices[3]=static_cast<std::uint16_t>(base+1); indices[4]=static_cast<std::uint16_t>(base+2);
}
REIMPL_REPLACE(0x140309f10,leaf::Build_Quad_KY);

std::uint32_t Set_Quad_Texture_KY(void* self,const char* name,const float* color,float scale) {
    auto* q=static_cast<Quad*>(self);
    std::uint32_t x,y,width,height;
    const bool found=Find_Name_Values_KQ(atlas::Command_Bar_As<void>(),name,&x,&y,&width,&height);
    q->Width=static_cast<float>(width); q->Height=static_cast<float>(height);
    const float tex_width=static_cast<float>(leaf_f::Get_Cached_Value_18(atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>()));
    const float tex_height=static_cast<float>(leaf_f::Get_Cached_Value_1C(atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>()));
    float u0=0,v0=0,u1=0,v1=0;
    if(found) { u0=static_cast<float>(x)/tex_width; v0=static_cast<float>(y)/tex_height; u1=q->Width/tex_width+u0; v1=q->Height/tex_height+v0; }
    q->U0=u0; q->V0=v0; q->V1=v1; q->U1=u1; q->Percent=100;
    if(color) { q->A=Color_Byte(color[3]); q->R=Color_Byte(color[0]); q->G=Color_Byte(color[1]); q->B=Color_Byte(color[2]); }
    else { q->A=255; q->R=255; q->G=255; q->B=255; }
    q->Scale=scale; q->Alpha=0xffffffffU; return found?1U:0U;
}
REIMPL_REPLACE(0x140354cc0,leaf::Set_Quad_Texture_KY);

void Erase_Named_Record_KY(void* self,void* object) {
    if(!object) return;
    auto* owner=static_cast<NamedOwner*>(self);
    auto* first=owner->Records.First; auto* last=owner->Records.Last;
    if(first==last) return;
    for(;;) {
        const char* name=Get_Name_CStr(object);
        const auto length=std::strlen(name);
        if(first->Name.Size==length && std::memcmp(first->Name.c_str(),name,length)==0) break;
        if(++first==last) return;
    }
    if(first+1!=last) {
        auto* source=first+1;
        do {
            auto* destination=source-1;
            if(destination!=source) {
                if(destination->Name.Capacity>=16) game_stl::Deallocate_Bytes(destination->Name.Pointer,destination->Name.Capacity+1);
                std::memcpy(&destination->Name,&source->Name,0x10);
                std::memcpy(&destination->Name.Size,&source->Name.Size,0x10);
                source->Name.Size=0; source->Name.Capacity=15; source->Name.Buffer[0]=0;
            }
            destination->Value=source->Value;
            ++source;
        } while(source!=last);
        last=owner->Records.Last;
    }
    auto* tail=last-1;
    if(tail->Name.Capacity>=16) game_stl::Deallocate_Bytes(tail->Name.Pointer,tail->Name.Capacity+1);
    tail->Name.Size=0; tail->Name.Buffer[0]=0; tail->Name.Capacity=15;
    --owner->Records.Last;
}
REIMPL_REPLACE(0x14037bb10,leaf::Erase_Named_Record_KY);

bool Place_Grid_Texture_KY(void* unused,void* object,std::uint64_t* slots,std::int32_t index,std::int32_t origin,std::uint8_t reserve) {
    if(!object || !slots || index<0 || index>=128 || static_cast<std::uint32_t>(origin)-0x79U>0x67U) return false;
    auto* slot=slots+index; if(*slot) return false;
    bool wide=false,tall=false;
    if(reserve) { wide=static_cast<std::uint8_t>(Large_Texture_Width_KR(unused,object))!=0; tall=static_cast<std::uint8_t>(Large_Texture_Height_KR(unused,object))!=0; }
    auto* action=reinterpret_cast<GridAction*>(leaf_c::Global_Table72_Value(static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+static_cast<std::uint32_t>(origin))));
    if(!action) return false;
    auto* right=action->Right; auto* up=action->Up; auto* diagonal=right?right->Up:nullptr;
    const auto offset=[origin](GridAction* item) {
        return static_cast<std::uint32_t>(item->Id)-static_cast<std::uint32_t>(origin);
    };
    const auto available=[&](GridAction* item) {
        return item && offset(item)<128 && !slots[offset(item)];
    };
    if (wide && !available(right)) return false;
    if (tall && !available(up)) return false;
    if (wide && tall && !available(diagonal)) return false;
    *slot=reinterpret_cast<std::uint64_t>(object);
    if(wide) slots[offset(right)]=1;
    if(tall) slots[offset(up)]=1;
    if(wide && tall) slots[offset(diagonal)]=1;
    return true;
}
REIMPL_REPLACE(0x1403ca290,leaf::Place_Grid_Texture_KY);

void* Construct_Registry_Owner_KY(void* self) {
    auto* owner=static_cast<RegistryOwner*>(self);
    Init_Map(&owner->Registry,0x20);
    owner->Items40={nullptr,nullptr,nullptr};
    owner->Items58.Items={nullptr,nullptr,nullptr}; owner->Items58.Count=0;
    owner->Items78.Items={nullptr,nullptr,nullptr}; owner->Items78.Count=0;
    owner->Items98.Items={nullptr,nullptr,nullptr}; owner->Items98.Count=0;
    for(auto& word:owner->StateWords) word=0;
    for(auto& flag:owner->Enabled) flag=1;
    owner->State128=0; owner->Flag12c=0; owner->Scale=1; return self;
}
REIMPL_REPLACE(0x1403ef010,leaf::Construct_Registry_Owner_KY);

float Path_Bounding_Radius_KY(void* self) {
    auto* data=static_cast<RadiusOwner*>(self)->Link->Data;
    if(!data) return 0;
    const auto count=data->Count;
    if(count<=0) return 0;
    float maximum=0; std::int32_t selected=-1;
    // Both the movss selection and cmovbe retain the old value on NaN.
    // Thus the unrolled four-point loop is equivalent to this ordered scan.
    for(std::int32_t i=0;i<count;++i) {
        const float squared=Squared_Length(data->Points[i]);
        if(squared>maximum) { maximum=squared; selected=i; }
    }
    if(selected==-1) return 0;
    const float radius=foundation::Square_Root(Squared_Length(data->Points[selected]));
    return radius+Scaled_Child_Value_KY_Entry((*data->Type)->RadiusObject);
}
REIMPL_REPLACE(0x140404cd0,leaf::Path_Bounding_Radius_KY);

void* Construct_Path_Owner_KY(void* self) {
    auto* owner=static_cast<PathOwner*>(self);
    owner->Objects={nullptr,nullptr,nullptr};
    unsigned complete=0;
    try {
        Init_Map(&owner->Paths,0x30); ++complete;
        Init_Default_Record(owner->Defaults);
        for(auto& buffer:owner->Buffers) buffer={nullptr,nullptr,nullptr};
        Init_Map(&owner->Map100,0x20); ++complete;
        Init_Map(&owner->Map140,0x20); ++complete;
        Init_Map(&owner->Map180,0x18); ++complete;
    } catch(...) {
        // Only completed, empty maps own storage during this constructor prefix.
        if(complete>=3) statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&owner->Map140));
        if(complete>=2) statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&owner->Map100));
        if(complete>=1) statics::Destroy_Hash_Map_Trivial<0x30>(reinterpret_cast<std::uint8_t*>(&owner->Paths));
        throw;
    }
    owner->State1c0=0; owner->Index1c4=-1; owner->Items1c8={nullptr,nullptr,nullptr};
    owner->Zero1e0=0; owner->Zero1e8=0; owner->Zero1f0=0; owner->Zero1f8=0; owner->Zero200=0;
    owner->State208=0; owner->Value20c=-1; owner->Zero210=0; owner->Index218=-1; owner->Zero220=0;
    owner->Index228=-1; owner->State22c=0; owner->Flag230=0;
    for(auto& word:owner->PackedZero234) word=0;
    owner->Zero248=0; owner->Zero250=0;
    collision::Initialize_Collision_Bounds(owner->Bounds); return self;
}
REIMPL_REPLACE(0x14040d660,leaf::Construct_Path_Owner_KY);

bool Equal_Path_Records_KY(const void* first,const void* second) {
    const auto* a=static_cast<const PathRecord*>(first); const auto* b=static_cast<const PathRecord*>(second);
    if(a->Kind!=b->Kind || a->Flags!=b->Flags || a->Value54!=b->Value54 || a->Value4c!=b->Value4c || a->Flag5e!=b->Flag5e || a->Value50!=b->Value50) return false;
    for(int i=0;i<4;++i) if(a->Flags60[i]!=b->Flags60[i]) return false;
    switch(a->Kind) {
    case 1: return a->Position[0]==b->Position[0] && a->Position[1]==b->Position[1] && a->Position[2]==b->Position[2];
    case 2: {
        float left[3]={a->Position[0]-a->Target[0],a->Position[1]-a->Target[1],a->Position[2]-a->Target[2]};
        Normalize_Vector3_Fast_BP(left);
        float right[3]={b->Position[0]-b->Target[0],b->Position[1]-b->Target[1],b->Position[2]-b->Target[2]};
        Normalize_Vector3_Fast_BP(right);
        return left[0]==right[0] && left[1]==right[1] && left[2]==right[2];
    }
    case 3:
        return a->FirstKey==b->FirstKey && a->SecondKey==b->SecondKey && a->Position[0]==b->Position[0] && a->Position[1]==b->Position[1] && a->Position[2]==b->Position[2] && a->FirstValue==b->FirstValue && a->SecondValue==b->SecondValue && a->Mode==b->Mode;
    case 4: return a->Radius==b->Radius;
    default: return false;
    }
}
REIMPL_REPLACE(0x14040dc90,leaf::Equal_Path_Records_KY);

float* Sample_Combined_Path_KY(void* self,float* out,void* object,float time) {
    auto* owner=static_cast<SampleOwner*>(self);
    const auto count=static_cast<std::int64_t>(owner->Indices.Last-owner->Indices.First);
    float base[3];
    if(object && static_cast<std::int32_t>(count)!=0 && static_cast<SampleObject*>(object)->Samples) {
        std::uint32_t index=static_cast<std::uint32_t>(count)-1;
        const auto frame=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(time/ engine::pathfinding::Path_Sample_Interval())));
        if(frame<=index) index=frame;
        const auto sample=static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(count)?owner->Indices.First[index]:0;
        Record12_Copy_At_Index_Or_Zero(static_cast<SampleObject*>(object)->Samples,base,sample);
    } else { base[0]=0; base[1]=0; base[2]=0; }
    float scratch[9]; float* offset=Interpolate_Path_KR(self,scratch,object,time);
    const float z=base[2]+offset[2], y=base[1]+offset[1], x=base[0]+offset[0];
    out[2]=z; out[1]=y; out[0]=x; return out;
}
REIMPL_REPLACE(0x14041ada0,leaf::Sample_Combined_Path_KY);

bool Erase_Path_Object_KY(void* self,void* object) {
    if(!object) return false;
    auto* owner=static_cast<EraseOwner*>(self);
    if(!Erase_Pointer(&owner->Objects,object)) return false;
    auto* map=&owner->Paths; const auto key=static_cast<PathObjectKey*>(object)->Key;
    auto& bucket=map->Buckets.First[Hash_Key(static_cast<std::uint32_t>(key))&map->Mask];
    Node* node=bucket.Last;
    if(node!=map->Head) {
        while(static_cast<std::int32_t>(node->Keys.Low)>key) { if(node==bucket.First) goto remaining; node=node->Prev; }
        if(static_cast<std::int32_t>(node->Keys.Low)>=key && node && node!=map->Head) {
            Remove_Bucket_Node(map,node);
            Node* next=node->Next; --map->Count; node->Prev->Next=next; next->Prev=node->Prev;
            Destroy_Vector_Object_30_KY_Entry(reinterpret_cast<std::uintptr_t>(&map->Head),node);
        }
    }
remaining:
    for(auto* current=reinterpret_cast<PathNode*>(map->Head->Next);current!=reinterpret_cast<PathNode*>(map->Head);current=current->Next) Erase_Pointer(&current->Objects,object);
    return true;
}
REIMPL_REPLACE(0x140421ac0,leaf::Erase_Path_Object_KY);

void* Erase_Path_Map_Range_KY(void* self,void* first,void* last) {
    auto* map=static_cast<Map*>(self); auto* begin=static_cast<Node*>(first); auto* end=static_cast<Node*>(last);
    if(begin==end) return last;
    auto* buckets=map->Buckets.First; Node* head=map->Head; Node* before=begin->Prev; Node* next=begin->Next;
    auto* bucket=&buckets[Hash_Key(begin->Keys.Low)&map->Mask]; Node* bucket_first=bucket->First; Node* bucket_last=bucket->Last;
    Destroy_Vector_Object_30_KY_Entry(reinterpret_cast<std::uintptr_t>(&map->Head),begin); --map->Count;
    Node* erased=begin;
    while(erased!=bucket_last) {
        if(next==end) { if(bucket_first==begin) bucket->First=next; goto unlink; }
        erased=next; next=next->Next;
        Destroy_Vector_Object_30_KY_Entry(reinterpret_cast<std::uintptr_t>(&map->Head),erased); --map->Count;
    }
    if(bucket_first==begin) { bucket->First=head; bucket->Last=head; }
    else bucket->Last=before;
    while(next!=end) {
        Node* current=next; next=next->Next;
        bucket=&buckets[Hash_Key(current->Keys.Low)&map->Mask]; bucket_last=bucket->Last;
        Destroy_Vector_Object_30_KY_Entry(reinterpret_cast<std::uintptr_t>(&map->Head),current); --map->Count;
        erased=current;
        while(erased!=bucket_last) {
            if(next==end) { bucket->First=next; goto unlink; }
            erased=next; next=next->Next;
            Destroy_Vector_Object_30_KY_Entry(reinterpret_cast<std::uintptr_t>(&map->Head),erased); --map->Count;
        }
        bucket->First=head; bucket->Last=head;
    }
unlink:
    before->Next=next; next->Prev=before; return last;
}
REIMPL_REPLACE(0x140425690,leaf::Erase_Path_Map_Range_KY);

void Clear_Formation_Path_Map_KY(void* self) {
    auto* map=static_cast<Map*>(self); if(!map->Count) return;
    if((map->BucketCount>>3)>map->Count) { Erase_Path_Map_Range_KY(map,map->Head->Next,map->Head); return; }
    Free_Chain_Nodes_JK(&map->Head,map->Head);
    map->Head->Next=map->Head; map->Head->Prev=map->Head; map->Count=0;
    for(auto* b=map->Buckets.First;b!=map->Buckets.Last;++b) b->First=b->Last=map->Head;
}

bool Moving_Circle_Time_KY(const double* position,const double* velocity,const double* center,const double* center_velocity,double radius,double end_radius,float* time) {
    const double vx=velocity[0]-center_velocity[0], px=position[0]-center[0];
    const double dr=end_radius-radius, py=position[1]-center[1], vy=velocity[1]-center_velocity[1];
    const double a=(vy*vy+vx*vx)-dr*dr;
    const double c=(py*py+px*px)-radius*radius;
    const double b=(vy*py+px*vx)*2.0-(radius*2.0)*dr;
    // Negated ordered predicates below preserve COMISD's unordered branches.
    if(a==0.0) {
        if(b==0.0) { if(!(0.0>=c)) return false; *time=0; return true; }
        const double root=-c/b;
        if(0.0>b && 1.0>=root) { *time=static_cast<float>(0.0>root?0.0:root); return true; }
        if(!(b>0.0) || !(root>=0.0)) return false;
        *time=0; return true;
    }
    const double discriminant=b*b-(a*4.0)*c;
    if(0.0>discriminant || discriminant==0.0) {
        if(!(0.0>a)) return false;
        *time=0; return true;
    }
    const double inverse=1.0/(a*2.0);
    const double square_root=static_cast<double>(foundation::Square_Root(static_cast<float>(discriminant)));
    const double high=(square_root-b)*inverse, low=(-b-square_root)*inverse;
    if(a>0.0) {
        if(0.0>high || low>1.0) return false;
        if(low>=0.0) { *time=static_cast<float>(low); return true; }
        if(!(1.0>=high)) return true; // Success without writing the out-parameter.
        *time=static_cast<float>(high); return true;
    }
    if(!(0.0>=high) || !(low>=1.0)) {
        if(high>=0.0) *time=0;
        else *time=static_cast<float>(0.0>low?0.0:low);
        return true;
    }
    return false;
}
REIMPL_REPLACE(0x1404422f0,leaf::Moving_Circle_Time_KY);
} // namespace leaf
