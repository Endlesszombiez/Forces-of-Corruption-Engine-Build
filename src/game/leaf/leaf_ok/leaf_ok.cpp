#include "game/foundation/byte_calculation.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_o/next_mode_value.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Indirect retry group ok. Original names are unknown except RTTI class names.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return (*reinterpret_cast<Fn* const*>(object))[index];
}
#define FIELD(type, field, offset) static_assert(offsetof(type, field) == offset)
// MSVC unordered-map node/bucket/header, as used by the keyed lookups below.
template<class K, class V> struct HashNode { HashNode* Next; HashNode* Prev; K Key; V Value; };
struct IntNode { IntNode* Next; IntNode* Prev; std::int32_t Key; std::uint32_t Pad14; void* Value; };
FIELD(IntNode,Next,0); FIELD(IntNode,Prev,8); FIELD(IntNode,Key,0x10); FIELD(IntNode,Value,0x18);
template<class N> struct Bucket { N* First; N* Last; };
template<class N> struct HashMap { std::uint64_t Traits; N* Head; std::uint64_t Size; Bucket<N>* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; std::uint64_t MaxIndex; };
FIELD(HashMap<IntNode>,Head,8); FIELD(HashMap<IntNode>,Size,0x10); FIELD(HashMap<IntNode>,Buckets,0x18); FIELD(HashMap<IntNode>,Mask,0x30);
std::uint32_t Hash(std::uint32_t key) {
    const auto n=(key^0xdeadbeefU)&0x7fffffffU;
    const auto bits=(n%0x1f31dU)*0x41a7U-(n/0x1f31dU)*0xb14U;
    return static_cast<std::int32_t>(bits)<0 ? bits+0x7fffffffU : bits;
}
template<class N, class K> N* Find(HashMap<N>& map, K key, bool normalize_null=false) {
    auto& bucket=map.Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(Hash(static_cast<std::uint32_t>(key)))))&map.Mask];
    N* node=bucket.Last;
    if(node==map.Head) return map.Head;
    while(key<node->Key) { if(node==bucket.First) return map.Head; node=node->Prev; }
    if(node->Key<key) return map.Head;
    if(normalize_null && !node) node=map.Head;
    return node;
}
// GameObjectClass fields evidenced by 038290; type mask/rank in GameObjectTypeClass.
struct RankedType { std::uint8_t Pad00[0x1648]; std::uint64_t Mask; std::uint8_t Pad1650[0x10]; std::int32_t Priority; };
FIELD(RankedType,Mask,0x1648); FIELD(RankedType,Priority,0x1660);
struct RankedObject { void* VTable; std::uint8_t Pad08[0xf0]; void* Contained; std::uint8_t Pad100[0x198]; RankedType* Type; std::uint8_t Pad2a0[0x96]; std::int8_t Behavior4; };
FIELD(RankedObject,VTable,0); FIELD(RankedObject,Contained,0xf8); FIELD(RankedObject,Type,0x298); FIELD(RankedObject,Behavior4,0x336);
struct RankedOwner { std::uint8_t Pad00[0x48]; RankedObject** Items; std::int32_t Count; };
FIELD(RankedOwner,Items,0x48); FIELD(RankedOwner,Count,0x50);
// 1a0ab0 indexes these animation records with stride 0x88. Packed tail at +5e.
#pragma pack(push,1)
struct AnimationRecord { game_stl::String Name; std::uint32_t Flags; std::uint32_t Mode; float First[3]; float Second[3]; std::uint16_t Kind; std::uint8_t Pad42[2]; float Third[3]; float Fourth[3]; std::uint16_t Count; std::uint8_t Range[8]; std::uint16_t Tail; };
#pragma pack(pop)
FIELD(AnimationRecord,Name,0); FIELD(AnimationRecord,Flags,0x20); FIELD(AnimationRecord,Mode,0x24); FIELD(AnimationRecord,First,0x28); FIELD(AnimationRecord,Second,0x34); FIELD(AnimationRecord,Kind,0x40); FIELD(AnimationRecord,Third,0x44); FIELD(AnimationRecord,Fourth,0x50); FIELD(AnimationRecord,Count,0x5c); FIELD(AnimationRecord,Range,0x5e); FIELD(AnimationRecord,Tail,0x66);
// Texture-backed GUI inspection record; TextureClass created at 10ab40 via 271bb0.
struct TreeHead { TreeHead* Left; TreeHead* Parent; TreeHead* Right; std::uint16_t Flags; std::uint8_t Unknown1a[0x1e]; };
FIELD(TreeHead,Left,0); FIELD(TreeHead,Parent,8); FIELD(TreeHead,Right,0x10); FIELD(TreeHead,Flags,0x18); static_assert(sizeof(TreeHead)==0x38);
struct Tree { TreeHead* Head; std::uint64_t Size; };
struct InspectRecord { void* Object; game_stl::WString Name; void* Texture; std::uint32_t Values[5]; std::uint8_t Pad44[4]; game_stl::String Text; std::uint32_t Value68; std::uint8_t Pad6c[4]; game_stl::String Text70; std::uint32_t Value90; std::uint8_t Pad94[4]; game_stl::String Text98; std::uint32_t ValueB8; std::uint8_t PadBc[4]; game_stl::Vector<void*> Pointers; game_stl::Vector<game_stl::String> TextVectors[2]; Tree Trees[4]; game_stl::Vector<std::uint64_t> Vectors[4]; };
FIELD(InspectRecord,Object,0); FIELD(InspectRecord,Name,8); FIELD(InspectRecord,Texture,0x28); FIELD(InspectRecord,Values,0x30); FIELD(InspectRecord,Text,0x48); FIELD(InspectRecord,Value68,0x68); FIELD(InspectRecord,Text70,0x70); FIELD(InspectRecord,Value90,0x90); FIELD(InspectRecord,Text98,0x98); FIELD(InspectRecord,ValueB8,0xb8); FIELD(InspectRecord,Pointers,0xc0); FIELD(InspectRecord,TextVectors,0xd8); FIELD(InspectRecord,Trees,0x108); FIELD(InspectRecord,Vectors,0x148); static_assert(sizeof(InspectRecord)==0x1a8);
void Move_String(game_stl::String& to, game_stl::String& from) { to.Pointer=nullptr;to.Size=0;to.Capacity=0; std::memcpy(&to,&from,0x20);from.Size=0;from.Capacity=15;from.Buffer[0]=0; }
template<class T> void Move_Vector(game_stl::Vector<T>& to,game_stl::Vector<T>& from) { auto first=from.First;auto last=from.Last;auto end=from.End;from.End=nullptr;from.Last=nullptr;from.First=nullptr;to.First=first;to.Last=last;to.End=end; }
void Move_Tree(Tree& to,Tree& from) { to.Head=nullptr;to.Size=0;auto* head=static_cast<TreeHead*>(game_stl::Game_New(0x38));head->Left=head;head->Parent=head;head->Right=head;head->Flags=0x101;to.Head=head;to.Head=from.Head;from.Head=head;auto size=from.Size;from.Size=to.Size;to.Size=size; }
// Pixel lock record resembles D3DLOCKED_RECT; receiver is the image owner at +470.
struct PixelLock { std::uint32_t Pitch; std::uint32_t Pad04; std::uint8_t* Bits; };
FIELD(PixelLock,Pitch,0); FIELD(PixelLock,Bits,8);
struct PixelOwner { std::uint8_t Pad00[0x60]; float Left,Bottom,Right,Top; std::uint8_t Pad70[0x78]; std::int32_t Width,Height; std::uint8_t PadF0[0x380]; PixelLock* Lock; std::uint8_t Pad478[0x48]; std::uint8_t Flip; };
FIELD(PixelOwner,Left,0x60); FIELD(PixelOwner,Bottom,0x64); FIELD(PixelOwner,Right,0x68); FIELD(PixelOwner,Top,0x6c); FIELD(PixelOwner,Width,0xe8); FIELD(PixelOwner,Height,0xec); FIELD(PixelOwner,Lock,0x470); FIELD(PixelOwner,Flip,0x4c0);
void Write_Pixel(PixelLock* lock,std::uint32_t xbytes,std::uint32_t y,std::uint32_t color) { const std::uint32_t offset=y*lock->Pitch+xbytes; std::memcpy(lock->Bits+offset,&color,4); }
// PlayerClass: owner index +4c, exclusion flags +370, tactical ranges +3a0.
struct Player { std::uint8_t Pad00[0x4c]; std::int32_t Index; std::uint8_t Pad50[0x12]; std::uint8_t Flag62; std::uint8_t Pad63[0x30d]; std::int32_t* Excluded; std::uint8_t Pad378[0x28]; void* Ranges; };
FIELD(Player,Index,0x4c); FIELD(Player,Flag62,0x62); FIELD(Player,Excluded,0x370); FIELD(Player,Ranges,0x3a0);
struct ObjectOwner { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0xa4]; void* Data; std::uint8_t Pad108[0x286]; std::int8_t Flag38e; std::uint8_t Pad38f[5]; std::int8_t Flag394; };
FIELD(ObjectOwner,Owner,0x58); FIELD(ObjectOwner,Data,0x100); FIELD(ObjectOwner,Flag38e,0x38e); FIELD(ObjectOwner,Flag394,0x394);
struct QueryList { std::uint8_t Pad00[8]; void** Items; std::int32_t Count; };
FIELD(QueryList,Items,8); FIELD(QueryList,Count,0x10);
struct OwnerCache { std::uint32_t Unknown; std::int32_t Owner; };
FIELD(OwnerCache,Owner,4);
struct ModeObjects { std::uint8_t Pad00[0x18]; void* Objects; };
FIELD(ModeObjects,Objects,0x18);
std::int32_t Player_Count() { const auto* v=::players::Primary_Field<game_stl::Vector<void*>>();return static_cast<std::int32_t>(v->Last-v->First); }
// Boolean property map value: list of bool, optional lower and upper clamps.
struct PropertyNode {
    PropertyNode* Next; PropertyNode* Prev; std::int32_t Key; std::uint32_t Pad14;
    engine::calculation::ByteCalculation Value;
};
FIELD(PropertyNode,Next,0); FIELD(PropertyNode,Prev,8); FIELD(PropertyNode,Key,0x10); FIELD(PropertyNode,Value,0x18);
struct PropertyData { std::uint8_t Pad00[0xa0]; HashMap<PropertyNode> Properties; };
FIELD(PropertyData,Properties,0xa0);
struct PropertyType { std::uint8_t Pad00[0x38]; std::int32_t Key; std::uint8_t Pad3c[0x12c]; std::uint8_t Filter; };
FIELD(PropertyType,Key,0x38); FIELD(PropertyType,Filter,0x168);
// Perception evaluation context and manager map, as used by 4dd1d0.
struct EvalContext { std::uint8_t Pad00[0x58]; void* Local; std::int32_t* Current; std::int32_t* End; };
FIELD(EvalContext,Local,0x58); FIELD(EvalContext,Current,0x60); FIELD(EvalContext,End,0x68);
struct EvalManager { std::uint8_t Pad00[0x38]; HashMap<IntNode> Evaluators; };
FIELD(EvalManager,Evaluators,0x38);
struct CollisionNode { CollisionNode* Next; CollisionNode* Prev; std::int32_t Key; std::uint32_t Pad14; game_stl::Vector<std::uint32_t> Ids; };
FIELD(CollisionNode,Next,0); FIELD(CollisionNode,Prev,8); FIELD(CollisionNode,Key,0x10); FIELD(CollisionNode,Ids,0x18);
struct CollisionSystem { std::uint8_t Pad00[0x78]; HashMap<CollisionNode> Objects; };
FIELD(CollisionSystem,Objects,0x78);
struct CollisionObject { std::uint8_t Pad00[0x50]; std::int32_t Id; };
FIELD(CollisionObject,Id,0x50);
// InstantiatedGoalClass: ctor 691710 sets +48, 353f30 sets manager +88.
struct Goal { std::uint8_t Pad00[0x48]; std::uint64_t* Key; std::uint8_t Pad50[0x38]; void* Manager; };
FIELD(Goal,Key,0x48); FIELD(Goal,Manager,0x88);
using GoalNode=HashNode<std::uint64_t,Goal*>;
using GroupNode=HashNode<std::uint64_t,HashMap<GoalNode>*>;
FIELD(GoalNode,Next,0); FIELD(GoalNode,Prev,8); FIELD(GoalNode,Key,0x10); FIELD(GoalNode,Value,0x18);
FIELD(GroupNode,Next,0); FIELD(GroupNode,Value,0x18);
#undef FIELD
}

namespace leaf {
void* Select_Minimum_Ranked_OK(void* self,std::uint8_t contained) {
    auto* owner=static_cast<RankedOwner*>(self);if(owner->Count==0)return nullptr;
    void* best=nullptr;std::int32_t rank=-1,priority=-1;
    for(std::int32_t i=0;i<owner->Count;++i) {
        auto* object=owner->Items[i];void* candidate=nullptr;std::int32_t r=-1,p=-1;
        if(object->Behavior4==-1) {
            if(object->Type->Mask) {
                const auto q=object->Type->Priority;const auto hit=Find_First_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(),object->Type->Mask);
                if(hit>=0 && (rank==-1 || hit<rank || priority==-1 || q<priority)) { if(rank==-1 || hit<rank)rank=hit;best=object;priority=q; }
            }
            if(contained==1 && object->Contained) candidate=Select_Minimum_Ranked_Object_CQ(object->Contained,&r,&p);
        } else if(contained==1) {
            // GameObjectClass primary slot 2, 140395ac0: (this,int32) -> behavior pointer.
            void* behavior=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,4);
            if(behavior) candidate=reimpl::original<void*(*)(void*,void*,std::int32_t*,std::int32_t*,std::uint8_t)>(0x1404327c0)(behavior,object,&r,&p,1);
        }
        if(candidate && (rank==-1 || r<rank || priority==-1 || p<priority)) { if(rank==-1 || r<rank)rank=r;best=candidate;priority=p; }
    }
    return best;
}
REIMPL_REPLACE(0x140038290,leaf::Select_Minimum_Ranked_OK);

void* Move_Inspection_Record_OK(void* self,void* source) {
    auto* d=static_cast<InspectRecord*>(self);auto* s=static_cast<InspectRecord*>(source);
    d->Object=s->Object;d->Name.Pointer=nullptr;d->Name.Size=0;d->Name.Capacity=0;std::memcpy(&d->Name,&s->Name,0x20);s->Name.Size=0;s->Name.Capacity=7;s->Name.Buffer[0]=0;
    d->Texture=s->Texture;
    // TextureClass slot 0, 1401f92b0: uint32 retain(this), no flags.
    if(d->Texture)Slot<std::uint32_t(*)(void*)>(d->Texture,0)(d->Texture);
    for(unsigned i=0;i<5;++i)d->Values[i]=s->Values[i];
    Move_String(d->Text,s->Text);d->Value68=s->Value68;Move_String(d->Text70,s->Text70);d->Value90=s->Value90;Move_String(d->Text98,s->Text98);d->ValueB8=s->ValueB8;
    Move_Vector(d->Pointers,s->Pointers);for(unsigned i=0;i<2;++i)Move_Vector(d->TextVectors[i],s->TextVectors[i]);
    for(unsigned i=0;i<4;++i)Move_Tree(d->Trees[i],s->Trees[i]);
    for(unsigned i=0;i<4;++i)Move_Vector(d->Vectors[i],s->Vectors[i]);
    return self;
}
REIMPL_REPLACE(0x14010e1d0,leaf::Move_Inspection_Record_OK);

void Destroy_Inspection_Record_OK(void* self) {
    auto* s=static_cast<InspectRecord*>(self);
    for(int i=3;i>=0;--i) { auto& v=s->Vectors[i];if(v.First) {game_stl::Deallocate_Bytes(v.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(v.End)-reinterpret_cast<std::uintptr_t>(v.First))&~std::uint64_t{15});v.First=nullptr;v.Last=nullptr;v.End=nullptr;} }
    for(int i=3;i>=0;--i)reimpl::original<void(*)(void*,void*)>(0x14010ca80)(&s->Trees[i],&s->Trees[i]);
    Tidy_Vector_Of_Strings_IY(&s->TextVectors[1]);Tidy_Vector_Of_Strings_IY(&s->TextVectors[0]);
    if(s->Pointers.First)game_stl::Free_Storage(&s->Pointers);
    game_stl::Tidy(&s->Text98);game_stl::Tidy(&s->Text70);game_stl::Tidy(&s->Text);
    // TextureClass slot 1, 1401f92c0: uint32 release(this).
    if(s->Texture)Slot<std::uint32_t(*)(void*)>(s->Texture,1)(s->Texture);
    Tidy_WString_Member_Entry(&s->Name);
}
REIMPL_REPLACE(0x14010ed20,leaf::Destroy_Inspection_Record_OK);

bool Read_Animation_Record_OK(void* self,void* input) {
    auto* s=static_cast<AnimationRecord*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    // Jump table at 1401a1124: IDs 4..17; 11..13 use the default.
    while(reader->Open_Micro_Chunk()) {
        float triple[4]; // original local +20 has 0x10 bytes before next local
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 4:reader->Read_String(reinterpret_cast<std::string*>(&s->Name),nullptr);break;
        case 5:reader->Read(&s->Flags,4,nullptr);break;
        case 6:reader->Read(triple,12,nullptr);s->First[0]=triple[0];s->First[2]=triple[2];s->First[1]=triple[1];break;
        case 7:reader->Read(triple,12,nullptr);s->Second[0]=triple[0];s->Second[2]=triple[2];s->Second[1]=triple[1];break;
        case 8:reader->Read(triple,12,nullptr);s->Third[0]=triple[0];s->Third[2]=triple[2];s->Third[1]=triple[1];break;
        case 9:reader->Read(triple,12,nullptr);s->Fourth[0]=triple[0];s->Fourth[2]=triple[2];s->Fourth[1]=triple[1];break;
        case 10:{std::uint32_t mode=0;reader->Read(&mode,4,nullptr);s->Mode=mode;break;}
        case 14:reader->Read(&s->Kind,2,nullptr);break;
        case 15:reader->Read(&s->Count,2,nullptr);break;
        case 16:reader->Read(&s->Tail,2,nullptr);break;
        case 17:reader->Read(s->Range,8,nullptr);break;
        default:break;
        }
        reader->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x1401a0f40,leaf::Read_Animation_Record_OK);



void Write_Image_Pixel_OK(void* self,const float* point,std::int32_t size,std::uint32_t color) {
    auto* s=static_cast<PixelOwner*>(self);
    using ThreadId=std::uint32_t(*)();
    if((*reimpl::at<ThreadId>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return;
    auto* lock=s->Lock;if(!lock)return;
    float x=(point[0]-s->Left)/(s->Right-s->Left);const float y=(point[1]-s->Bottom)/(s->Top-s->Bottom);float v=1.0f-y;
    if(s->Flip){x=1.0f-x;v=y;}
    const auto ix=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(s->Width)*x));auto iy=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(s->Height)*v));
    if(ix<0 || iy<0 || ix>=s->Width || iy>=s->Height)return;
    const auto xb=static_cast<std::uint32_t>(ix)*4;
    if(size!=2){Write_Pixel(lock,xb,static_cast<std::uint32_t>(iy),color);return;}
    Write_Pixel(lock,xb,static_cast<std::uint32_t>(iy),color);
    if(ix+1<s->Width)Write_Pixel(s->Lock,xb+4,static_cast<std::uint32_t>(iy),color);
    ++iy;if(iy<s->Height)Write_Pixel(s->Lock,xb,static_cast<std::uint32_t>(iy),color);
    if(ix+1<s->Width && iy<s->Height)Write_Pixel(s->Lock,xb+4,static_cast<std::uint32_t>(iy),color);
}
REIMPL_REPLACE(0x14026add0,leaf::Write_Image_Pixel_OK);

std::uint32_t Count_Player_Groups_OK(void* self,void* key,std::uint8_t all) {
    auto* s=static_cast<Player*>(self);std::uint32_t total=0;
    using Count=std::int32_t(*)(void*,void*);
    if(s->Ranges) {
        if(!all)return static_cast<std::uint32_t>(reimpl::original<Count>(0x1404975b0)(s->Ranges,key));
        for(std::int32_t i=0;i<Player_Count();++i) {auto* p=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(p && s->Excluded[p->Index]==0 && p->Ranges)total+=reimpl::original<Count>(0x1404975b0)(p->Ranges,key);}
    } else {
        float origin[4]={}; // +40..+50, last 4 bytes padding
        auto* mode=*engine::modes::Manager_Field<ModeObjects*,0x38>();
        auto* list=static_cast<QueryList*>(Filter_Objects_KX(mode->Objects,6,-1,-1,origin,0.0f,0x7fffffff,-1));
        if(list) {const auto count=list->Count;for(std::int32_t i=0;i<count;++i) {
            void* object=list->Items[i];const auto index=static_cast<OwnerCache*>(Get_Cached_Owner_Value_KR(object))->Owner;
            if(index!=-1 && s->Excluded[index]==0 && (all || index==s->Index)) {
                // GameObjectClass primary slot 2, implementation 140395ac0.
                void* behavior=Slot<void*(*)(void*,std::int32_t)>(object,2)(object,6);
                total+=reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x140401ac0)(behavior,object,reinterpret_cast<std::uint64_t>(key));
            }
        }}
    }
    return total;
}
REIMPL_REPLACE(0x140281ac0,leaf::Count_Player_Groups_OK);

std::uint32_t Query_Related_Player_Flag_OK(void*,void* object,void* owner) {
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 30: galactic 13b7d0 false, land/space 17dc70 true.
    if(!mode->Is_Tactical())return 0;
    auto* o=static_cast<ObjectOwner*>(object);if(!owner)owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner);
    const auto index=static_cast<Player*>(owner)->Index;std::uint8_t result=0;void* manager=engine::modes::Manager_Field<void,0x0>();
    using Flag=bool(*)(void*,std::uint32_t,std::int32_t);
    for(std::int32_t i=0;i<*::players::Primary_Field<std::int32_t, 0x28>();++i) {
        auto* p=(*::players::Primary_Field<Player**, 0x20>())[i];const auto id=p->Index;
        if(id==index || !leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(p),index))continue;
        const bool tactical=leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(manager),mode)!=nullptr;
        if(tactical) {
            if(id!=leaf::Get_Child_Value_4_Or_Minus_One_O(manager) && id!=Lookup_Value08_Or_Minus_One_LE_Entry(manager))continue;
        }
        result=static_cast<std::uint8_t>(::leaf::Lookup_Through_Inner_Value(manager,tactical?11U:18U,id));if(result)continue;
        if(o->Flag394!=-1) {
            result=static_cast<std::uint8_t>(::leaf::Lookup_Through_Inner_Value(manager,tactical?13U:19U,id));
            if(!result)result=static_cast<std::uint8_t>(::leaf::Lookup_Through_Inner_Value(manager,tactical?14U:20U,id));
        } else if(o->Flag38e!=-1)result=static_cast<std::uint8_t>(::leaf::Lookup_Through_Inner_Value(manager,tactical?15U:22U,id));
    }
    return result;
}
REIMPL_REPLACE(0x1402c0340,leaf::Query_Related_Player_Flag_OK);

std::uint8_t Query_Object_Property_OK(void* self,void* object) {
    auto* type=static_cast<PropertyType*>(self);auto* o=static_cast<ObjectOwner*>(object);
    if(!o || !o->Data)return 0; auto* data=static_cast<PropertyData*>(o->Data);
    void* manager=engine::modes::Manager_Field<void,0x0>();
    if(!leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(manager)) && !*events::Scheduled_Field<std::uint8_t,0xbe>() && tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))return 0;
    if(!Is_Unblocked_Tactical_Owner_NA(manager) && type->Filter) {
        void* filter=Find_Ptr_Matching_Value(static_cast<void*>(&engine::resources::Black_Market_Items()),type->Key);
        if(filter) {void* p=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner);if(p && !reimpl::original<bool(*)(void*,void*)>(0x140282070)(p,filter))return 0;}
    }
    auto& map=data->Properties;auto* node=Find(map,type->Key);
    if(node!=map.Head)
        return static_cast<std::uint8_t>(engine::calculation::And_Values(&node->Value));
    void* p=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner);
    if(!p)return 0;
    p=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner);
    const auto result= ::players::Control_Source_Present<std::uint8_t, void*>(p);
    return result==1 && static_cast<Player*>(p)->Flag62==0 ? result : 0;
}
REIMPL_REPLACE(0x14048d5e0,leaf::Query_Object_Property_OK);

std::uintptr_t Evaluate_Next_Token_OK(void* self,void* context,void* output) {
    auto* c=static_cast<EvalContext*>(context);if(c->Current==c->End || *c->Current==-1)return 0;
    const auto token=*c->Current;
    void* evaluator=reinterpret_cast<void*>(engine::ai::Lookup_Perception_Local(c->Local,static_cast<std::uint32_t>(token)));
    if(!evaluator) {
        auto& map=static_cast<EvalManager*>(self)->Evaluators;auto* n=Find(map,token,true);
        if(n==map.Head) {auto& global=*reinterpret_cast<HashMap<IntNode>*>(&engine::ai::Global_Perception_Evaluators());n=Find(global,token);if(n==global.Head)return 0;}
        evaluator=n->Value;if(!evaluator)return 0;
    }
    if(c->Current!=c->End)++c->Current;
    // PerceptualEvaluatorClass primary slot 1 (64d890,64d740,64f3e0,
    // 652040,65a980,65aa20,65abc0,6dee80): this/context/output, RAX forwarded.
    return Slot<std::uintptr_t(*)(void*,void*,void*)>(evaluator,1)(evaluator,context,output);
}
REIMPL_REPLACE(0x1404dd1d0,leaf::Evaluate_Next_Token_OK);

float Minimum_Collision_Speed_OK(void* self,float speed,void* object,std::uint8_t* flag) {
    *flag=0;if(!object)return speed;
    auto& map=static_cast<CollisionSystem*>(self)->Objects;auto* node=Find(map,static_cast<CollisionObject*>(object)->Id,true);if(node==map.Head)return speed;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(node->Ids.Last-node->Ids.First);++i) {
        void* collision=Find_Int_Keyed_Value_JM(self,node->Ids.First[i]);if(!collision)continue;
        // CollisionClass primary slot 8: 5c78e0 (base/stopped/terrain),
        // 680d00 (moving/moving), 684660 (moving/stopped), float(this,object,bool*).
        using Speed=float(*)(void*,void*,std::uint8_t*);
        const float candidate=Slot<Speed>(collision,8)(collision,object,flag);
        // COMISS/JA: unordered comparisons take the second-call path too.
        if(!(candidate>speed))speed=Slot<Speed>(collision,8)(collision,object,flag);
    }
    return speed;
}
REIMPL_REPLACE(0x140509ea0,leaf::Minimum_Collision_Speed_OK);

void Remove_Instantiated_Goal_OK(void* self,void* const* goal_ref) {
    auto* goal=static_cast<Goal*>(*goal_ref);if(!goal)return;
    auto& map=*static_cast<HashMap<GroupNode>*>(self);auto* head=map.Head;const auto key=*goal->Key;
    for(auto* group=head->Next;group!=head;group=group->Next) {
        auto* inner=group->Value;auto* node=Find(*inner,key);
        if(node==inner->Head || node->Value!=goal)continue;
        tiny::Set_Qword_Field<0x88>(node->Value,std::uint64_t{0});
        auto& b=inner->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(Hash(static_cast<std::uint32_t>(node->Key)))))&inner->Mask];
        if(b.Last==node){if(b.First==node)b.First=b.Last=inner->Head;else b.Last=node->Prev;}else if(b.First==node)b.First=node->Next;
        --inner->Size;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;
        // InstantiatedGoalClass primary slot 1, 1401f92c0: release(this), ctor 691710.
        if(node->Value)Slot<std::uint32_t(*)(void*)>(node->Value,1)(node->Value);
        game_stl::Game_Delete(node,0x20);return;
    }
}
REIMPL_REPLACE(0x1407225d0,leaf::Remove_Instantiated_Goal_OK);
}
