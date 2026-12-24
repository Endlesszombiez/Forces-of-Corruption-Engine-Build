#include "game/render/model_hierarchy.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
namespace {
struct InfectionOwnerCX {std::uint8_t Gap0[0x188];std::string Bone;std::uint8_t Gap1a8[0x10];void* Prototype;};
struct GrenadeOwnerCX {std::uint8_t Gap0[0x1b8];void* Prototype;std::uint8_t Gap1c0[8];std::string Bone;float Scale;};
struct EffectTargetCX {void** Vtable;std::uint8_t Gap8[0x298];void* Model;std::uint8_t Gap2a8[0xd0];std::uint8_t State;};
struct EffectRequestCX {void* Target;std::uint8_t Unwritten8[0x10];std::uint64_t Bone;void* Context;std::uint64_t Zero28;std::uint32_t Zero30,Invalid34;void* Prototype;std::uint32_t Zero40,Default44,Zero48;std::uint16_t Zero4c;std::uint8_t Unwritten4e[2];};
struct StateResultCX {std::uint64_t Value;std::uint32_t Index;};
static_assert(offsetof(InfectionOwnerCX,Bone)==0x188 && offsetof(InfectionOwnerCX,Prototype)==0x1b8 && offsetof(GrenadeOwnerCX,Bone)==0x1c8 && offsetof(GrenadeOwnerCX,Scale)==0x1e8 && offsetof(EffectTargetCX,Model)==0x2a0 && offsetof(EffectTargetCX,State)==0x378);
static_assert(sizeof(EffectRequestCX)==0x50 && offsetof(EffectRequestCX,Bone)==0x18 && offsetof(EffectRequestCX,Context)==0x20 && offsetof(EffectRequestCX,Prototype)==0x38);
void* QueryEffectInterfaceCX(void* object,std::uint32_t id) {auto** table=*static_cast<void***>(object);return reinterpret_cast<void*(*)(void*,std::uint32_t)>(table[2])(object,id);}
std::int32_t FindEffectBoneCX(void* model,const std::string& bone) {
    const char* name=bone.c_str();void* hierarchy=game::Get_Hierarchy_Model(model);return static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(hierarchy,name));
}
}
namespace leaf {
// Original name unknown. A valid request succeeds even when no object is spawned.
bool Spawn_Infection_Effect_CX(void* self,void* object,void* context) {
    if(!object || !context)return false;auto* owner=static_cast<InfectionOwnerCX*>(self);void* prototype=owner->Prototype;if(!prototype)return false;
    auto* target=static_cast<EffectTargetCX*>(object);std::int32_t bone=-1;
    if(target->Model && !owner->Bone.empty())bone=FindEffectBoneCX(target->Model,owner->Bone);
    EffectRequestCX request;leaf::Construct_Object_Scale_Record_WS(&request,nullptr);
    request.Target=object;*reinterpret_cast<std::int32_t*>(&request.Bone)=bone;request.Prototype=prototype;request.Context=context;
    if(static_cast<void*>(leaf::Spawn_Projectile_ZU(&request)))Set_Interface_46_Value(static_cast<GameObjectClass*>(object),0x42);return true;
}
REIMPL_REPLACE(0x1406ccbd0,Spawn_Infection_Effect_CX);
bool Spawn_Grenade_Effect_CX(void* self,void* object,void* context) {
    if(!object || !context)return false;auto* owner=static_cast<GrenadeOwnerCX*>(self);void* prototype=owner->Prototype;if(!prototype)return false;
    auto* target=static_cast<EffectTargetCX*>(object);std::int32_t bone=-1;
    if(target->Model && !owner->Bone.empty())bone=FindEffectBoneCX(target->Model,owner->Bone);
    EffectRequestCX request;leaf::Construct_Object_Scale_Record_WS(&request,nullptr);
    request.Target=object;*reinterpret_cast<std::int32_t*>(&request.Bone)=bone;request.Prototype=prototype;request.Context=context;
    void* spawned=static_cast<void*>(leaf::Spawn_Projectile_ZU(&request));if(!spawned)return false;
    void* interface34=QueryEffectInterfaceCX(spawned,0x34);
    if(!interface34) {leaf::Destroy_Object_ZI(spawned,std::uint8_t{1});return false;}
    leaf::Schedule_Animation_YM(interface34,spawned,std::uint32_t{0x3fffff},owner->Scale,std::uint32_t{1},0.0f);
    if(target->State!=255) {
        StateResultCX result;result.Value=0;result.Index=0;
        leaf::Perform_Ability_ZH(object,std::uint32_t{0x16},std::uint8_t{1},&result,std::uint32_t{0xffffffff},std::uint32_t{0x3fffff});
        if(void* interface46=QueryEffectInterfaceCX(object,0x46))leaf::Arm_Modified_Recharge_VV(interface46,std::uint32_t{0x16});
    }
    return true;
}
REIMPL_REPLACE(0x140700a70,Spawn_Grenade_Effect_CX);
}
