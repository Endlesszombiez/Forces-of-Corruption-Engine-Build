#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/allocation.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/input/ime_state.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/terrain_shadow.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Group leaf_td. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/render/model_hierarchy.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <limits>

namespace {
using game_stl::Vector;
struct Record16 { std::uint64_t Words[2]; };
struct Record24 { std::uint64_t Pointer; std::uint32_t A, B, C, Padding; };
struct Record96 { std::uint8_t Bytes[96]; };
static_assert(sizeof(Record16)==16 && sizeof(Record24)==24 && sizeof(Record96)==96);
static_assert(offsetof(Record16,Words)==0 && offsetof(Record24,Pointer)==0);
static_assert(offsetof(Record24,A)==8 && offsetof(Record24,B)==0xc && offsetof(Record24,C)==0x10);
std::uint64_t Growth_TD(std::uint64_t capacity, std::uint64_t count, std::uint64_t maximum) {
    if (capacity > maximum - capacity/2) return maximum;
    const auto grown=capacity+capacity/2;
    return grown<count ? count : grown;
}
// 16-byte indexed reference record, copied as a dword and an owning pointer.
struct IndexedReference { std::uint32_t Index, Padding; void* Reference; };
static_assert(offsetof(IndexedReference, Index)==0 && offsetof(IndexedReference, Reference)==8);
static_assert(sizeof(IndexedReference)==16);
// Signature from call site 0x14012eaa6: rcx reference, rdx destination;
// the subsequent loop call 0x14012eafa defines only rcx. Slots 0/1 retain/release.
// RefCountClass implementations 0x1401f92b0/0x1401f92c0 ignore the extra rdx.
void Reference_Call_TD(void* object, std::size_t slot) {
    using Fn=std::uint32_t (*)(void*);
    (*static_cast<Fn**>(object))[slot](object);
}
// MSVC tree node layouts observed at 0x14010f3c0 and 0x14025d660.
struct TreeNode { TreeNode *Left, *Parent, *Right; std::uint8_t Color, Nil; std::uint8_t Pad[2]; std::uint32_t Key1c; };
struct Node50 { TreeNode Links; std::uint64_t Value[6]; };
struct Node38 { TreeNode Links; std::uint32_t Key, Pad24; std::uint64_t Value[2]; };
struct Tree { TreeNode* Head; std::uint64_t Size; };
struct TreeLocation { TreeNode* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(offsetof(TreeNode, Left)==0 && offsetof(TreeNode, Parent)==8 && offsetof(TreeNode, Right)==16);
static_assert(offsetof(TreeNode, Color)==24 && offsetof(TreeNode, Nil)==25);
static_assert(offsetof(TreeNode, Key1c)==0x1c && offsetof(Node50, Value)==0x20 && sizeof(Node50)==0x50);
static_assert(offsetof(Node38, Key)==0x20 && offsetof(Node38, Value)==0x28 && sizeof(Node38)==0x38);
static_assert(offsetof(Tree, Head)==0 && offsetof(Tree, Size)==8);
static_assert(offsetof(TreeLocation, Parent)==0 && offsetof(TreeLocation, Left)==8 && sizeof(TreeLocation)==16);
}

namespace leaf {
void* Vector96_At_TD(void* self, std::uint64_t index) {
    auto* v=static_cast<Vector<Record96>*>(self);
    if(index<static_cast<std::uint64_t>(v->Last-v->First)) return v->First+index;
    Throw_Invalid_Vector_Subscript_RY();
    __assume(0);
}
REIMPL_REPLACE(0x140025960, leaf::Vector96_At_TD);

void Grow_Zero_Vector16_TD(void* self, std::uint64_t count) {
    auto* v=static_cast<Vector<Record16>*>(self);
    constexpr auto max=0xfffffffffffffffULL;
    if(count>max) Throw_Container_Length_RX();
    const auto old=v->size(), capacity=Growth_TD(v->capacity(),count,max);
    auto* data=static_cast<Record16*>(Allocate_Count_Records_16_IY(self,capacity));
    // Catch funclet 0x1407e2780: allocator accessor is a no-op, then free storage.
    try {
        for(auto* end=data+old; end!=data+count; ++end) { end->Words[0]=0; end->Words[1]=0; }
        std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*16);
    } catch(...) {
        reimpl::original<void (*)(void*,void*,std::uint64_t)>(0x140058900)(Identity_SE(self),data,capacity);
        throw;
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*16);
    v->First=data; v->Last=data+count; v->End=data+capacity;
}
REIMPL_REPLACE(0x140057ec0, leaf::Grow_Zero_Vector16_TD);

void Grow_Zero_Record24_Vector_TD(void* self, std::uint64_t count) {
    auto* v=static_cast<Vector<Record24>*>(self);
    constexpr auto max=0xaaaaaaaaaaaaaaaULL;
    if(count>max) Throw_Container_Length_RX();
    const auto old=v->size(), cap=v->capacity();
    if(cap>max-cap/2) Throw_Bad_Array_New_Length_Entry();
    const auto capacity=cap+cap/2<count ? count : cap+cap/2;
    if(capacity>max) Throw_Bad_Array_New_Length_Entry();
    auto* data=static_cast<Record24*>(game_stl::Allocate_Bytes(capacity*24));
    // Catch funclet 0x1407e3ed0: no-op range destructor, free new allocation, rethrow.
    try {
        for(auto* p=data+old; p!=data+count; ++p) { p->Pointer=0; p->A=0; p->B=0; p->C=0; }
        auto* to=data;
        for(auto* from=v->First; from!=v->Last; ++from,++to) {
            to->Pointer=from->Pointer; to->A=from->A; to->B=from->B; to->C=from->C;
        }
    } catch(...) {
        reimpl::original<void (*)(void*,void*,void*)>(0x14001fa90)(self,data+old,data+count);
        reimpl::original<void (*)(void*,void*,std::uint64_t)>(0x14014edd0)(Identity_SE(self),data,capacity);
        throw;
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*24);
    v->First=data; v->Last=data+count; v->End=data+capacity;
}
REIMPL_REPLACE(0x1403eed70, leaf::Grow_Zero_Record24_Vector_TD);

void* Grow_Fill_Dword_Vector_TD(void* self,std::uint64_t count,const void* value) {
    auto* v=static_cast<Vector<std::uint32_t>*>(self);
    constexpr auto max=0x3fffffffffffffffULL;
    if(count>max) Throw_Container_Length_RX();
    const auto old=v->size(),capacity=Growth_TD(v->capacity(),count,max);
    auto* data=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(self,capacity));
    leaf::Fill_Dwords_IK(self,data+old,count-old,value);
    std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*4);
    return Reset_Vector_Dwords_IY(self,data,count,capacity);
}
REIMPL_REPLACE(0x1403eea40, leaf::Grow_Fill_Dword_Vector_TD);

void* Insert_Word_Reallocate_TD(void* self,void* position,const std::uint16_t* value) {
    auto* v=static_cast<Vector<std::uint16_t>*>(self);
    const auto old=v->size();
    if(old==0x7fffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Growth_TD(v->capacity(),old+1,0x7fffffffffffffffULL);
    const auto index=static_cast<std::uint16_t*>(position)-v->First;
    auto* data=static_cast<std::uint16_t*>(Allocate_Count_Wchars_IY(self,capacity));
    auto* inserted=data+index; *inserted=*value;
    if(position==v->Last) std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*2);
    else {
        std::memmove(data,v->First,static_cast<std::size_t>(static_cast<std::uint16_t*>(position)-v->First)*2);
        std::memmove(inserted+1,position,static_cast<std::size_t>(v->Last-static_cast<std::uint16_t*>(position))*2);
    }
    Assign_Word_Vector_Storage_IZ_Entry(self,data,old+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x140152690, leaf::Insert_Word_Reallocate_TD);

void* Insert_String_Move_Reallocate_TD(void* self,void* position,void* source) {
    auto* v=static_cast<Vector<game_stl::String>*>(self);
    const auto old=v->size();
    if(old==0x7ffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Growth_TD(v->capacity(),old+1,0x7ffffffffffffffULL);
    const auto index=static_cast<game_stl::String*>(position)-v->First;
    auto* data=static_cast<game_stl::String*>(Allocate_Count_Records_32_IY(self,capacity));
    auto* inserted=data+index;
    auto* guard=inserted+1;
    // Catch funclet 0x1407e2620 covers construction and both move ranges.
    try {
        inserted->Pointer=nullptr; inserted->Size=0; inserted->Capacity=0;
        std::memcpy(inserted,source,16);
        std::memcpy(&inserted->Size,&static_cast<game_stl::String*>(source)->Size,16);
        game_stl::Construct_Empty(static_cast<game_stl::String*>(source));
        guard=inserted;
        if(position==v->Last) Move_Strings_20_IY(v->First,v->Last,data,self);
        else {
            Move_Strings_20_IY(v->First,position,data,self);
            guard=data;
            Move_Strings_20_IY(position,v->Last,inserted+1,self);
        }
    } catch(...) {
        for(auto* text=guard;text!=inserted+1;++text)game_stl::Tidy(text);
        game_stl::Deallocate_Bytes(data,capacity*32);
        throw;
    }
    if(v->First) {
        for(auto* text=v->First;text!=v->Last;++text)game_stl::Tidy(text);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*32);
    }
    v->First=data; v->Last=data+old+1; v->End=data+capacity;
    return inserted;
}
REIMPL_REPLACE(0x140025550, leaf::Insert_String_Move_Reallocate_TD);

void* Insert_String_Copy_Reallocate_TD(void* self,void* position,const void* source) {
    auto* v=static_cast<Vector<game_stl::String>*>(self);
    const auto old=v->size();
    if(old==0x7ffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Growth_TD(v->capacity(),old+1,0x7ffffffffffffffULL);
    const auto index=static_cast<game_stl::String*>(position)-v->First;
    auto* data=static_cast<game_stl::String*>(Allocate_Count_Records_32_IY(self,capacity));
    auto* inserted=data+index;
    auto* guard=inserted+1;
    // Shared catch funclet 0x1407e2620; construction itself is inside its try state.
    try {
        Copy_String_Construct(inserted,source);
        guard=inserted;
        if(position==v->Last) Move_Strings_20_IY(v->First,v->Last,data,self);
        else {
            Move_Strings_20_IY(v->First,position,data,self);
            guard=data;
            Move_Strings_20_IY(position,v->Last,inserted+1,self);
        }
    } catch(...) {
        for(auto* p=guard;p!=inserted+1;++p)game_stl::Tidy(p);
        game_stl::Deallocate_Bytes(data,capacity*32);
        throw;
    }
    if(v->First) {
        for(auto* p=v->First;p!=v->Last;++p)game_stl::Tidy(p);
        game_stl::Deallocate_Bytes(v->First,v->capacity()*32);
    }
    v->First=data; v->Last=data+old+1; v->End=data+capacity;
    return inserted;
}
REIMPL_REPLACE(0x14010c910, leaf::Insert_String_Copy_Reallocate_TD);

void* Insert_Triple_Move_Reallocate_TD(void* self,void* position,void* source) {
    auto* v=static_cast<Vector<Record24>*>(self);
    const auto old=v->size();
    if(old==0xaaaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto capacity=Growth_TD(v->capacity(),old+1,0xaaaaaaaaaaaaaaaULL);
    const auto index=static_cast<Record24*>(position)-v->First;
    auto* data=static_cast<Record24*>(statics::Allocate<24>(self,capacity));
    auto* inserted=data+index;
    auto* guard=inserted+1;
    // Catch funclet 0x1407e4110 destroys its guard range then frees storage.
    try {
        auto* from=static_cast<Vector<void*>*>(source);
        auto* to=reinterpret_cast<Vector<void*>*>(inserted);
        auto* end=from->End; from->End=nullptr;
        auto* last=from->Last; from->Last=nullptr;
        auto* first=from->First; from->First=nullptr;
        to->First=first; to->Last=last; to->End=end;
        guard=inserted;
        using Move=void* (*)(void*,void*,void*,void*);
        if(position==v->Last) reimpl::original<Move>(0x140438750)(v->First,v->Last,data,self);
        else {
            reimpl::original<Move>(0x140438750)(v->First,position,data,self);
            guard=data;
            reimpl::original<Move>(0x140438750)(position,v->Last,inserted+1,self);
        }
    } catch(...) {
        reimpl::original<void (*)(void*,void*,void*)>(0x1403c17b0)(self,guard,inserted+1);
        reimpl::original<void (*)(void*,void*,std::uint64_t)>(0x14014edd0)(self,data,capacity);
        throw;
    }
    reimpl::original<void (*)(void*,void*,std::uint64_t,std::uint64_t)>(0x14043e920)(self,data,old+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x1404385d0, leaf::Insert_Triple_Move_Reallocate_TD);

void* Insert_Indexed_Reference_Reallocate_TD(void* self,void* position,const void* source) {
    auto* v=static_cast<Vector<IndexedReference>*>(self);
    const auto old=v->size();
    if(old==0xfffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Growth_TD(v->capacity(),old+1,0xfffffffffffffffULL);
    const auto index=static_cast<IndexedReference*>(position)-v->First;
    auto* data=static_cast<IndexedReference*>(Allocate_Count_Records_16_IY(self,capacity));
    auto* inserted=data+index;
    auto* guard=inserted+1;
    // Catch funclet 0x1407e2bd0 releases the guard range, frees storage and rethrows.
    try {
        auto* from=static_cast<const IndexedReference*>(source);
        inserted->Index=from->Index; inserted->Reference=from->Reference;
        if(inserted->Reference) {
            // Signature from call site 0x14012eaa6: rcx reference and rdx inserted record.
            using Fn=std::uint32_t (*)(void*,void*);
            (*static_cast<Fn**>(inserted->Reference))[0](inserted->Reference,inserted);
        }
        guard=inserted;
        if(position==v->Last) {
            auto* to=data;
            for(auto* p=v->First; p!=v->Last; ++p,++to) {
                to->Index=p->Index; to->Reference=p->Reference;
                if(to->Reference) Reference_Call_TD(to->Reference,0); // signature from call site 0x14012eafa: rcx only; slot 0 retain.
            }
        } else {
            Copy_Indexed_References_OD(self,v->First,position,data);
            guard=data;
            Copy_Indexed_References_OD(self,position,v->Last,inserted+1);
        }
    } catch(...) {
        for(auto* p=guard;p!=inserted+1;++p)
            if(p->Reference) Reference_Call_TD(p->Reference,1);
        game_stl::Deallocate_Bytes(data,capacity*sizeof(IndexedReference));
        throw;
    }
    Reset_Renderable_Children_MT(self,data,old+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x14012e9e0, leaf::Insert_Indexed_Reference_Reallocate_TD);

void* Find_Or_Insert_U32_Pair_TD(void* self,const std::uint32_t* key) {
    auto* tree=static_cast<Tree*>(self);
    auto* head=tree->Head;
    TreeLocation location{head->Parent,0,0};
    auto* bound=head;
    for(auto* node=head->Parent; !node->Nil;) {
        location.Parent=node;
        location.Left=*key<=reinterpret_cast<Node38*>(node)->Key;
        if(location.Left) { bound=node; node=node->Left; } else node=node->Right;
    }
    if(bound->Nil || *key<reinterpret_cast<Node38*>(bound)->Key) {
        if(tree->Size==0x492492492492492ULL) leaf::Throw_Vector_Too_Long_RZ();
        auto* node=static_cast<Node38*>(game_stl::Game_New(0x38));
        node->Key=*key; node->Value[0]=0; node->Value[1]=0;
        node->Links.Left=head; node->Links.Parent=head; node->Links.Right=head;
        node->Links.Color=0; node->Links.Nil=0;
        bound=static_cast<TreeNode*>(Insert_Tree_Node_QI(self,&location,node));
    }
    return reinterpret_cast<Node38*>(bound)->Value;
}
REIMPL_REPLACE(0x14010f3c0, leaf::Find_Or_Insert_U32_Pair_TD);


} // namespace leaf

namespace {
// Partial objects, named from the fields read by these routines.
struct CameraSettings { std::uint8_t Pad[0x3c]; float Second, First; };
static_assert(offsetof(CameraSettings, Second)==0x3c && offsetof(CameraSettings, First)==0x40);
struct TerrainShadow {
    std::uint8_t Pad00[0x20]; void* Grid;
    std::uint8_t Pad28[0x38]; float U[4], V[4];
    std::uint8_t Pad80[0x10]; float MaximumHeight;
    std::uint8_t Pad94[0x34]; float RadiusX,RadiusY,HeightSpan,X,Y;
    std::uint8_t PadDC[0xc]; float* Vertices; std::uint16_t* Indices;
    std::uint8_t PadF8[4]; std::uint32_t Color;
    std::int32_t MinX,MaxX,MinY,MaxY,VertexCount,IndexCount;
};
static_assert(offsetof(TerrainShadow, Grid)==0x20 && offsetof(TerrainShadow, U)==0x60 && offsetof(TerrainShadow, V)==0x70);
static_assert(offsetof(TerrainShadow, MaximumHeight)==0x90 && offsetof(TerrainShadow, RadiusX)==0xc8 && offsetof(TerrainShadow, RadiusY)==0xcc);
static_assert(offsetof(TerrainShadow, HeightSpan)==0xd0 && offsetof(TerrainShadow, X)==0xd4 && offsetof(TerrainShadow, Y)==0xd8);
static_assert(offsetof(TerrainShadow, Vertices)==0xe8 && offsetof(TerrainShadow, Indices)==0xf0 && offsetof(TerrainShadow, Color)==0xfc);
static_assert(offsetof(TerrainShadow, MinX)==0x100 && offsetof(TerrainShadow, MaxX)==0x104 && offsetof(TerrainShadow, MinY)==0x108 && offsetof(TerrainShadow, MaxY)==0x10c);
static_assert(offsetof(TerrainShadow, VertexCount)==0x110 && offsetof(TerrainShadow, IndexCount)==0x114);
struct ShadowOwner { std::uint8_t Pad00[0x20]; void* ListVTable; void* Sentinel; void* First; std::uint8_t Pad38[0x30]; Vector<void*> Geometry; };
static_assert(offsetof(ShadowOwner,ListVTable)==0x20 && offsetof(ShadowOwner,Sentinel)==0x28 && offsetof(ShadowOwner,First)==0x30 && offsetof(ShadowOwner,Geometry)==0x68);
struct Float3 { float X,Y,Z; };
static_assert(sizeof(Float3)==12 && offsetof(Float3,X)==0 && offsetof(Float3,Y)==4 && offsetof(Float3,Z)==8);
struct PointResult { Float3 Point; std::uint32_t Padding; };
static_assert(sizeof(PointResult)==16 && offsetof(PointResult,Point)==0);
// ReferenceList members are embedded at +0x18 of the refcounted object.
struct ReferenceObject { void** VTable; std::uint8_t Pad[0x10]; std::uint8_t Membership; };
static_assert(offsetof(ReferenceObject,VTable)==0 && offsetof(ReferenceObject,Membership)==0x18);
struct TypeData { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x1d8]; float Color[4]; std::uint8_t Pad300[0x738]; game_stl::String Bone; std::uint8_t PadA58[0x1110]; float HeightOffset; };
static_assert(offsetof(TypeData,Name)==0xf8 && offsetof(TypeData,Color)==0x2f0 && offsetof(TypeData,Bone)==0xa38 && offsetof(TypeData,HeightOffset)==0x1b68);
struct ObjectData { std::uint8_t Pad00[0x58]; std::int32_t OwnerID; std::uint8_t Pad5c[0x1c]; Float3 Position; std::uint8_t Pad84[0x24]; void* Motion; std::uint8_t PadB0[0x1e8]; TypeData* Type; void* Model; std::uint8_t Pad2A8[0xef]; std::uint8_t TrackingID; };
static_assert(offsetof(ObjectData,OwnerID)==0x58 && offsetof(ObjectData,Position)==0x78 && offsetof(ObjectData,Motion)==0xa8 && offsetof(ObjectData,Type)==0x298 && offsetof(ObjectData,Model)==0x2a0 && offsetof(ObjectData,TrackingID)==0x397);
struct OwnerStyle { std::uint8_t Pad00[0xd8]; float Color[4]; std::uint8_t PadE8[0x20]; std::uint8_t Special; };
struct PlayerData { std::uint8_t Pad00[0x54]; std::int32_t ID; std::uint8_t Pad58[0x10]; OwnerStyle* Style; std::uint8_t Pad70[0x350]; std::uint8_t Disabled; };
static_assert(offsetof(OwnerStyle,Color)==0xd8 && offsetof(OwnerStyle,Special)==0x108);
static_assert(offsetof(PlayerData,ID)==0x54 && offsetof(PlayerData,Style)==0x68 && offsetof(PlayerData,Disabled)==0x3c0);
struct NormalOwner { std::uint8_t Pad00[0xf0]; void* Terrain; std::uint8_t PadF8[8]; float Offset; std::uint8_t Pad104[0xa4]; std::int32_t Mode; };
static_assert(offsetof(NormalOwner,Terrain)==0xf0 && offsetof(NormalOwner,Offset)==0x100 && offsetof(NormalOwner,Mode)==0x1a8);
struct CameraOwner { std::uint8_t Pad[0x28]; ObjectData* Object; };
struct MotionData { std::uint8_t Pad[0x14]; Float3 Step; };
struct ModeData { void** VTable; std::uint8_t Pad[0x330]; void* Terrain; };
static_assert(offsetof(CameraOwner,Object)==0x28 && offsetof(MotionData,Step)==0x14 && offsetof(ModeData,VTable)==0 && offsetof(ModeData,Terrain)==0x338);
struct Parser { std::uint8_t Pad[0x10]; game_stl::String Filename; std::uint8_t Pad30[8]; std::uint8_t *Cursor,*End; std::int32_t Line,Column; };
static_assert(offsetof(Parser,Filename)==0x10 && offsetof(Parser,Cursor)==0x38 && offsetof(Parser,End)==0x40 && offsetof(Parser,Line)==0x48 && offsetof(Parser,Column)==0x4c);
struct Sample { float Direction[3],Basis[11]; };
static_assert(sizeof(Sample)==0x38 && offsetof(Sample,Direction)==0 && offsetof(Sample,Basis)==0xc);
struct StateOwner { std::uint8_t Pad00[0x68]; void* Device; void* Active; std::uint8_t Pad78[0x10]; std::int32_t Restore; std::uint8_t Pad8C[0x14]; std::int32_t Index; std::uint8_t PadA4[0xc]; std::uint8_t Saved; };
static_assert(offsetof(StateOwner,Device)==0x68 && offsetof(StateOwner,Active)==0x70 && offsetof(StateOwner,Restore)==0x88 && offsetof(StateOwner,Index)==0xa0 && offsetof(StateOwner,Saved)==0xb0);
struct ColorOwner { std::uint8_t Pad00[0x2c0]; std::uint8_t Enabled; std::uint8_t Pad2C1[0x17]; std::uint8_t Primary[0xc0]; std::uint8_t Secondary[0x78]; void** Children; std::int32_t Count; };
static_assert(offsetof(ColorOwner,Enabled)==0x2c0 && offsetof(ColorOwner,Primary)==0x2d8 && offsetof(ColorOwner,Secondary)==0x398 && offsetof(ColorOwner,Children)==0x410 && offsetof(ColorOwner,Count)==0x418);
struct TrackingEntry { TypeData* Type; std::int32_t ID; std::uint32_t Padding; };
struct TrackingVector { std::uint64_t Capacity; TrackingEntry* Data; std::int32_t Count; };
struct Tracker { std::uint8_t Pad[0x20]; TrackingVector Entries; };
static_assert(sizeof(TrackingEntry)==16 && offsetof(TrackingEntry,Type)==0 && offsetof(TrackingEntry,ID)==8);
static_assert(offsetof(Tracker,Entries)==0x20 && offsetof(TrackingVector,Data)==8 && offsetof(TrackingVector,Count)==0x10);
template<class Fn> Fn Slot_TD(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
}
namespace leaf {



void Build_Terrain_Shadow_Geometry_TD(void* self) {static_cast<engine::graphics::Terrain_Shadow_Blob*>(self)->Build_Geometry();}
// Native implementation registered by terrain_shadow.cpp.

void Accumulate_Spherical_Basis_TD(float* output,void (*callback)(const float*,float*)) {
    std::memset(output,0,27*sizeof(float));
    auto* sample=reimpl::at<Sample>(0x140a807c8);
    do {
        if(!*reimpl::at<std::uint8_t>(0x140b09340)) Initialize_Spherical_Samples_QJ();
        float result[4]; // rsp+20 through rsp+2f; next local is the saved xmm7 at +30.
        // Signature from call site 0x140236dc7: rcx direction, rdx output buffer.
        callback(sample->Direction,result);
        for(std::size_t basis=0;basis<9;++basis)
            for(std::size_t component=0;component<3;++component)
                output[basis*3+component]=result[component]*sample->Basis[basis]+output[basis*3+component];
        ++sample;
    } while(reinterpret_cast<std::uintptr_t>(&sample->Basis[0])<reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x140b09354)));
    const float scale=(3.1415927410125732421875f * 4.0f) / 10000.0f; // .rdata 0x1408007dc/e0/fc.
    for(std::size_t i=0;i<27;++i) output[i]=output[i]*scale;
}
REIMPL_REPLACE(0x140236d40, leaf::Accumulate_Spherical_Basis_TD);

void* Grow_Insert_WString_TD(void* self,std::uint64_t added,std::uintptr_t /*unused*/,std::uint64_t position,const void* text,std::uint64_t length) {
    auto* s=static_cast<game_stl::WString*>(self);
    constexpr auto maximum=0x7ffffffffffffffeULL;
    const auto old=s->Size,oldCapacity=s->Capacity;
    if(maximum-old<added) leaf::Throw_Vector_Too_Long_RW();
    const auto rounded=(old+added)|7ULL;
    std::uint64_t capacity=maximum;
    if(rounded<=maximum && oldCapacity<=maximum-oldCapacity/2) {
        capacity=rounded;
        if(capacity<oldCapacity+oldCapacity/2) capacity=oldCapacity+oldCapacity/2;
    }
    auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(self,capacity+1));
    s->Size=old+added; s->Capacity=capacity;
    auto* previous=oldCapacity<8 ? s->Buffer : s->Pointer;
    std::memmove(data,previous,position*2);
    std::memmove(data+position,text,length*2);
    std::memmove(data+position+length,previous+position,(old-position)*2+2);
    if(oldCapacity>=8) game_stl::Deallocate_Bytes(previous,oldCapacity*2+2);
    s->Pointer=data;
    return self;
}
REIMPL_REPLACE(0x1400bf830, leaf::Grow_Insert_WString_TD);

void* Terrain_Point_At_Origin_TD(void* self,void* output,float x,float y,void* normal) {
    auto* s=static_cast<NormalOwner*>(self);
    auto* out=static_cast<Float3*>(output);
    float height=0;
    const auto mode=s->Mode;
    if(mode==0) {
        if(normal) { auto* n=static_cast<Float3*>(normal); n->X=0; n->Y=0; n->Z=1; }
        height=([](void* receiver, float) -> float { return ::tiny::Get_Float_Field<0x200>(receiver); })(s->Terrain,x)+1.0f;
    } else if(mode==1 || mode==2) {
        PointResult result;
        Sample_Terrain_SK(s->Terrain,x,y,&result.Point.X,static_cast<float*>(normal));
        height=result.Point.Z;
        if(mode==2) height=height+s->Offset;
    }
    out->Z=height; out->X=0; out->Y=0;
    return output;
}
REIMPL_REPLACE(0x140156b40, leaf::Terrain_Point_At_Origin_TD);

void* Object_Bone_Position_TD(void* /*unused*/,void* output,void* object) {
    auto* out=static_cast<Float3*>(output);
    auto* s=static_cast<ObjectData*>(object);
    if(!s) { out->X=0; out->Y=0; out->Z=0; return output; }
    if(s->Model) {
        void* model=game::Get_Hierarchy_Model(s->Model);
        if(model && s->Type->Bone.Size) {
            const auto index=Find_Owner_String_Index_RW(model,s->Type->Bone.c_str());
            if(index>=0) {
                float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
                if(alHModel_Copy_Matrix_NF(model,index,matrix)) {
                    out->X=matrix[3]; out->Z=matrix[11]; out->Y=matrix[7]; return output;
                }
            }
        }
    }
    out->X=s->Position.X; out->Y=s->Position.Y; out->Z=s->Position.Z;
    return output;
}
REIMPL_REPLACE(0x14042e280, leaf::Object_Bone_Position_TD);

void* Destroy_Shadow_List_TD(void* self) {
    auto* s=static_cast<ShadowOwner*>(self);
    if(s->Geometry.First) game_stl::Free_Storage(&s->Geometry);
    reimpl::use_original_vtable(&s->ListVTable,0x140818ef0); // MultiLinkedListClass<alTerrainShadowBlob>.
    while(s->First!=&s->Sentinel) { void* result; Take_First_Membership(&s->ListVTable,&result); }
    return Set_Generic_Multi_Linked_List_Vtable_RW(&s->ListVTable);
}
REIMPL_REPLACE(0x1401385f0, leaf::Destroy_Shadow_List_TD);

void* Destroy_GameObject_Reference_List_TD(void* self) {
    gameobject::Install_Registry_Reference_List_Table(self); // ReferenceListClass<GameObjectClass>.
    while(gameobject::First_Registry_List_Object(self)) {
        void* result;
        void* member=Take_First_Membership(self,&result);
        if(member) {
            // The returned membership is the field at +0x18 in a reference-counted object.
            auto* object=static_cast<std::uint8_t*>(member)-offsetof(ReferenceObject,Membership);
            if(object) {
                // Signature from call site 0x14029aa0e: rcx adjusted object only, slot 1 release.
                Slot_TD<void (*)(void*)>(object,1)(object);
            }
        }
    }
    return Set_Generic_Multi_Linked_List_Vtable_RW(self);
}
REIMPL_REPLACE(0x14029a9d0, leaf::Destroy_GameObject_Reference_List_TD);

bool Scan_XML_Token_End_TD(void* self,std::uint8_t* delimiter) {
    auto* s=static_cast<Parser*>(self);
    auto* current=s->Cursor; auto* end=s->End;
    for(;;) {
        const auto c=*current;
        if((c<=32 && ((0x100002600ULL>>c)&1)) || c=='/' || c=='>' || c=='=') break;
        end=s->End;
        if(current>=end) {
            Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012",s->Filename.c_str(),s->Line,s->Column);
            return false;
        }
        ++s->Column; ++current; s->Cursor=current;
    }
    if(current<end) { *delimiter=*current; *s->Cursor=0; ++s->Cursor; return true; }
    Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012",s->Filename.c_str(),s->Line,s->Column);
    return false;
}
REIMPL_REPLACE(0x14023a0d0, leaf::Scan_XML_Token_End_TD);

bool Remove_Persistent_Tracking_TD(void* self,void* object) {
    auto* s=static_cast<Tracker*>(self); auto* obj=static_cast<ObjectData*>(object);
    if(obj && obj->TrackingID!=0xff) {
        const auto count=s->Entries.Count; const auto id=obj->OwnerID;
        for(std::int32_t i=0;i<count;++i) {
            const auto& entry=s->Entries.Data[i];
            if(entry.ID==id && entry.Type==obj->Type) {
                Debug_Printf("%s: Successfully removed from persistent tracking\012",obj->Type->Name.c_str());
                reimpl::original<bool (*)(void*,std::int32_t)>(0x1404b7570)(&s->Entries,i);
                return true;
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x1404bb690, leaf::Remove_Persistent_Tracking_TD);

} // namespace leaf

namespace {
struct MutexData { void* Handle; const char* Owner; };
struct NetworkPlayer { std::uint8_t Pad[0x70]; std::uint8_t Key[6]; std::uint8_t Rest[0x162]; };
struct Broadcaster { std::uint8_t Pad[0xd0]; NetworkPlayer* Players; std::int32_t Count; std::uint8_t PadDC[0x54]; MutexData Mutex; };
static_assert(offsetof(MutexData,Handle)==0 && offsetof(MutexData,Owner)==8);
static_assert(offsetof(NetworkPlayer,Key)==0x70 && sizeof(NetworkPlayer)==0x1d8);
static_assert(offsetof(Broadcaster,Players)==0xd0 && offsetof(Broadcaster,Count)==0xd8 && offsetof(Broadcaster,Mutex)==0x130);
struct RefCounted { std::uint8_t Pad[0x10]; std::int32_t Count; };
struct NamedNode { NamedNode* Next; void* Previous; game_stl::String Name; RefCounted* Value; };
static_assert(offsetof(RefCounted,Count)==0x10 && offsetof(NamedNode,Next)==0 && offsetof(NamedNode,Name)==0x10 && offsetof(NamedNode,Value)==0x30);
#pragma pack(push,1)
struct ResourceRecord {
    void* Handle; std::uint16_t Flags; std::uint8_t Flag; std::uint8_t Pad0B;
    std::uint64_t Cleared[6]; std::uint8_t Active; std::uint8_t Pad3D[3];
    std::uint32_t Count; std::uint8_t Pad44[4]; std::uint64_t Token;
};
#pragma pack(pop)
static_assert(sizeof(ResourceRecord)==0x50 && offsetof(ResourceRecord,Handle)==0 && offsetof(ResourceRecord,Flags)==8 && offsetof(ResourceRecord,Flag)==0xa && offsetof(ResourceRecord,Cleared)==0xc && offsetof(ResourceRecord,Active)==0x3c && offsetof(ResourceRecord,Count)==0x40 && offsetof(ResourceRecord,Token)==0x48);
struct ResourceOwner { std::uint8_t Pad00[0x14]; std::int32_t Count; std::uint8_t Pad18[8]; ResourceRecord Records[32]; std::uint8_t Hash[0x10]; NamedNode* Head; };
static_assert(offsetof(ResourceOwner,Count)==0x14 && offsetof(ResourceOwner,Records)==0x20 && offsetof(ResourceOwner,Hash)==0xa20 && offsetof(ResourceOwner,Head)==0xa30);
struct EligibilityTarget { std::uint8_t Pad[0x660]; std::uint8_t Enabled; };
struct EligibilityNode { EligibilityNode* Next; std::uint8_t Pad[0x10]; EligibilityTarget* Target; };
struct EligibilityOwner { std::uint8_t Pad[0x68]; EligibilityNode* Head; };
struct BehaviorOwner { std::uint8_t Pad[0x28]; void* Owner; };
struct EffectiveType { std::uint8_t Pad[0x13]; std::uint8_t Flag; };
static_assert(offsetof(EligibilityTarget,Enabled)==0x660 && offsetof(EligibilityNode,Next)==0 && offsetof(EligibilityNode,Target)==0x18 && offsetof(EligibilityOwner,Head)==0x68);
static_assert(offsetof(BehaviorOwner,Owner)==0x28 && offsetof(EffectiveType,Flag)==0x13);
}
namespace leaf {
void* Find_Broadcaster_Player_TD(void* self,std::int32_t id) {
    auto* s=static_cast<Broadcaster*>(self);
    auto* mutex=&s->Mutex;
    using Wait=std::uint32_t (*)(void*,std::uint32_t);
    using Release=std::int32_t (*)(void*);
    using LastError=std::uint32_t (*)();
    if((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=reimpl::at<const char>(0x14085ea20);
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012","BroadcasterClass::Find_Player_From_ID",mutex->Owner ? mutex->Owner : "Unknown");
    NetworkPlayer* found=nullptr;
    for(std::int32_t i=0;i<s->Count;++i) {
        if(static_cast<std::int32_t>(Hash_Six_Byte_Key_RY(s->Players[i].Key))==id) { found=s->Players+i; break; }
    }
    const char* owner=mutex->Owner;
    mutex->Owner=nullptr;
    if(!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) {
        const auto error=(*reimpl::at<LastError>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
    return found;
}
REIMPL_REPLACE(0x140334220, leaf::Find_Broadcaster_Player_TD);



void Propagate_Object_Color_TD(void* self,std::uint8_t disabled) {
    auto* s=static_cast<ColorOwner*>(self);
    // Signatures from call sites 0x1401f5377/539a/53d5/53f0/5436/5453/5483:
    // rcx receiver, rdx color. Slots 5, 24 and 25 consume colors; return unused.
    using Set=void (*)(void*,const void*);
    auto set=[](void* object,std::size_t slot,const void* color) { Slot_TD<Set>(object,slot)(object,color); };
    if(!disabled && s->Enabled) {
        set(s->Primary,5,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Primary));
        if(static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ())==0x12) {
            set(s->Secondary,5,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Inactive_Background));
            if(engine::ime::Shared_State().Recolor_Candidates) for(std::int32_t i=0;i<s->Count;++i) {
                set(s->Children[i],24,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Text));
                set(s->Children[i],25,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Highlight));
            }
        }
    } else {
        float color[4]; Float4_Set_One(color); color[3]=0;
        set(s->Primary,5,color);
        if(static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ())==0x12) {
            set(s->Secondary,5,color);
            if(engine::ime::Shared_State().Recolor_Candidates) for(std::int32_t i=0;i<s->Count;++i) set(s->Children[i],5,color);
        }

    }
}
REIMPL_REPLACE(0x1401f5340, leaf::Propagate_Object_Color_TD);

bool Any_Eligible_Target_TD(void* self,void* object,void* target) {
    auto* s=static_cast<EligibilityOwner*>(self);
    if(Get_Object_Gate(object) && Get_Object_Gate(object)) {
        auto* player=static_cast<PlayerData*>(Current_Pointer(::players::Primary_Field<void>()));
        if(!player->Disabled) {
            // Signature from call site 0x14032697f: rcx object, edx behavior index 4, slot 2.
            auto* behavior=static_cast<BehaviorOwner*>(Slot_TD<void* (*)(void*,std::uint32_t)>(object,2)(object,4));
            auto count=[&] { return static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(behavior,behavior->Owner)); };
            bool blocked=false;
            for(std::int32_t i=0;i<count();++i) {
                auto* child=leaf_h::Holder_Pointer_At_Or_Null(behavior,static_cast<leaf_h::PointerHolderOwner*>(object),static_cast<std::uint32_t>(i));
                auto* type=static_cast<EffectiveType*>(GameObject_Get_Effective_Type_OV(child));
                if(type->Flag) { blocked=true; break; }
            }
            if(!blocked) return true;
        }
    }
    for(auto* node=s->Head->Next;node!=s->Head;node=node->Next)
        if(node->Target->Enabled && Any_Ability_Applies_SI(node->Target,object,target)) return true;
    return false;
}
REIMPL_REPLACE(0x140326920, leaf::Any_Eligible_Target_TD);

void* Select_Object_Color_TD(void* self,void* player) {
    auto* s=static_cast<ObjectData*>(self);
    if(!player) player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->OwnerID);
    auto* selected=static_cast<PlayerData*>(player);
    auto* current=static_cast<PlayerData*>(Current_Pointer(::players::Primary_Field<void>()));
    if(selected && current) {
        if((!selected->Style || !selected->Style->Special) && selected->ID!=-1) {
            if(selected->ID==current->ID) {
                if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return Select_Field_By_Current(selected->Style,0);
            } else {
                // edx still holds selected->ID at 0x140396248 (no intervening call).
                current=static_cast<PlayerData*>(Find_Player_By_ID(::players::Primary_Field<void>(),selected->ID));
                if(!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return Select_Field_By_Current(current->Style,0);
            }
            return Lookup_Owner_Table_Element_SE(current);
        }
        float transparent[4];
        auto* color=::Float4_Set(transparent,0,0,0,0);
        const bool different=Color_Not_Equal(s->Type->Color,color);

        if(different) return s->Type->Color;
        if(selected->Style) return selected->Style->Color;
    }
    return engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Object_Default);
}
REIMPL_REPLACE(0x140396190, leaf::Select_Object_Color_TD);

void* Adjust_Camera_Terrain_Height_TD(void* self,void* output,const float* position) {
    auto* owner=static_cast<CameraOwner*>(self);
    auto* mode=*engine::modes::Manager_Field<ModeData*,0x38>();
    // GameModeClass slot 28: implementations 0x14018ceb0/0x14018cec0/0x14017d070.
    if(Slot_TD<std::int32_t (*)(void*)>(mode,28)(mode)!=1) {
        auto* out=static_cast<Float3*>(output); out->X=position[0]; out->Y=position[1]; out->Z=position[2]; return output;
    }
    float z=position[2]; const float x=position[0],y=position[1];
    auto* motion=static_cast<MotionData*>(owner->Object->Motion);
    if(motion) {
        mode=*engine::modes::Manager_Field<ModeData*,0x38>();
        float height=0;
        for(std::uint32_t i=0;i<60;++i) {
            const float f=static_cast<float>(i);
            Float3 point{f*motion->Step.X+position[0],f*motion->Step.Y+position[1],f*motion->Step.Z+position[2]};
            std::uint8_t boundsStorage[128]; // original rsp+30 to rsp+af.
            // GameModeClass slot 63: 0x1403b8020 (Land), 0x1404d7780 (Space),
            // 0x14035e390 (base/Galactic) all take rcx self, rdx output; floats are scratch.
            auto raw=Slot_TD<std::uintptr_t (*)(void*,void*)>(mode,63)(mode,boundsStorage);
            auto* bounds=reinterpret_cast<float*>(raw);
            if(!(std::fabs(point.X-bounds[0])>bounds[3]) && !(std::fabs(point.Y-bounds[1])>bounds[4])) {
                float candidate=Terrain_Bilinear_Height_CE(mode->Terrain,point.X,point.Y)+owner->Object->Type->HeightOffset;
                if(!(height>candidate)) height=Terrain_Bilinear_Height_CE(mode->Terrain,point.X,point.Y)+owner->Object->Type->HeightOffset;
                candidate=Query_Terrain_Height_KU(mode->Terrain,&point.X)+5.0f;
                if(!(height>candidate)) height=Query_Terrain_Height_KU(mode->Terrain,&point.X)+5.0f;
            }
        }
        height=height-position[2];
        float step=::leaf::Scaled_Field_3A0_By_Mode(owner->Object->Type);
        step=step>0.5f ? step : 0.5f;
        if(height>0) { step=step<height ? step : height; z=z+step; }
        else if(height<0) { const float magnitude=-height; step=step<magnitude ? step : magnitude; z=z-step; }
    }
    auto* out=static_cast<Float3*>(output); out->Z=z; out->Y=y; out->X=x; return output;
}
REIMPL_REPLACE(0x1405c9090, leaf::Adjust_Camera_Terrain_Height_TD);
} // namespace leaf
