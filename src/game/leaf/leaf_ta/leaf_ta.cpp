#include "game/io/verbose_log.hpp"
#include "game/threading/battle_load_thread.hpp"
#include "game/events/ev_a/select_event.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_as/leaf_api_as.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/allocation.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/foundation/name_references.hpp"
#include "game/render/radar_database.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/saved_pointer_diagnostics.hpp"
#include "game/foundation/reference_fixup_runtime.hpp"
#include "game/foundation/reference_identity_maps.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/direction_samples.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_ta.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <new>
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/events/event.hpp"
#include "game/foundation/root_class.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/core/debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
namespace {
using U64 = std::uint64_t;
using U32 = std::uint32_t;
using I32 = std::int32_t;
template<class T> using Vector = game_stl::Vector<T>;
U64 Growth(U64 capacity,U64 requested,U64 maximum) {
    if(capacity>maximum-(capacity>>1)) return maximum;
    return (std::max)(capacity+(capacity>>1),requested);
}
// Original record names unknown; strides and fields follow the assigned instructions.
struct Record72 { std::uint8_t Data[72]; };
static_assert(sizeof(Record72)==72);
struct StringPair { game_stl::String First,Second; };
static_assert(sizeof(StringPair)==0x40);
struct Tuple40 { U64 Values[4]; std::uint8_t Flag; std::uint8_t Pad[7]; };
static_assert(offsetof(Tuple40,Flag)==0x20);
static_assert(sizeof(Tuple40)==0x28);
struct Member40 { U32 Key; std::uint8_t Pad[4]; std::uint8_t Member[0x20]; };
static_assert(offsetof(Member40,Member)==8);
static_assert(sizeof(Member40)==0x28);
#pragma pack(push,1)
struct Record10 { std::uint8_t Flag; U32 Value; std::uint8_t Untouched; U32 Tail; };
#pragma pack(pop)
static_assert(offsetof(Record10,Value)==1);
static_assert(offsetof(Record10,Tail)==6);
static_assert(sizeof(Record10)==10);
struct ReferenceObject { std::uint8_t Pad[0x30]; void** ReferenceVtable; };
static_assert(offsetof(ReferenceObject,ReferenceVtable)==0x30);
void Reference(void* object,std::size_t slot) {
    if(object) {
        auto* ref=static_cast<ReferenceObject*>(object);
        // signature from call site 0x1404d0ee4 (retain) / 0x1404d0f87 (release): RCX=member +0x30 only.
        reinterpret_cast<void(*)(void*)>(ref->ReferenceVtable[slot])(&ref->ReferenceVtable);
    }
}
void Copy_References(void** first,void** last,void** destination) {
    auto* constructed=destination;
    try {
        for(;first!=last;++first,++constructed) { *constructed=*first; Reference(*constructed,0); }
    } catch(...) {
        // The uninitialized-copy cleanup releases only the completed prefix.
        for(auto* p=destination;p!=constructed;++p) Reference(*p,1);
        throw;
    }
}
struct TreeNode {
    TreeNode *Left,*Parent,*Right;
    std::uint8_t Color,IsNil,Pad1[6];
    I32 Key; U32 Pad2;
    U64 Value[3];
};
static_assert(offsetof(TreeNode,Left)==0);
static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==0x10);
static_assert(offsetof(TreeNode,Color)==0x18);
static_assert(offsetof(TreeNode,IsNil)==0x19);
static_assert(offsetof(TreeNode,Key)==0x20);
static_assert(offsetof(TreeNode,Value)==0x28);
static_assert(sizeof(TreeNode)==0x40);
struct Tree { TreeNode* Head; U64 Size; };
static_assert(offsetof(Tree,Head)==0);
static_assert(offsetof(Tree,Size)==8);
struct TreeLocation { TreeNode* Parent; U32 Left; U32 Padding; };
static_assert(offsetof(TreeLocation,Parent)==0);
static_assert(offsetof(TreeLocation,Left)==8);
static_assert(sizeof(TreeLocation)==0x10);
TreeNode* Find_Node(Tree* tree,I32 key,TreeLocation& location) {
    auto* candidate=tree->Head;
    auto* current=tree->Head->Parent;
    location.Parent=current; location.Left=0;
    while(!current->IsNil) {
        location.Parent=current;
        location.Left=static_cast<U32>(key<=current->Key);
        if(location.Left) {candidate=current;current=current->Left;}
        else current=current->Right;
    }
    return candidate;
}
// Game object fields used by the assigned gameplay routines (original class GameObjectClass).
struct TypeInfo {
    std::uint8_t Pad0[0x88]; std::uint8_t CacheVectors;
    std::uint8_t Pad89[0xf8-0x89]; game_stl::String Name;
    std::uint8_t Pad118[0x520-0x118]; void* Visual; float VisualScale;
    std::uint8_t Pad52c[0x800-0x52c]; float CostBonus;
};
static_assert(offsetof(TypeInfo,CacheVectors)==0x88);
static_assert(offsetof(TypeInfo,Name)==0xf8);
static_assert(offsetof(TypeInfo,Visual)==0x520);
static_assert(offsetof(TypeInfo,VisualScale)==0x528);
static_assert(offsetof(TypeInfo,CostBonus)==0x800);
struct Object {
    void** Vtable; std::uint8_t Pad8[0x38-8]; std::uint8_t Signals[0x18];
    I32 Id; U32 Pad54; I32 OwnerId;
    std::uint8_t Pad5c[0x100-0x5c]; void* Orders;
    std::uint8_t Pad108[8]; void* ParentLink;
    std::uint8_t Pad118[0x298-0x118]; TypeInfo* Type;
    std::uint8_t Pad2a0[0x348-0x2a0]; std::uint8_t Formation;
};
static_assert(offsetof(Object,Signals)==0x38);
static_assert(offsetof(Object,Id)==0x50);
static_assert(offsetof(Object,OwnerId)==0x58);
static_assert(offsetof(Object,Orders)==0x100);
static_assert(offsetof(Object,ParentLink)==0x110);
static_assert(offsetof(Object,Type)==0x298);
static_assert(offsetof(Object,Formation)==0x348);
struct Faction { std::uint8_t Pad[0x20]; I32 Id; };
static_assert(offsetof(Faction,Id)==0x20);
struct Player {
    std::uint8_t Pad[0x62]; std::uint8_t Special;
    std::uint8_t Pad63[5]; Faction* FactionInfo;
    std::uint8_t Pad70[0x448-0x70]; std::uint8_t AlternateCost;
};
static_assert(offsetof(Player,Special)==0x62);
static_assert(offsetof(Player,FactionInfo)==0x68);
static_assert(offsetof(Player,AlternateCost)==0x448);
Player* Lookup(I32 id) { return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)); }
I32 Player_Count() { return static_cast<I32>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
}
namespace leaf {
// Native implementation in game/foundation/string_records.cpp.

void* Grow_Qwords_Fill_TA(void* self,U64 count,const U64* value) {
    auto* v=static_cast<Vector<U64>*>(self);
    if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto old_size=v->size(); const auto capacity=Growth(v->capacity(),count,0x1fffffffffffffff);
    auto* block=static_cast<U64*>(Allocate_Count_Qwords_IY(self,capacity));
    if(*value==0) std::memset(block+old_size,0,(count-old_size)*8);
    else for(U64 i=old_size;i!=count;++i) block[i]=*value;
    std::memmove(block,v->First,static_cast<std::size_t>(v->Last-v->First)*8);
    return Reset_Vector_Qwords_IY(self,block,count,capacity);
}
REIMPL_REPLACE(0x1404d1160,leaf::Grow_Qwords_Fill_TA);


void* Insert_Record72_TA(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Record72>*>(self);auto* where=static_cast<Record72*>(position);
    const auto offset=where-v->First;const auto size=v->size();
    if(size==0x38e38e38e38e38e) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),size+1,0x38e38e38e38e38e);
    auto* block=static_cast<Record72*>(static_cast<void*>(statics::Allocate<72>(self,capacity)));
    auto* inserted=block+offset;
    // Funclet 0x1407e33e0 frees the allocation if relocation throws.
    try {
        std::memcpy(inserted,value,72);
        if(where==v->Last) std::memmove(block,v->First,static_cast<std::size_t>(v->Last-v->First)*72);
        else {std::memmove(block,v->First,static_cast<std::size_t>(where-v->First)*72);std::memmove(inserted+1,where,static_cast<std::size_t>(v->Last-where)*72);}
    } catch(...) { reimpl::original<void(*)(void*,void*,U64)>(0x1401a2030)(self,block,capacity);throw; }
    reimpl::original<void(*)(void*,void*,U64,U64)>(0x1401b1860)(self,block,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x1401b0a30,leaf::Insert_Record72_TA);
void* Insert_Reference_Reallocate_TA(void* self,void* position,void* const* value) {
    auto* v=static_cast<Vector<void*>*>(self);auto* where=static_cast<void**>(position);
    const auto offset=where-v->First;const auto size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),size+1,0x1fffffffffffffff);
    auto* block=static_cast<void**>(Allocate_Count_Qwords_IY(self,capacity));auto* inserted=block+offset;
    void** cleanup_first=inserted+1;
    try {
        *inserted=*value; Reference(*inserted,0); cleanup_first=inserted;
        if(where==v->Last) Copy_References(v->First,v->Last,block);
        else {Copy_References(v->First,where,block);cleanup_first=block;Copy_References(where,v->Last,inserted+1);}
    } catch(...) {
        // Funclet 0x1407e4270: release the completed range, then free the new storage.
        reimpl::original<void(*)(void*,void*,void*)>(0x1404d6640)(self,cleanup_first,inserted+1);
        reimpl::original<void(*)(void*,void*,U64)>(0x1400229d0)(self,block,capacity);throw;
    }
    Reset_Reference_Vector_RG(self,block,size+1,capacity);return inserted;
}
REIMPL_REPLACE(0x1404d0e10,leaf::Insert_Reference_Reallocate_TA);
void Grow_Animation_Flags_TA(void* self,U64 count) {
    auto* v=static_cast<Vector<std::uint8_t>*>(self);
    if(count>0x7fffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size();const auto capacity=Growth(v->capacity(),count,0x7fffffffffffffff);
    auto* block=static_cast<std::uint8_t*>(game_stl::Allocate_Bytes(capacity));
    for(auto* p=block+size;p!=block+count;++p) {
        // Preserve bit 7 from the allocated byte, as the original default constructor does.
        *p|=1;*p&=0xfd;*p|=4;*p&=0x87;
    }
    auto* out=block;
    for(auto* p=v->First;p!=v->Last;++p,++out) *out=*p;
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity());
    v->First=block;v->Last=block+count;v->End=block+capacity;
}
REIMPL_REPLACE(0x140148070,leaf::Grow_Animation_Flags_TA);
void Grow_String_Pairs_TA(void* self,U64 count) {
    auto* v=static_cast<Vector<StringPair>*>(self);
    if(count>0x3ffffffffffffff) Throw_Container_Length_RX();
    const auto size=v->size();const auto capacity=Growth(v->capacity(),count,0x3ffffffffffffff);
    auto* block=static_cast<StringPair*>(Allocate_Count_Records_64_IY(self,capacity));
    auto* tail=block+size;
    for(U64 i=size;i!=count;++i,++tail) {
        tail->First.Pointer=nullptr;tail->First.Size=0;tail->First.Capacity=15;
        tail->Second.Pointer=nullptr;tail->Second.Size=0;tail->Second.Capacity=15;tail->Second.Buffer[0]=0;
    }
    reimpl::original<void(*)(void*,void*)>(0x140079450)(tail,tail);
    Move_Range_Two_Strings_40_IY(self,v->First,v->Last,block);
    reimpl::original<void(*)(void*,void*,U64,U64)>(0x14007c3a0)(self,block,count,capacity);
}
REIMPL_REPLACE(0x140079da0,leaf::Grow_String_Pairs_TA);
void Resize_Lua_Tuples_TA(void* self,U64 count) {
    auto* v=static_cast<Vector<Tuple40>*>(self);const auto size=v->size();
    if(count<size) {auto* end=v->First+count;reimpl::original<std::uintptr_t(*)(void*,void*)>(0x14056cf40)(end,v->Last);v->Last=end;}
    else if(size<count) {
        if(v->capacity()<count) {Grow_Lua_Tuples_SK(self,count);return;}
        auto* end=v->Last;
        for(U64 i=count-size;i;--i,++end) {for(auto& x:end->Values)x=0;end->Flag=0;}
        reimpl::original<std::uintptr_t(*)(void*,void*)>(0x14056cf40)(end,end);v->Last=end;
    }
}
REIMPL_REPLACE(0x140582c70,leaf::Resize_Lua_Tuples_TA);
void Resize_Member_Records_TA(void* self,U64 count) {
    foundation::Resize_Name_Reference_Records(self,count,false);
}
REIMPL_REPLACE(0x14051fb70,leaf::Resize_Member_Records_TA);
void Resize_Records10_TA(void* self,U64 count) {
    auto* v=static_cast<Vector<Record10>*>(self);const auto size=v->size();
    if(count<size) v->Last=v->First+count;
    else if(size<count) {
        if(v->capacity()<count) {Grow_Records10_SL(self,count);return;}
        auto* end=v->Last;
        for(U64 i=count-size;i;--i,++end) {end->Value=0xffff0000;end->Flag=0;end->Tail=0;}
        v->Last=end;
    }
}
REIMPL_REPLACE(0x1401a4d60,leaf::Resize_Records10_TA);
void* Tree_Vector_Value_TA(void* self,const I32* key) {
    auto* tree=static_cast<Tree*>(self);TreeLocation location;
    auto* node=Find_Node(tree,*key,location);
    if(node->IsNil || *key<node->Key) {
        if(tree->Size==0x3ffffffffffffff) Throw_Vector_Too_Long_RZ();
        auto* fresh=static_cast<TreeNode*>(game_stl::Game_New(0x40));
        fresh->Key=*key;for(auto& x:fresh->Value)x=0;
        fresh->Left=fresh->Parent=fresh->Right=tree->Head;fresh->Color=0;fresh->IsNil=0;
        node=static_cast<TreeNode*>(Insert_Tree_Node_QI(self,&location,fresh));
    }
    return node->Value;
}
REIMPL_REPLACE(0x1403f3520,leaf::Tree_Vector_Value_TA);
} // namespace leaf

namespace {
// SelectEventClass, constructor 0x1403ac9d0; base ScheduledEventClass occupies 0x48.
struct SelectEvent { std::uint8_t Base[0x20]; I32 Type; std::uint8_t Pad24[0x244-0x24]; U32 Count; };
static_assert(offsetof(SelectEvent,Type)==0x20);
static_assert(offsetof(SelectEvent,Count)==0x244);
// LoadingThreadClass vtable 0x140805140, owned member +0x28 and string +0x40.
struct LoadingThread { void** Vtable; std::uint8_t Pad8[0x20]; void* Owned; std::uint8_t Pad30[0x10]; game_stl::String Name; };
static_assert(offsetof(LoadingThread,Owned)==0x28);
static_assert(offsetof(LoadingThread,Name)==0x40);
struct ValidationAbility {
    std::uint8_t Pad0[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x28]; U64 Categories;
    std::uint8_t Pad68[0x10]; I32 TypeCount;
    std::uint8_t Pad7c[0x178-0x7c]; float MinRange,MaxRange;
};
static_assert(offsetof(ValidationAbility,Name)==0x18);
static_assert(offsetof(ValidationAbility,Categories)==0x60);
static_assert(offsetof(ValidationAbility,TypeCount)==0x78);
static_assert(offsetof(ValidationAbility,MinRange)==0x178);
static_assert(offsetof(ValidationAbility,MaxRange)==0x17c);
struct PathOwner {std::uint8_t Pad[0xa8]; void* Path;};
static_assert(offsetof(PathOwner,Path)==0xa8);
struct PathState {std::uint8_t Pad[0x1f0]; void* Steps;};
static_assert(offsetof(PathState,Steps)==0x1f0);
struct Camera {std::uint8_t Pad[0x58];float Previous,Current,Delta;};
static_assert(offsetof(Camera,Previous)==0x58);
static_assert(offsetof(Camera,Current)==0x5c);
static_assert(offsetof(Camera,Delta)==0x60);
struct PositionSource {std::uint8_t Pad[0x78];float Pair[2];};
static_assert(offsetof(PositionSource,Pair)==0x78);
struct PositionOwner {std::uint8_t Pad[0x20];void* View;std::uint8_t Pad28[0x98];PositionSource* Position;};
static_assert(offsetof(PositionOwner,View)==0x20);
static_assert(offsetof(PositionOwner,Position)==0xc0);
// SpaceModeClass, vtable 0x1408792f8. Constructor initializes these members after GameModeClass.
struct SpaceMode {
    std::uint8_t Base[0x320]; Vector<void*> Objects; std::uint8_t Pad338[8];
    std::uint8_t Active; std::uint8_t Pad341[3]; float LoadFactor;
    game_stl::List Entries; Vector<void*> Buckets; U64 Mask,MaxIndex;
    U64 Value380,Value388; float Center[3],Extent[3],InnerCenter[3],InnerExtent[3]; U64 Value3c0;
};
static_assert(offsetof(SpaceMode,Objects)==0x320);
static_assert(offsetof(SpaceMode,Active)==0x340);
static_assert(offsetof(SpaceMode,LoadFactor)==0x344);
static_assert(offsetof(SpaceMode,Entries)==0x348);
static_assert(offsetof(SpaceMode,Buckets)==0x358);
static_assert(offsetof(SpaceMode,Mask)==0x370);
static_assert(offsetof(SpaceMode,MaxIndex)==0x378);
static_assert(offsetof(SpaceMode,Value380)==0x380);
static_assert(offsetof(SpaceMode,Value388)==0x388);
static_assert(offsetof(SpaceMode,Center)==0x390);
static_assert(offsetof(SpaceMode,Extent)==0x39c);
static_assert(offsetof(SpaceMode,InnerCenter)==0x3a8);
static_assert(offsetof(SpaceMode,InnerExtent)==0x3b4);
static_assert(offsetof(SpaceMode,Value3c0)==0x3c0);
struct CachedVectors {
    void* Link; void* Vtable; void* Data; U32 Count,CapacityFlags; I32 ObjectId;
    U32 Pad24; TypeInfo* Type; I32 OwnerId;std::uint8_t Flag;
};
static_assert(offsetof(CachedVectors,Link)==0);
static_assert(offsetof(CachedVectors,Vtable)==8);
static_assert(offsetof(CachedVectors,Data)==0x10);
static_assert(offsetof(CachedVectors,Count)==0x18);
static_assert(offsetof(CachedVectors,CapacityFlags)==0x1c);
static_assert(offsetof(CachedVectors,ObjectId)==0x20);
static_assert(offsetof(CachedVectors,Type)==0x28);
static_assert(offsetof(CachedVectors,OwnerId)==0x30);
static_assert(offsetof(CachedVectors,Flag)==0x34);
static_assert(sizeof(CachedVectors)==0x38);
struct PlanetRecord {Object* Planet; Object* Units[48];};
static_assert(offsetof(PlanetRecord,Units)==8);
static_assert(sizeof(PlanetRecord)==0x188);
struct InvasionOwner {
    std::uint8_t Pad[0xde0];PlanetRecord* Planets;
    std::uint8_t Pade8[0x2160-0xde8];void* SourceSelection;
    std::uint8_t Pad2168[0x38];void* DestinationSelection;
};
static_assert(offsetof(InvasionOwner,Planets)==0xde0);
static_assert(offsetof(InvasionOwner,SourceSelection)==0x2160);
static_assert(offsetof(InvasionOwner,DestinationSelection)==0x21a0);
struct Selection {std::uint8_t Pad[0x28];void* Owner;};
static_assert(offsetof(Selection,Owner)==0x28);
struct DebugConnection {std::uint8_t Pad[8];void* Peer;std::uint8_t Pad10[4];std::uint8_t Enabled;std::uint8_t Pad15[11];};
static_assert(offsetof(DebugConnection,Peer)==8);
static_assert(offsetof(DebugConnection,Enabled)==0x14);
static_assert(sizeof(DebugConnection)==0x20);
struct Debugger {std::uint8_t Pad[0x10];Vector<DebugConnection> Connections;std::uint8_t Enabled;std::uint8_t Pad29[3];I32 Current;};
static_assert(offsetof(Debugger,Connections)==0x10);
static_assert(offsetof(Debugger,Enabled)==0x28);
static_assert(offsetof(Debugger,Current)==0x2c);
// Terrain ray result occupies 0x24 bytes in this frame; terrain renderer writes hit xyz +0x18.
struct RayResult {std::uint16_t Flags;std::uint16_t Pad2;float Fraction;U32 Value8;float Normal[3];float Hit[3];};
static_assert(offsetof(RayResult,Fraction)==4);
static_assert(offsetof(RayResult,Value8)==8);
static_assert(offsetof(RayResult,Normal)==0xc);
static_assert(offsetof(RayResult,Hit)==0x18);
static_assert(sizeof(RayResult)==0x24);
struct RayOwner {std::uint8_t Pad[0x90];void* Camera;std::uint8_t Pad98[0x338-0x98];void* Terrain;};
static_assert(offsetof(RayOwner,Camera)==0x90);
static_assert(offsetof(RayOwner,Terrain)==0x338);
struct Ribbon {
    std::uint8_t Pad[0x20]; std::uint8_t Points[0x90];
    std::uint8_t *First,*Last; std::uint8_t Padc0[0xfc-0xc0];std::uint8_t Flags;
    std::uint8_t Padfd[0x178-0xfd];U32 VertexCount;I32 IndexCount;U32 First180,First184,Start188;
    std::uint8_t Pad18c[0xc];I32 Buffer198,Buffer19c,Indices1a0;
    std::uint8_t Pad1a4[0x1f0-0x1a4];float Matrix[12];void* Texture;
    std::uint8_t Pad228[0x270-0x228];std::uint8_t SamplerA,SamplerB;
};
static_assert(offsetof(Ribbon,Points)==0x20);
static_assert(offsetof(Ribbon,First)==0xb0);
static_assert(offsetof(Ribbon,Last)==0xb8);
static_assert(offsetof(Ribbon,Flags)==0xfc);
static_assert(offsetof(Ribbon,VertexCount)==0x178);
static_assert(offsetof(Ribbon,IndexCount)==0x17c);
static_assert(offsetof(Ribbon,First180)==0x180);
static_assert(offsetof(Ribbon,First184)==0x184);
static_assert(offsetof(Ribbon,Start188)==0x188);
static_assert(offsetof(Ribbon,Buffer198)==0x198);
static_assert(offsetof(Ribbon,Buffer19c)==0x19c);
static_assert(offsetof(Ribbon,Indices1a0)==0x1a0);
static_assert(offsetof(Ribbon,Matrix)==0x1f0);
static_assert(offsetof(Ribbon,Texture)==0x220);
static_assert(offsetof(Ribbon,SamplerA)==0x270);
static_assert(offsetof(Ribbon,SamplerB)==0x271);
}
namespace leaf {
void* Construct_Select_Event_TA(void* self) {
    ::new(self) SelectEventClass;
    Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(),0);return self;
}
REIMPL_REPLACE(0x1403ac9d0,leaf::Construct_Select_Event_TA);
void* Destroy_Loading_Thread_TA(void* self) {
    auto* thread=static_cast<LoadingThread*>(self);engine::threading::Install_Battle_Load_Thread_Table(self);
    // signature from call sites 0x14009286f / 0x1400928d1: RCX=owned object, slot 1, no defined extra arguments.
    auto release=[](void* object) {reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[1])(object);};
    if(thread->Owned) {release(thread->Owned);thread->Owned=nullptr;}
    game_stl::Tidy(&thread->Name);
    if(thread->Owned) release(thread->Owned);
    return Reset_Thread_Vtable_RX(self);
}
REIMPL_REPLACE(0x140092850,leaf::Destroy_Loading_Thread_TA);
std::uintptr_t Validate_Activation_Ranges_TA(void* self) {
    auto* ability=static_cast<ValidationAbility*>(self);std::uintptr_t result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format) {engine::abilities::Warn(format,ability->Name.c_str());result=0;};
    if(ability->Categories==0 && ability->TypeCount<1) warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    if(0.0f>ability->MinRange) {warn("Error: (%s) Activation_Min_Range cannot be less than zero.");ability->MinRange=0;}
    if(0.0f>ability->MaxRange) {warn("Error: (%s) Activation_Max_Range cannot be less than zero.");ability->MaxRange=0;}
    return result;
}
REIMPL_REPLACE(0x140702110,leaf::Validate_Activation_Ranges_TA);
bool Path_Has_Flag16_TA(void* self) {
    auto* owner=static_cast<PathOwner*>(self);
    if(!owner->Path) return false;
    auto* path=static_cast<PathState*>(owner->Path);if(!path->Steps) return false;
    if(!reimpl::original<I32(*)(void*)>(0x14041afb0)(path->Steps)) return false;
    path=static_cast<PathState*>(owner->Path);
    return Has_Mask_Bits_SD(static_cast<void*>(foundation::Last_Movement_Command(path->Steps)),16);
}
REIMPL_REPLACE(0x1403970c0,leaf::Path_Has_Flag16_TA);
void Set_View_Position_TA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* owner=static_cast<PositionOwner*>(self);
    if(!owner->Position) return;
    // signature from call site 0x1402b3e1f: RCX=view; RDX/R8/R9 retain entry parameters, RAX is scratch vtable.
    using GetCamera=Camera*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    auto* camera=reinterpret_cast<GetCamera>((*static_cast<void***>(owner->View))[61])(owner->View,pass_rdx,pass_r8,pass_r9);
    if(!camera) return;
    auto* source=owner->Position;Set_Proxy_Enabled_SA(engine::graphics::Radar_Field<void,0x0>(),0);
    const float pair[2]={source->Pair[0],source->Pair[1]};
    reimpl::original<void(*)(void*,const float*)>(0x1402d03d0)(camera,pair);
    camera->Previous=camera->Current;camera->Current=camera->Current;camera->Delta=0;
}
REIMPL_REPLACE(0x1402b3e00,leaf::Set_View_Position_TA);

void* Get_Object_Vector_Cache_TA(void* self,void* object) {return engine::modes::fog::Cache(self,object);}
REIMPL_REPLACE(0x1404eb320,leaf::Get_Object_Vector_Cache_TA);
void Handle_Invasion_Selection_TA(void* self) {
    auto* owner=static_cast<InvasionOwner*>(self);
    const I32 dest=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(owner->DestinationSelection),0));
    const I32 source=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(owner->SourceSelection),0));
    const I32 index=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(owner->SourceSelection),1));
    auto* unit=owner->Planets[source].Units[index];auto* planet=owner->Planets[source].Planet;auto* destination=owner->Planets[dest].Planet;
    // GameObjectClass / IRootClass slot 2 Get_Interface, implementation 0x140395ac0.
    void* selection=reinterpret_cast<IRootClass*>(unit)->Get_Interface(4);
    if(dest!=source) {
        void* target=Selection_Matches_Masks_OW(selection,static_cast<Selection*>(selection)->Owner)==1?destination:nullptr;
        reimpl::original<void(*)(void*,void*,void*)>(0x140435750)(selection,unit,target);
    } else {
        void* player=Lookup(planet->OwnerId);
        if(player==Current_Pointer(::players::Primary_Field<void>())) {if(!*engine::tutorial::Field<std::uint8_t>(0x29b))return;}
        else if(!Value_Not_In_List(engine::tutorial::Field<void>(0x0),reinterpret_cast<U64>(planet))) {
            Debug_Printf("Invasion at planet %s has been disabled through script\n",planet->Type->Name.c_str());return;
        }
        Issue_Transport_Orders_SS(self,unit,planet);
    }
}
REIMPL_REPLACE(0x1403d62a0,leaf::Handle_Invasion_Selection_TA);
void Send_Debugger_Output_TA(void* self,U32 kind) {
    auto* text=static_cast<game_stl::String*>(self);auto* debugger=static_cast<Debugger*>(engine::lua::Network_Debugger());
    if (text && engine::verbose::Enabled())
        engine::verbose::Debug_Event("LuaOutput", __LINE__, text->c_str());
    if(!debugger || !debugger->Enabled || debugger->Current>=static_cast<I32>(debugger->Connections.size()) || debugger->Current<0)return;
    Debug_Printf("LuaNetworkDebuggerClass::Send_Output_To_Debugger -- Message: %s\n",text->c_str());
    debugger=static_cast<Debugger*>(engine::lua::Network_Debugger());auto* connection=debugger->Connections.First+debugger->Current;
    if(!connection->Enabled)return;void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)return;
    // BitStreamClass slot 0 Reset, implementation 0x1402047d0; RCX=packet at 0x1402500e2.
    static_cast<BitStreamClass*>(packet)->Reset();
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
    static_cast<BitStreamClass*>(packet)->Write_Bits(0x21,32);
    static_cast<BitStreamClass*>(packet)->Write_Bits(kind,32);
    static_cast<BitStreamClass*>(packet)->Write_CString(text->c_str());
    leaf::Query_Connection_Reliable(connection->Peer,packet,nullptr);
}
REIMPL_REPLACE(0x140250040,leaf::Send_Debugger_Output_TA);
std::uint8_t Screen_Terrain_Point_TA(void* self,I32 x,I32 y,float* output) {
    auto* owner=static_cast<RayOwner*>(self);float origin[4],direction[4],end[4];
    Camera_Pixel_Ray_RY(owner->Camera,x,y,origin,direction);
    for(int i=0;i<3;++i)end[i]=origin[i]+direction[i]*10000.0f; // 0x1408007fc
    RayResult result;result.Flags=1;result.Fraction=1;result.Value8=0;
    result.Normal[0]=0;result.Normal[1]=0;result.Normal[2]=1;
    for(auto& f:result.Hit)f=0;
    // The hit flag stays in al through the stores below (round 100: callers such as 0x1403c1400 read it).
    const auto hit=Terrain_Intersect_Segment_MP(owner->Terrain,origin,end,&result);
    output[0]=result.Hit[0];output[2]=result.Hit[2];output[1]=result.Hit[1];
    return hit;
}
REIMPL_REPLACE(0x1403bb2d0,leaf::Screen_Terrain_Point_TA);
std::uintptr_t Draw_Ribbon_TA(void* self) {
    engine::graphics::Draw_Terrain_Spline(self,engine::graphics::Terrain_Spline_Surface_Only()!=0);return 0;
}
REIMPL_REPLACE(0x140154f00,leaf::Draw_Ribbon_TA);
void Test_Save_Pointer_Linkage_TA() {
    foundation::test_saved_pointer_linkage();
}
REIMPL_REPLACE(0x1401fed20,leaf::Test_Save_Pointer_Linkage_TA);
} // namespace leaf

namespace {
struct Sample {float X,Y,Z;};
static_assert(sizeof(Sample)==12);
struct CostRecord {std::uint8_t Pad[0x28];float Penalty;std::uint8_t Pad2c[0x24];Faction* FactionInfo;};
static_assert(offsetof(CostRecord,Penalty)==0x28);
static_assert(offsetof(CostRecord,FactionInfo)==0x50);
struct CostResult {void* Record;float Cost;std::uint8_t Eligible;std::uint8_t Pad[3];};
static_assert(offsetof(CostResult,Record)==0);
static_assert(offsetof(CostResult,Cost)==8);
static_assert(offsetof(CostResult,Eligible)==0xc);
static_assert(sizeof(CostResult)==16);
struct CostOwner {std::uint8_t Pad[0x1a8];float Multiplier;};
static_assert(offsetof(CostOwner,Multiplier)==0x1a8);
struct RemovalContext {std::uint8_t Pad[0x68];void* Index;};
static_assert(offsetof(RemovalContext,Index)==0x68);
struct RemovalMode {std::uint8_t Pad[0x88];RemovalContext* Context;};
static_assert(offsetof(RemovalMode,Context)==0x88);
struct GroupOwner {
    std::uint8_t Pad[0x28];std::uint8_t Signals[0x38];Vector<void*> Types;
    Vector<void*> Members;Vector<U32> Values;
    std::uint8_t Pada8[0xf0-0xa8];RemovalMode* Mode;
};
static_assert(offsetof(GroupOwner,Signals)==0x28);
static_assert(offsetof(GroupOwner,Types)==0x60);
static_assert(offsetof(GroupOwner,Members)==0x78);
static_assert(offsetof(GroupOwner,Values)==0x90);
static_assert(offsetof(GroupOwner,Mode)==0xf0);
struct OrderEntry;
struct OrderNode {OrderNode* Next;OrderNode* Prev;std::uint8_t Pad10[0x10];std::uint8_t Key[0x20];};
static_assert(offsetof(OrderNode,Next)==0);
static_assert(offsetof(OrderNode,Prev)==8);
static_assert(offsetof(OrderNode,Key)==0x20);
static_assert(sizeof(OrderNode)==0x40);
struct OrderEntry {OrderEntry* Next;std::uint8_t Pad8[0x10];OrderNode* Head;U64 Size;};
static_assert(offsetof(OrderEntry,Next)==0);
static_assert(offsetof(OrderEntry,Head)==0x18);
static_assert(offsetof(OrderEntry,Size)==0x20);
struct OrderOwner {std::uint8_t Pad[0xa8];OrderEntry* Head;};
static_assert(offsetof(OrderOwner,Head)==0xa8);
// GameObjectClass / IRootClass slot 2 Get_Interface, implementation 0x140395ac0.
void* Interface(Object* object,I32 id) {return reinterpret_cast<IRootClass*>(object)->Get_Interface(id);}
void Intrusive_Reference(void* object,std::size_t slot) {
    // signature from call sites 0x1405ff859, 0x1405ff86b, 0x1405ff88c: RCX=reference only; slots 1 release / 0 retain.
    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[slot])(object);
}
void Set_Visual(void* receiver,TypeInfo* type) {
    reimpl::original<void(*)(void*,void*)>(0x140568c60)(receiver,type->Visual);
    leaf::Set_Float_158_Of_Sub_Entry(receiver,type->VisualScale);
}
}
namespace leaf {
void Initialize_Direction_Samples_TA() {engine::graphics::Initialize_Direction_Samples();}
void Append_Production_Costs_TA(void* self,void* object,void* input,void* output,void* reference) {
    auto* owner=static_cast<CostOwner*>(self);auto* source=static_cast<Object*>(object);
    auto* records=static_cast<Vector<CostRecord*>*>(input);auto* results=static_cast<Vector<CostResult>*>(output);auto* ref=static_cast<Object*>(reference);
    auto* it=records->First;const auto count=records->size();
    if(results->capacity()<count) {if(count>0xfffffffffffffff)Throw_Container_Length_RX();Reserve_Records16_KM(output,count);it=records->First;}
    float bonus=0;if(ref && ref->Type)bonus=ref->Type->CostBonus;
    auto* player=Lookup(source->OwnerId);std::uint8_t alternate=player?player->AlternateCost:0;
    auto cost=&leaf::Get_Field_11c_Or_90_Entry;
    auto level=&leaf::Select_Int_58_Or_118_Entry;
    auto tech=reimpl::original<I32(*)(void*)>(0x1402813c0);
    for(;it!=records->Last;++it) {
        auto* record=*it;if(!record)continue;auto* faction=record->FactionInfo;
        if(ref) {auto* p=Lookup(ref->OwnerId);if(p && p->FactionInfo && faction && p->FactionInfo->Id!=faction->Id)continue;}
        CostResult value;value.Record=record;value.Cost=0;value.Eligible=0;
        if(results->Last==results->End)Insert_Record16_Reallocate_SS(results,results->Last,&value);
        else {results->Last->Record=record;results->Last->Cost=0;results->Last->Eligible=0;++results->Last;}
        auto* end=results->Last;
        float price=static_cast<float>(cost(record,alternate));float multiplier=player?Evaluate_Float_Modifiers_NT(player):1.0f;
        if(!alternate)price=((price+bonus)*owner->Multiplier)*multiplier;
        float penalty=1;
        if(faction) {
            if(reimpl::original<bool(*)(void*)>(0x14028af30)(engine::modes::Manager_Field<void,0x0>()) && player && player->Special) {
                I32 highest=-1;
                for(I32 i=0;i<Player_Count();++i) {auto* other=Lookup(i);if(other && other!=player) {const I32 n=tech(other);if(n>highest)highest=n;}}
                if(highest<level(record,alternate))penalty=record->Penalty;
            } else {
                for(I32 i=0;i<Player_Count();++i) {auto* other=Lookup(i);if(other && other->FactionInfo && other->FactionInfo->Id==faction->Id) {
                    const I32 n=tech(other);if(n<level(record,alternate)) {penalty=record->Penalty;break;}
                }}
            }
        }
        const bool eligible=player && reimpl::original<bool(*)(void*,void*)>(0x140282070)(player,record);
        price*=penalty;end[-1].Eligible=static_cast<std::uint8_t>(eligible);
        if(!(price>0))price=0; // COMISS/JA clamps NaN as well as nonpositive values.
        end[-1].Cost=price;
    }
}
REIMPL_REPLACE(0x14061ad20,leaf::Append_Production_Costs_TA);
bool Remove_Group_Object_TA(void* self,void* object) {
    auto* group=static_cast<GroupOwner*>(self);auto* obj=static_cast<Object*>(object);
    void* signals=group?group->Signals:nullptr;void* object_signals=obj?obj->Signals:nullptr;
    for(U32 signal:{0x1au,0x10u,0x1eu,0x1fu,0x20u,0x21u,0x2bu,0x2cu,0x29u,0x2du})
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object_signals,signals,signal);
    bool removed=false;
    if(group->Members.size()==0)return false;
    auto object_of=::engine::lua::Wrapped_Object_Value<void*>;
    for(U32 i=0;static_cast<U64>(i)<group->Members.size();++i) {
        if(!object_of(group->Members.First[i]) || object_of(group->Members.First[i])==object) {
            auto* current=group->Members.First+i;auto* end=group->Members.Last;
            for(auto* next=current+1;next!=end;++next,++current) {
                if(*current!=*next) {if(*current)Intrusive_Reference(*current,1);*current=*next;if(*current)Intrusive_Reference(*current,0);}
            }
            end=group->Members.Last;if(end[-1])Intrusive_Reference(end[-1],1);
            --group->Members.Last;removed=true;
        }
    }
    if(!removed)return false;
    for(U32 i=0;static_cast<U64>(i)<group->Types.size();++i) {
        void* type=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(group->Types.First[i]));
        if(type==GameObject_Get_Effective_Type_OV(object)) {
            void* out;Erase_Reference_Vector_OU(&group->Types,&out,group->Types.First+i);
            auto* value=group->Values.First+i;std::memmove(value,value+1,static_cast<std::size_t>(group->Values.Last-(value+1))*4);--group->Values.Last;break;
        }
    }
    if(group->Mode->Context->Index)Remove_Indexed_Object_SO(group->Mode->Context->Index,object);
    void* visual=Interface(obj,9);
    if(visual) {
        auto* type=obj->Type;
        if(obj->ParentLink && Get_First_Node_Link(obj->ParentLink)) type=static_cast<Object*>(Get_First_Node_Link(obj->ParentLink))->Type;
        if(type)Set_Visual(visual,type);
    }
    void* mode_object=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(group->Mode));
    auto* orders=static_cast<OrderOwner*>(obj->Orders);
    if(mode_object && orders) {
        for(auto* entry=orders->Head->Next;entry!=orders->Head;entry=entry->Next) {
            alignas(8) std::uint8_t key[0x20];void* match=Key_Init_From_Source(key,obj,reinterpret_cast<U64>(mode_object),0);
            for(auto* node=entry->Head->Next;node!=entry->Head;) {
                const bool equal=leaf_h::Record_Key_Equal_Raw(node->Key,match);
                auto* next=node->Next;
                if(equal) {node->Prev->Next=next;node->Next->Prev=node->Prev;--entry->Size;Clear_Object_Key_Record(node->Key);game_stl::Game_Delete(node,0x40);}
                node=next;
            }
            Clear_Object_Key_Record(key);
        }
    }
    if(!GameObject_Has_Active_Locomotion_PF(object))Restore_Type_Ability_States_CI(object);
    if(obj->Formation!=0xff) {
        void* formation=Interface(obj,0x16);auto size=collision::Interface_Member_Count;
        for(I32 i=0;i<size(formation);++i) {
            auto* member=static_cast<Object*>(collision::Interface_Member_At(formation,i));
            if(member) {void* render=Interface(member,9);if(render) {
                reimpl::original<void(*)(void*,void*)>(0x140568c60)(render,member->Type->Visual);
                Set_Float_158_Of_Sub_Entry(render,member->Type->VisualScale);
            }}
        }
    }
    return true;
}
REIMPL_REPLACE(0x1405ff610,leaf::Remove_Group_Object_TA);
} // namespace leaf
