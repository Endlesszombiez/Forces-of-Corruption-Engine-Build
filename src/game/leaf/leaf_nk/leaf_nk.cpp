#include "game/gameobject/team_types.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/application/runtime.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/anim/skeleton.hpp"
// Original names unknown except the RTTI class names. Layout evidence is the
// assigned function disassembly; virtual-call evidence is documented at each call.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <xmmintrin.h>

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
template<class Fn> Fn Slot(void* object, std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
// IRootClass::Get_Interface, GameObjectClass primary slot 2, 140395ac0.
void* Interface(void* object, std::int32_t id) { return Slot<void*(*)(void*, std::int32_t)>(object, 2)(object, id); }
struct Vec3 { float X, Y, Z; };
FIELD(Vec3,X,0); FIELD(Vec3,Y,4); FIELD(Vec3,Z,8); static_assert(sizeof(Vec3)==12);
struct TerrainCell { std::int16_t Height; std::uint8_t Material, Shadow; };
FIELD(TerrainCell,Height,0); FIELD(TerrainCell,Shadow,3); static_assert(sizeof(TerrainCell)==4);
// alTerrain: dimensions/height array and scale fields, renderer constructed as
// alD3dTerrainRender (14081b610) by the rendering subsystem.
struct Terrain {
    std::uint8_t Pad0[0x10]; std::int32_t Width, Height; std::uint8_t Pad18[8];
    TerrainCell* Cells; std::uint8_t Pad28[0x74]; float CellScale;
    std::uint8_t Pada0[4]; float HeightScale; std::uint8_t Pada8[0x30]; void* Renderer;
    std::uint8_t Pade0[0x44]; std::uint8_t ShadowDirty;
};
FIELD(Terrain,Width,0x10); FIELD(Terrain,Height,0x14); FIELD(Terrain,Cells,0x20);
FIELD(Terrain,CellScale,0x9c); FIELD(Terrain,HeightScale,0xa4); FIELD(Terrain,Renderer,0xd8); FIELD(Terrain,ShadowDirty,0x124);
struct Ray { Vec3 Start, End, Delta, Direction; float LengthSquared, Length; };
FIELD(Ray,Start,0); FIELD(Ray,End,0xc); FIELD(Ray,Delta,0x18); FIELD(Ray,Direction,0x24); FIELD(Ray,LengthSquared,0x30); FIELD(Ray,Length,0x34); static_assert(sizeof(Ray)==0x38);
// 0x28 bytes from rbp-79 to the next local rbp-51. Two padding bytes at
// +2 are not initialized by the original; all actual input fields are.
struct RayHit { std::uint16_t Flags; std::uint16_t Padding; float Fraction; std::uint32_t Unknown8, Material; Vec3 Normal; std::uint32_t Unknown1c; std::uint64_t Object; };
FIELD(RayHit,Flags,0); FIELD(RayHit,Fraction,4); FIELD(RayHit,Unknown8,8); FIELD(RayHit,Material,0xc); FIELD(RayHit,Normal,0x10); FIELD(RayHit,Unknown1c,0x1c); FIELD(RayHit,Object,0x20); static_assert(sizeof(RayHit)==0x28);
struct Record48 { std::uint8_t Data[0x30]; }; static_assert(sizeof(Record48)==0x30);
// alHModel's shared mesh state (copy constructor 14012b330 owns this at +e8).
// The first and +70 pointers implement IRefCountClass (1401f92b0/1401f92c0).
struct MeshState { void* Mesh; std::uint32_t Index; std::uint8_t Padc[4]; game_stl::Vector<std::uint8_t> Bytes; game_stl::Vector<Record48> Records[3]; void* Other; std::uint32_t OtherIndex; };
FIELD(MeshState,Mesh,0); FIELD(MeshState,Index,8); FIELD(MeshState,Bytes,0x10); FIELD(MeshState,Records,0x28); FIELD(MeshState,Other,0x70); FIELD(MeshState,OtherIndex,0x78);
// unordered_map<int, refcounted render resource> used by 140041680.
struct HashNode { HashNode* Next; HashNode* Previous; std::uint32_t Key; std::uint8_t Pad14[4]; void* Resource; };
FIELD(HashNode,Next,0); FIELD(HashNode,Previous,8); FIELD(HashNode,Key,0x10); FIELD(HashNode,Resource,0x18); static_assert(sizeof(HashNode)==0x20);
struct Bucket { HashNode* First; HashNode* Last; }; FIELD(Bucket,First,0); FIELD(Bucket,Last,8);
struct Hash { std::uint8_t Pad0[8]; HashNode* Head; std::uint64_t Size; Bucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
FIELD(Hash,Head,8); FIELD(Hash,Size,0x10); FIELD(Hash,Buckets,0x18); FIELD(Hash,Mask,0x30);
std::uint64_t HashKey(std::uint32_t key) {
    const auto value=(key^0xdeadbeefU)&0x7fffffffU;
    const auto result=static_cast<std::int32_t>((value%0x1f31dU)*0x41a7U-(value/0x1f31dU)*0xb14U);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(result<0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(result)+0x7fffffffU) : result));
}
void DestroyNode(Hash* map, HashNode* node) {
    // IRefCountClass slot 1: RefCountClass::Release, 1401f92c0.
    if(node->Resource) Slot<std::uint32_t(*)(void*)>(node->Resource,1)(node->Resource);
    game_stl::Game_Delete(node,0x20); --map->Size;
}
struct Gadget { void* VTable; std::uint8_t Pad8[0x8a]; std::uint8_t Focused; };
FIELD(Gadget,VTable,0); FIELD(Gadget,Focused,0x92);
struct GadgetNode { GadgetNode* Next; GadgetNode* Previous; Gadget* Value; };
FIELD(GadgetNode,Next,0); FIELD(GadgetNode,Previous,8); FIELD(GadgetNode,Value,0x10);
struct GadgetOwner { std::uint8_t Pad0[0xc8]; GadgetNode* Head; std::uint64_t Size; };
FIELD(GadgetOwner,Head,0xc8); FIELD(GadgetOwner,Size,0xd0);
struct GadgetEvent { std::int32_t Type; std::uint32_t X,Y; std::uint8_t Flag; std::uint8_t Padd[3]; std::uint64_t Payload; std::uint32_t Value; std::uint8_t Pad1c[4]; game_stl::WString Text; };
FIELD(GadgetEvent,Type,0); FIELD(GadgetEvent,X,4); FIELD(GadgetEvent,Y,8); FIELD(GadgetEvent,Flag,0xc); FIELD(GadgetEvent,Payload,0x10); FIELD(GadgetEvent,Value,0x18); FIELD(GadgetEvent,Text,0x20); static_assert(sizeof(GadgetEvent)==0x40);
struct Scroll { std::uint8_t Pad0[0x38]; std::uint8_t Enabled; std::uint8_t Pad39[0x9f]; std::uint32_t StartTime; std::uint8_t Paddc[0x10]; std::uint8_t Drag, Disabled, Blocked; std::uint8_t Padef[0xd]; std::uint8_t Special; std::uint8_t Padfd[3]; float OriginX,OriginY; std::uint8_t Pad108[0x7d8]; std::uint8_t Up,Down,Left,Right; };
FIELD(Scroll,Enabled,0x38); FIELD(Scroll,StartTime,0xd8); FIELD(Scroll,Drag,0xec); FIELD(Scroll,Disabled,0xed); FIELD(Scroll,Blocked,0xee); FIELD(Scroll,Special,0xfc); FIELD(Scroll,OriginX,0x100); FIELD(Scroll,OriginY,0x104); FIELD(Scroll,Up,0x8e0); FIELD(Scroll,Down,0x8e1); FIELD(Scroll,Left,0x8e2); FIELD(Scroll,Right,0x8e3);
struct ModeMarker { std::uint8_t Pad0[0x1f8]; std::int32_t Marker; }; FIELD(ModeMarker,Marker,0x1f8);
}

namespace leaf {
void* Erase_Resource_Hash_Range_NK(void* self, void* begin, void* end) {
    auto* map=static_cast<Hash*>(self); auto* first=static_cast<HashNode*>(begin); auto* stop=static_cast<HashNode*>(end);
    if(first==stop) return stop;
    auto* buckets=map->Buckets; auto* previous=first->Previous; auto* head=map->Head;
    auto* bucket=&buckets[HashKey(first->Key)&map->Mask]; auto* bucketFirst=bucket->First; auto* bucketLast=bucket->Last;
    auto* node=first;
    for(;;) {
        auto* removed=node; node=node->Next; DestroyNode(map,removed);
        if(removed==bucketLast) break;
        if(node==stop) { if(bucketFirst==first) bucket->First=node; previous->Next=node; node->Previous=previous; return stop; }
    }
    auto* tail=previous; if(bucketFirst==first) { bucket->First=head; tail=head; } bucket->Last=tail;
    while(node!=stop) {
        bucket=&buckets[HashKey(node->Key)&map->Mask]; bucketLast=bucket->Last;
        for(;;) {
            auto* removed=node; node=node->Next; DestroyNode(map,removed);
            if(removed==bucketLast) break;
            if(node==stop) { bucket->First=node; previous->Next=node; node->Previous=previous; return stop; }
        }
        bucket->First=head; bucket->Last=head;
    }
    previous->Next=node; node->Previous=previous; return stop;
}
REIMPL_REPLACE(0x140048a20,leaf::Erase_Resource_Hash_Range_NK);

std::uintptr_t alTerrain_Render_Query_NK(void* self) {
    if(!*engine::graphics::Terrain_Water_Query_Field()) return 0;
    void* renderer=static_cast<Terrain*>(self)->Renderer;
    // alTerrainRender slot 12: alD3dTerrainRender 14018fe10 (AL), abstract
    // 14076af38. Preserve the tail-forward RAX as CODEX_INDIRECT rule 5 requires.
    return Slot<std::uintptr_t(*)(void*)>(renderer,12)(renderer);
}
REIMPL_REPLACE(0x140136880,leaf::alTerrain_Render_Query_NK);

std::uintptr_t alTerrain_Update_Shadow_NK(void* self, const float* direction) {
    auto* terrain=static_cast<Terrain*>(self);
    for(std::int32_t y=0;y<terrain->Height;++y) {
        for(std::int32_t x=0;x<terrain->Height;++x) {
            const float ox=static_cast<float>(x)*terrain->CellScale, oy=static_cast<float>(y)*terrain->CellScale;
            const auto cx=x<0?0:(x>terrain->Width-1?terrain->Width-1:x);
            const auto cy=y<0?0:(y>terrain->Height-1?terrain->Height-1:y);
            const float height=static_cast<float>(terrain->Cells[terrain->Width*cy+cx].Height)*terrain->HeightScale;
            Ray ray;
            ray.Start={direction[0]+ox,direction[1]+oy,direction[2]+height};
            ray.End={direction[0]*10000.0f+ox,direction[1]*10000.0f+oy,direction[2]*10000.0f+height};
            ray.Delta={ray.End.X-ray.Start.X,ray.End.Y-ray.Start.Y,ray.End.Z-ray.Start.Z};
            ray.LengthSquared=(ray.Delta.Y*ray.Delta.Y+ray.Delta.X*ray.Delta.X)+ray.Delta.Z*ray.Delta.Z;
            ray.Length=std::sqrt(ray.LengthSquared); const float reciprocal=1.0f/ray.Length;
            ray.Direction={ray.Delta.X*reciprocal,ray.Delta.Y*reciprocal,ray.Delta.Z*reciprocal};
            RayHit hit; hit.Flags=1; hit.Fraction=1.0f; hit.Unknown8=0; hit.Material=0;
            hit.Normal={0,1.0f,0}; hit.Unknown1c=0; hit.Object=0;
            // alTerrainRender slot 3, alD3dTerrainRender::Cast_Ray 14018f490:
            // (self, Ray*, RayHit*), byte return. Abstract target 14076af38.
            auto renderer=terrain->Renderer;
            const auto blocked=Slot<std::uint8_t(*)(void*,const Ray*,RayHit*)>(renderer,3)(renderer,&ray,&hit);
            terrain->Cells[y*terrain->Width+x].Shadow=blocked?0:255;
        }
    }
    // Deliberately in-place, with both loop bounds based on Height.
    for(std::int32_t y=2;y<=terrain->Height-1;++y) {
        for(std::int32_t x=1;x<terrain->Height-1;++x) {
            auto* cells=terrain->Cells; const auto w=terrain->Width;
            const auto a=(y-2)*w+x, b=(y-1)*w+x, c=y*w+x;
            const std::uint32_t sum=cells[b-1].Shadow+cells[a-1].Shadow+cells[c-1].Shadow+cells[b+1].Shadow+cells[a+1].Shadow+cells[a].Shadow+cells[c+1].Shadow+cells[c].Shadow+cells[b].Shadow;
            cells[b].Shadow=static_cast<std::uint8_t>(sum/9);
        }
    }
    terrain->ShadowDirty=1;
    if(!terrain->Renderer) return 0;
    Rebuild_Terrain_Normal_Indices_BY(self,0,terrain->Width,0,terrain->Height);
    auto renderer=terrain->Renderer;
    // alTerrainRender slot 5, alD3dTerrainRender 14018fad0, three byte flags;
    // void implementation leaves residual RAX, forwarded under indirect rule 5.
    return Slot<std::uintptr_t(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t)>(renderer,5)(renderer,1,0,0);
}
REIMPL_REPLACE(0x140133dd0,leaf::alTerrain_Update_Shadow_NK);

void* Copy_Mesh_State_NK(void* self, const void* source) {
    return engine::animation::Copy_Skeleton(self,source);
}
// Registration moved to anim/skeleton.cpp.


void Focus_Next_Edit_Gadget_NK(void* self,void* current) {
    auto* owner=static_cast<GadgetOwner*>(self); auto* head=owner->Head; auto* node=head->Next;
    while(node!=head && node->Value!=current) node=node->Next;
    if(node==head || owner->Size==1) return;
    node=node->Next; std::uint32_t visited=0;
    do {
        if(node==owner->Head) node=owner->Head->Next;
        auto* gadget=node->Value;
        // GUIGadgetClass slot 17: false 14013b7d0; edit/IME true 14017dc70.
        if(gadget && Slot<bool(*)(void*)>(gadget,17)(gadget)) {
            GadgetEvent event; event.Type=0x11; event.X=0; event.Y=0; event.Flag=0; event.Payload=0; event.Value=0;
            event.Text.Pointer=nullptr; event.Text.Size=0; event.Text.Capacity=7;
            struct Cleanup{game_stl::WString& Value;~Cleanup(){game_stl::Tidy(&Value);}} cleanup{event.Text};
            // GUIGadgetClass slot 14: event argument, editbox 1401e5e90,
            // IME 1401f44c0. Return ignored on both dispatches.
            Slot<void(*)(void*,GadgetEvent*)>(gadget,14)(gadget,&event);
            event.Type=0x12; Slot<void(*)(void*,GadgetEvent*)>(current,14)(current,&event);
            gadget->Focused=1; static_cast<Gadget*>(current)->Focused=0;
            event.Type=-1; event.X=0; event.Y=0; event.Flag=0; event.Payload=0; event.Value=0; event.Text.Size=0;
            auto* text=event.Text.Capacity>=8?event.Text.Pointer:event.Text.Buffer; *text=0;
            // Scope cleanup also runs if a child handler throws.
            return;
        }
        ++visited; node=node->Next;
    } while(static_cast<std::uint64_t>(visited)<owner->Size-1);
}
REIMPL_REPLACE(0x1401e1d30,leaf::Focus_Next_Edit_Gadget_NK);

float* Compute_Edge_Scroll_NK(void* self,float* result,const float* cursor,std::uint32_t time) {
    auto* scroll=static_cast<Scroll*>(self); auto* mode=game::Active_Game_Mode();
    const bool tactical=mode && mode->Is_Tactical();
    const auto minimum=*engine::config::Game_Constants_Offset<std::int32_t>(tactical?0x280:0x290);
    const auto maximum=*engine::config::Game_Constants_Offset<std::int32_t>(tactical?0x27c:0x28c);
    const auto extent=*engine::config::Game_Constants_Offset<std::int32_t>(tactical?0x284:0x294);
    float ramp=static_cast<float>(time-scroll->StartTime)/1000.0f; if(!(1.0f>ramp)) ramp=1.0f;
    result[0]=0; result[1]=0; mode=game::Active_Game_Mode();
    std::uint32_t blocked=0; if(mode) { blocked=Byte_30_Of_Ptr_1F0_Or_Zero(mode); mode=game::Active_Game_Mode(); }
    auto specialMode=*player_profile::Field<std::uint8_t>(&PlayerProfileClass::AbsoluteScroll);
    if((!scroll->Special || !specialMode) && !scroll->Disabled && (!scroll->Blocked || (blocked&255)) && (scroll->Enabled || scroll->Special) && !*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()) {
        float right,down,left,up;
        if(!specialMode && scroll->Drag) {
            const float margin=static_cast<float>(*engine::config::Game_Constants_Field<std::int32_t,0x278>()*5);
            right=(cursor[0]-scroll->OriginX)-margin; down=(cursor[1]-scroll->OriginY)-margin;
            left=(scroll->OriginX-cursor[0])-margin; up=(scroll->OriginY-cursor[1])-margin;
        } else {
            const bool edgeTactical=mode && mode->Is_Tactical();
            const auto width=Read_First_Of_Zeroed_Pair();
            right=cursor[0]-static_cast<float>(width-*engine::config::Game_Constants_Offset<std::int32_t>(edgeTactical?0x278:0x288)-1);
            const auto height=Read_Second_Of_Zeroed_Pair(); const auto margin=*engine::config::Game_Constants_Offset<std::int32_t>(edgeTactical?0x278:0x288);
            up=static_cast<float>(margin)-cursor[1]; left=static_cast<float>(margin)-cursor[0];
            down=cursor[1]-static_cast<float>(height-margin-1); mode=game::Active_Game_Mode(); specialMode=*player_profile::Field<std::uint8_t>(&PlayerProfileClass::AbsoluteScroll);
        }
        const float limit=static_cast<float>(extent);
        auto clamp=[limit](float value) { if(!(value>0.0f)) value=0; if(!(limit>value)) value=limit; return value; };
        right=clamp(right); down=clamp(down); left=clamp(left); up=clamp(up);
        const float range=static_cast<float>(maximum-minimum);
        if(scroll->Right) right=limit; if(scroll->Left) left=limit; if(scroll->Up) up=limit; if(scroll->Down) down=limit;
        const bool proportional=engine::application::Current().Windowed!=0;
        auto speed=[=](float value) { if(value==0.0f) return 0.0f; return proportional ? (value/limit)*range+static_cast<float>(minimum) : range/2.0f+static_cast<float>(minimum); };
        result[0]=(speed(right)+result[0])-speed(left); result[1]=(speed(down)+result[1])-speed(up);
        // MAXSS returns its second operand on NaN.
        const float setting=*player_profile::Field<float>(&PlayerProfileClass::ScrollSpeed); const float scale=0.1f>setting?0.1f:setting;
        result[0]=(ramp*result[0])*scale; result[1]=(ramp*result[1])*scale;
        if(scroll->Special && !specialMode) { result[0]*=*engine::config::Game_Constants_Field<float,0x298>(); result[1]*=*engine::config::Game_Constants_Field<float,0x298>(); }
        result[1]*=1.2f;
    }
    if((result[0]!=0.0f || result[1]!=0.0f) && *engine::camera::Motion_Field<std::uint8_t,0x349>() && mode) {
        auto* marker=reinterpret_cast<ModeMarker*>(mode); if(marker->Marker!=-1) { *engine::camera::Motion_Field<std::uint8_t,0x349>()=0; marker->Marker=-1; }
    }
    return result;
}
REIMPL_REPLACE(0x14003c360,leaf::Compute_Edge_Scroll_NK);
} // namespace leaf

#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/singletons.hpp"
namespace {
// GameObjectClass and locomotion data pack fields read by 1406228c0/140622e90.
struct Motion {
    std::uint8_t Pad0[0x14]; Vec3 Velocity; std::uint8_t Pad20[0xc]; Vec3 Target;
    Vec3 Angles; float DesiredAngle; std::int32_t State,Substate,Mode; float Blend;
    std::uint8_t Pad58[4]; std::int32_t Marker; std::uint8_t Pad60[0x28]; Vec3 Start;
    std::uint8_t Pad94[0xc]; Vec3 Destination;
};
FIELD(Motion,Velocity,0x14); FIELD(Motion,Target,0x2c); FIELD(Motion,Angles,0x38); FIELD(Motion,DesiredAngle,0x44); FIELD(Motion,State,0x48); FIELD(Motion,Substate,0x4c); FIELD(Motion,Mode,0x50); FIELD(Motion,Blend,0x54); FIELD(Motion,Marker,0x5c); FIELD(Motion,Start,0x88); FIELD(Motion,Destination,0xa0);
struct Object {
    std::uint8_t Pad0[0x18]; std::uint8_t Membership[0x20]; std::uint8_t Signal[0x20]; std::int32_t OwnerId;
    std::uint8_t Pad5c[0x1c]; Vec3 Position,Angles; std::uint8_t Pad90[0x18]; Motion* Movement;
    std::uint8_t Padb0[8]; void* PlanetData; std::uint8_t Padc0[0x1d8]; void* Type;
    std::uint8_t Pad2a0[0xa7]; std::uint8_t ShieldIndex,TeamIndex;
};
FIELD(Object,Membership,0x18); FIELD(Object,Signal,0x38); FIELD(Object,OwnerId,0x58); FIELD(Object,Position,0x78); FIELD(Object,Angles,0x84); FIELD(Object,Movement,0xa8); FIELD(Object,PlanetData,0xb8); FIELD(Object,Type,0x298); FIELD(Object,ShieldIndex,0x347); FIELD(Object,TeamIndex,0x348);
struct Behavior { std::uint8_t Pad0[0x28]; Object* Owner; }; FIELD(Behavior,Owner,0x28);
struct TypeTurning { std::uint8_t Pad0[0x39c]; float RollLimit; std::uint8_t Pad3a0[0xa5c]; float Height; };
FIELD(TypeTurning,RollLimit,0x39c); FIELD(TypeTurning,Height,0xdfc);
struct Player { std::uint8_t Pad0[0x48]; std::int32_t Index; std::uint8_t Pad4c[0x1c]; void* Faction; };
FIELD(Player,Index,0x48); FIELD(Player,Faction,0x68);
struct PlanetData { std::uint8_t Pad0[0x124]; std::int32_t BaseLevel; void* BaseType; std::int32_t Upgrade; };
FIELD(PlanetData,BaseLevel,0x124); FIELD(PlanetData,BaseType,0x128); FIELD(PlanetData,Upgrade,0x130);
struct BaseType { std::uint8_t Pad0[0x8a0]; std::int32_t Level; std::uint8_t Pad8a4[0x1c]; void* GroundBase; };
FIELD(BaseType,Level,0x8a0); FIELD(BaseType,GroundBase,0x8c0);
struct OwnerIdentity { std::uint8_t Pad0[0xc]; std::int32_t Owner; }; FIELD(OwnerIdentity,Owner,0xc);
struct Collision { std::uint8_t Pad0[0x78]; std::int32_t Kind; std::uint32_t ObjectId; };
FIELD(Collision,Kind,0x78); FIELD(Collision,ObjectId,0x7c);
struct ModeRegistry { std::uint8_t Pad0[0x18]; void* Registry; }; FIELD(ModeRegistry,Registry,0x18);
struct PathRecord { float X,Y; std::uint8_t Pad8[0x2c]; }; static_assert(sizeof(PathRecord)==0x34);
float Sqrt(float value) { return foundation::Square_Root(value); }
float Min(float a,float b) { return a<b?a:b; }
float Max(float a,float b) { return a>b?a:b; }
float Wrap(float value) { return ::Wrap_Degrees_180(value); }

}
namespace leaf {
void* PlanetaryBehaviorClass_Next_Ground_Base_NK(void* self,void* object) {
    auto* planet=static_cast<Object*>(object); auto* data=static_cast<PlanetData*>(planet->PlanetData); void* type;
    if(data->BaseType) type=static_cast<BaseType*>(data->BaseType)->GroundBase;
    else {
        // PlanetaryBehaviorClass inherited BehaviorClass slot 19, 1404c3090
        // -> 1403956c0: owner-identity record pointer, no further parameters.
        auto* identity=Slot<OwnerIdentity*(*)(void*)>(self,19)(self);
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),identity->Owner));
        if(!player) return nullptr;
        void* faction=player->Faction; const char* name=nullptr;
        const std::uintptr_t factionNames[]={0x14085b044,0x140802918,0x14085b050};
        const std::uintptr_t baseNames[]={0x140868898,0x1408688b0,0x1408688c8};
        const std::uint64_t lengths[]={5,6,7};
        for(std::size_t i=0;i<3;++i) {
            game_stl::String key; game_stl::Construct_Empty(&key); key.Size=lengths[i];
            std::memcpy(key.Buffer,reimpl::at<char>(factionNames[i]),lengths[i]); key.Buffer[lengths[i]]=0;
            const bool matches=faction==Find_Named_Element_Entry((&engine::factions::Primary()),&key);
            game_stl::Tidy(&key); if(matches) { name=reimpl::at<char>(baseNames[i]); break; }
        }
        if(!name) return nullptr; type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name);
    }
    if(!type) return nullptr;
    data=static_cast<PlanetData*>(planet->PlanetData); std::uint32_t level=0;
    if(planet->OwnerId!=-1) {
        void* production=Interface(object,6);
        if(!Production_Lists_Have_Type_Flag_CI(production,object,0x5b)) {
            if(data->BaseLevel==-1) level=Capped_Value_92c_Or_Delegate_Entry(planet->Type,object)>=1?1:0;
            else if(data->Upgrade!=5) { level=static_cast<std::uint32_t>(data->Upgrade)+1; if(static_cast<std::int32_t>(Capped_Value_92c_Or_Delegate_Entry(planet->Type,object))<static_cast<std::int32_t>(level)) level=0; }
        }
    }
    return static_cast<BaseType*>(type)->Level<=static_cast<std::int32_t>(level)?type:nullptr;
}
REIMPL_REPLACE(0x1403f8c40,leaf::PlanetaryBehaviorClass_Next_Ground_Base_NK);

void StarshipLocomotorBehaviorClass_Decelerate_NK(void* self) {
    auto* behavior=static_cast<Behavior*>(self); auto* owner=behavior->Owner; if(!owner || !owner->Movement) return;
    auto* motion=owner->Movement; const float dx=motion->Target.X-owner->Position.X,dy=motion->Target.Y-owner->Position.Y,dz=motion->Target.Z-owner->Position.Z;
    float y=motion->Velocity.Y,x=motion->Velocity.X,z=motion->Velocity.Z;
    const float distance=Sqrt((dx*dx+dy*dy)+dz*dz);
    if(!(distance>-4500.0f && distance<4500.0f)) return;
    float angle=((distance-(-4500.0f))/(4500.0f-(-4500.0f)))*(3.1415927f/2.0f); angle=angle/3.0f;
    std::uint32_t bits; std::memcpy(&bits,&angle,4); if((bits&0x7f800000)>0x1d000000) angle=foundation::Sine(angle);
    float factor=1.0f-angle; if(1.0f>factor) { if(!(factor>0.7f)) factor=0.7f; } else factor=1.0f;
    y*=factor; z*=factor; x*=factor;
    const float speed=Sqrt((y*y+x*x)+z*z);
    const float minimum=collision::Collision_Type_Speed(behavior->Owner->Type,behavior->Owner);
    // COMISS/JB also selects the slow branch for unordered values.
    if(!(speed>=minimum)) {
        if(motion->Substate==8) {
            tiny::Set_Dword_Field<0x48>(motion,8);
            motion->Marker=-1; motion->Substate=0; motion->Start=owner->Position; motion->Destination=owner->Position;
        } else {
            Vec3 target=motion->Target;
            // StarshipLocomotorBehaviorClass slot 26, 140623530:
            // (self, Vec3*, GameObjectClass*), integer result ignored.
            Slot<std::uintptr_t(*)(void*,const Vec3*,void*)>(self,26)(self,&target,behavior->Owner);
            tiny::Set_Dword_Field<0x48>(motion,0);
        }
    } else {
        motion->Velocity={x,y,z};
        if(self==*reimpl::at<void*>(0x140b39918)) Sqrt((y*y+x*x)+z*z);
        owner=behavior->Owner;
        if(owner->ShieldIndex!=255) {
            void* shield=Interface(owner,0x15);
            // ShieldBehaviorClass inherited slot 9, 140549510:
            // self and GameObjectClass*, forwarded to 140549cd0.
            if(shield) Slot<std::uintptr_t(*)(void*,void*)>(shield,9)(shield,behavior->Owner);
        }
    }
}
REIMPL_REPLACE(0x1406228c0,leaf::StarshipLocomotorBehaviorClass_Decelerate_NK);

bool MovingVsMovingCollisionClass_Heading_Compatible_NK(void* self,void* path) {
    auto* collision=static_cast<Collision*>(self); if(collision->Kind!=4) return true;
    auto* mode=*engine::modes::Manager_Field<ModeRegistry*,0x38>();
    auto* object=static_cast<Object*>(collision::Find_Object_By_Id(mode->Registry,collision->ObjectId)); if(!object) return false;
    void* locomotor=Interface(object,1); float heading[2]; Degrees_To_Cos_Sin_LB_Entry(&object->Angles,heading);
    // LocomotorInterfaceClass slot 54: 14042cd30, Fleet folded false
    // 14013b7d0. Both read only self, return AL.
    if(Slot<bool(*)(void*)>(locomotor,54)(locomotor)) {
        // Original local at rsp+20 ends at saved xmm11 rsp+30: 0x10 bytes.
        float angles[4];
        // Slot 63: 14042c9f0 / Fleet 14042c630, (self,out Vec3*,byte),
        // both return out in RAX and write 12 bytes.
        auto* result=Slot<const void*(*)(void*,float*,std::uint8_t)>(locomotor,63)(locomotor,angles,0);
        auto* pair=Degrees_To_Cos_Sin_LB_Entry(result,heading); heading[0]=pair[0]; heading[1]=pair[1];
    }
    float length=Sqrt(heading[1]*heading[1]+heading[0]*heading[0]);
    if(length>0) { const float reciprocal=1.0f/length; heading[0]*=reciprocal; heading[1]*=reciprocal; }
    auto* vector=static_cast<game_stl::Vector<PathRecord>*>(path);
    if(static_cast<std::uint32_t>(vector->Last-vector->First)<2) return false;
    auto* first=static_cast<float*>(Get_Entry_Clamped(path,0)); auto* second=static_cast<float*>(Get_Entry_Clamped(path,1));
    float y=second[1]-first[1],x=second[0]-first[0]; length=Sqrt(x*x+y*y);
    if(length>0) { const float reciprocal=1.0f/length; x*=reciprocal; y=reciprocal*y; }
    // JBE after COMISS (-0.5, dot) accepts unordered, too.
    return !(-0.5f>y*heading[1]+x*heading[0]);
}
REIMPL_REPLACE(0x14067ee60,leaf::MovingVsMovingCollisionClass_Heading_Compatible_NK);



void StarshipLocomotorBehaviorClass_Update_Turn_NK(void* self,void* object,void* movement) {
    auto* owner=static_cast<Object*>(object); auto* motion=static_cast<Motion*>(movement); auto* type=static_cast<TypeTurning*>(owner->Type); const auto state=motion->State;
    if(!type) return;
    const Vec3 position=owner->Position; auto* target=static_cast<Vec3*>(Get_Render_Value_NF(self)); Vec3 destination{target->X,target->Y,type->Height};
    Vec3 angles; Direction_To_Euler_BV(&angles,&position,&destination); motion->Angles.X=angles.X; motion->Angles.Z=angles.Z; motion->Angles.Y=angles.Y;
    const float current=Wrap(owner->Angles.X); float pitch=0;
    if(current>motion->DesiredAngle) { const float rate=Scale_By_Mode_Table_KT_Entry(type); pitch=-Min(rate,current-motion->DesiredAngle); }
    else if(motion->DesiredAngle>current) { const float rate=Scale_By_Mode_Table_KT_Entry(type); pitch=Min(rate,motion->DesiredAngle-current); }
    float rate=Scaled_Field_38C_By_Mode(owner->Type); float limit=type->RollLimit; if(state==3) limit=-limit;
    float turn=(-current*rate)/limit;
    rate=Scaled_Field_38C_By_Mode(owner->Type); if(!(rate>turn)) turn=Scaled_Field_38C_By_Mode(owner->Type);
    rate=Scaled_Field_38C_By_Mode(owner->Type); if(!(turn>rate/7.0f)) turn=Scaled_Field_38C_By_Mode(owner->Type)/7.0f;
    float delta[4]; Subtract_Euler_Once_CE(&motion->Angles.X,delta,&owner->Angles.X);
    const float z=Wrap(delta[2]); float yaw=0;
    bool setState=true;
    if(z!=0) {
        yaw=Min(turn,z); if(state==3) yaw=-yaw;
        const float speed=Max(Scale_By_Mode_Table_KT_Entry(type),1.0f); const float threshold=50.0f/speed;
        if(!(threshold>z) && !(z>360.0f-threshold)) { motion->Blend=0.25f; setState=false; }
        else {
            motion->DesiredAngle=0; motion->Blend=0.5f;
            const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(current)));
            if(!(Scale_By_Mode_Table_KT_Entry(type)>=absolute)) setState=false;
        }
    }
    if(setState) tiny::Set_Dword_Field<0x48>(motion,1);
    const float y=Wrap(delta[1]); float bank=0;
    if(y!=0) bank=y>0?Min(turn,y):Max(-turn,y);
    float adjustment[3]={pitch,bank,yaw}; float newAngles[4];
    Angle_Vec3_Add_Entry(&owner->Angles.X,newAngles,adjustment); Set_Object_Position_Pair(object,newAngles);
    if(motion->DesiredAngle==0) {
        target=static_cast<Vec3*>(Get_Render_Value_NF(self));
        // rbp-80 to saved xmm13 at rsp+90 is 0x10 bytes for this local.
        float direction[4]; Direction_To_Euler_BV(direction,&owner->Position,target); Subtract_Euler_Once_CE(direction,adjustment,&owner->Angles.X);
        if((adjustment[1]>70.0f && adjustment[1]<290.0f) || (adjustment[2]>70.0f && adjustment[2]<290.0f)) {
            motion->Blend=0.4f; target=static_cast<Vec3*>(Get_Render_Value_NF(self));
            const float dy=target->Y-position.Y,dx=target->X-position.X,dz=target->Z-position.Z;
            const float distance=Sqrt((dy*dy+dx*dx)+dz*dz);
            if(distance>collision::Collision_Type_Speed(type,owner)*20.0f) Initialize_Random_Turn_CS(self,object,movement);
            auto* teamOwner=static_cast<Behavior*>(self)->Owner;
            if(teamOwner->TeamIndex!=255) { void* team=Interface(teamOwner,0x16); if(team) gameobject::Set_Team_Flag_44(team,0); }
        }
    }
}
REIMPL_REPLACE(0x140622e90,leaf::StarshipLocomotorBehaviorClass_Update_Turn_NK);
} // namespace leaf

#include "game/audio/sound_manager_storage.hpp"
namespace leaf {
// Native primary ownership is implemented in audio/sfx_manager.cpp.
} // namespace leaf
