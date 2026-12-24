#include "game/render/mesh_additive.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/event_runtime.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
// Recovery group ph. Names are descriptive where the original name is unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include <cmath>
#include <windows.h>
#include <intrin.h>
#include <immintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
template<class Fn> Fn SlotPH(void* self,std::size_t slot) { return (*static_cast<Fn**>(self))[slot]; }
// DynamicVectorClass header, evidenced by the two capacity setters.
template<class T> struct VectorPH { void* VTable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(VectorPH<void*>, VTable)==0);
static_assert(offsetof(VectorPH<void*>, Data)==8);
static_assert(offsetof(VectorPH<void*>, Count)==0x10);
static_assert(offsetof(VectorPH<void*>, CapacityFlags)==0x14);
struct Record16PH { std::uint32_t Words[4]; };
static_assert(sizeof(Record16PH)==16);
// Registered text and its associated qword, assigned by 0x1404c4940.
struct TextPairPH { char* Text; std::uint64_t Value; };
static_assert(sizeof(TextPairPH)==16);
static_assert(offsetof(TextPairPH,Text)==0);
static_assert(offsetof(TextPairPH,Value)==8);
std::int32_t CapacityPH(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
HANDLE HeapPH() { return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Resize_PH(void* old,std::uint64_t bytes) {
    const auto heap=HeapPH();
    if(old) return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes);
    return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes);
}
template<class T> void Free_Vector_PH(VectorPH<T>* vector) {
    if(!vector->Data) return;
    if(vector->CapacityFlags&0x80000000u)
        (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(HeapPH(),0,vector->Data);
    else reimpl::call<void>(0x140769c94,vector->Data);
    vector->CapacityFlags&=0x80000000u;
    vector->Data=nullptr;
    vector->Count=0;
}
template<class T,bool Cookie> T* Allocate_PH(std::uint64_t count) {
    constexpr auto max=std::numeric_limits<std::uint64_t>::max();
    auto bytes=count>max/sizeof(T)?max:count*sizeof(T);
    if constexpr(Cookie) bytes=bytes>max-8?max:bytes+8;
    void* memory=reimpl::call<void*>(0x140769c9c,bytes);
    if constexpr(Cookie) {
        if(!memory) return nullptr;
        auto* header=static_cast<std::uint64_t*>(memory);
        *header=count;
        auto* data=reinterpret_cast<T*>(header+1);
        for(std::uint64_t i=0;i<count;++i) data[i]={};
        return data;
    } else return static_cast<T*>(memory);
}
// StoryEventClass, vtable 0x14086d270: destructor member addresses.
struct StoryEventPH {
    void* VTable;
    std::uint8_t Pad08[0x10];
    game_stl::String Name;
    std::uint8_t Pad38[0x18];
    game_stl::String Parameters[14];
    game_stl::Vector<game_stl::String> Strings;
    std::uint8_t Pad228[8];
    game_stl::String Text230;
    std::uint8_t Pad250[8];
    game_stl::String Text258,Text278,Text298;
    std::uint8_t Pad2b8[8];
    game_stl::Vector<game_stl::WString> Records2c0;
    std::uint8_t Pad2d8[8];
    game_stl::String Text2e0;
    std::uint8_t Pad300[0x10];
    VectorPH<void*> Nested310,Nested328,Events340;
};
static_assert(offsetof(StoryEventPH,VTable)==0);
static_assert(offsetof(StoryEventPH,Name)==0x18);
static_assert(offsetof(StoryEventPH,Parameters)==0x50);
static_assert(offsetof(StoryEventPH,Strings)==0x210);
static_assert(offsetof(StoryEventPH,Text230)==0x230);
static_assert(offsetof(StoryEventPH,Text258)==0x258);
static_assert(offsetof(StoryEventPH,Text278)==0x278);
static_assert(offsetof(StoryEventPH,Text298)==0x298);
static_assert(offsetof(StoryEventPH,Records2c0)==0x2c0);
static_assert(offsetof(StoryEventPH,Text2e0)==0x2e0);
static_assert(offsetof(StoryEventPH,Nested310)==0x310);
static_assert(offsetof(StoryEventPH,Nested328)==0x328);
static_assert(offsetof(StoryEventPH,Events340)==0x340);
// Building queue records: 24-byte production entry and 16-byte secondary entry.
struct BuildingRecordPH { std::uint64_t Words[2]; std::int32_t Level,Owner; };
static_assert(sizeof(BuildingRecordPH)==24);
static_assert(offsetof(BuildingRecordPH,Level)==16);
static_assert(offsetof(BuildingRecordPH,Owner)==20);
struct SecondaryRecordPH { std::uint64_t Value; std::int32_t Owner; std::uint32_t Other; };
static_assert(sizeof(SecondaryRecordPH)==16);
static_assert(offsetof(SecondaryRecordPH,Owner)==8);
struct BuildingObjectPH { std::uint8_t Pad[0x3a0]; std::uint8_t Flags; };
static_assert(offsetof(BuildingObjectPH,Flags)==0x3a0);
struct BuildingQueuePH {
    std::uint8_t Pad00[8]; VectorPH<BuildingRecordPH> Production;
    VectorPH<SecondaryRecordPH> Secondary;
    std::uint8_t Pad38[0x3c]; std::int32_t Owner;
    std::uint8_t Pad78[0xa8]; std::int32_t State,SelectedOwner;
    void* BuildingType; std::int32_t Level;
    std::uint8_t Pad134[0x1c]; VectorPH<BuildingObjectPH*> Buildings;
};
static_assert(offsetof(BuildingQueuePH,Production)==8);
static_assert(offsetof(BuildingQueuePH,Secondary)==0x20);
static_assert(offsetof(BuildingQueuePH,Owner)==0x74);
static_assert(offsetof(BuildingQueuePH,State)==0x120);
static_assert(offsetof(BuildingQueuePH,SelectedOwner)==0x124);
static_assert(offsetof(BuildingQueuePH,BuildingType)==0x128);
static_assert(offsetof(BuildingQueuePH,Level)==0x130);
static_assert(offsetof(BuildingQueuePH,Buildings)==0x150);
struct PlayerPH { std::uint8_t Pad00[0x48]; std::int32_t Index; std::uint8_t Pad4c[0x1c]; void* Faction; };
static_assert(offsetof(PlayerPH,Index)==0x48);
static_assert(offsetof(PlayerPH,Faction)==0x68);
// Threat grid: the player maps have 24-byte vector records.
struct ThreatGridPH {
    std::uint8_t Pad00[0x28]; game_stl::Vector<float>* Visible;
    std::uint8_t Pad30[0x28]; game_stl::Vector<float>* Hidden;
    std::uint8_t Pad60[0x40]; float OriginX,OriginY;
    std::uint8_t PadA8[8]; std::int32_t Width,Height; float CellWidth,CellHeight;
};
static_assert(offsetof(ThreatGridPH,Visible)==0x28);
static_assert(offsetof(ThreatGridPH,Hidden)==0x58);
static_assert(offsetof(ThreatGridPH,OriginX)==0xa0);
static_assert(offsetof(ThreatGridPH,OriginY)==0xa4);
static_assert(offsetof(ThreatGridPH,Width)==0xb0);
static_assert(offsetof(ThreatGridPH,Height)==0xb4);
static_assert(offsetof(ThreatGridPH,CellWidth)==0xb8);
static_assert(offsetof(ThreatGridPH,CellHeight)==0xbc);
struct ThreadEpochPH { std::uint8_t Pad[0xd4]; std::int32_t Epoch; };
static_assert(offsetof(ThreadEpochPH,Epoch)==0xd4);
// LuaVar pointers held by PerceptionParameterBindingsClass's node values
// (1403ef220 calls LuaVar slot 5 on these same values).
struct BindingNodePH { BindingNodePH* Next; BindingNodePH* Prev; std::uint32_t Key; std::uint32_t Padding; void* Variable; };
struct BindingListPH { BindingNodePH* Head; std::uint64_t Size; };
static_assert(sizeof(BindingNodePH)==0x20);
static_assert(offsetof(BindingNodePH,Next)==0);
static_assert(offsetof(BindingNodePH,Prev)==8);
static_assert(offsetof(BindingNodePH,Key)==0x10);
static_assert(offsetof(BindingNodePH,Variable)==0x18);
static_assert(offsetof(BindingListPH,Head)==0);
static_assert(offsetof(BindingListPH,Size)==8);
// LuaVar's IRefCountClass slots 0/1: RefCountClass 1401f92b0/1401f92c0.
void AddRefPH(void* variable) { SlotPH<std::uint32_t(*)(void*)>(variable,0)(variable); }
void ReleasePH(void* variable) { SlotPH<std::uint32_t(*)(void*)>(variable,1)(variable); }
// StorySubPlotClass: 61 event vectors start at +0x58 (52e220).
struct StoryPlotPH { std::uint8_t Pad[0x58]; VectorPH<StoryEventPH*> Events[61]; };
static_assert(offsetof(StoryPlotPH,Events)==0x58);
struct StoryFlagsPH { void* VTable; std::uint8_t Pad08[0x44]; std::uint8_t Triggered,Active,Multiplayer,Disabled; };
static_assert(offsetof(StoryFlagsPH,VTable)==0);
static_assert(offsetof(StoryFlagsPH,Triggered)==0x4c);
static_assert(offsetof(StoryFlagsPH,Active)==0x4d);
static_assert(offsetof(StoryFlagsPH,Multiplayer)==0x4e);
static_assert(offsetof(StoryFlagsPH,Disabled)==0x4f);
struct TypeStoryPH { std::uint8_t Pad[0x13]; std::uint8_t Special; };
static_assert(offsetof(TypeStoryPH,Special)==0x13);
// alRenderable / alHModel and alRenderableMesh shared header and child pairs.
struct BoundsPH { float Center[3]; float Extent[3]; };
static_assert(sizeof(BoundsPH)==0x18);
static_assert(offsetof(BoundsPH,Center)==0);
static_assert(offsetof(BoundsPH,Extent)==0xc);
struct MatrixPH { float Row[3][4]; };
static_assert(sizeof(MatrixPH)==0x30);
struct CullNodePH { void* Owner; void* Unknown08; CullNodePH* Next; };
static_assert(offsetof(CullNodePH,Owner)==0);
static_assert(offsetof(CullNodePH,Next)==0x10);
struct RenderFlagsPH { std::uint8_t Pad[0x30]; std::uint8_t Flags; };
static_assert(offsetof(RenderFlagsPH,Flags)==0x30);
struct RenderPairPH { std::int32_t Bone; std::uint32_t Padding; void* Object; };
static_assert(sizeof(RenderPairPH)==0x10);
static_assert(offsetof(RenderPairPH,Bone)==0);
static_assert(offsetof(RenderPairPH,Object)==8);
struct BoneOwnerPH { std::uint8_t Pad[0x28]; MatrixPH* Matrices; };
static_assert(offsetof(BoneOwnerPH,Matrices)==0x28);
struct HierarchyPH {
    void* VTable; std::uint8_t Pad08[0x20]; CullNodePH* CullNodes;
    std::uint8_t Flags,Flags31; std::uint8_t Pad32[0x66]; BoundsPH WorldBounds;
    RenderFlagsPH* Parent; std::uint8_t PadB8[0x30]; BoneOwnerPH* Bones;
    game_stl::Vector<RenderPairPH> Children; BoundsPH Bounds,MarkedBounds;
    std::uint8_t Pad138[0x20]; float Minimum[3],Maximum[3];
};
static_assert(offsetof(HierarchyPH,VTable)==0);
static_assert(offsetof(HierarchyPH,CullNodes)==0x28);
static_assert(offsetof(HierarchyPH,Flags)==0x30);
static_assert(offsetof(HierarchyPH,Flags31)==0x31);
static_assert(offsetof(HierarchyPH,WorldBounds)==0x98);
static_assert(offsetof(HierarchyPH,Parent)==0xb0);
static_assert(offsetof(HierarchyPH,Bones)==0xe8);
static_assert(offsetof(HierarchyPH,Children)==0xf0);
static_assert(offsetof(HierarchyPH,Bounds)==0x108);
static_assert(offsetof(HierarchyPH,MarkedBounds)==0x120);
static_assert(offsetof(HierarchyPH,Minimum)==0x158);
static_assert(offsetof(HierarchyPH,Maximum)==0x164);
struct MeshPH { std::uint8_t Pad[0xf0]; RenderPairPH* Materials; std::int32_t Count; };
static_assert(offsetof(MeshPH,Materials)==0xf0);
static_assert(offsetof(MeshPH,Count)==0xf8);
struct RenderGameObjectPH { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x21c]; void* Model; };
static_assert(offsetof(RenderGameObjectPH,Position)==0x78);
static_assert(offsetof(RenderGameObjectPH,Model)==0x2a0);
struct RenderHolderPH { std::uint8_t Pad[0x28]; RenderGameObjectPH* Object; };
static_assert(offsetof(RenderHolderPH,Object)==0x28);
struct CablePH { std::uint8_t Pad[0xc8]; std::uint64_t State; float Scale; };
static_assert(offsetof(CablePH,State)==0xc8);
static_assert(offsetof(CablePH,Scale)==0xd0);
struct StoryTargetPH { std::uint8_t Pad[0x337]; std::uint8_t TransportIndex; };
static_assert(offsetof(StoryTargetPH,TransportIndex)==0x337);
struct LocomotorDataPH { std::uint8_t Pad[0xec]; float Speed; };
static_assert(offsetof(LocomotorDataPH,Speed)==0xec);
struct MovingObjectPH {
    void* VTable; std::uint8_t Pad08[0x48]; std::int32_t Id;
    std::uint8_t Pad54[0x24]; float X,Y,Z,Angle;
    std::uint8_t Pad88[0x20]; LocomotorDataPH* Motion;
    std::uint8_t PadB0[0x1e8]; void* Type;
};
static_assert(offsetof(MovingObjectPH,VTable)==0);
static_assert(offsetof(MovingObjectPH,Id)==0x50);
static_assert(offsetof(MovingObjectPH,X)==0x78);
static_assert(offsetof(MovingObjectPH,Y)==0x7c);
static_assert(offsetof(MovingObjectPH,Angle)==0x84);
static_assert(offsetof(MovingObjectPH,Motion)==0xa8);
static_assert(offsetof(MovingObjectPH,Type)==0x298);
struct CollisionOwnerPH { std::uint8_t Pad00[0x80]; std::int32_t Id; std::uint8_t Pad84[0x39]; std::uint8_t OtherBlocked,SelfBlocked; };
static_assert(offsetof(CollisionOwnerPH,Id)==0x80);
static_assert(offsetof(CollisionOwnerPH,OtherBlocked)==0xbd);
static_assert(offsetof(CollisionOwnerPH,SelfBlocked)==0xbe);
// Four float pairs from Construct_Rotated_Bounds_KR; next stack local is
// 0x20 bytes away in 14067f130 (rsp+20 and rsp+40).
struct AxisBoxPH { float Axis0[2],Axis1[2],Center[2],Extent[2]; };
static_assert(sizeof(AxisBoxPH)==0x20);
static_assert(offsetof(AxisBoxPH,Extent)==0x18);
// alRenderable slot 4 returns its custom type chain, confirmed by 13b810,
// alHModel 12ef90 and alRenderableMesh 14e0f0.
bool Has_Render_Type_PH(void* object,std::uintptr_t type) {
    auto* descriptor=SlotPH<game::RenderTypeDescriptor*(*)(void*)>(object,4)(object);
    for(;descriptor;descriptor=descriptor->Parent) if(descriptor==(type==0x140a12540?engine::graphics::Mesh_Type<game::RenderTypeDescriptor>():type==0x140a12518?reinterpret_cast<const game::RenderTypeDescriptor*>(engine::graphics::Light_Renderable_Type()):reimpl::at<game::RenderTypeDescriptor>(type))) return true;
    return false;
}
std::int32_t Child_Count_PH(void* model) { return static_cast<std::int32_t>(engine::graphics::Hierarchy_Count_As<std::int64_t>(model)); }
float MinPH(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float MaxPH(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
}

namespace leaf {
void Resize_Records16_PH(void* object,std::uint32_t requested,std::uint8_t set_count,std::uint8_t copy_old) {
    auto* self=static_cast<VectorPH<Record16PH>*>(object);
    if(!requested) foundation::free_dynamic_vector_storage(self);
    else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(requested)));
        const bool had_storage=self->Data!=nullptr;
        Record16PH* data;
        if(self->CapacityFlags&0x80000000u) data=static_cast<Record16PH*>(Heap_Resize_PH(self->Data,count*16));
        else {
            data=Allocate_PH<Record16PH,false>(count);
            if(had_storage) {
                if(copy_old) {
                    auto limit=CapacityPH(self->CapacityFlags);
                    if(static_cast<std::int32_t>(requested)<limit) limit=static_cast<std::int32_t>(requested);
                    for(std::int32_t i=0;i<limit;++i) for(int j=0;j<4;++j) data[i].Words[j]=self->Data[i].Words[j];
                }
                reimpl::call<void>(0x140769c94,self->Data);
            }
        }
        self->Data=data;
        self->CapacityFlags=(self->CapacityFlags&0x80000000u)|(requested&0x7fffffffu);
        if(!had_storage) self->Count=0;
        else if(self->Count>=static_cast<std::int32_t>(requested)) self->Count=static_cast<std::int32_t>(requested);
    }
    if(set_count) self->Count=CapacityPH(self->CapacityFlags);
}
REIMPL_REPLACE(0x14019f400,leaf::Resize_Records16_PH);

void Resize_Registered_Text_PH(void* object,std::uint32_t requested,std::uint8_t set_count,std::uint8_t copy_old) {
    foundation::Resize_Name_Reference_Vector(object,requested,set_count,copy_old);
}
REIMPL_REPLACE(0x1404c50e0,leaf::Resize_Registered_Text_PH);

void StoryEventClass_Destroy_PH(void* object) {
    auto* self=static_cast<StoryEventPH*>(object);
    engine::story::Install_Event_Table(self);
    Destroy_Nested_String_Vector_OZ(&self->Nested328);
    foundation::free_dynamic_vector_storage(&self->Events340);
    engine::story::Install_Event_Vector(&self->Events340);
    foundation::free_dynamic_vector_storage(&self->Events340);
    engine::story::Install_Event_Nested_Vector(&self->Nested328,true);
    Destroy_Nested_String_Vector_OZ(&self->Nested328);
    engine::story::Install_Event_Nested_Vector(&self->Nested310,false);
    Destroy_Nested_String_Vector_OZ(&self->Nested310);
    game_stl::Tidy(&self->Text2e0);
    for(auto* text=self->Records2c0.First;text!=self->Records2c0.Last;++text)game_stl::Tidy(text);
    game_stl::Free_Storage(&self->Records2c0);
    game_stl::Tidy(&self->Text298);
    game_stl::Tidy(&self->Text278);
    game_stl::Tidy(&self->Text258);
    game_stl::Tidy(&self->Text230);
    Tidy_Vector_Of_Strings_IY(&self->Strings);
    for(int i=13;i>=0;--i) game_stl::Tidy(&self->Parameters[i]);
    game_stl::Tidy(&self->Name);
    game::Destroy_Signal_Generator(self);
}
REIMPL_REPLACE(0x140450600,leaf::StoryEventClass_Destroy_PH);

std::int32_t Update_Building_Level_PH(void* object) {
    auto* self=static_cast<BuildingQueuePH*>(object);
    std::int32_t level=0;
    const auto initial_count=self->Buildings.Count;
    for(std::int32_t i=0;i<initial_count;++i) {
        auto* building=self->Buildings.Data[i];
        if(building && !(building->Flags&0x42)) ++level;
    }
    if(!level) {
        self->Level=0; self->State=-1; self->SelectedOwner=-1; self->BuildingType=nullptr;
        return 0;
    }
    if(level<0) level=0; else if(level>5) level=5;
    self->Level=level;
    const auto owner=self->Owner;
    if(owner==-1) {
        self->BuildingType=nullptr; self->SelectedOwner=-1;
        Free_Vector_PH(&self->Production); Free_Vector_PH(&self->Secondary);
    } else {
        auto* player=static_cast<PlayerPH*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));
        if(player) {
            self->BuildingType=Find_Building_Type_CI(foundation::Type_Directory_Field<void,0x0>(),level,player->Faction,0x5b);
            self->SelectedOwner=owner;
            for(std::int32_t i=self->Production.Count-1;i>=0;--i) {
                const auto& record=self->Production.Data[i];
                if((record.Owner!=owner || record.Level>level) && i<self->Production.Count) {
                    Move_Records24_OL(&self->Production,i,i+1,self->Production.Count-i-1);
                    --self->Production.Count;
                }
            }
            // Keep the saved end source on the process-heap branch (0x1404bdc26).
            std::int32_t saved_end=self->Secondary.Count;
            for(std::int32_t i=saved_end-1;i>=0;--i,--saved_end) {
                if(self->Secondary.Data[i].Owner!=owner && i<self->Secondary.Count) {
                    const auto count=self->Secondary.Count-i-1;
                    if(count) {
                        if(self->Secondary.CapacityFlags&0x80000000u)
                            std::memmove(self->Secondary.Data+i,self->Secondary.Data+saved_end,static_cast<std::int64_t>(count)*16);
                        else if(count>0) {
                            if(i>saved_end) for(std::int32_t n=count-1;n>=0;--n) self->Secondary.Data[i+n]=self->Secondary.Data[self->Secondary.Count-count+n];
                            else for(std::int32_t n=0;n<count;++n) self->Secondary.Data[i+n]=self->Secondary.Data[i+1+n];
                        }
                    }
                    --self->Secondary.Count;
                }
            }
        }
    }
    return level;
}
REIMPL_REPLACE(0x1404bdaa0,leaf::Update_Building_Level_PH);

float Sample_Threat_Grid_PH(void* object,const float* position,void* player_object) {
    if(!player_object) return 0.0f;
    auto* self=static_cast<ThreatGridPH*>(object);
    // The native scale is the area of a square with twice the mode radius.
    constexpr float space_area=4.f*2000.f*2000.f;
    constexpr float land_area=4.f*400.f*400.f;
    auto* mode=game::Active_Game_Mode();
    const auto type=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type())
                        :*engine::modes::Manager_Field<std::int32_t,0x1c>();
    float scale=type==2?space_area:type==1?land_area:0.f;
    scale=scale/(self->CellHeight*self->CellWidth);
    const auto x=_mm_cvttss_si32(_mm_set_ss((position[0]-self->OriginX)/self->CellWidth));
    if(x<0 || x>=self->Width) return 0.0f;
    const auto y=_mm_cvttss_si32(_mm_set_ss((self->OriginY-position[1])/self->CellHeight));
    if(y<0 || y>=self->Height) return 0.0f;
    const bool visible=Grid_Cell_Has_Disallowed_Obstacle_PA(self,x,y,player_object);
    const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(self->Width)+static_cast<std::uint32_t>(x));
    const auto player=static_cast<PlayerPH*>(player_object)->Index;
    auto* maps=visible?self->Visible:self->Hidden;
    return scale*maps[player].First[index];
}
REIMPL_REPLACE(0x140653ff0,leaf::Sample_Threat_Grid_PH);

void Assign_Binding_List_PH(void* object,void* first_object,void* last_object) {
    auto* self=static_cast<BindingListPH*>(object);
    auto* first=static_cast<BindingNodePH*>(first_object);
    auto* last=static_cast<BindingNodePH*>(last_object);
    auto* sentinel=self->Head;
    auto* node=sentinel->Next;
    while(node!=sentinel && first!=last) {
        node->Key=first->Key;
        if(node->Variable!=first->Variable) {
            if(node->Variable) ReleasePH(node->Variable);
            node->Variable=first->Variable;
            if(node->Variable) AddRefPH(node->Variable);
        }
        node=node->Next; first=first->Next;
    }
    if(node==sentinel) {
        BindingNodePH* chain=nullptr;
        BindingNodePH* tail=nullptr;
        std::uint64_t count=0;
        for(;first!=last;first=first->Next) {
            auto* added=static_cast<BindingNodePH*>(game_stl::Game_New(0x20));
            added->Key=first->Key; added->Variable=first->Variable;
            if(added->Variable) AddRefPH(added->Variable);
            if(tail) { tail->Next=added; added->Prev=tail; } else chain=added;
            tail=added; ++count;
        }
        sentinel=self->Head;
        if(count) {
            chain->Prev=sentinel->Prev; sentinel->Prev->Next=chain;
            tail->Next=sentinel; sentinel->Prev=tail; self->Size+=count;
        }
    } else {
        node->Prev->Next=sentinel; sentinel->Prev=node->Prev;
        std::uint64_t count=0;
        do {
            auto* next=node->Next;
            if(node->Variable) ReleasePH(node->Variable);
            game_stl::Game_Delete(node,0x20);
            node=next; ++count;
        } while(node!=sentinel);
        self->Size-=count;
    }
}
REIMPL_REPLACE(0x1403ee6e0,leaf::Assign_Binding_List_PH);

bool StorySubPlotClass_Matches_PH(void* object,void* target,void* context,std::uint8_t skip_special) {
    auto* self=static_cast<StoryPlotPH*>(object);
    auto enabled=[](StoryEventPH* event) {
        auto* flags=reinterpret_cast<StoryFlagsPH*>(event);
        if(!event || !flags->Active || flags->Triggered || flags->Disabled) return false;
        const auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>();
        return mode==0 || mode==3 || flags->Multiplayer!=0;
    };
    // StoryEventClass slot 10: false base 13b7d0; Enter 452650,
    // HeroMove 452710, LoadTactical 452880 agree on bool(this,object,context).
    auto matches=[&](StoryEventPH* event,void* candidate) { return SlotPH<bool(*)(void*,void*,void*)>(event,10)(event,candidate,context); };
    auto search=[&](std::size_t index) {
        auto& events=self->Events[index];
        for(std::int32_t i=0;i<events.Count;++i) if(enabled(events.Data[i]) && matches(events.Data[i],target)) return true;
        return false;
    };
    if(!skip_special && search((0x490-0x58)/0x18)) return true;
    if((!target || !static_cast<TypeStoryPH*>(GameObject_Get_Effective_Type_OV(target))->Special) && search((0x88-0x58)/0x18)) return true;
    auto* transported=target && static_cast<StoryTargetPH*>(target)->TransportIndex!=0xff
        ? gameobject::Get_Transport_Objects(static_cast<GameObjectClass*>(target)):nullptr;
    auto& events=self->Events[(0x178-0x58)/0x18];
    for(std::int32_t i=0;i<events.Count;++i) {
        auto* event=events.Data[i];
        if(enabled(event)) {
            if(matches(event,target)) return true;
            if(transported) {
                auto* vector=reinterpret_cast<VectorPH<void*>*>(transported);
                for(std::int32_t j=0;j<vector->Count;++j) if(matches(event,vector->Data[j])) return true;
            }
        }
    }
    return false;
}
REIMPL_REPLACE(0x14052eb10,leaf::StorySubPlotClass_Matches_PH);

void Set_Mesh_Additive_PH(void* object,void* value) {
    auto* holder=static_cast<RenderHolderPH*>(object);
    if(!holder->Object->Model) return;
    void* model=game::Get_Hierarchy_Model(holder->Object->Model);
    if(!model) return;
    for(std::int32_t i=0;i<Child_Count_PH(model);++i) {
        void* child=Pair16_Value_At(model,i);
        if(!child || !Has_Render_Type_PH(child,0x140a12540)) continue;
        auto* mesh=static_cast<MeshPH*>(child);
        for(std::int32_t j=0;j<mesh->Count;++j) {
            void* material=mesh->Materials[j].Object;
            if(!material) continue;
            const auto* prefix=engine::graphics::Mesh_Additive_Prefix;
            const auto length=std::strlen(prefix);
            // alShaderInstance slot 6: alD3dEffect 1b1580, instance 18ce50 -> name.
            const char* name=SlotPH<const char*(*)(void*)>(material,6)(material);
            if(foundation::Compare_Case_Insensitive_Bounded(name,engine::graphics::Mesh_Additive_Prefix,length)) continue;
            // Slots 17 / 15 / 20: parameter index, type, vector setter.
            // EffectInstance 18b7d0 / 18b730 / 18b8d0; base 1b5640 / 18cea0 / 1b56e0.
            auto index=SlotPH<std::int32_t(*)(void*,const char*)>(material,17)(material,engine::graphics::Mesh_Additive_Color_Parameter);
            if(index!=-1 && SlotPH<std::int32_t(*)(void*,std::int32_t)>(material,15)(material,index)==3)
                SlotPH<std::uintptr_t(*)(void*,std::int32_t,void*)>(material,20)(material,index,value);
        }
    }
}
REIMPL_REPLACE(0x1405021f0,leaf::Set_Mesh_Additive_PH);

void Set_Cable_Collision_PH(void*,void* cable_object,std::uint32_t index,void* source,std::uint8_t add_plane) {
    auto* source_object=static_cast<RenderGameObjectPH*>(source);
    void* model=game::Get_Hierarchy_Model(source_object->Model);
    const auto count=Child_Count_PH(model);
    for(std::int32_t i=0;i<count;++i) {
        void* child=Pair16_Value_At(model,i);
        if(!child || !Has_Render_Type_PH(child,0x140a12540)) continue;
        // alRenderable slot 6: alRenderableMesh 14c250, returns name.
        const char* name=SlotPH<const char*(*)(void*)>(child,6)(child);
        if(foundation::Compare_Case_Insensitive(name,"Cablebox")) continue;
        BoundsPH bounds;
        // alRenderable slot 10: mesh 14c4e0 / alHModel 12c660 write 24 bytes;
        // slot 12 (13f890) returns the 3x4 world matrix.
        SlotPH<std::uint32_t(*)(void*,BoundsPH*)>(child,10)(child,&bounds);
        const auto matrix=*SlotPH<MatrixPH*(*)(void*)>(child,12)(child);
        if(add_plane) {
            float plane[4]={0,0,1,((source_object->Position[0]+0.0f)*0.0f+(source_object->Position[1]+0.0f)*0.0f)+(source_object->Position[2]+20.0f)};
            leaf::al3DCable_Add_Plane_ACL(cable_object,plane);
            auto* cable=static_cast<CablePH*>(cable_object);
            cable->Scale=*reimpl::at<float>(0x140a44a90); cable->State=0;
            reimpl::original<void*(*)(void*,const BoundsPH*,const MatrixPH*)>(0x1407b13e0)(cable_object,&bounds,&matrix);
        } else reimpl::original<void(*)(void*,std::uint32_t,const BoundsPH*,const MatrixPH*)>(0x1407b16d0)(cable_object,index,&bounds,&matrix);
        return;
    }
}
REIMPL_REPLACE(0x1406f3b80,leaf::Set_Cable_Collision_PH);

std::uintptr_t alHModel_Update_Bounds_PH(void* object) {return engine::graphics::Refresh_Hierarchy_Bounds(object);}


float Movement_Collision_Speed_PH(void* object,void* source_object,void* target_object) {
    if(!source_object) return 0.0f;
    auto* self=static_cast<CollisionOwnerPH*>(object);
    auto* source=static_cast<MovingObjectPH*>(source_object);
    auto* target=static_cast<MovingObjectPH*>(target_object);
    float current=source->Motion->Speed;
    const float minimum=Object_Type_Mode_Scale_OQ(source->Type,source);
    float speed=collision::Collision_Type_Speed(source->Type,source);
    if(!target) return speed;
    const float time_scale=1.0f/(*engine::config::Game_Constants_Field<float,0x14e0>()*30.0f);
    float dx=target->X-source->X,dy=target->Y-source->Y;
    float length=foundation::Square_Root(dx*dx+dy*dy);
    if(length>0) { const float reciprocal=1.0f/length; dx=dx*reciprocal; dy=reciprocal*dy; }
    float direction[2];
    Degrees_To_Cos_Sin_LB_Entry(&target->Angle,direction);
    float tx=direction[0],ty=direction[1];
    length=foundation::Square_Root(ty*ty+tx*tx);
    if(length>0) { const float reciprocal=1.0f/length; tx=tx*reciprocal; ty=ty*reciprocal; }
    const float target_component=(tx*target->Motion->Speed)*dx+(ty*target->Motion->Speed)*dy;
    Degrees_To_Cos_Sin_LB_Entry(&source->Angle,direction);
    float sx=direction[0],sy=direction[1];
    length=foundation::Square_Root(sy*sy+sx*sx);
    if(length>0) { const float reciprocal=1.0f/length; sx=sx*reciprocal; sy=sy*reciprocal; }
    const float source_component=(sx*speed)*(-dx)+(sy*speed)*(-dy);
    const float closing=source_component+target_component;
    if(closing>=0) return speed; // COMISS/JAE: unordered proceeds to collision.
    AxisBoxPH source_bounds,target_bounds;
    Construct_Rotated_Bounds_KR(source,&source_bounds);
    Construct_Rotated_Bounds_KR(target,&target_bounds);
    // GameObjectClass slot 2 is interface query (id 1 = locomotor).
    // LocomotorBehaviorClass slot 55: 42cd80; Fleet 13b7d0, bool(this).
    auto* locomotor=SlotPH<void*(*)(void*,std::int32_t)>(target,2)(target,1);
    if(locomotor && SlotPH<bool(*)(void*)>(locomotor,55)(locomotor)) {
        const auto radius=MaxPH(target_bounds.Extent[0],target_bounds.Extent[1]);
        target_bounds.Extent[0]=radius; target_bounds.Extent[1]=radius;
    }
    const float gap=reimpl::original<float(*)(const AxisBoxPH*,const AxisBoxPH*)>(0x14020dc10)(&source_bounds,&target_bounds);
    if(gap==0) {
        if(source->Id==self->Id) self->SelfBlocked=1; else self->OtherBlocked=1;
    }
    float time=gap/(-closing);
    float constrained=0.0f;
    if(source_component!=0) {
        const float ratio=static_cast<float>(foundation::Absolute(static_cast<double>(target_component/source_component)));
        const float candidate=(ratio*speed)*0.8f;
        constrained=minimum>candidate?minimum:MinPH(speed,candidate);
    }
    if(current>constrained) {
        locomotor=SlotPH<void*(*)(void*,std::int32_t)>(source,2)(source,1);
        if(locomotor) {
            // Locomotor slot 92: 42c4c0, Fleet 35deb0, TeamContainer 5ab540,
            // SimpleSpace 625040: float(this), no other parameters.
            const auto deceleration=SlotPH<float(*)(void*)>(locomotor,92)(locomotor);
            if(deceleration>0) time=MaxPH(0.0f,time-(current-constrained)/deceleration);
        }
    }
    if(0.0f>=target_component) {
        const auto scaled=time*time_scale;
        const float factor=0.0f>scaled?0.0f:MinPH(1.0f,scaled);
        return (speed-minimum)*factor+minimum;
    }
    // COMISS/JB sends unordered target_component here, too.
    if(!(gap>0)) return 0.0f;
    const auto scaled=time*time_scale;
    const float factor=0.0f>scaled?0.0f:MinPH(1.0f,scaled);
    return (speed-constrained)*factor+constrained;
}
REIMPL_REPLACE(0x14067f130,leaf::Movement_Collision_Speed_PH);

void* Complete_Reference_Fixups_PH() {
    return foundation::complete_reference_fixups();
}
REIMPL_REPLACE(0x1401fe7c0,leaf::Complete_Reference_Fixups_PH);
}
