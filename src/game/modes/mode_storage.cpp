#include "game/visibility/world_masks.hpp"
#include "mode_storage.hpp"
#include "mode_vectors.hpp"
#include "mode_resource_cleanup.hpp"
#include "hero_clash.hpp"
#include "game/foundation/memory.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstring>
namespace engine::modes {
namespace {
struct ModeHashFull {
    std::uint8_t Enabled; std::uint8_t Pad01[3]; float Load_Factor;
    void* Head; std::uint64_t Size; game_stl::Vector<void*> Buckets;
    std::uint64_t Mask,Maximum_Index;
};
static_assert(sizeof(ModeHashFull)==0x40);
static_assert(offsetof(ModeHashFull,Enabled)==0);
static_assert(offsetof(ModeHashFull,Load_Factor)==4);
static_assert(offsetof(ModeHashFull,Head)==8);
static_assert(offsetof(ModeHashFull,Size)==0x10);
static_assert(offsetof(ModeHashFull,Buckets)==0x18);
static_assert(offsetof(ModeHashFull,Mask)==0x30);
static_assert(offsetof(ModeHashFull,Maximum_Index)==0x38);
struct ModeVector3 { float X,Y,Z; };
static_assert(sizeof(ModeVector3)==12);
struct GameModeState {
    void* Vtable; std::int64_t ID; std::uint32_t State; float Speed;
    void* Managers[7]; game_stl::String Name,Filename;
    std::uint64_t Flags; std::uint16_t Flags98; std::uint8_t Active,Padding9B;
    std::uint32_t Counter; game_stl::String Map,Campaign;
    void* Resources[4]; ModeHashFull HashA;
    DynamicVectorClass<void*> Delayed_Events;
    DynamicVectorClass<void*> Objectives; std::uint32_t Objective_Mode; std::uint32_t Pad174;
    std::uint64_t Objective_State; std::uint8_t Pad180[8]; std::uint8_t Flag188; std::uint8_t Pad189[7];
    std::uint32_t Count190; std::uint32_t Pad194; void* Pointers198[4];
    DynamicVectorClass<int> Indices; std::int32_t Invalid_Index,Invalid_Index2; // 1d0,1d4
    DynamicVectorClass<DynamicVectorClass<void*>> Object_Groups; void* Placement; // 1f0: 0x14035e4c0/0x14035f790 read it as a pointer
    std::int32_t Selection_Index; std::uint32_t Pad1FC; void* Pointers200[5];
    float Width,Height,ScaleX,ScaleY; ModeHashFull HashB;
    std::uint8_t Flag278; std::uint8_t Pad279[7]; DynamicVectorClass<ModeVector3> Positions;
    void* Pointers298[3]; std::uint8_t Flag2B0; std::uint8_t Pad2B1[3];
    std::uint32_t Invalid_Fields[4]; std::uint32_t Mask,Invalid2C8,Flags2CC;
    std::uint16_t Flags2D0; std::uint8_t Pad2D2[2]; std::uint32_t Count2D4;
    void* Pointer2D8; game_stl::String TextA,TextB;
};
static_assert(offsetof(GameModeState,Vtable)==0x0);
static_assert(offsetof(GameModeState,ID)==0x8);
static_assert(offsetof(GameModeState,State)==0x10);
static_assert(offsetof(GameModeState,Speed)==0x14);
static_assert(offsetof(GameModeState,Managers)==0x18);
static_assert(offsetof(GameModeState,Name)==0x50);
static_assert(offsetof(GameModeState,Filename)==0x70);
static_assert(offsetof(GameModeState,Flags)==0x90);
static_assert(offsetof(GameModeState,Flags98)==0x98);
static_assert(offsetof(GameModeState,Active)==0x9a);
static_assert(offsetof(GameModeState,Counter)==0x9c);
static_assert(offsetof(GameModeState,Map)==0xa0);
static_assert(offsetof(GameModeState,Campaign)==0xc0);
static_assert(offsetof(GameModeState,Resources)==0xe0);
static_assert(offsetof(GameModeState,HashA)==0x100);
static_assert(offsetof(GameModeState,Delayed_Events)==0x140);
static_assert(offsetof(GameModeState,Objectives)==0x158);
static_assert(offsetof(GameModeState,Objective_Mode)==0x170);
static_assert(offsetof(GameModeState,Objective_State)==0x178);
static_assert(offsetof(GameModeState,Flag188)==0x188);
static_assert(offsetof(GameModeState,Count190)==0x190);
static_assert(offsetof(GameModeState,Pointers198)==0x198);
static_assert(offsetof(GameModeState,Indices)==0x1b8);
static_assert(offsetof(GameModeState,Invalid_Index)==0x1d0);
static_assert(offsetof(GameModeState,Invalid_Index2)==0x1d4);
static_assert(offsetof(GameModeState,Object_Groups)==0x1d8);
static_assert(offsetof(GameModeState,Placement)==0x1f0);
static_assert(offsetof(GameModeState,Selection_Index)==0x1f8);
static_assert(offsetof(GameModeState,Pointers200)==0x200);
static_assert(offsetof(GameModeState,Width)==0x228);
static_assert(offsetof(GameModeState,Height)==0x22c);
static_assert(offsetof(GameModeState,ScaleX)==0x230);
static_assert(offsetof(GameModeState,ScaleY)==0x234);
static_assert(offsetof(GameModeState,HashB)==0x238);
static_assert(offsetof(GameModeState,Flag278)==0x278);
static_assert(offsetof(GameModeState,Positions)==0x280);
static_assert(offsetof(GameModeState,Pointers298)==0x298);
static_assert(offsetof(GameModeState,Flag2B0)==0x2b0);
static_assert(offsetof(GameModeState,Invalid_Fields)==0x2b4);
static_assert(offsetof(GameModeState,Mask)==0x2c4);
static_assert(offsetof(GameModeState,Invalid2C8)==0x2c8);
static_assert(offsetof(GameModeState,Flags2CC)==0x2cc);
static_assert(offsetof(GameModeState,Flags2D0)==0x2d0);
static_assert(offsetof(GameModeState,Count2D4)==0x2d4);
static_assert(offsetof(GameModeState,Pointer2D8)==0x2d8);
static_assert(offsetof(GameModeState,TextA)==0x2e0);
static_assert(offsetof(GameModeState,TextB)==0x300);

struct ModeSentinel { ModeSentinel* Next; ModeSentinel* Previous; };
static_assert(offsetof(ModeSentinel,Next)==0);
static_assert(offsetof(ModeSentinel,Previous)==8);
void Empty_Mode_String(game_stl::String* text) {
    text->Pointer=nullptr; text->Size=0; text->Capacity=15;
}
struct GameModeRO {
    void* Vtable; std::uint8_t pad08[0x20]; std::uint64_t State28,State30,State38,State40;
    std::uint8_t pad48[8]; game_stl::String Text50,Text70; void* Ref90;
    std::uint8_t pad98[4]; std::int32_t Handle; std::uint8_t Story[0xf0];
    std::int32_t RecordCount; std::uint8_t pad194[4]; void** Records; void* Grid;
    std::uint8_t pad1a8[8]; void* Buffer; std::uint8_t IntVector[0x20]; std::uint8_t NestedVector[0x18];
    void* Setup; std::uint8_t pad1f8[0x10]; game_stl::Vector<std::uint8_t> Pairs;
    std::uint8_t pad220[0x18]; std::uint8_t Map[0x48]; std::uint8_t Vector[0x18];
    std::uint64_t State298; std::uint8_t pad2a0[0x10]; std::uint8_t Active; std::uint8_t pad2b1[3];
    std::uint32_t IdA,IdB; std::uint8_t pad2bc[0x24]; game_stl::String Text2e0,Text300;
};
static_assert(offsetof(GameModeRO,State28)==0x28); static_assert(offsetof(GameModeRO,State30)==0x30); static_assert(offsetof(GameModeRO,State38)==0x38); static_assert(offsetof(GameModeRO,State40)==0x40);
static_assert(offsetof(GameModeRO,Text50)==0x50); static_assert(offsetof(GameModeRO,Text70)==0x70); static_assert(offsetof(GameModeRO,Ref90)==0x90); static_assert(offsetof(GameModeRO,Handle)==0x9c);
static_assert(offsetof(GameModeRO,Story)==0xa0); static_assert(offsetof(GameModeRO,RecordCount)==0x190); static_assert(offsetof(GameModeRO,Records)==0x198); static_assert(offsetof(GameModeRO,Grid)==0x1a0);
static_assert(offsetof(GameModeRO,Buffer)==0x1b0); static_assert(offsetof(GameModeRO,IntVector)==0x1b8); static_assert(offsetof(GameModeRO,NestedVector)==0x1d8); static_assert(offsetof(GameModeRO,Setup)==0x1f0);
static_assert(offsetof(GameModeRO,Pairs)==0x208); static_assert(offsetof(GameModeRO,Map)==0x238); static_assert(offsetof(GameModeRO,Vector)==0x280); static_assert(offsetof(GameModeRO,State298)==0x298);
static_assert(offsetof(GameModeRO,Active)==0x2b0); static_assert(offsetof(GameModeRO,IdA)==0x2b4); static_assert(offsetof(GameModeRO,IdB)==0x2b8);
static_assert(offsetof(GameModeRO,Text2e0)==0x2e0); static_assert(offsetof(GameModeRO,Text300)==0x300); static_assert(sizeof(GameModeRO)==0x320);
struct RefSubobjectRO { void* Vtable; };
struct SetupRO { std::uint8_t pad00[0x10]; RefSubobjectRO Reference; }; static_assert(offsetof(SetupRO,Reference)==0x10);


void Destroy_Hash(void* self,unsigned nodeBytes){
    auto& h=*static_cast<ModeHashFull*>(self);
    const auto bytes=(reinterpret_cast<std::uintptr_t>(h.Buckets.Last)-reinterpret_cast<std::uintptr_t>(h.Buckets.First))&~std::uint64_t{7};
    game_stl::Deallocate_Bytes(h.Buckets.First,bytes);h.Buckets={};
    auto* head=static_cast<ModeSentinel*>(h.Head);head->Previous->Next=nullptr;
    for(auto* n=head->Next;n;){auto* next=n->Next;foundation::Deallocate_Sized(n,nodeBytes);n=next;}
    foundation::Deallocate_Sized(head,nodeBytes);
}
void Construct_Hash(void* self,unsigned nodeBytes){
    auto& h=*static_cast<ModeHashFull*>(self);h.Enabled=0;h.Load_Factor=0;h.Head=nullptr;h.Size=0;
    auto* head=static_cast<ModeSentinel*>(foundation::Allocate(nodeBytes));head->Next=head;head->Previous=head;h.Head=head;
    h.Buckets={};h.Mask=7;h.Maximum_Index=8;h.Load_Factor=1;
    try{auto** buckets=static_cast<void**>(foundation::Allocate(128));for(unsigned i=0;i<16;++i)buckets[i]=head;h.Buckets={buckets,buckets+16,buckets+16};}
    catch(...){foundation::Deallocate_Sized(head,nodeBytes);h.Head=nullptr;throw;}
}
void Discard_Base_Construction(void* self){
    // No runtime callbacks/global cleanup on constructor rollback. Only the five
    // resources just constructed belong to this unpublished base object.
    auto& m=*static_cast<GameModeState*>(self);Destroy_Positions(&m.Positions);Destroy_Hash(&m.HashB,24);Destroy_Hash(&m.HashA,32);
}
}
void* Construct_Base_Mode_Storage(void* self,const void* base_table) {
    auto* m=static_cast<GameModeState*>(self);
    bool hashA=false,hashB=false;
    try {
    Empty_Mode_String(&m->Name); Empty_Mode_String(&m->Filename);
    m->Vtable=const_cast<void*>(base_table);
    m->State=0; m->Speed=1.0f;
    for(auto& manager:m->Managers) manager=nullptr;
    m->ID=-1; m->Flags=0; m->Flags98=0; m->Active=1;
    m->Counter=0;
    Empty_Mode_String(&m->Map); Empty_Mode_String(&m->Campaign);
    for(auto& resource:m->Resources) resource=nullptr;
    Construct_Hash(&m->HashA,32);hashA=true;
    engine::modes::Install_Vector_Table(&m->Delayed_Events,engine::modes::Vector_Kind::Delayed_Events);
    m->Delayed_Events.Vector=nullptr; m->Delayed_Events.ActiveCount=0; m->Delayed_Events.VectorMax=0; m->Delayed_Events.IsAllocated=0;
    engine::modes::Install_Vector_Table(&m->Objectives,engine::modes::Vector_Kind::Objectives);
    m->Objectives.Vector=nullptr; m->Objectives.ActiveCount=0; m->Objectives.VectorMax=0; m->Objectives.IsAllocated=0;
    m->Objective_Mode=1; m->Objective_State=0; m->Flag188=0;
    engine::modes::Install_Vector_Table(&m->Indices,engine::modes::Vector_Kind::Indices);
    m->Indices.Vector=nullptr; m->Indices.ActiveCount=0; m->Indices.VectorMax=0; m->Indices.IsAllocated=-1;
    m->Invalid_Index=-1; m->Invalid_Index2=-1; m->Count190=0;
    for(auto& pointer:m->Pointers198) pointer=nullptr;
    engine::modes::Install_Vector_Table(&m->Object_Groups,engine::modes::Vector_Kind::Object_Groups);
    m->Object_Groups.Vector=nullptr; m->Object_Groups.ActiveCount=0; m->Object_Groups.VectorMax=0; m->Object_Groups.IsAllocated=0;
    m->Placement=nullptr; m->Selection_Index=-1;
    for(auto& pointer:m->Pointers200) pointer=nullptr;
    m->Width=10000.0f; m->Height=10000.0f; m->ScaleX=1.0f; m->ScaleY=1.0f;
    Construct_Hash(&m->HashB,24);hashB=true;
    m->Flag278=0; engine::modes::Install_Vector_Table(&m->Positions,engine::modes::Vector_Kind::Positions);
    m->Positions.Vector=nullptr; m->Positions.ActiveCount=0; m->Positions.VectorMax=0; m->Positions.IsAllocated=0;
    for(auto& pointer:m->Pointers298) pointer=nullptr;
    m->Flag2B0=0; for(auto& field:m->Invalid_Fields) field=0xffffffffu;
    m->Mask=0x3fffff; m->Invalid2C8=0xffffffffu; m->Flags2CC=0x1000000; m->Flags2D0=0;
    m->Count2D4=0; m->Pointer2D8=nullptr; Empty_Mode_String(&m->TextA); Empty_Mode_String(&m->TextB);
    const auto count=::players::kPlayerCapacity;
    if constexpr(::players::kPlayerCapacity!=0) {
        const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        const auto bytes=n>UINT64_MAX/12?UINT64_MAX:n*12;
        // Positions hold Vector3 records, not the style records used elsewhere.
        m->Positions.Vector=static_cast<ModeVector3*>(foundation::Allocate(bytes));
        m->Positions.VectorMax=count;
    }
    m->Positions.ActiveCount=m->Positions.VectorMax;
    auto* positions=m->Positions.Vector;
    for(std::int32_t i=0;i<m->Positions.ActiveCount;++i) { positions[i].X=0; positions[i].Y=0; positions[i].Z=0; }
    return self;
    }catch(...){if(hashB)Destroy_Hash(&m->HashB,24);if(hashA)Destroy_Hash(&m->HashA,32);throw;}
}

void Destroy_Base_Mode_Storage(void* self,const void* base_table) {
    auto* mode=static_cast<GameModeRO*>(self); mode->State28=0; mode->Vtable=const_cast<void*>(base_table);
    mode->State30=0; mode->State38=0; mode->State40=0; mode->State298=0;
    engine::visibility::Release_World_Masks(mode->RecordCount,mode->Records);
    if(mode->Buffer) { game_stl::Game_Delete(mode->Buffer,0); mode->Buffer=nullptr; }
    if(mode->Grid) {
        void* grid=mode->Grid; engine::modes::Release_Fow_Grid_Resources(grid);
        game_stl::Game_Delete(grid,0x1390); mode->Grid=nullptr;
    }
    leaf::Clear_Tactical_Perception_Grid_MG(0); mode->Active=0; mode->IdA=0xffffffffu; mode->IdB=0xffffffffu;
    game_stl::Tidy(&mode->Text300); game_stl::Tidy(&mode->Text2e0);
    engine::modes::Destroy_Positions(mode->Vector);
    Destroy_Hash(mode->Map,24);
    if(mode->Pairs.First) {
        const auto bytes=(reinterpret_cast<std::uintptr_t>(mode->Pairs.End)-reinterpret_cast<std::uintptr_t>(mode->Pairs.First))&~std::uint64_t{15};
        game_stl::Deallocate_Bytes(mode->Pairs.First,bytes); mode->Pairs.First=nullptr; mode->Pairs.Last=nullptr; mode->Pairs.End=nullptr;
    }
    if(mode->Setup) {
        auto* reference=&static_cast<SetupRO*>(mode->Setup)->Reference;
        // signature from call site 14035afbe: RCX setup+0x10, slot 1; result unused.
        (*reinterpret_cast<void(***)(void*)>(reference))[1](reference);
    }
    engine::modes::Destroy_Object_Groups(mode->NestedVector);
    engine::modes::Destroy_Indices(mode->IntVector); leaf::Destroy_Story_Members_MZ(mode->Story);
    mode->Handle=-1;
    if(mode->Ref90) {
        // signature from call site 14035b00a: RCX reference only, slot 1; result unused.
        (*static_cast<void(***)(void*)>(mode->Ref90))[1](mode->Ref90);
    }
    game_stl::Tidy(&mode->Text70); game_stl::Tidy(&mode->Text50);
}

namespace {
template<class T>T& Field(void* self,unsigned offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);}
}
void* Construct_Land_Mode_Storage(void* self,const void* base_table,const void* land_table){
    Construct_Base_Mode_Storage(self,base_table);bool collections=false,regions=false;
    try{
        Field<const void*>(self,0)=land_table;
        Field<game_stl::Vector<void*>>(self,0x328)={};Field<std::uint32_t>(self,0x340)=0;
        Construct_Hash(&Field<ModeHashFull>(self,0x348),32);collections=true;
        Field<void*>(self,0x388)=nullptr;Field<void*>(self,0x390)=nullptr;
        // The first tracking::Replace must see an empty waypoint owner,
        // including when a previous mode used this allocation.
        Field<void*>(self,0x398)=nullptr;
        Field<game_stl::Vector<void*>>(self,0x3a0)={};
        Construct_Hash(&Field<ModeHashFull>(self,0x3b8),24);regions=true;
        Construct_Hero_Clash_Manager(&Field<std::byte>(self,0x3f8));Field<std::uint64_t>(self,0x410)=0;return self;
    }catch(...){if(regions)Destroy_Hash(&Field<ModeHashFull>(self,0x3b8),24);if(collections)Destroy_Hash(&Field<ModeHashFull>(self,0x348),32);Discard_Base_Construction(self);throw;}
}
void* Construct_Space_Mode_Storage(void* self,const void* base_table,const void* space_table){
    Construct_Base_Mode_Storage(self,base_table);
    try{
        Field<const void*>(self,0)=space_table;Field<game_stl::Vector<void*>>(self,0x320)={};
        Construct_Hash(&Field<ModeHashFull>(self,0x340),32);
    }catch(...){Discard_Base_Construction(self);throw;}
    Field<std::uint64_t>(self,0x380)=0;Field<std::uint64_t>(self,0x388)=0;Field<std::uint64_t>(self,0x3c0)=0;
    for(unsigned i=0;i<3;++i){Field<float>(self,0x390+4*i)=0;Field<float>(self,0x39c+4*i)=5000;Field<float>(self,0x3a8+4*i)=0;Field<float>(self,0x3b4+4*i)=i==2?5000.0f:4600.0f;}
    return self;
}
void Destroy_Land_Mode_Collections(void* self){
    leaf::HeroClashManagerClass_Destroy_MT(&Field<std::byte>(self,0x3f8));
    Destroy_Hash(&Field<ModeHashFull>(self,0x3b8),24);
    auto& refs=Field<game_stl::Vector<void*>>(self,0x3a0);
    if(refs.First){auto* end=refs.Last;for(auto* it=refs.First;it!=end;++it)if(*it)(*static_cast<void(***)(void*)>(*it))[1](*it);game_stl::Free_Storage(&refs);}
    Destroy_Hash(&Field<ModeHashFull>(self,0x348),32);
}
void Destroy_Space_Mode_Collections(void* self){Destroy_Hash(&Field<ModeHashFull>(self,0x340),32);}
}
