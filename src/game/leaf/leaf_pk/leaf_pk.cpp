#include "game/gameobject/registry_resources.hpp"
#include "game/render/blob.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_pl/fleet_tolls.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include <windows.h>
#include <cmath>
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
template<class F> F Slot(void* object, std::size_t index) { return (*static_cast<F**>(object))[index]; }
// Partial GameObjectClass layout, as read by the position-reference and retreat routines.
struct Object {
    void** VTable;
    std::uint8_t Pad08[0x50];
    std::int32_t Owner;
    std::uint8_t Pad5c[0x1c];
    float Position[3];
    std::uint8_t Pad84[0x64];
    void* Projectile;
    std::uint8_t Padf0[0x1a8];
    void* Type;
    void* Model;
    std::uint8_t Pad2a8[8];
    void* Team;
    std::uint8_t Pad2b8[0x7f];
    std::int8_t Containment;
    std::uint8_t Pad338[0x10];
    std::int8_t Attachment;
};
static_assert(offsetof(Object,Owner)==0x58);
static_assert(offsetof(Object,Position)==0x78);
static_assert(offsetof(Object,Projectile)==0xe8);
static_assert(offsetof(Object,Type)==0x298);
static_assert(offsetof(Object,Model)==0x2a0);
static_assert(offsetof(Object,Team)==0x2b0);
static_assert(offsetof(Object,Containment)==0x337);
static_assert(offsetof(Object,Attachment)==0x348);
struct Type { std::uint8_t Pad00[0x7a]; std::uint8_t Retreat; std::uint8_t Pad7b[0x29]; std::uint8_t PositionFlag; std::uint8_t Pada5[0x15e3]; std::int32_t PathField; std::uint8_t Pad168c[0x95c]; std::int32_t ProjectileMode; };
static_assert(offsetof(Type,Retreat)==0x7a);
static_assert(offsetof(Type,PositionFlag)==0xa4);
static_assert(offsetof(Type,PathField)==0x1688);
static_assert(offsetof(Type,ProjectileMode)==0x1fe8);
struct Projectile { std::uint8_t Pad00[8]; void* Target; std::int32_t Attachment; };
static_assert(offsetof(Projectile,Target)==8);
static_assert(offsetof(Projectile,Attachment)==0x10);
struct PositionReference { float Point[3]; float Other[3]; float Cached[3]; std::int32_t Kind; Object* Target; void* Attachment; };
static_assert(offsetof(PositionReference,Point)==0);
static_assert(offsetof(PositionReference,Other)==0xc);
static_assert(offsetof(PositionReference,Cached)==0x18);
static_assert(offsetof(PositionReference,Kind)==0x24);
static_assert(offsetof(PositionReference,Target)==0x28);
static_assert(offsetof(PositionReference,Attachment)==0x30);
struct Attachment { std::uint8_t Pad00[0x18]; std::int32_t Index; };
static_assert(offsetof(Attachment,Index)==0x18);
struct Selection { std::uint8_t Pad00[0x378]; std::string* First; std::string* Last; std::uint8_t Pad388[0x24]; std::uint8_t Allow; std::uint8_t Exact; std::uint8_t Masks; };
static_assert(offsetof(Selection,First)==0x378);
static_assert(offsetof(Selection,Last)==0x380);
static_assert(offsetof(Selection,Allow)==0x3ac);
static_assert(offsetof(Selection,Exact)==0x3ad);
static_assert(offsetof(Selection,Masks)==0x3ae);
struct Behavior { std::uint8_t Pad00[0x28]; Object* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
struct Retreat { std::uint8_t Pad00[0x1c]; std::int32_t Player; };
static_assert(offsetof(Retreat,Player)==0x1c);
struct Mode { std::uint8_t Pad00[0x18]; void* Registry; };
static_assert(offsetof(Mode,Registry)==0x18);
// Intrusive multi-list: sentinel at registry record +8, next at +8, member at +0x18.
struct Node { void* Previous; Node* Next; std::uint8_t Pad10[8]; std::uint8_t* Member; };
static_assert(offsetof(Node,Next)==8);
static_assert(offsetof(Node,Member)==0x18);
struct RegistryRecord { std::uint8_t Pad00[8]; Node Sentinel; };
static_assert(offsetof(RegistryRecord,Sentinel)==8);
// alBlob derives alRenderable (CullObjectClass at +0x20). TreeCullClass
// 14020e600 allocates the links, stores its this at +0, and attaches at +8
// of the CullObjectClass subobject via 14023e080.
struct CullLink { void* System; void* Object; CullLink* Next; };
static_assert(offsetof(CullLink,System)==0);
static_assert(offsetof(CullLink,Next)==0x10);
struct BlobParent { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
static_assert(offsetof(BlobParent,Flags)==0x30);
struct Matrix { float Row[3][4]; };
static_assert(sizeof(Matrix)==0x30);
static_assert(offsetof(Matrix,Row)==0);
struct Blob { std::uint8_t Pad00[0x28]; CullLink* Links; std::uint8_t Flags; std::uint8_t Pad31[0x67]; float Bounds[6]; BlobParent* Parent; std::uint8_t Padb8[0x18]; Matrix Transform; float Scale[2]; float Angle; float Position[3]; float Alpha; std::uint8_t Pad11c[0x20]; float Corners[4][3]; };
static_assert(offsetof(Blob,Links)==0x28);
static_assert(offsetof(Blob,Flags)==0x30);
static_assert(offsetof(Blob,Bounds)==0x98);
static_assert(offsetof(Blob,Parent)==0xb0);
static_assert(offsetof(Blob,Transform)==0xd0);
static_assert(offsetof(Blob,Scale)==0x100);
static_assert(offsetof(Blob,Angle)==0x108);
static_assert(offsetof(Blob,Position)==0x10c);
static_assert(offsetof(Blob,Alpha)==0x118);
static_assert(offsetof(Blob,Corners)==0x13c);
// StoryModeClass callbacks are installed by 14030ae50, arguments 19 and 33.
// 14004b250 supplies 140037810 (bool, no args) and 140037ce0 (vector*, no args).
struct Story { std::uint8_t Pad00[0x21a0]; void* Event; std::uint8_t Pad21a8[0x688]; bool (*HasSelection)(); std::uint8_t Pad2838[0x78]; game_stl::Vector<Object*>* (*GetSelection)(); };
static_assert(offsetof(Story,Event)==0x21a0);
static_assert(offsetof(Story,HasSelection)==0x2830);
static_assert(offsetof(Story,GetSelection)==0x28b0);
struct StoryEvent { std::uint8_t Pad00[0xa8]; std::int32_t Kind; };
static_assert(offsetof(StoryEvent,Kind)==0xa8);
struct PlayerFlags { std::uint8_t Pad00[0x10b]; std::uint8_t Enabled; std::uint8_t EasilyBribed; };
static_assert(offsetof(PlayerFlags,Enabled)==0x10b);
static_assert(offsetof(PlayerFlags,EasilyBribed)==0x10c);
struct Player { std::uint8_t Pad00[0x68]; PlayerFlags* Flags; };
static_assert(offsetof(Player,Flags)==0x68);
struct Planetary { std::uint8_t Pad00[0x2f4]; std::int32_t State; };
static_assert(offsetof(Planetary,State)==0x2f4);
struct PlanetObject { std::uint8_t Pad00[0xb8]; Planetary* Data; };
static_assert(offsetof(PlanetObject,Data)==0xb8);
struct MeshEntry { void* Geometry; void* Extra; };
static_assert(sizeof(MeshEntry)==0x10);
static_assert(offsetof(MeshEntry,Geometry)==0);
// alRenderableMesh, RTTI vtable 140819778; fields read in slot 16.
struct Mesh { std::uint8_t Pad00[0x30]; std::int8_t Flags; std::uint8_t Pad31[0x8f]; std::uint32_t Mask; std::uint8_t Padc4[0x2c]; MeshEntry* Entries; std::int32_t Count; };
static_assert(offsetof(Mesh,Flags)==0x30);
static_assert(offsetof(Mesh,Mask)==0xc0);
static_assert(offsetof(Mesh,Entries)==0xf0);
static_assert(offsetof(Mesh,Count)==0xf8);
struct Hit { std::uint8_t HasPoint; std::uint8_t Pad01[0xb]; float Normal[3]; float Point[3]; };
static_assert(offsetof(Hit,HasPoint)==0);
static_assert(offsetof(Hit,Normal)==0xc);
static_assert(offsetof(Hit,Point)==0x18);
struct Segment { float Start[3]; float End[3]; std::uint8_t Remaining[0x20]; };
static_assert(offsetof(Segment,Start)==0);
static_assert(offsetof(Segment,End)==0xc);
static_assert(sizeof(Segment)==0x38);
struct MeshQuery { Hit* Result; void* Object; std::uint8_t Flag; std::uint8_t Pad11[3]; std::uint32_t Mask; Segment Ray; };
static_assert(offsetof(MeshQuery,Result)==0);
static_assert(offsetof(MeshQuery,Object)==8);
static_assert(offsetof(MeshQuery,Flag)==0x10);
static_assert(offsetof(MeshQuery,Mask)==0x14);
static_assert(offsetof(MeshQuery,Ray)==0x18);
static_assert(sizeof(MeshQuery)==0x50);
struct Camera { std::uint8_t Pad00[0x18]; float Position[3]; };
static_assert(offsetof(Camera,Position)==0x18);
struct Cinematic { std::uint8_t Pad00[8]; Camera* View; std::uint8_t Pad10[0x194]; float BaseDistance; float DistanceScale; std::uint8_t Pad1ac[8]; float Yaw; float Pitch; std::uint8_t Pad1bc[0x15c]; Object* Target; };
static_assert(offsetof(Cinematic,View)==8);
static_assert(offsetof(Cinematic,BaseDistance)==0x1a4);
static_assert(offsetof(Cinematic,DistanceScale)==0x1a8);
static_assert(offsetof(Cinematic,Yaw)==0x1b4);
static_assert(offsetof(Cinematic,Pitch)==0x1b8);
static_assert(offsetof(Cinematic,Target)==0x318);
struct TeamData { std::uint8_t Pad00[0x10]; Object** Members; std::int32_t Count; std::uint8_t Pad1c[0x24]; float Radius; std::uint8_t Pad44[0x48]; float Center[3]; float Extent[3]; float Formation[3]; };
static_assert(offsetof(TeamData,Members)==0x10);
static_assert(offsetof(TeamData,Count)==0x18);
static_assert(offsetof(TeamData,Radius)==0x40);
static_assert(offsetof(TeamData,Center)==0x8c);
static_assert(offsetof(TeamData,Extent)==0x98);
static_assert(offsetof(TeamData,Formation)==0xa4);
struct TeamObject { std::uint8_t Pad00[0xa8]; void* LocomotorData; std::uint8_t Padb0[0x60]; TeamData* Data; };
static_assert(offsetof(TeamObject,LocomotorData)==0xa8);
static_assert(offsetof(TeamObject,Data)==0x110);
struct FormationData { std::uint8_t Pad00[0x1cc]; std::int32_t First; std::int32_t Second; };
static_assert(offsetof(FormationData,First)==0x1cc);
static_assert(offsetof(FormationData,Second)==0x1d0);
struct FormationSystem { std::uint8_t Pad00[0x38]; std::uint8_t Records[1]; };
static_assert(offsetof(FormationSystem,Records)==0x38);
struct PositionNode { std::uint8_t Pad00[0x84]; float Position[3]; };
static_assert(offsetof(PositionNode,Position)==0x84);
struct InspectRecord { std::uint8_t Storage[0x1a8]; };
static_assert(sizeof(InspectRecord)==0x1a8);
struct ObjectRecord { std::uint32_t Kind; std::uint8_t Pad04[4]; void* Key; DynamicVectorClass<void*> Objects; std::int32_t References; std::int32_t Tag; std::uint8_t Flag; std::uint8_t Pad31[7]; };
static_assert(offsetof(ObjectRecord,Kind)==0);
static_assert(offsetof(ObjectRecord,Key)==8);
static_assert(offsetof(ObjectRecord,Objects)==0x10);
static_assert(offsetof(ObjectRecord,References)==0x28);
static_assert(offsetof(ObjectRecord,Tag)==0x2c);
static_assert(offsetof(ObjectRecord,Flag)==0x30);
static_assert(sizeof(ObjectRecord)==0x38);
using Objects=DynamicVectorClass<Object*>;
void Init(Objects& objects) { gameobject::Install_Registry_Vector_Table(&objects,gameobject::Registry_Vector::Pointers); objects.Vector=nullptr; objects.ActiveCount=0; objects.VectorMax=0; objects.IsAllocated=0; }
void Free(Objects& objects) {
    gameobject::Install_Registry_Vector_Table(&objects,gameobject::Registry_Vector::Pointers);
    if (!objects.Vector) return;
    if (objects.IsAllocated) { auto heap=(*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); (*reimpl::at<BOOL (*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects.Vector); }
    else reimpl::call<void>(0x140769c94,objects.Vector);
}
int Mode_Type() { auto* mode=game::Active_Game_Mode(); return mode ? static_cast<int>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>(); }
float* Copy(float* out,const float* in) { out[0]=in[0]; out[1]=in[1]; out[2]=in[2]; return out; }
float Sqrt(float value) { return foundation::Square_Root(value); }
float Clamp(float v) { return v<0.0f ? 0.0f : (v<1.0f ? v : (v==v ? 1.0f : v)); }
}

namespace leaf {
void* Sift_Inspect_Record_Up_PK(void* base,std::int64_t hole,std::int64_t top,void* value,bool (*compare)(void*,void*)) {
    auto* records=static_cast<InspectRecord*>(base);
    while (top<hole) { const auto parent=(hole-1)>>1; if (!compare(records+parent,value)) break; Move_Inspect_Record_OW(records+hole,records+parent); hole=parent; }
    return Move_Inspect_Record_OW(records+hole,value);
}
REIMPL_REPLACE(0x14010d930,leaf::Sift_Inspect_Record_Up_PK);

std::uint32_t Selection_Contains_Required_Types_PK(void* self,void* object) {
    auto* filter=static_cast<Selection*>(self);
    if (!object) return 1;
    if (filter->First==filter->Last && !filter->Masks) { if (filter->Allow) return 1; return Get_Object_Gate(object)==0; }
    Objects objects; Init(objects); bool result=true;
    if (filter->Masks) {
        // GameObjectClass/IRootClass slot 2: Get_Interface(int32), root_class.hpp.
        void* behavior=Slot<void* (*)(void*,std::int32_t)>(object,2)(object,4);
        result=Selection_Matches_Masks_OW(behavior,static_cast<Behavior*>(behavior)->Owner)!=0;
    } else {
        Append_Contained_Objects_CF(object,&objects,1);
        for (std::uint32_t i=0;i<static_cast<std::uint64_t>(filter->Last-filter->First);++i) {
            void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),filter->First+i);
            bool found=false;
            for (int j=0;j<objects.ActiveCount;++j) if (GameObject_Get_Effective_Type_OV(objects.Vector[j])==type) { found=true; break; }
            if (!found) { result=false; break; }
        }
        if (result && filter->Exact) { objects.ActiveCount=0; Append_Contained_Objects_CF(object,&objects,0); result=objects.ActiveCount==static_cast<std::int32_t>(filter->Last-filter->First); }
    }
    Free(objects); return result ? 1u : 0u;
}
REIMPL_REPLACE(0x140451e20,leaf::Selection_Contains_Required_Types_PK);

float LandRetreatCoordinatorClass_Weight_PK(void* self) {
    auto* retreat=static_cast<Retreat*>(self);
    float weight=*engine::config::Game_Constants_Field<float,0x11710>();
    auto* mode=reinterpret_cast<Mode*>(game::Active_Game_Mode());
    auto* registry=static_cast<RegistryRecord*>(Record72_At_Index_Entry(mode->Registry,retreat->Player));
    for (Node* node=registry->Sentinel.Next;node!=&registry->Sentinel;node=node->Next) {
        auto* object=node->Member ? reinterpret_cast<Object*>(node->Member-0x18) : nullptr;
        if (object && static_cast<Type*>(GameObject_Get_Effective_Type_OV(object))->Retreat) return weight<1.0f ? weight : 1.0f;
    }
    auto* id=static_cast<std::uint32_t*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()));
    if (!id) return weight;
    void* planet=reimpl::original<void* (*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),game::Active_Game_Mode(),*id);
    if (!planet) return weight;
    auto* groups=static_cast<Objects*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));
    if (!groups) return weight;
    for (int i=0;i<groups->ActiveCount;++i) {
        Object* object=groups->Vector[i];
        if (!object || object->Owner==retreat->Player || Get_Object_Gate(object)) continue;
        Objects objects; Init(objects); Append_Contained_Objects_CF(object,&objects,0);
        bool found=false;
        for (int j=0;j<objects.ActiveCount;++j) if (objects.Vector[j]->Containment==-1 && !Get_Object_Gate(objects.Vector[j])) { found=true; break; }
        if (found) { weight+=*engine::config::Game_Constants_Field<float,0x11714>(); weight=weight<1.0f ? weight : 1.0f; Free(objects); return weight; }
        Free(objects);
    }
    return weight<1.0f ? weight : 1.0f;
}
REIMPL_REPLACE(0x140535240,leaf::LandRetreatCoordinatorClass_Weight_PK);

bool Projectile_Intersect_Terrain_PK(void*,void* object,const float* start,const float* end,void* result) {
    auto* obj=static_cast<Object*>(object);
    if (Mode_Type()!=1) return false;
    if (static_cast<std::uint32_t>(static_cast<Type*>(obj->Type)->ProjectileMode)+1u<2u) {
        auto* projectile=static_cast<Projectile*>(obj->Projectile);
        if (!projectile) return false;
        if (projectile->Target) {
            // Original local at rsp+0x20 extends to the next local at +0x30.
            alignas(16) std::uint8_t position[0x10];
            auto* target=projectile->Attachment<0 ? static_cast<float*>( ::gameobject::Position_With_Type_Offset<void*, void*>(projectile->Target,position)) : static_cast<float*>(Get_Attachment_Position_BU(projectile->Target,position,projectile->Attachment));
            bool same=true;
            for (int i=0;i<3;++i) if ((target[i]-obj->Position[i]<0.0f)!=(end[i]-start[i]<0.0f)) { same=false; break; }
            if (same) return false;
        }
    }
    return Terrain_Intersect_Segment_MP(SceneClass_Get_Root_LW(reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(obj))),start,end,result)!=0;
}
REIMPL_REPLACE(0x1404d0630,leaf::Projectile_Intersect_Terrain_PK);

float* Resolve_Position_Reference_PK(void* self,float* out,void* object) {
    auto* ref=static_cast<PositionReference*>(self); auto* obj=static_cast<Object*>(object);
    if (ref->Kind==1) return Copy(out,ref->Point);
    if (ref->Kind==2) {
        const float z=obj ? obj->Position[2] : 0.0f;
        const float y=((ref->Point[1]-ref->Other[1])/(ref->Point[2]-ref->Other[2]))*(z-ref->Other[2])+ref->Other[1];
        const float x=((ref->Point[0]-ref->Other[0])/(ref->Point[2]-ref->Other[2]))*(z-ref->Other[2])+ref->Other[0];
        out[1]=y; out[2]=z; out[0]=x; return out;
    }
    if (ref->Kind==3 && ref->Target) {
        if (obj && (ref->Cached[0]!=1.0e18f || ref->Cached[1]!=1.0e18f || ref->Cached[2]!=1.0e18f)) {
            if (Check_Mode_Grid_Points_PC(game::Active_Game_Mode(),obj->Owner,ref->Target,1)) return Copy(out,ref->Cached);
            if (leaf::Timeout_Check_Field_2BC_Entry(ref->Target) && !static_cast<Type*>(obj->Type)->PositionFlag) return Copy(out,obj->Position);
        }
        if (ref->Attachment) { Get_Attachment_Position_BU(ref->Target,out,static_cast<Attachment*>(ref->Attachment)->Index); return out; }
        if (Mode_Type()==1 && obj && ref->Target->Attachment!=-1) {
            // GameObjectClass primary slot 2: Get_Interface, transport id 9.
            void* transport=Slot<void* (*)(void*,std::int32_t)>(obj,2)(obj,9);
            if (transport) { auto* target=static_cast<Object*>(Resolve_Transport_Target_NY(transport,ref->Target)); if (target) return Copy(out,target->Position); }
        }
        return Copy(out,ref->Target->Position);
    }
    if (ref->Kind==4 && obj) return Copy(out,obj->Position);
    out[0]=0.0f; out[1]=0.0f; out[2]=0.0f; return out;
}
REIMPL_REPLACE(0x140583680,leaf::Resolve_Position_Reference_PK);

float* Compute_Avoidance_Side_PK(float* out,void* object,void* other,const float* direction,float scale) {
    auto* obj=static_cast<Object*>(object); auto* target=static_cast<Object*>(other);
    if (obj && target && (!obj->Team || obj->Team!=target->Team)) {
        // GameModeClass slot 69, land 0x1403b8070 / space 0x1404d77d0: no arguments, pointer result.
        void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
        if (system) {
            void* group=gameobject::Locomotor_Formation(system,obj);
            float weight;
            if (group && Ptr_A8_Field_1f0_Equals(reinterpret_cast<std::uint64_t>(group),target)) {
                // Stack buffers at +0x48 and +0x68; latter extends to saved xmm9 at +0xa0.
                alignas(16) std::uint8_t target_bounds[0x20], object_bounds[0x38];
                void* b=Construct_Rotated_Bounds_KR(target,target_bounds);
                void* a=Construct_Rotated_Bounds_KR(obj,object_bounds);
                weight=Clamp(Box_Overlap_Fraction(a,b));
            } else {
                const float a=GameObject_Get_Bounds_Radius_OV(obj), b=GameObject_Get_Bounds_Radius_OV(target);
                const float range=((b+a)*1.3f)*scale;
                if (range<=0.0f) { out[0]=out[1]=out[2]=0.0f; return out; }
                const float y=obj->Position[1]-target->Position[1], x=obj->Position[0]-target->Position[0], z=obj->Position[2]-target->Position[2];
                weight=Clamp(1.0f-Sqrt((y*y+x*x)+z*z)/range);
            }
            if (weight!=0.0f) {
                const float a=GameObject_Get_Bounds_Radius_OV(obj), b=GameObject_Get_Bounds_Radius_OV(target);
                const float dx=direction[0], dy=-direction[1];
                const float side=dy*(target->Position[0]-obj->Position[0])+(target->Position[1]-obj->Position[1])*dx;
                float position[2]={target->Position[0],target->Position[1]}, dir[2]={dx,direction[1]};
                std::uint8_t first=1, second=1;
                reimpl::original<void (*)(const float*,float,const float*,std::int32_t,std::uint8_t*,std::uint8_t*)>(0x1405c66a0)(position,(b+a)*1.3f,dir,static_cast<Type*>(obj->Type)->PathField,&first,&second);
                if (side<0.0f && first) { out[1]=dx*weight; out[0]=dy*weight; out[2]=0.0f; return out; }
                if (second) { out[2]=-0.0f; out[1]=-(dx*weight); out[0]=-(dy*weight); return out; }
            }
        }
    }
    out[0]=out[1]=out[2]=0.0f; return out;
}
REIMPL_REPLACE(0x1405c71a0,leaf::Compute_Avoidance_Side_PK);

std::uintptr_t Add_Object_Record_PK(void*,void* records,std::uint32_t kind,void* key,void* object,std::int32_t tag) {
    auto* list=static_cast<DynamicVectorClass<ObjectRecord>*>(records);
    for (int i=0;i<list->ActiveCount;++i) {
        if (list->Vector[i].Key!=key || list->Vector[i].Tag!=tag) continue;
        ++list->Vector[i].References; auto* record=list->Vector+i;
        const int capacity=record->Objects.VectorMax;
        if (record->Objects.ActiveCount>=capacity) Resize_Pointer_Vector_BV(&record->Objects,static_cast<std::uint32_t>(capacity)+(capacity/10<10 ? 10u : static_cast<std::uint32_t>(capacity/10)),0,1);
        record->Objects.Vector[record->Objects.ActiveCount]=object; ++record->Objects.ActiveCount;
        return reinterpret_cast<std::uintptr_t>(object);
    }
    ObjectRecord record; record.Kind=kind; record.Key=key;
    gameobject::Install_Registry_Vector_Table(&record.Objects,gameobject::Registry_Vector::Pointers);
    record.Objects.Vector=reimpl::call<void**>(0x140769c9c,std::uint64_t{0x50});
    record.Objects.Vector[0]=object; record.Objects.ActiveCount=1; record.Objects.VectorMax=10; record.Objects.IsAllocated=0;
    record.References=1; record.Tag=tag; record.Flag=0;
    const int capacity=list->VectorMax;
    if (list->ActiveCount>=capacity) Reserve_Object_Records_OX(list,capacity+(capacity/10<10 ? 10 : capacity/10),0,1);
    const int index=list->ActiveCount; list->ActiveCount=index+1;
    void* result=Assign_Pointer_Vector_Record_KK(list->Vector+index,&record);
    if (!record.Objects.Vector) return reinterpret_cast<std::uintptr_t>(result);
    if (record.Objects.IsAllocated) { auto heap=(*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); return static_cast<std::uint32_t>((*reimpl::at<BOOL (*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,record.Objects.Vector)); }
    return reimpl::original<std::uintptr_t (*)(void*)>(0x140769c94)(record.Objects.Vector);
}
REIMPL_REPLACE(0x1402de9f0,leaf::Add_Object_Record_PK);
}

namespace leaf {
std::uint32_t alRenderableMesh_Intersect_PK(void* self,void* query){return engine::graphics::Intersect_Renderable_Mesh(self,query);}

std::uintptr_t Cinematic_Adjust_Distance_PK(void* self,float delta) {
    auto* cinematic=static_cast<Cinematic*>(self); Camera* view=cinematic->View;
    if (!view) return reimpl::original<std::uintptr_t (*)(void*)>(0x14049b5c0)(self);
    auto* mode=game::Active_Game_Mode();
    const float distance=cinematic->BaseDistance*cinematic->DistanceScale;
    float upper=distance, lower=0.0f;
    const float step=delta/120.0f;
    if (cinematic->Target) {
        alignas(16) float bounds[12];
        if (cinematic->Target->Model) {
            // ModelClass slot 12 (140264a10) forwards to alRenderable slot 10,
            // which fills six floats (alHModel 14012c660, mesh 14014c4e0).
            Slot<void (*)(void*,void*)>(cinematic->Target->Model,12)(cinematic->Target->Model,bounds);
        } else std::memcpy(bounds,GameObject_Get_Bounds_PA(cinematic->Target),6*sizeof(float));
        lower=Sqrt((bounds[4]*bounds[4]+bounds[3]*bounds[3])+bounds[5]*bounds[5])*3.0f;
        upper=Sqrt((bounds[4]*bounds[4]+bounds[3]*bounds[3])+bounds[5]*bounds[5])*10.0f;
    }
    const float wanted=distance-step*25.0f;
    mode->Get_Sub_Mode_Type();
    const float chosen=lower>wanted ? lower : (upper<wanted ? upper : wanted);
    cinematic->DistanceScale=chosen/cinematic->BaseDistance;
    Matrix matrix={{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};
    Rotate_Transform_X_BW(&matrix,((2.0f*3.1415927410125732f)/360.0f)*90.0f);
    Rotate_Matrix_Y_BT(&matrix,((2.0f*3.1415927410125732f)/360.0f)*cinematic->Yaw);
    const auto result=reimpl::original<std::uintptr_t (*)(void*,float)>(0x1402cf8d0)(&matrix,((2.0f*3.1415927410125732f)/360.0f)*cinematic->Pitch);
    for (int i=0;i<3;++i) { auto* row=matrix.Row[i]; view->Position[i]=row[3]+((row[1]*0.0f+row[0]*0.0f)+(-chosen)*row[2]); }
    // Integer RAX of the final rotation passes through the remaining MOVSS stores.
    return result;
}
REIMPL_REPLACE(0x1404ac520,leaf::Cinematic_Adjust_Distance_PK);

std::uint32_t TeamBehaviorClass_Update_Bounds_PK(void* self,void* object,std::uint32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    auto* behavior=static_cast<Behavior*>(self); auto* obj=static_cast<TeamObject*>(object); TeamData* team=obj->Data;
    if (!team) return 0x650000;
    const auto count=team->Count;
    for (int i=0;i<3;++i) { team->Center[i]=0.0f; team->Extent[i]=0.0f; }
    float position[3]={0,0,0}, radius=0.0f;
    for (int i=0;i<count;++i) {
        Object* member=team->Members[i]; alignas(16) float bounds[8];
        if (member->Model) ModelClass_World_Bounds_OV(member->Model,bounds);
        else for (int k=0;k<3;++k) { bounds[k]=(member->Position[k]+member->Position[k])*0.5f; bounds[k+3]=std::fabs(member->Position[k]-member->Position[k])*0.5f; }
        if (i==0) { for (int k=0;k<3;++k) { team->Center[k]=bounds[k]; team->Extent[k]=bounds[k+3]; } }
        else for (int k=0;k<3;++k) {
            const float oldmax=team->Center[k]+team->Extent[k], othermax=bounds[k]+bounds[k+3];
            const float oldmin=team->Center[k]-team->Extent[k], othermin=bounds[k]-bounds[k+3];
            const float high=oldmax>othermax ? oldmax : othermax, low=oldmin<othermin ? oldmin : othermin;
            team->Center[k]=(high+low)*0.5f; team->Extent[k]=std::fabs(high-low)*0.5f;
        }
    }
    if (count>0) { radius=(team->Extent[0]>team->Extent[1] ? team->Extent[0] : team->Extent[1])*2.0f; for (int i=0;i<3;++i) position[i]=team->Center[i]; }
    // GameObjectClass slot 2 = Get_Interface(1); LocomotorBehaviorClass slot 70
    // (14013b7d0 / 14017dc70) returns a bool without further arguments.
    void* locomotor=Slot<void* (*)(void*,std::int32_t)>(behavior->Owner,2)(behavior->Owner,1);
    if (!locomotor || !Slot<bool (*)(void*)>(locomotor,70)(locomotor)) Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Owner),position,0);
    auto* owner=reinterpret_cast<TeamObject*>(behavior->Owner);
    if (owner->Data) owner->Data->Radius=radius;
    if (Mode_Type()==2) {
        auto* data=reinterpret_cast<TeamObject*>(behavior->Owner)->Data;
        if (data && Get_First_Node_Link(data)) { auto* node=static_cast<PositionNode*>(Get_First_Node_Link(data)); Set_Object_Position_Pair(behavior->Owner,node->Position); }
        Update_Formation_Local_Positions_NX(self);
        void* system=engine::modes::fighter_cells::Get();
        bool first=Owner_Cell_Contains_Value_1c4_Entry(system,behavior->Owner);
        system=engine::modes::fighter_cells::Get();
        bool second=Owner_Cell_Contains_Value_1cc_Entry(system,behavior->Owner);
        if (!first && !second) {
            auto* current=reinterpret_cast<TeamObject*>(behavior->Owner)->Data;
            Copy(team->Formation,current ? current->Center : reimpl::at<float>(0x140b2f008));
        } else if (second) {
            auto* current=reinterpret_cast<TeamObject*>(behavior->Owner);
            auto* formation=static_cast<FormationData*>(current->LocomotorData);
            const auto index=formation->Second, kind=formation->First;
            auto* manager=reinterpret_cast<FormationSystem*>(engine::modes::fighter_cells::Get());
            auto* point=engine::modes::fighter_cells::Cell_Center_Point(manager->Records,behavior->Owner,kind,index);
            float newposition[3]; Copy(newposition,point); Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Owner),newposition,0);
        }
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140405b10,leaf::TeamBehaviorClass_Update_Bounds_PK);
}

namespace leaf {
std::uintptr_t alBlob_Set_Transform_PK(void* self,const float* position,float angle,const float* scale,float alpha) {
    auto* blob=static_cast<Blob*>(self);
    const auto thread=(*reimpl::at<DWORD (*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if (thread==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return thread;
    // UCOMISS + JNE treats unordered pairs as equal in this routine.
    auto different=[](float a,float b) { return a==a && b==b && a!=b; };
    const bool moved=different(blob->Position[0],position[0]) || different(blob->Position[1],position[1]) || different(blob->Position[2],position[2]);
    const bool rotated=different(angle,blob->Angle);
    if (!different(scale[0],blob->Scale[0]) && !different(blob->Scale[1],scale[1]) && !moved && !rotated) {
        if (different(alpha,blob->Alpha)) return reimpl::original<std::uintptr_t (*)(void*)>(0x14013b3b0)(self);
        return thread&0xffffff00u;
    }
    blob->Scale[0]=scale[0]; blob->Scale[1]=scale[1]; blob->Angle=angle; Copy(blob->Position,position);
    blob->Transform={{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; blob->Alpha=alpha;
    Translate_Affine_Matrix(&blob->Transform,blob->Position);
    const float radians=blob->Angle; std::uint32_t bits; std::memcpy(&bits,&radians,4);
    const float sine=(bits&0x7f800000u)>0x1d000000u ? foundation::Sine(radians) : radians;
    const float cosine=(bits&0x7f800000u)>0x1d000000u ? foundation::Cosine(radians) : 1.0f;
    for (int i=0;i<3;++i) { auto* row=blob->Transform.Row[i]; const float x=row[0],y=row[1]; row[1]=y*cosine-x*sine; row[0]=x*cosine+y*sine; }
    const float sx=scale[0],sy=scale[1];
    for (int i=0;i<3;++i) { auto* row=blob->Transform.Row[i]; row[0]=sx*row[0]; row[1]=sy*row[1]; }
    for (int i=0;i<3;++i) { auto* row=blob->Transform.Row[i]; row[3]=row[3]-(row[1]+row[0])*0.5f; }
    for (int c=0;c<4;++c) {
        const float x=engine::graphics::Blob_Quad_UV[c*2], y=engine::graphics::Blob_Quad_UV[c*2+1];
        for (int i=0;i<3;++i) { auto* row=blob->Transform.Row[i]; blob->Corners[c][i]=((c==0 && i==0) ? x*row[0]+y*row[1] : y*row[1]+x*row[0])+row[3]; }
    }
    reimpl::original<std::uintptr_t (*)(void*)>(0x14013b3b0)(self);
    auto* parent=blob->Parent; blob->Flags|=0x10;
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(parent);
    if (parent && (parent->Flags&0x40)) {
        result=Update_Renderable_Bounds_OW(self,nullptr);
        for (auto* link=blob->Links;link;link=link->Next) {
            // CullSystemClass slot 4, concrete TreeCullClass 14020f0a0:
            // (this, link, six-float bounds), ignored integer RAX passes through.
            result=Slot<std::uintptr_t (*)(void*,void*,const float*)>(link->System,4)(link->System,link,blob->Bounds);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14013a460,leaf::alBlob_Set_Transform_PK);

std::int32_t Story_Sum_Selected_Population_PK(void* self,void* selected) {
    auto* story = static_cast<Story*>(self);
    auto* objects = static_cast<DynamicVectorClass<GameObjectClass*>*>(selected);
    if (!story || !story->GetSelection || !story->HasSelection || !objects || !objects->Vector ||
        objects->Count() <= 0 || objects->Count() > objects->VectorMax) return 0;
    if (!story->HasSelection()) {
        auto* event = static_cast<StoryEvent*>(story->Event);
        if (!event || (event->Kind != 0x1f2 && event->Kind != 0x206)) return 0;
    }
    bool any = false;
    for (int i = 0; i < objects->Count(); ++i) {
        if ((*objects)[i] && !Get_Object_Gate((*objects)[i])) { any = true; break; }
    }
    if (!any) return 0;
    auto* selection = story->GetSelection();
    if (!selection || !selection->First || !selection->Last || !selection->End ||
        selection->Last <= selection->First || selection->Last > selection->End || selection->size() < 3) return 0;
    auto* current = static_cast<Player*>(Current_Pointer(::players::Primary_Field<void>()));
    if (!current || !current->Flags || !current->Flags->Enabled) return 0;

    // Snapshot intermediate stops before querying their behaviors.
    const std::vector<Object*> stops(selection->First + 1, selection->Last - 1);
    std::int32_t sum = 0;
    for (auto* object : stops) {
        if (!object) return 0;
        auto* data = reinterpret_cast<PlanetObject*>(object)->Data;
        if (!data) return 0;
        if (data->State == -1) continue;
        auto* planetary = Slot<void* (*)(void*,std::int32_t)>(object,2)(object,3);
        if (!planetary || static_cast<BehaviorClass*>(planetary)->Owner != reinterpret_cast<GameObjectClass*>(object))
            return 0;
        auto* player = ::players::Native_Index_Lookup<Player* (*)(void*,std::int32_t)>()(
            ::players::Primary_Field<void>(), object->Owner);
        if (!player || !player->Flags) return 0;
        void* owner = Planetary_Find_Owner_NF(planetary);
        if (!owner || owner == current) continue;
        const auto cost = Base_Bribe_Cost_PL(*objects, player->Flags->EasilyBribed);
        if (!cost || *cost > INT32_MAX - sum) return 0;
        sum += *cost;
    }
    return sum;
}
REIMPL_REPLACE(0x1403cb080,leaf::Story_Sum_Selected_Population_PK);
}
