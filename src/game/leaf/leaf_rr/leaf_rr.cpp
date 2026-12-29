#include "game/modes/threat_cells.hpp"
#include "game/modes/threat_query.hpp"
#include <cstdio>
#include "game/modes/perception_grid_lists.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/startup_targets.hpp"
#include "game/config/game_constants.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/render/shader_quality.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/render_references.hpp"
#include "game/render/render_target_state.hpp"
// Original names unknown; descriptive entry names, layouts from the assigned disassemblies.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <d3d9.h>
#include <cmath>
#include <cstring>
#include <emmintrin.h>

namespace {
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using Byte=std::uint8_t;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* self,unsigned slot) { return (*reinterpret_cast<F**>(self))[slot]; }
void Delete(void* p,U64 n) { reimpl::call<void>(0x140769c94,p,n); }

// CD3DEnumeration's growable array: constructor 1401a8290, access 1401a83f0.
struct Array { U32 Kind,Padding; void* Data; U32 Stride,Count; U64 Reserved; };
FIELD(Array,Data,8); FIELD(Array,Stride,0x10); FIELD(Array,Count,0x14); static_assert(sizeof(Array)==0x20);




struct Enumeration { IDirect3D9* D3D; Array* Adapters; Byte Unknown10[8]; U32 MinimumWidth,MinimumHeight,MinimumBits; Byte Unknown24[0x14]; Array* Formats; };
FIELD(Enumeration,D3D,0); FIELD(Enumeration,Adapters,8); FIELD(Enumeration,MinimumWidth,0x18); FIELD(Enumeration,MinimumHeight,0x1c); FIELD(Enumeration,MinimumBits,0x20); FIELD(Enumeration,Formats,0x38);
struct Adapter { U32 Index; Byte Unknown04[4]; D3DADAPTER_IDENTIFIER9 Identifier; Array* Modes; Array* Devices; };
FIELD(Adapter,Index,0); FIELD(Adapter,Identifier,8); FIELD(Adapter,Modes,0x458); FIELD(Adapter,Devices,0x460); static_assert(sizeof(Adapter)==0x468);
struct Device { U32 AdapterIndex; D3DDEVTYPE Type; D3DCAPS9 Caps; Array* Combinations; };
FIELD(Device,AdapterIndex,0); FIELD(Device,Type,4); FIELD(Device,Caps,8); FIELD(Device,Combinations,0x138); static_assert(sizeof(Device)==0x140);


// Type manager reset: active byte, DynamicVector of types, string, string-record vector.
struct TypeManager { Byte Active; Byte Unknown01[7]; void* VectorVtable; void** Items; I32 Count; U32 Capacity; game_stl::String Name; game_stl::Vector<Byte> Records; };
FIELD(TypeManager,Active,0); FIELD(TypeManager,Items,0x10); FIELD(TypeManager,Count,0x18); FIELD(TypeManager,Capacity,0x1c); FIELD(TypeManager,Name,0x20); FIELD(TypeManager,Records,0x40);
struct TypeNode { TypeNode* Next; Byte Unknown08[0x28]; void* Resource; };
FIELD(TypeNode,Next,0); FIELD(TypeNode,Resource,0x30);
struct TypeSystem { void* Vtable; U64 HashPrefix; TypeNode* Head; };
FIELD(TypeSystem,Head,0x10); FIELD(TypeSystem,HashPrefix,8);

// Radar resource tree nodes, as traversed by 140359830.
struct RadarValue { Byte Unknown00[0x48]; void* Resource; };
FIELD(RadarValue,Resource,0x48);
struct RadarNode { RadarNode *Left,*Parent,*Right; Byte Color,Nil; Byte Unknown1a[0xe]; RadarValue* Value; };
FIELD(RadarNode,Left,0); FIELD(RadarNode,Parent,8); FIELD(RadarNode,Right,0x10); FIELD(RadarNode,Nil,0x19); FIELD(RadarNode,Value,0x28); static_assert(sizeof(RadarNode)==0x30);
struct RadarTexture { Byte Unknown00[0x460]; void* Owner; };
FIELD(RadarTexture,Owner,0x460);
struct Radar { RadarTexture* Texture; U32 Unknown08; U32 Colors[19]; Byte Unknown58[8]; void* Storage; void* Resource; Byte Unknown70[0x38]; U64 CachedA; Byte Unknownb0[0x68]; U64 CachedB; Byte Unknown120[0x18]; void* Layer; RadarNode* Head; U64 Count; Byte Unknown150[0x368]; U64 FinalCache; };
FIELD(Radar,Texture,0); FIELD(Radar,Colors,0xc); FIELD(Radar,Storage,0x60); FIELD(Radar,Resource,0x68); FIELD(Radar,CachedA,0xa8); FIELD(Radar,CachedB,0x118); FIELD(Radar,Layer,0x138); FIELD(Radar,Head,0x140); FIELD(Radar,Count,0x148); FIELD(Radar,FinalCache,0x4b8);
RadarNode* Next(RadarNode* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil)n=n->Left; return n; }
    auto* p=n->Parent; while(!p->Nil && n==p->Right) { n=p; p=p->Parent; } return p;
}
struct Registry { Byte Unknown00[0x18]; void* Objects; };
FIELD(Registry,Objects,0x18);
struct RegistryCount { Byte Unknown00[0x68]; I32 Count; };
FIELD(RegistryCount,Count,0x68);
struct PathOwner { Byte Unknown00[0xd8]; void* Objects; Byte Initialized; };
FIELD(PathOwner,Objects,0xd8); FIELD(PathOwner,Initialized,0xe0);
struct ObjectType { Byte Unknown00[0x45]; Byte CollisionFlag; Byte Unknown46[0x61]; Byte AlternateCollision; Byte Unknowna8[0x444]; float ProductionTime; Byte Unknown4f0[0x1158]; U64 CategoryMask; Byte Unknown1650[0xd9c]; float AlternateRadius; };
FIELD(ObjectType,CollisionFlag,0x45); FIELD(ObjectType,AlternateCollision,0xa7); FIELD(ObjectType,ProductionTime,0x4ec); FIELD(ObjectType,CategoryMask,0x1648); FIELD(ObjectType,AlternateRadius,0x23ec);
struct Attachment { void* Unknown00; void* Object; };
FIELD(Attachment,Object,8);
struct Object { void* Vtable; Byte Unknown08[0x50]; I32 Player; Byte Unknown5c[0x1c]; float Position[3]; Byte Unknown84[0x64]; Attachment* AttachmentValue; Byte Unknownf0[0x1a8]; ObjectType* Type; Byte Unknown2a0[0x10]; Object* Team; Byte Unknown2b8[0x6c]; I32 TypeIndex; Byte Unknown328[0xf]; Byte SubobjectFlag; Byte Unknown338[0xc]; std::int8_t ThreatFlag; Byte Unknown345[3]; std::int8_t TeamFlag; Byte Unknown349[0x1f]; std::int8_t CollisionState; };
FIELD(Object,Player,0x58); FIELD(Object,Position,0x78); FIELD(Object,AttachmentValue,0xe8); FIELD(Object,Type,0x298); FIELD(Object,Team,0x2b0); FIELD(Object,TypeIndex,0x324); FIELD(Object,SubobjectFlag,0x337); FIELD(Object,ThreatFlag,0x344); FIELD(Object,TeamFlag,0x348); FIELD(Object,CollisionState,0x368);
struct Component { Byte Unknown00[0x28]; Object* Owner; };
FIELD(Component,Owner,0x28);
struct ProductionValues { Byte Unknown00[0x24]; U32 Time,Remaining; };
FIELD(ProductionValues,Time,0x24); FIELD(ProductionValues,Remaining,0x28);
struct ModifierTree { void* Head; U64 Count; float Lower,Upper; Byte Flags[2]; Byte Padding[6]; };
static_assert(sizeof(ModifierTree)==0x20);
struct Modifiers { ModifierTree Trees[11]; };
static_assert(sizeof(Modifiers)==0x160); FIELD(Modifiers,Trees,0);
struct Screen { Byte Unknown00[0x1008]; float Width,Height; };
FIELD(Screen,Width,0x1008); FIELD(Screen,Height,0x100c);
struct Pair { float X,Y; };
static_assert(sizeof(Pair)==8);
// Ray result stores at +0/+4/+14/+28/+30/+38; second result begins at +3c.
#pragma pack(push,1)
struct PackedRay { std::uint16_t Valid; Byte Unknown02[2]; float Fraction; U32 Zero08; U64 Zero0c; float Scale; U32 Zero18; U64 Zero1c; Byte TerrainStatus; Byte Unknown25[3]; void* Component; Object* Hit; Byte HasHit; Byte Padding39[3]; };
#pragma pack(pop)
FIELD(PackedRay,Fraction,4); FIELD(PackedRay,Zero08,8); FIELD(PackedRay,Zero0c,0xc); FIELD(PackedRay,Scale,0x14); FIELD(PackedRay,Zero18,0x18); FIELD(PackedRay,Zero1c,0x1c); FIELD(PackedRay,TerrainStatus,0x24); FIELD(PackedRay,Component,0x28); FIELD(PackedRay,Hit,0x30); FIELD(PackedRay,HasHit,0x38); static_assert(sizeof(PackedRay)==0x3c);
struct HitResults { PackedRay ObjectResult,TerrainResult; };
FIELD(HitResults,ObjectResult,0); FIELD(HitResults,TerrainResult,0x3c);
void Initialize_Ray(PackedRay& r) { r.Valid=1; r.Fraction=1; r.Zero08=0; r.Zero0c=0; r.Scale=1; r.Zero18=0; r.Zero1c=0; }
}

namespace leaf {


void Reset_Type_Manager_RR(void* self){engine::factions::Reset_Database(*static_cast<engine::factions::Database*>(self));}
REIMPL_REPLACE(0x140332920,leaf::Reset_Type_Manager_RR);

void Reset_Radar_Resources_RR(void* self,Byte preserve) {
 engine::graphics::Reset_Radar_Manager(*static_cast<engine::graphics::Radar_Manager*>(self),preserve!=0);
}
REIMPL_REPLACE(0x140359830,leaf::Reset_Radar_Resources_RR);



void Clear_Movement_Target_RR(void* self) {
    auto* c=static_cast<Component*>(self); auto* owner=c->Owner; auto* team=owner->Team;
    if(team && team->TeamFlag!=-1) {
        // signature from call site 1405c9cd3: RCX=team, EDX=22, R8=team (loaded at 1405c9cad); slot 2.
        void* group=Slot<void*(*)(void*,U32,void*)>(team,2)(team,22,team);
        gameobject::Set_Team_Flag_45(group,0);
        Group_Set_Target_RP(group,nullptr,-1);
        owner=c->Owner;
        void* system=engine::modes::fighter_cells::Get();
        leaf::Detach_Cell_Element_SG(system,owner->Team);
        return;
    }
    // signature from call site 1405c9d1b: RCX=owner, EDX=9, R8=team (possibly null); slot 2.
    void* move=Slot<void*(*)(void*,U32,void*)>(owner,2)(owner,9,team);
    if(!move)return;
    void* vtable=*static_cast<void**>(move);
    // Actual callers ignore RAX; retain tail arguments without inventing a return value.
    Slot<void(*)(void*,U32,void*)>(move,27)(move,0,vtable);
}
REIMPL_REPLACE(0x1405c9ca0,leaf::Clear_Movement_Target_RR);

void Initialize_Path_Object_List_RR(void* self) {
    void* objects=(*engine::modes::Manager_Field<Registry*,0x38>())->Objects; if(!objects)return;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),objects,self,0x1c);
    I32 count=static_cast<RegistryCount*>(objects)->Count;
    auto* owner=static_cast<PathOwner*>(self);
    owner->Objects=engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects);
    for(I32 i=0;i<count;++i)if(void* object=Cached_List_Element_At_Entry(objects,i))Attach_Eligible_Path_Object_RO(self,object);
    owner->Initialized=1;
}
REIMPL_REPLACE(0x140509120,leaf::Initialize_Path_Object_List_RR);

void Update_Production_Time_RR(void*,void* objectValue,void* output) {
    auto* object=static_cast<Object*>(objectValue); auto* values=static_cast<ProductionValues*>(output);
    --values->Remaining; if(!values->Remaining) { Compute_Production_Values_RP(object,output); return; }
    ObjectType* type=object->Type;
    if(Front_Entry_Is_Type_3C(type)) { auto* entry=static_cast<ObjectType*>(Entry_Value_At_Or_Null(object->Type,object->TypeIndex)); type=entry?entry:object->Type; }
    float base=static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())*type->ProductionTime;
    values->Time=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(base)));
    float factor=collision::Object_Behavior_Factor(object,1);
    values->Time=static_cast<U32>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(values->Time)*factor+0.5f)));
    float ticks=static_cast<float>(values->Time);
    factor=collision::Object_Behavior_Factor(object,9);
    // rsp+20..180: eleven trees; reducer rsp+e0 is tree 6 inside the same aggregate.
    Modifiers modifiers; Construct_Eleven_Tree_Settings_LA(&modifiers); Merge_Object_Parameters_MC(object,&modifiers);
    void* greater; void* plus; greater=engine::modifiers::Float_Greater_Table(); plus=engine::modifiers::Float_Plus_Table();
    factor=factor*(Reduce_Float_Modifiers_OV(&modifiers.Trees[6],&plus,&greater)+1.0f);
    if(factor>0)values->Time=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(ticks/factor)));
    else { values->Remaining=0; values->Time=0; } // JBE also takes unordered.
    Destroy_Eleven_Trees_QQ(&modifiers);
}
REIMPL_REPLACE(0x14054d8f0,leaf::Update_Production_Time_RR);

std::uintptr_t Position_Credits_Component_RR(void* self,const float* position,void** component) {
    auto* s=static_cast<Screen*>(self); Pair minimum{},maximum{},fraction{},lower{},upper{};
    if(void* global=*engine::graphics::Radar_Field<void*,0x0>())reimpl::original<void(*)(void*,void*,void*)>(0x140268f80)(global,&minimum,&maximum);
    fraction.X=(position[0]-minimum.X)/(maximum.X-minimum.X); fraction.Y=(position[1]-minimum.Y)/(maximum.Y-minimum.Y);
    Credits_Screen_Bounds_RP(self,&lower.X,&upper.X);
    lower.X=(lower.X/2.0f+0.5f)*s->Width; lower.Y=(1.0f-(lower.Y/2.0f+0.5f))*s->Height;
    upper.X=(upper.X/2.0f+0.5f)*s->Width; upper.Y=(1.0f-(upper.Y/2.0f+0.5f))*s->Height;
    fraction.X=fraction.X*(upper.X-lower.X)+lower.X; fraction.Y=upper.Y-fraction.Y*(upper.Y-lower.Y);
    return Set_Component_Position_OQ(*component,&fraction.X,nullptr,1);
}
REIMPL_REPLACE(0x1402fccb0,leaf::Position_Credits_Component_RR);

void* Query_Projectile_Hit_RR(void* unused,void* resultValue,void* objectValue,const float* end) {
    auto* result=static_cast<HitResults*>(resultValue); auto* object=static_cast<Object*>(objectValue);
    Initialize_Ray(result->ObjectResult); Initialize_Ray(result->TerrainResult);
    float start[4]={object->Position[0],object->Position[1],object->Position[2]}; // rsp+40..50: 16 bytes available, callee consumes Vector3.
    Byte terrain=Projectile_Intersect_Terrain_PK(unused,object,start,end,&result->TerrainResult);
    result->ObjectResult.Component=nullptr;
    result->TerrainResult.TerrainStatus=terrain;
    const I32 player=object->Player; const U32 mask=object->Type->CollisionFlag?7u:5u;
    auto getRegistry=[] { return (*engine::modes::Manager_Field<Registry*,0x38>())->Objects; };
    auto* hit=static_cast<Object*>(Find_First_Collidable_RN(getRegistry(),player,start,end,&result->ObjectResult,&result->ObjectResult.Component,object,mask));
    if(!hit && (object->Type->AlternateRadius>0.0f || object->Type->AlternateCollision)) {
        hit=static_cast<Object*>(Find_Segment_Object_RP(getRegistry(),player,start,end,&result->ObjectResult,&result->ObjectResult.Component,object,mask));
        if(hit) {
            if(hit->Player==object->Player && object->AttachmentValue && hit!=object->AttachmentValue->Object)hit=nullptr;
            else if(hit->CollisionState!=-1)hit=nullptr;
        }
    }
    result->ObjectResult.Hit=hit;
    bool objectWins=false,terrainWins=false;
    if(terrain==1) {
        if(!hit)terrainWins=true;
        else { float a=result->ObjectResult.Fraction,b=result->TerrainResult.Fraction; objectWins=!(a>b); terrainWins=a>b; } // COMISS SETBE includes NaN.
    } else if(!terrain && hit)objectWins=true;
    // Original AL is stored at +60 (inside the second result), not at +78.
    result->TerrainResult.TerrainStatus=terrainWins;
    result->ObjectResult.HasHit=objectWins;
    return resultValue;
}
REIMPL_REPLACE(0x1404c97a0,leaf::Query_Projectile_Hit_RR);
}

namespace {
// Camera stack object at rsp+90..398 (0x308). The inverse matrix at +84
// aliases the output passed at 1403ba6a3; plane +64 and enabled byte +60.
struct Camera { float Transform[12]; Byte Unknown30[0x30]; Byte PlaneEnabled; Byte Unknown61[3]; float Plane[4]; Byte Unknown74[0x10]; float Inverse[12]; Byte Unknownb4[0x254]; };
FIELD(Camera,Transform,0); FIELD(Camera,PlaneEnabled,0x60); FIELD(Camera,Plane,0x64); FIELD(Camera,Inverse,0x84); static_assert(sizeof(Camera)==0x308);
struct Scene { Byte Unknown00[0x40]; void* CameraState; };
FIELD(Scene,CameraState,0x40);
struct FogRecord { void* Current; U64 Unknown08; void* Previous; Byte Unknown18[0xc]; U32 Width,Height; Byte Unknown2c[0x20]; I32 Rate; };
FIELD(FogRecord,Current,0); FIELD(FogRecord,Previous,0x10); FIELD(FogRecord,Width,0x24); FIELD(FogRecord,Height,0x28); FIELD(FogRecord,Rate,0x4c);
struct TerrainMode { void* Vtable; Byte Unknown08[0x88]; Scene* SceneObject; Byte Unknown98[0x100]; FogRecord** FogRecords; void* Fog; Byte Unknown1a8[0x180]; void* Renderer; Byte Unknown330[8]; void* Terrain; };
FIELD(TerrainMode,SceneObject,0x90); FIELD(TerrainMode,FogRecords,0x198); FIELD(TerrainMode,Fog,0x1a0); FIELD(TerrainMode,Renderer,0x328); FIELD(TerrainMode,Terrain,0x338);
void* Texture(void* p) { return reimpl::original<void*(*)(void*)>(0x14013d250)(p); }
void Set_Flag_Pairs(void* self,Byte value) { reimpl::original<void(*)(void*,Byte)>(0x1403bbd00)(self,value); }
void* Model_Color(void* self) { return reimpl::original<void*(*)(void*,I32)>(0x1402733e0)(self,-1); }
bool Set_Target(void* target,void* depth) { return (reimpl::original<U64(*)(void*,void*,U64,U64,Byte)>(0x14013ce10)(target,depth,1,1,1)&0xff)!=0; }

struct Faction { Byte Unknown00[0x108]; Byte Disabled; };
FIELD(Faction,Disabled,0x108);
struct Player { Byte Unknown00[0x48]; I32 Index; Byte Unknown4c[0x1c]; Faction* FactionValue; };
FIELD(Player,Index,0x48); FIELD(Player,FactionValue,0x68);
struct ThreatItem { Byte Unknown00[0x10]; Object* Owner; I32 Index; Byte Unknown1c[0x18]; float Divisor; };
FIELD(ThreatItem,Owner,0x10); FIELD(ThreatItem,Index,0x18); FIELD(ThreatItem,Divisor,0x34);
struct ThreatNode { void* Unknown00; ThreatNode* Next; void* Unknown10; ThreatItem* Item; };
FIELD(ThreatNode,Next,8); FIELD(ThreatNode,Item,0x18);
struct ThreatList { void* Vtable; ThreatNode Sentinel; };
FIELD(ThreatList,Sentinel,8);
// Sentinel's Next is list+10; nodes follow +8, payload +18.
struct ThreatFactionGrid { ThreatList** Cells; U64 Unknown08,Unknown10; };
FIELD(ThreatFactionGrid,Cells,0); static_assert(sizeof(ThreatFactionGrid)==0x18);
struct ThreatGrid { Byte Unknown00[0x10]; ThreatList** Cells; Byte Unknown18[0x28]; ThreatFactionGrid* Factions; Byte Unknown48[0x68]; I32 Width; U32 Unknownb4; float CellWidth,CellHeight; };
FIELD(ThreatGrid,Cells,0x10); FIELD(ThreatGrid,Factions,0x40); FIELD(ThreatGrid,Width,0xb0); FIELD(ThreatGrid,CellWidth,0xb8); FIELD(ThreatGrid,CellHeight,0xbc);
struct IndexedThreat { Byte Unknown00[0x88]; float Value; };
FIELD(IndexedThreat,Value,0x88);
Player* Find_Player(I32 id) { return static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)); }
float Threat_Value(ThreatItem* item,void* type) {
    if(item->Index>=0)return static_cast<IndexedThreat*>(leaf::Vector_Element_Or_Null(item->Owner,item->Index))->Value;
    if(item->Owner->SubobjectFlag==0xff)return leaf::Get_Type_Scaled_Value_MC(type);
    return leaf::Get_Type_Scaled_Value_MC(item->Owner->Type);
}
}

namespace leaf {
std::uintptr_t Render_Terrain_Targets_RR(void* self) {
    auto* s=static_cast<TerrainMode*>(self);
    if(void* target=*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube)) {
        void* texture=nullptr;
        if(!engine::graphics::Render_Target_Ready(target)) {
            I32 mode=engine::graphics::Water_Quality();
            if(mode<1)Apply_Mode_Gated_By_Predicate(1);
            else Apply_Mode_Gated_By_Predicate(engine::graphics::Water_Quality());
        } else {
            I32 mode=engine::graphics::Render_Target_Generation(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube));
            if(mode!=static_cast<I32>(engine::graphics::Startup_Cube_Generation()) || *engine::modes::Manager_Field<Byte,0xb0>()) {
                // signature from call site 1403ba47b: RCX=self, slot 81; other registers volatile after preceding call.
                Slot<void(*)(void*)>(self,81)(self);
            }
            texture=Texture(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Cube));
        }
        Set_Cube_Texture_If_Compatible_MS(texture);
    }
    if(s->Fog && engine::graphics::Fog_Of_War_Rendering()) {
        I32 index=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        void* scene=s->SceneObject->CameraState;
        auto* record=s->FogRecords[index]; U32 width=record->Width,height=record->Height;
        void* current=record->Current; void* previous=record->Previous;
        U32 mode=(Byte_30_Of_Ptr_1F0_Or_Zero(self)!=0)+1;
        record=s->FogRecords[index]; float rate=static_cast<float>(record->Rate)/16.0f;
        I32 gap=reimpl::original<I32(*)(void*)>(0x1404c0dc0)(record);
        reimpl::original<void(*)(void*,void*,U32,U32,void*,void*,I32,U32,float)>(0x1407db070)(s->Fog,scene,width,height,current,previous,gap,mode,rate);
    }
    // signature from call site 1403ba5ae: RCX=self, slot 88. Rule 5 forwards RAX on the no-terrain path.
    auto result=Slot<std::uintptr_t(*)(void*)>(self,88)(self);
    if(!s->Terrain)return result;
    // signature from call site 1403ba5d4: RCX=renderer, slot 15, result read as full pointer.
    void* render=Slot<void*(*)(void*)>(s->Renderer,15)(s->Renderer);
    void* vtable=*static_cast<void**>(render);
    // signature from call site 1403ba5e0: RCX=render, RDX=vtable loaded at 1403ba5dd; slot 19.
    void* saved=Slot<void*(*)(void*,void*)>(render,19)(render,vtable);
    const float offset=*engine::config::Game_Constants_Field<float,0x11dc>();
    if(Terrain_Has_Active_Layer_LX(s->Terrain) && *engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Reflection) && *engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Depth)) {
        float plane[4]={0,0,1,::tiny::Get_Float_Field<0x200>(s->Terrain)};
        Camera camera; Copy_Camera_State_LI(&camera,s->SceneObject->CameraState);
        float transform[12]; std::memcpy(transform,camera.Transform,sizeof(transform));
        Reflect_Transform_RM(transform,plane); std::memcpy(camera.Transform,transform,sizeof(transform));
        Invert_Affine_Matrix_RC(camera.Transform,camera.Inverse); Update_Camera_Frusta_QP(&camera);
        plane[3]=plane[3]-offset;
        camera.PlaneEnabled=1; std::memcpy(camera.Plane,plane,sizeof(plane));
        if(static_cast<Byte>(alTerrain_Render_Query_NK(s->Terrain))) {
            // The reflection pass uses the white RGB triplet at 0x140a28818.
            constexpr float reflection_clear[3]={1.f,1.f,1.f};
            Store_Packed_Rgb_Color_Components(reflection_clear);
            Set_Flag_Pairs(self,0);
        } else Store_Packed_Rgb_Color_Components(static_cast<const float*>(Model_Color(s->Renderer)));
        // signature from call site 1403ba736: RCX=render, RDX=&camera, slot 18; return ignored.
        Slot<void(*)(void*,void*)>(render,18)(render,&camera);
        if(Set_Target(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Reflection),*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Depth))) {
            // signature from call site 1403ba76e: RCX=renderer, EDX=1, slot 10.
            Slot<void(*)(void*,U32)>(s->Renderer,10)(s->Renderer,1);
            reimpl::original<void(*)()>(0x14013ce40)();
            engine::graphics::Set_Reflection_Texture(Texture(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Reflection)));
            static bool reported=false;
            if (!reported) {std::fprintf(stderr,"Water reflection pass rendered\n");reported=true;}
        }
        Set_Flag_Pairs(self,1); reimpl::original<void(*)(void*)>(0x140140500)(&camera);
    }
    if(Terrain_Has_Layer_Frames_LX(s->Terrain) && *engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Refraction) && *engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Depth)) {
        float height=::tiny::Get_Float_Field<0x200>(s->Terrain)+offset;
        Camera camera; Copy_Camera_State_LI(&camera,s->SceneObject->CameraState);
        camera.PlaneEnabled=1; camera.Plane[0]=0; camera.Plane[1]=0; camera.Plane[2]=1; camera.Plane[3]=height;
        // signature from call site 1403ba816: RCX=render, RDX=&camera, slot 18.
        Slot<void(*)(void*,void*)>(render,18)(render,&camera);
        Store_Packed_Rgb_Color_Components(static_cast<const float*>(Model_Color(s->Renderer)));
        if(Set_Target(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Refraction),*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Depth))) {
            // signature from call site 1403ba867: RCX=renderer, EDX=2, slot 10.
            Slot<void(*)(void*,U32)>(s->Renderer,10)(s->Renderer,2);
            reimpl::original<void(*)()>(0x14013ce40)();
            engine::graphics::Set_Refraction_Texture(Texture(*engine::graphics::Startup_Target_Storage(engine::graphics::Startup_Target::Refraction)));
        }
        reimpl::original<void(*)(void*)>(0x140140500)(&camera);
    }
    // signature from call site 1403ba895: RCX=render, RDX=saved camera, slot 18; rule 5 forwards RAX.
    return Slot<std::uintptr_t(*)(void*,void*)>(render,18)(render,saved);
}
REIMPL_REPLACE(0x1403ba400,leaf::Render_Terrain_Targets_RR);

float Score_Grid_Threats_RR(void* self,I32 x,I32 y,U64 mask,void* player,Byte relation,float adjustment,void* excluded,void* faction) {
    engine::modes::ThreatQuery query(self,mask,player,relation,adjustment,excluded,faction);
    return query.Score(x,y);
}
REIMPL_REPLACE(0x1406545d0,leaf::Score_Grid_Threats_RR);
}

namespace engine::modes {
inline ThreatQuery::Entry* ThreatQuery::Eligible(void* raw) {
    // Check the full pointer on collisions. A null type caches rejection.
    const auto key = reinterpret_cast<std::uintptr_t>(raw) >> 4;
    const auto slot = (key ^ (key >> 6)) & 63;
    const auto bit = U64{1} << slot;
    auto& entry = entries_[slot];
    if ((occupied_ & bit) && entry.object == raw) return entry.type ? &entry : nullptr;

    auto* object = static_cast<Object*>(raw);
    occupied_ |= bit;
    entry = {raw, nullptr, 0.f, false};
    if (object->ThreatFlag != -1) {
        void* behavior = Slot<void*(*)(void*, U32)>(object, 2)(object, 18);
        if (static_cast<Byte>(engine::behaviors::Byte_Table_Lookup_Or_One(behavior, player_))) return nullptr;
    }
    if (object == excluded_) return nullptr;
    auto* owner = Find_Player(object->Player);
    if (!owner || (faction_ && owner->FactionValue != faction_)) return nullptr;
    if (owner->FactionValue && owner->FactionValue->Disabled) return nullptr;
    if (static_cast<Byte>(leaf::Flag_Table_Is_Clear_For_Entry(owner, player_)) != relation_) return nullptr;
    auto* type = static_cast<ObjectType*>(leaf::Query_Slot2_Then_Forward(object));
    if (type->CategoryMask & mask_) entry.type = type;
    return entry.type ? &entry : nullptr;
}

inline float ThreatQuery::Weight(Entry& entry) {
    // Each leaf read first clamps Speed to its fixed maximum. Team
    // means recursively read those same leaves in fixed order. Within
    // this single query another clamp cannot change any leaf or mean.
    if (entry.weighted) {
        if (Threat_Cells::Verify() && static_cast<Object*>(entry.object)->TeamFlag != -1) {
            const float fraction = leaf::Get_Speed_Fraction_RN(entry.object);
            const float reference = 1.0f - (1.0f - fraction) * adjustment_;
            if (std::memcmp(&entry.weight, &reference, sizeof reference)) std::abort();
        }
        return entry.weight;
    }
    const float fraction = leaf::Get_Speed_Fraction_RN(entry.object);
    entry.weight = 1.0f - (1.0f - fraction) * adjustment_;
    entry.weighted = static_cast<Object*>(entry.object)->TeamFlag == -1 || Threat_Cells::Active();
    return entry.weight;
}

float ThreatQuery::Score(I32 x,I32 y) {
    if (traversal_.profile) ++traversal_.profile->cells;
    auto* grid=static_cast<ThreatGrid*>(grid_); I32 width=grid->Width;
    auto* list=grid->Cells[static_cast<I32>(static_cast<U32>(width)*static_cast<U32>(y)+static_cast<U32>(x))];
    auto* end=&list->Sentinel; float total=0; const bool hadEntries=end->Next!=end;
    auto add = [&](void* raw, Entry& entry) {
        auto* item = static_cast<ThreatItem*>(raw);
        total += traversal_.Term(item,[&] {
            float value = Threat_Value(item,entry.type) / item->Divisor;
            value *= grid->CellHeight * grid->CellWidth;
            return Weight(entry) * value;
        });
    };
    if (hadEntries && !Threat_Cells::Visit(list, [&](void* owner) { return Eligible(owner); }, add)) {
        for (auto* n=end->Next; n!=end; n=n->Next)
            if (auto* entry=Eligible(n->Item->Owner)) add(n->Item, *entry);
    }
    // Original re-reads the width only when the first list was nonempty.
    if(hadEntries)width=grid->Width;
    auto* owner=static_cast<Player*>(player_);
    list=grid->Factions[owner->Index].Cells[static_cast<I32>(static_cast<U32>(width)*static_cast<U32>(y)+static_cast<U32>(x))];
    end=&list->Sentinel;
    for(auto* n=end->Next;n!=end;n=n->Next) {
        Object* object=n->Item->Owner;
        auto* entry=Eligible(object);
        if(!entry)continue;
        auto* item=n->Item;
        float weight=Weight(*entry);
        float value=Threat_Value(item,entry->type)/item->Divisor;
        value=value*(grid->CellHeight*grid->CellWidth);
        total=total+value*weight;
    }
    return total;
}
}
