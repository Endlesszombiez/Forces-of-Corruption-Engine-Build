#include "game/gameobject/team_types.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_call_result.hpp"
#include "game/platform/steam_callbacks.hpp"
#include "game/render/render_references.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_state.hpp"
// Recovery group py. Descriptive names are original-name unknown.
#include "core/hook.hpp"
#include "leaf_api_py.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include "game/render/device.hpp"
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
using Word=std::uintptr_t;
template<class F> F Slot(void* p,std::size_t n) { return (*reinterpret_cast<F* const*>(p))[n]; }
IDirect3DDevice9* Device() { return engine::graphics::Device(); }
// alD3dRenderTarget and alD3dDepthBuffer; 1980c0/1989b0 writes.
struct RenderTarget { std::uint8_t Gap[0x40]; IDirect3DSurface9* Saved; std::int32_t Index,Absolute,Width,Height; float ScaleX,ScaleY; std::uint32_t Format; };
FIELD(RenderTarget,Saved,0x40); FIELD(RenderTarget,Index,0x48); FIELD(RenderTarget,Absolute,0x4c); FIELD(RenderTarget,Width,0x50); FIELD(RenderTarget,Height,0x54); FIELD(RenderTarget,ScaleX,0x58); FIELD(RenderTarget,ScaleY,0x5c); FIELD(RenderTarget,Format,0x60);
struct DepthBuffer { std::uint8_t Gap[0x48]; std::int32_t Absolute,Width,Height; float ScaleX,ScaleY; std::uint32_t Format; };
FIELD(DepthBuffer,Absolute,0x48); FIELD(DepthBuffer,Width,0x4c); FIELD(DepthBuffer,Height,0x50); FIELD(DepthBuffer,ScaleX,0x54); FIELD(DepthBuffer,ScaleY,0x58); FIELD(DepthBuffer,Format,0x5c);
// DynamicVectorClass<TypeSelection>; element destructor 522dd0, stride 68.
struct Selection { std::uint8_t Bytes[0x68]; }; static_assert(sizeof(Selection)==0x68);
struct SelectionVector { void* VTable; Selection* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(SelectionVector,Data,8); FIELD(SelectionVector,Count,0x10); FIELD(SelectionVector,Flags,0x14);
struct Cookie { std::uint64_t Count; }; FIELD(Cookie,Count,0);
// GameModeClass registry and GameObjectClass nested object containers.
struct Mode { std::uint8_t Gap[0x18]; void* Registry; }; FIELD(Mode,Registry,0x18);
struct Pointers { void* VTable; void** Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(Pointers,Data,8); FIELD(Pointers,Count,0x10);
struct ModeLists { std::uint8_t Gap[0xd8]; Pointers Objects; }; FIELD(ModeLists,Objects,0xd8);
struct ChildLists { std::uint8_t Gap[8]; Pointers Objects; }; FIELD(ChildLists,Objects,8);
struct Object { std::uint8_t Gap[0xb8]; ModeLists* Lists; std::uint8_t GapC0[8]; ChildLists* Children; std::uint8_t GapD0[0x20]; void* Aim; std::uint8_t GapF8[0x18]; void* Team; std::uint8_t Gap118[0x180]; void* Type; std::uint8_t Gap2a0[0x93]; std::uint8_t HasLocomotor; std::uint8_t Gap334[7]; std::uint8_t HasTransport; std::uint8_t Gap33c[0xb]; std::uint8_t HasSquad; std::uint8_t HasTransportTarget; };
FIELD(Object,Lists,0xb8); FIELD(Object,Children,0xc8); FIELD(Object,Aim,0xf0); FIELD(Object,Team,0x110); FIELD(Object,Type,0x298); FIELD(Object,HasLocomotor,0x333); FIELD(Object,HasTransport,0x33b); FIELD(Object,HasSquad,0x347); FIELD(Object,HasTransportTarget,0x348);
struct Behavior { std::uint8_t Gap[0x28]; Object* Owner; }; FIELD(Behavior,Owner,0x28);
struct Team { std::uint8_t Gap[0x10]; Object** Data; std::int32_t Count; }; FIELD(Team,Data,0x10); FIELD(Team,Count,0x18);
struct AimData { std::uint8_t Gap[0x40]; std::int32_t Bone; std::uint8_t Gap44[4]; float Rest[3],Current[3],Target[3]; std::uint8_t Gap6c[0x8a]; std::uint8_t Enabled; };
FIELD(AimData,Bone,0x40); FIELD(AimData,Rest,0x48); FIELD(AimData,Current,0x54); FIELD(AimData,Target,0x60); FIELD(AimData,Enabled,0xf6);
// GameObjectClass primary slot 2, implementation 395ac0: pointer(this,int32).
void* Interface(void* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
// Position reference fields used by 583200 (original class name unknown).
struct PositionReference { float Offset[3]; std::uint8_t Gap[0x18]; std::uint32_t Kind; };
FIELD(PositionReference,Offset,0); FIELD(PositionReference,Kind,0x24);
float Minimum(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Clamp(float value,float low,float high) { return low>value ? low : Minimum(high,value); }
// GameModeClass slot 65, land 3b8150 / space 4d77e0 / base 35e390:
// writes six floats, only this/output read; return deliberately discarded.
void Bounds(float* output) { void* mode=*engine::modes::Manager_Field<void*,0x38>(); Slot<float*(*)(void*,float*)>(mode,65)(mode,output); }
#undef FIELD
}
namespace leaf {





Word Clear_Type_Selection_Vector_PY(void* self) {
    auto* s=static_cast<SelectionVector*>(self); if(!s->Data) return 0;
    if(s->Flags&0x80000000u) {
        HeapFree(GetProcessHeap(),0,s->Data);
    } else {
        auto* cookie=reinterpret_cast<Cookie*>(reinterpret_cast<Word>(s->Data)-sizeof(Cookie));
        auto count=cookie->Count; auto* end=s->Data+count;
        while(count) { --end; Clear_Type_Selection_PU(end); --count; }
        game_stl::Game_Delete(cookie,cookie->Count*sizeof(Selection)+sizeof(Cookie));
    }
    s->Flags&=0x80000000u; s->Data=nullptr; s->Count=0; return 0;
}
REIMPL_REPLACE(0x1402e7560,leaf::Clear_Type_Selection_Vector_PY);
void* Find_Nested_Mode_Object_Type_PY(void* key,void* type) {
    if(!type) return nullptr;
    if(void* found=Find_Mode_Object_Type_PQ(key,type)) return found;
    auto* record=static_cast<std::uint32_t*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>())); if(!record) return nullptr;
    auto* mode=static_cast<Mode*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),key));
    if(!mode) return nullptr;
    // GameModeClass slot 31: galactic 17dc70 true, land/space 13b7d0 false.
    if(!Slot<bool(*)(void*)>(mode,31)(mode) || !mode->Registry) return nullptr;
    auto* object=static_cast<Object*>(collision::Find_Object_By_Id(mode->Registry,*record));
    if(!object || !object->Lists) return nullptr;
    auto* lists=object->Lists;
    if(reinterpret_cast<Word>(&lists->Objects)==0) return nullptr;
    const auto count=lists->Objects.Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* child=static_cast<Object*>(lists->Objects.Data[i]); if(!child || !child->Children) continue;
        auto* children=child->Children; if(reinterpret_cast<Word>(&children->Objects)==0) continue;
        const auto nestedCount=children->Objects.Count;
        for(std::int32_t j=0;j<nestedCount;++j) {
            auto* candidate=static_cast<Object*>(children->Objects.Data[j]); if(candidate && candidate->Type==type) return candidate;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14035d800,leaf::Find_Nested_Mode_Object_Type_PY);
Word Ensure_Squad_Leader_Locomotor_PY(void* self) {
    auto* s=static_cast<Behavior*>(self); auto* team=static_cast<Team*>(s->Owner->Team);
    if(!team) return 0;
    if(!team->Count) return reinterpret_cast<Word>(team);
    Object* object=*team->Data;
    // These exits retain the loaded array address in RAX (406252).
    if(!object || object->HasLocomotor==0xff) return reinterpret_cast<Word>(team->Data);
    if(object->HasSquad==0xff) {
        game_stl::String name; std::memcpy(name.Buffer,gameobject::Squad_Leader_Behavior_Token,8);
        std::memcpy(name.Buffer+8,gameobject::Squad_Leader_Behavior_Token+8,4); name.Buffer[12]=0; name.Size=12; name.Capacity=15;
        void* behavior=Create_Named_Behavior_NL(&name); game_stl::Tidy(&name);
        if(!behavior) return 0;
        Attach_Behavior_PU(object,behavior,0);
    } else if(!Interface(object,0x15)) return 0;
    void* locomotor=Interface(object,1); if(!locomotor) return 0;
    // LocomotorBehaviorClass slot 32: 01fa90 (empty), Starship 622480
    // (this only, tail 559250). Preserve heterogeneous/residual RAX per brief.
    return Slot<Word(*)(void*)>(locomotor,32)(locomotor);
}
REIMPL_REPLACE(0x140406230,leaf::Ensure_Squad_Leader_Locomotor_PY);
float* Clamp_Offset_Position_To_Mode_PY(void* self,float* point,void* object) {
    auto* s=static_cast<PositionReference*>(self); void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 28: 18ceb0/18cec0/17d070, uint32(this).
    auto kind=Slot<std::uint32_t(*)(void*)>(mode,28)(mode);
    const float bottom=(-5000.0f),top=(5000.0f);
    if(kind==2 && s->Kind!=1 && s->Kind!=2 && s->Kind!=4) {
        if(s->Kind==3) {
            float local[4]; Resolve_Position_Reference_PK(self,local,object);
            float bounds[6]; Bounds(bounds);
            const float x=Clamp(local[0],bounds[0]-bounds[3],bounds[0]+bounds[3]);
            const float y=Clamp(local[1],bounds[1]-bounds[4],bounds[1]+bounds[4]);
            const float z=Clamp(local[2],bottom,top);
            point[2]=z+s->Offset[2]; point[1]=y+s->Offset[1]; point[0]=x+s->Offset[0];
        } else { point[0]=0; point[1]=0; point[2]=0; }
    } else Clamp_Position_To_Mode_PT(self,point,object);
    float bounds[6]; Bounds(bounds);
    point[0]=Clamp(point[0],bounds[0]-bounds[3],bounds[0]+bounds[3]);
    point[1]=Clamp(point[1],bounds[1]-bounds[4],bounds[1]+bounds[4]); point[2]=Clamp(point[2],bottom,top); return point;
}
REIMPL_REPLACE(0x140583200,leaf::Clamp_Offset_Position_To_Mode_PY);
bool Set_Aiming_Target_Object_PY(void* self,void* target) {
    auto* s=static_cast<Behavior*>(self); auto* object=static_cast<Object*>(target); if(!object) return false;
    if(object->HasTransportTarget!=0xff && s->Owner->HasTransport!=0xff) {
        if(void* transport=Interface(s->Owner,9)) if(void* resolved=Resolve_Transport_Target_NY(transport,object)) object=static_cast<Object*>(resolved);
    }
    float local[4]; const float* position=gameobject::Get_Position_With_Type_Offset(reinterpret_cast<GameObjectClass*>(object),local);
    auto* aim=static_cast<AimData*>(s->Owner->Aim); if(!aim || aim->Bone==-1) return false;
    aim->Target[0]=position[0]; aim->Target[1]=position[1]; aim->Target[2]=position[2]; aim->Enabled=1;
    if(!Update_Aiming_Bones_PV(self)) { aim->Enabled=0; return false; }
    return Angles_Equal_Within_Tolerance_BZ(aim->Current,aim->Rest);
}
REIMPL_REPLACE(0x140632050,leaf::Set_Aiming_Target_Object_PY);
} // namespace leaf

namespace {
// SteamPeerLobbyClass embeds CCallback/CCallResult objects; RTTI confirms
// tables 803a90..803bf0. SteamAPI_RegisterCallback imports at 7fdc90.
struct SteamCallback { void* VTable; std::uint8_t Flags; std::uint8_t Gap[3]; std::int32_t ID; void* Owner; void* Callback; };
static_assert(sizeof(SteamCallback)==0x20);
static_assert(offsetof(SteamCallback,Flags)==8); static_assert(offsetof(SteamCallback,ID)==0xc);
static_assert(offsetof(SteamCallback,Owner)==0x10); static_assert(offsetof(SteamCallback,Callback)==0x18);
struct SteamResult { void* VTable; std::uint8_t Flags; std::uint8_t Gap[3]; std::int32_t ID; std::uint64_t Handle; void* Owner; void* Callback; };
static_assert(sizeof(SteamResult)==0x28);
static_assert(offsetof(SteamResult,Flags)==8); static_assert(offsetof(SteamResult,ID)==0xc);
static_assert(offsetof(SteamResult,Handle)==0x10); static_assert(offsetof(SteamResult,Owner)==0x18); static_assert(offsetof(SteamResult,Callback)==0x20);
struct LobbyNode { void* Owner; void* Next; };
static_assert(offsetof(LobbyNode,Owner)==0); static_assert(offsetof(LobbyNode,Next)==8);
struct SteamLobby {
    SteamCallback Callbacks[6]; SteamResult Results[4];
    std::uint64_t LobbyID,OwnerID;
    game_stl::String Strings[5];
    std::uint64_t Query,QueryValue,QueryKind; std::int32_t Index; std::uint8_t Busy; std::uint8_t Gap22d[3];
    std::uint8_t RenderSelection[0x24]; std::int32_t State;
    game_stl::WString WideName; game_stl::String Name,Description;
    std::uint64_t FirstVector[3],SecondVector[3];
    LobbyNode* Head; std::uint64_t ChainFields[4];
    std::uint64_t PeerFields[6]; std::int32_t PeerIndex,PeerState; std::uint16_t PeerFlags;
};
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
FIELD(SteamLobby,Callbacks,0); FIELD(SteamLobby,Results,0xc0); FIELD(SteamLobby,LobbyID,0x160); FIELD(SteamLobby,OwnerID,0x168);
FIELD(SteamLobby,Strings,0x170); FIELD(SteamLobby,Query,0x210); FIELD(SteamLobby,QueryValue,0x218); FIELD(SteamLobby,QueryKind,0x220);
FIELD(SteamLobby,Index,0x228); FIELD(SteamLobby,Busy,0x22c); FIELD(SteamLobby,RenderSelection,0x230); FIELD(SteamLobby,State,0x254);
FIELD(SteamLobby,WideName,0x258); FIELD(SteamLobby,Name,0x278); FIELD(SteamLobby,Description,0x298); FIELD(SteamLobby,FirstVector,0x2b8); FIELD(SteamLobby,SecondVector,0x2d0);
FIELD(SteamLobby,Head,0x2e8); FIELD(SteamLobby,ChainFields,0x2f0); FIELD(SteamLobby,PeerFields,0x310); FIELD(SteamLobby,PeerIndex,0x340); FIELD(SteamLobby,PeerState,0x344); FIELD(SteamLobby,PeerFlags,0x348);
#undef FIELD
void Init_Lobby_String(game_stl::String& text) { text.Pointer=nullptr; text.Size=0; text.Capacity=15; }
}
namespace leaf {
}
