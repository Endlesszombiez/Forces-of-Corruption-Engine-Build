#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/static_templates.hpp"
#include "game/core/debug.hpp"
#include "core/hook.hpp"
#include <string>
#include <cstddef>
#include <bit>
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
namespace {
struct EffectTypeCP { std::uint8_t Pad0[0xf8];std::string Name; };
struct EffectComponentCP { std::uint8_t Pad0[0x2c8];std::uint8_t Suppress; };
struct EffectObjectCP {
    std::uint8_t Pad0[0x58];std::int32_t Player;
    std::uint8_t Pad5c[0xb8-0x5c];EffectComponentCP* Component;
    std::uint8_t Padc0[0x298-0xc0];EffectTypeCP* Type;
};
struct PlayerEffectCP {
    std::uint8_t Pad0[0x18];std::string Name;
    std::uint8_t Pad38[0x180-0x38];EffectTypeCP* First;void* Pad188;EffectTypeCP* Second;
};
struct PlayerTypeCP { std::uint8_t Pad0[0x20a8];std::uint8_t Playable; };
struct EffectPlayerCP {
    std::uint8_t Pad0[0x28];std::wstring Name;
    std::uint8_t Pad48[4];std::int32_t ID;
    std::uint8_t Pad50[0x68-0x50];PlayerTypeCP* Type;
};
struct RelatedPlayersEffectCP { std::uint8_t Pad0[0x195];std::uint8_t Related; };
struct PlayablePlayersEffectCP { std::uint8_t Pad0[0x184];std::uint8_t Related; };
struct PlayerRegistryCP { void** Begin;void** End; };
static_assert(offsetof(EffectTypeCP,Name)==0xf8);
static_assert(offsetof(EffectComponentCP,Suppress)==0x2c8);
static_assert(offsetof(EffectObjectCP,Player)==0x58);
static_assert(offsetof(EffectObjectCP,Component)==0xb8);
static_assert(offsetof(EffectObjectCP,Type)==0x298);
static_assert(offsetof(PlayerEffectCP,Name)==0x18);
static_assert(offsetof(PlayerEffectCP,First)==0x180);
static_assert(offsetof(PlayerEffectCP,Second)==0x190);
static_assert(offsetof(EffectPlayerCP,Name)==0x28);
static_assert(offsetof(EffectPlayerCP,ID)==0x4c);
static_assert(offsetof(EffectPlayerCP,Type)==0x68);
static_assert(offsetof(PlayerTypeCP,Playable)==0x20a8);
static_assert(offsetof(RelatedPlayersEffectCP,Related)==0x195);
static_assert(offsetof(PlayablePlayersEffectCP,Related)==0x184);
void Log_Player_Effect_CP(const char* format,PlayerEffectCP* self,EffectObjectCP* target,EffectPlayerCP* player,EffectTypeCP* type) {
    Debug_Printf(format,target->Type->Name.c_str(),self->Name.c_str(),type->Name.c_str(),player->Name.c_str());
}
void Append_Player_ID_CP(DynamicVectorClass<std::int32_t>* out,std::int32_t id) {
    const auto capacity=out->VectorMax;
    if (out->ActiveCount>=capacity) {
        const auto growth=capacity/10<10?10:capacity/10;
        foundation::set_dword_vector_capacity(out,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
    }
    out->Vector[out->ActiveCount]=id;
    out->ActiveCount=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(out->ActiveCount)+1u);
}
std::int32_t Player_Count_CP() {
    auto* registry=::players::Primary_Field<PlayerRegistryCP>();
    const auto bytes=reinterpret_cast<std::uintptr_t>(registry->End)-reinterpret_cast<std::uintptr_t>(registry->Begin);
    return static_cast<std::int32_t>(std::bit_cast<std::int64_t>(bytes)>>3);
}
}
namespace leaf {
// Original names unknown. Successful operations are exactly byte1; other
// nonzero callback values do not count as success.
bool Apply_Player_Type_Effect_CP(void* effect, void* object, void* owner) {
    if (!object || !owner) return false;
    auto* self=static_cast<PlayerEffectCP*>(effect);
    auto* target=static_cast<EffectObjectCP*>(object);
    auto* player=static_cast<EffectPlayerCP*>(owner);
    if (target->Component && target->Component->Suppress==1) return false;
    bool applied=false;
    auto* type=self->First;
    if (type && static_cast<std::uint8_t>(leaf::Append_Applied_Effect_CQ(owner,type))==1) {
        applied=true;
        Log_Player_Effect_CP("%s has APPLIED its %s effect for object type %s to player %S.\n",self,target,player,type);
    }
    type=self->Second;
    if (type && static_cast<std::uint8_t>(leaf::Append_Removed_Effect_CQ(owner,type))==1) {
        applied=true;
        Log_Player_Effect_CP("%s has APPLIED its %s effect for object type %s to player %S.\n",self,target,player,type);
    }
    if (applied) Apply_Effect_To_Two_Objects_CG(effect,object,nullptr);
    return applied;
}
REIMPL_REPLACE(0x1406ff5d0, Apply_Player_Type_Effect_CP);
bool Remove_Player_Type_Effect_CP(void* effect, void* object, void* owner) {
    if (!object || !owner) return false;
    auto* self=static_cast<PlayerEffectCP*>(effect);
    auto* target=static_cast<EffectObjectCP*>(object);
    auto* player=static_cast<EffectPlayerCP*>(owner);
    bool removed=false;
    auto* type=self->First;
    if (type && statics::Remove_From_Vector<0x300>(static_cast<std::uint8_t*>(owner),type)) {
        removed=true;
        Log_Player_Effect_CP("%s has REMOVED its %s effect for object type %s from player %S.\n",self,target,player,type);
    }
    type=self->Second;
    if (type && statics::Remove_From_Vector<0x318>(static_cast<std::uint8_t*>(owner),type)) {
        removed=true;
        Log_Player_Effect_CP("%s has REMOVED its %s effect for object type %s from player %S.\n",self,target,player,type);
    }
    return removed;
}
REIMPL_REPLACE(0x1406ff980, Remove_Player_Type_Effect_CP);
void Collect_Related_Player_IDs_CP(void* effect, void* object, void* output) {
    if (!object || !output) return;
    const auto player=static_cast<EffectObjectCP*>(object)->Player;
    auto* out=static_cast<DynamicVectorClass<std::int32_t>*>(output);
    if (static_cast<RelatedPlayersEffectCP*>(effect)->Related!=1) {
        Append_Player_ID_CP(out,player);
        return;
    }
    // This variant reloads the registry count after every iteration.
    for (std::int32_t i=0;i<Player_Count_CP();++i) {
        auto* owner=static_cast<EffectPlayerCP*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if (owner && Flag_Table_Is_Clear(owner,player)) Append_Player_ID_CP(out,owner->ID);
    }
}
REIMPL_REPLACE(0x1406f1130, Collect_Related_Player_IDs_CP);
void Record_Related_Playable_Players_CP(void* effect, void* object, void* output) {
    if (!object || !output) return;
    const auto player=static_cast<EffectObjectCP*>(object)->Player;
    if (static_cast<PlayablePlayersEffectCP*>(effect)->Related!=1) {
        leaf::Insert_Valid_Player_Id_SY(output,player);
        return;
    }
    const auto count=Player_Count_CP();
    for (std::int32_t i=0;i<count;++i) {
        auto* owner=static_cast<EffectPlayerCP*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if (owner && Flag_Table_Is_Clear(owner,player) && owner->Type->Playable)
            leaf::Insert_Valid_Player_Id_SY(output,owner->ID);
    }
}
REIMPL_REPLACE(0x1407038b0, Record_Related_Playable_Players_CP);
}
