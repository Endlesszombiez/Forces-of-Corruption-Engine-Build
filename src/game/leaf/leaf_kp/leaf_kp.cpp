#include "game/foundation/reference_identity_maps.hpp"
#include "game/signals/registry.hpp"
#include "game/foundation/random_state.hpp"
#include "game/render/light_context.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/terrain_queries.hpp"
// Ready-retry group kp. Original names are unknown unless RTTI is cited.
#include "core/hook.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Vec3 { float X, Y, Z; };
static_assert(offsetof(Vec3, X) == 0);
static_assert(offsetof(Vec3, Y) == 4);
static_assert(offsetof(Vec3, Z) == 8);
static_assert(sizeof(Vec3) == 12);
struct Matrix { float M[4][4]; };
struct SplineChannel { float Values[4]; };
static_assert(sizeof(SplineChannel)==0x10);
static_assert(sizeof(Matrix) == 0x40);
// Cylinder sampling object: radius +28, rim-only byte +2c, height +30.
struct Cylinder { std::uint8_t Unknown[0x28]; float Radius; std::uint8_t Rim; std::uint8_t Pad[3]; float Height; };
static_assert(offsetof(Cylinder, Radius) == 0x28);
static_assert(offsetof(Cylinder, Rim) == 0x2c);
static_assert(offsetof(Cylinder, Height) == 0x30);
// Terrain patch: grid pointer and signed sample offsets.
struct Patch { void* Grid; std::uint8_t Unknown[0x28]; std::int32_t X,Y; };
static_assert(offsetof(Patch, Grid)==0);
static_assert(offsetof(Patch, X)==0x30);
static_assert(offsetof(Patch, Y)==0x34);
struct Triangle { Vec3* Vertices[3]; Vec3 Edge1,Edge2; };
static_assert(offsetof(Triangle, Vertices)==0);
static_assert(offsetof(Triangle, Edge1)==0x18);
static_assert(offsetof(Triangle, Edge2)==0x24);
Vec3 Difference(const Vec3& a,const Vec3& b) { return {a.X-b.X,a.Y-b.Y,a.Z-b.Z}; }
// alLightContext (RTTI 14084e608): colors, direction triples and 27 SH coefficients.
struct Light {
    void* Vtable; std::uint32_t State; std::uint8_t Unknown[4];
    float Ambient[3]; float MainWeight,FillWeight,BackWeight;
    float MainColor[3],FillColor[3],BackColor[3],WhiteColor[3];
    float ZeroColor1[3],ZeroColor2[3];
    float MainDirection[3],FillDirection[3],BackDirection[3],SH[27];
};
#define KP_OFFSET(type,field,offset) static_assert(offsetof(type,field)==offset)
KP_OFFSET(Light,Vtable,0); KP_OFFSET(Light,State,8); KP_OFFSET(Light,Ambient,0x10);
KP_OFFSET(Light,MainWeight,0x1c); KP_OFFSET(Light,FillWeight,0x20); KP_OFFSET(Light,BackWeight,0x24);
KP_OFFSET(Light,MainColor,0x28); KP_OFFSET(Light,FillColor,0x34); KP_OFFSET(Light,BackColor,0x40);
KP_OFFSET(Light,WhiteColor,0x4c); KP_OFFSET(Light,ZeroColor1,0x58); KP_OFFSET(Light,ZeroColor2,0x64);
KP_OFFSET(Light,MainDirection,0x70); KP_OFFSET(Light,FillDirection,0x7c); KP_OFFSET(Light,BackDirection,0x88); KP_OFFSET(Light,SH,0x94);
struct WideBuffer { wchar_t* Data; std::int32_t Capacity,Length; std::uint8_t Unknown[8]; std::uint8_t Dirty; };
KP_OFFSET(WideBuffer,Data,0); KP_OFFSET(WideBuffer,Capacity,8); KP_OFFSET(WideBuffer,Length,0xc); KP_OFFSET(WideBuffer,Dirty,0x18);
// A string record, copied at 1401fda50 and destroyed at 1401fdb70.
struct TextRecord { std::uint32_t Key; std::uint8_t Pad[4]; game_stl::String Name,Value; std::uint32_t Flags,Mode; game_stl::WString Texts[11]; };
KP_OFFSET(TextRecord,Key,0); KP_OFFSET(TextRecord,Name,8); KP_OFFSET(TextRecord,Value,0x28);
KP_OFFSET(TextRecord,Flags,0x48); KP_OFFSET(TextRecord,Mode,0x4c); KP_OFFSET(TextRecord,Texts,0x50);
static_assert(sizeof(TextRecord)==0x1b0);
// Hash containers have list sentinel +10, size +18, bucket begin +20, mask +38.
template<class Key,class Value> struct HashNode { HashNode* Next; HashNode* Prev; Key KeyValue; Value ValueData; };
template<class Node> struct Bucket { Node* First; Node* Last; };
template<class Node> struct Hash {
    std::uint8_t Unknown[0x10]; Node* Head; std::uint64_t Size;
    Bucket<Node>* Buckets; std::uint8_t Unknown_28[0x10]; std::uint64_t Mask;
};
using StringNode=HashNode<std::int32_t,game_stl::String>;
using PointerNode=HashNode<std::uint64_t,void*>;
KP_OFFSET(StringNode,Next,0); KP_OFFSET(StringNode,Prev,8); KP_OFFSET(StringNode,KeyValue,0x10); KP_OFFSET(StringNode,ValueData,0x18);
KP_OFFSET(PointerNode,Next,0); KP_OFFSET(PointerNode,Prev,8); KP_OFFSET(PointerNode,KeyValue,0x10); KP_OFFSET(PointerNode,ValueData,0x18);
KP_OFFSET(Hash<PointerNode>,Head,0x10); KP_OFFSET(Hash<PointerNode>,Size,0x18); KP_OFFSET(Hash<PointerNode>,Buckets,0x20); KP_OFFSET(Hash<PointerNode>,Mask,0x38);
KP_OFFSET(Hash<StringNode>,Head,0x10); KP_OFFSET(Hash<StringNode>,Buckets,0x20); KP_OFFSET(Hash<StringNode>,Mask,0x38);
std::uint64_t Hash_Index(std::uint32_t key,std::uint64_t mask) {
    const std::uint32_t seed=(key^0xdeadbeef)&0x7fffffff;
    const std::uint32_t mixed=(seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14;
    const std::uint32_t positive=static_cast<std::int32_t>(mixed)<0 ? mixed+0x7fffffff : mixed;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(positive)))&mask;
}
template<class Node,class Key> Node* Find(Hash<Node>* table, Key key) {
    auto& bucket=table->Buckets[Hash_Index(static_cast<std::uint32_t>(key),table->Mask)];
    auto* node=bucket.Last;
    if(node==table->Head) return table->Head;
    if(key<node->KeyValue) {
        do { if(node==bucket.First) return table->Head; node=node->Prev; } while(key<node->KeyValue);
    }
    if(node->KeyValue<key) return table->Head;
    return node ? node : table->Head;
}
// Wstring-rich 1d0-byte object, including an 8-byte gap before the last pair.
struct WideRecord { game_stl::WString Texts[12]; std::uint8_t Gap[8]; game_stl::WString Penultimate,Last; std::uint8_t Tail[8]; };
KP_OFFSET(WideRecord,Texts,0); KP_OFFSET(WideRecord,Penultimate,0x188); KP_OFFSET(WideRecord,Last,0x1a8); static_assert(sizeof(WideRecord)==0x1d0);
struct ArrayCookie { std::uint64_t Count; }; KP_OFFSET(ArrayCookie,Count,0);
// SplineClass, vtable 140854ef8; base RefCountClass vtable 1407ff8b8.
struct Spline {
    void* Vtable; std::uint8_t Unknown_08[8]; game_stl::Vector<Vec3> Points;
    game_stl::Vector<SplineChannel> Channels[3]; game_stl::Vector<float> Times;
    std::uint8_t Unknown_88[8]; game_stl::Vector<std::uint8_t> Records28;
    std::uint8_t Unknown_A8[8]; game_stl::Vector<float> Distances;
};
KP_OFFSET(Spline,Vtable,0); KP_OFFSET(Spline,Points,0x10); KP_OFFSET(Spline,Channels,0x28);
KP_OFFSET(Spline,Times,0x70); KP_OFFSET(Spline,Records28,0x90); KP_OFFSET(Spline,Distances,0xb0);
// Removal registry's 16-byte entries hold the comparison id at +8.
struct RegistryEntry { std::uint64_t Object; std::int32_t Id; std::uint32_t Flags; };
struct Registry { RegistryEntry* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
struct RegisteredObject { std::uint8_t Unknown[0x20]; std::int32_t Id; };
KP_OFFSET(RegistryEntry,Object,0); KP_OFFSET(RegistryEntry,Id,8); KP_OFFSET(RegistryEntry,Flags,0xc); static_assert(sizeof(RegistryEntry)==16);
KP_OFFSET(Registry,Data,0); KP_OFFSET(Registry,Count,8); KP_OFFSET(Registry,CapacityFlags,0xc); KP_OFFSET(RegisteredObject,Id,0x20);
// Six-child records selected by the mode-dependent container helper.
struct SixChildren { std::uint8_t Unknown[0x18]; void* Children[6]; };
struct ChildContainer { std::uint8_t Unknown[0x14]; std::uint32_t Count; };
struct ChildOwner { std::uint8_t Unknown[0x138]; ChildContainer* Container; };
KP_OFFSET(SixChildren,Children,0x18); static_assert(sizeof(SixChildren)==0x48);
KP_OFFSET(ChildContainer,Count,0x14); KP_OFFSET(ChildOwner,Container,0x138);
void Destroy_Child(void* child) {
    if(!child) return;
    // The sized-delete export ultimately reaches the pointer-only runtime
    // free thunk (1407864b8); its other register arguments are not consumed.
    statics::Forward_To_Field<0x8,0x140769c94>(child,0,0,0);
    game_stl::Game_Delete(child,0x20);
}
} // namespace

namespace leaf {
void* Random_Cylinder_Point_KP(void* self,float* out) {
    auto* cylinder=static_cast<Cylinder*>(self);
    auto& state=*foundation::Free_Random_State_Field<std::uint32_t>();
    std::uint32_t random=state;
    float radius=cylinder->Radius;
    if(!cylinder->Rim) { random=random*0x41c64e6d+0xbdf; state=random; radius=(static_cast<float>((random>>10)&0x7fff)*3.0518509447574615e-05f)*cylinder->Radius; }
    static constexpr std::uint32_t identity_words[12] = {
        0x3f800000u, 0u, 0u, 0u, 0u, 0x3f800000u, 0u, 0u,
        0u, 0u, 0x3f800000u, 0u
    };
    float basis[12]; std::memcpy(basis,identity_words,sizeof basis);
    random=random*0x41c64e6d+0xbdf; state=random;
    Rotate_Matrix_Z_BP(basis,static_cast<float>((random>>10)&0x7fff)*0.00019175345369149f);
    random=random*0x41c64e6d+0xbdf;
    const float height=cylinder->Height;
    state=random;
    out[0]=radius*basis[1]+basis[3]; out[1]=radius*basis[5]+basis[7];
    out[2]=(static_cast<float>((random>>10)&0x7fff)*3.0518509447574615e-05f)*height;
    return out;
}
REIMPL_REPLACE(0x1401a60a0,leaf::Random_Cylinder_Point_KP);
bool Ray_Patch_Hit_KP(void* self,std::int32_t x,std::int32_t y,void* ray,void* hit) { return engine::graphics::Trace_Terrain_Patch(self,x,y,ray,hit); }
void* Construct_Light_Context_KP(void* self) {return engine::graphics::Construct_Light_Context(self);}
bool Insert_Wide_Character_KP(void* self,std::int32_t index,std::uint16_t character) {
    auto* b=static_cast<WideBuffer*>(self);
    if(index>b->Length) return false;
    const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(b->Length)+1);
    if(next>=0xffff) return false;
    if(next>=b->Capacity && !Grow_Wide_Buffer_KJ(self,-1)) return false;
    const auto count=static_cast<std::int32_t>(static_cast<std::uint32_t>(b->Length)-static_cast<std::uint32_t>(index)+1);
    std::memmove(b->Data+index+1,b->Data+index,static_cast<std::size_t>(static_cast<std::int64_t>(count)*2));
    b->Data[index]=static_cast<wchar_t>(character); ++b->Length; b->Dirty=1; return true;
}
REIMPL_REPLACE(0x1401d2720,leaf::Insert_Wide_Character_KP);
void* Lookup_String_Or_Bad_Value_KP(void* self,void* out,std::int32_t key) {
    auto* t=static_cast<Hash<StringNode>*>(self); auto* n=Find(t,key);
    if(n!=t->Head) { Copy_String_Construct(out,&n->ValueData); return out; }
    auto* s=static_cast<game_stl::String*>(out); s->Pointer=nullptr; s->Capacity=15; s->Size=11;
    std::memmove(s->Buffer,"-BAD VALUE-",11); s->Buffer[11]=0; return out;
}
REIMPL_REPLACE(0x1401dc0e0,leaf::Lookup_String_Or_Bad_Value_KP);
void* Reverse_Enum_String_KP(void* self,void* out,std::int32_t key){Lookup_String_Or_Bad_Value_KP(self,out,key);return out;}
REIMPL_REPLACE(0x1401dc0c0,leaf::Reverse_Enum_String_KP);
void* Copy_Text_Record_KP(void* dest,const void* source) {
    auto* d=static_cast<TextRecord*>(dest); const auto* s=static_cast<const TextRecord*>(source);
    d->Key=s->Key; Copy_String_Construct(&d->Name,&s->Name); Copy_String_Construct(&d->Value,&s->Value);
    d->Flags=s->Flags; d->Mode=s->Mode;
    for(int i=0;i<11;++i) {
        auto& target=d->Texts[i]; const auto& text=s->Texts[i];
        target.Pointer=nullptr; target.Size=0; target.Capacity=0;
        const auto size=text.Size; const auto* data=text.c_str(); std::uint64_t capacity;
        if(size<8) { std::memcpy(target.Buffer,data,16); capacity=7; }
        else { capacity=size|7; if(capacity>0x7ffffffffffffffe) capacity=0x7ffffffffffffffe;
            target.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&target,capacity+1)); std::memmove(target.Pointer,data,size*2+2); }
        target.Size=size; target.Capacity=capacity;
    }
    return dest;
}
REIMPL_REPLACE(0x1401fda50,leaf::Copy_Text_Record_KP);
void Destroy_Text_Record_KP(void* self) {
    auto* r=static_cast<TextRecord*>(self);
    for(int i=10;i>=0;--i) game_stl::Tidy(&r->Texts[i]);
    game_stl::Tidy(&r->Value); game_stl::Tidy(&r->Name);
}
REIMPL_REPLACE(0x1401fdb70,leaf::Destroy_Text_Record_KP);
bool Is_Registered_Key_KP(std::uint64_t key) {
    return foundation::contains_saved_identity(key);
}
REIMPL_REPLACE(0x1401feb70,leaf::Is_Registered_Key_KP);


void Erase_Hash_Key_KP(void* self,std::uint64_t key) {
    engine::signals::Unregister_Generator(self,key);
}
REIMPL_REPLACE(0x140221440,leaf::Erase_Hash_Key_KP);
void* Destroy_Wide_Record_Array_KP(void* self,std::uint32_t flags) {
    if(!(flags&2)) { Destroy_Thirteen_WString_Members_JA_Entry(self); if(flags&1) game_stl::Game_Delete(self,0x1d0); return self; }
    auto* cookie=reinterpret_cast<ArrayCookie*>(self)-1;
    auto* end=static_cast<WideRecord*>(self)+cookie->Count;
    for(auto count=cookie->Count;count;--count) {
        --end; Tidy_WString_Member_Entry(&end->Last); Tidy_WString_Member_Entry(&end->Penultimate);
        for(int i=11;i>=0;--i) Tidy_WString_Member_Entry(&end->Texts[i]);
    }
    if(flags&1) reimpl::call<void>(0x140769ca4,cookie,cookie->Count*0x1d0+8);
    return cookie;
}
REIMPL_REPLACE(0x140226690,leaf::Destroy_Wide_Record_Array_KP);

void* Destroy_Spline_KP(void* self) {return engine::graphics::Destroy_Cubic_Spline(self);}
REIMPL_REPLACE(0x14022fac0,leaf::Destroy_Spline_KP);
} // namespace leaf

namespace leaf {
void Destroy_Child_Container_KP(void* self) {
    auto* owner=static_cast<ChildOwner*>(self); auto* container=owner->Container;
    if(!container) return;
    for(std::uint32_t i=0;i<container->Count;++i) {
        auto* record=static_cast<SixChildren*>(Get_Element_Address_By_Mode_Entry(container,i));
        if(record) {
            // Reload each child after the preceding destructor, as the original does.
            for(int k=0;k<6;++k) Destroy_Child(record->Children[k]);
            game_stl::Game_Delete(record,0x48);
        }
        container=owner->Container;
    }
    if(container) Destroy_Child(container);
}
REIMPL_REPLACE(0x1401a8770,leaf::Destroy_Child_Container_KP);

// Native sample-handle pool ownership lives in game/audio/sample_handles.cpp.
} // namespace leaf
