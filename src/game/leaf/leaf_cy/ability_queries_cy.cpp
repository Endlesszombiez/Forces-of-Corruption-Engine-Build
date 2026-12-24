#include "game/modes/manager.hpp"
#include "leaf_api_cy.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
namespace {
struct NamedAbility { std::uint8_t Unknown00[0x18]; std::string Name; };
struct AbilityObject { std::uint8_t Unknown00[0x100]; void* NamedEntries; };
struct ObjectID { std::uint8_t Unknown00[0x10]; std::uint32_t ID; };
struct NamedEntry { ObjectID** Objects; std::uint64_t Count; };
struct GameContext { std::uint8_t Unknown00[0x18]; void* ObjectRegistry; };
static_assert(offsetof(NamedAbility,Name)==0x18);
static_assert(offsetof(AbilityObject,NamedEntries)==0x100);
static_assert(offsetof(ObjectID,ID)==0x10);
static_assert(offsetof(NamedEntry,Count)==8);
static_assert(offsetof(GameContext,ObjectRegistry)==0x18);
struct MovementTarget { std::uint8_t Unknown00[0x60]; void* Value; };
struct MovementStatus { std::uint8_t Unknown00[0x40]; std::uint8_t Complete; std::uint8_t RefreshPending; std::uint8_t Unknown42[6]; MovementTarget* Target; };
static_assert(offsetof(MovementStatus,Complete)==0x40);
static_assert(offsetof(MovementStatus,RefreshPending)==0x41);
static_assert(offsetof(MovementStatus,Target)==0x48);
static_assert(offsetof(MovementTarget,Value)==0x60);
struct HashNode { HashNode* Next; HashNode* Previous; std::int32_t Key; std::uint32_t Unknown14; void* Value; };
struct HashBucket { HashNode* First; HashNode* Last; };
struct PlanManager { std::uint8_t Unknown00[0x48]; HashNode* Head; std::uint64_t Count; HashBucket* Buckets; std::uint8_t Unknown60[0x10]; std::uint64_t Mask; };
static_assert(offsetof(PlanManager,Head)==0x48);
static_assert(offsetof(PlanManager,Buckets)==0x58);
static_assert(offsetof(PlanManager,Mask)==0x70);
static_assert(offsetof(HashNode,Key)==0x10);
static_assert(offsetof(HashNode,Value)==0x18);
struct Point { float X,Y,Z; };
static_assert(sizeof(Point)==12);
}
namespace leaf {
// Original method name unknown. Look up the first named ability object and
// resolve its ID through the current game's registry after the first lookup.
void* Find_Named_Ability_Object_CY(void* self,void* object) {
    auto* owner=static_cast<AbilityObject*>(object);
    if(!owner->NamedEntries) return nullptr;
    auto* entry=static_cast<NamedEntry*>(Find_Crc_Keyed_Entry(owner->NamedEntries,static_cast<NamedAbility*>(self)->Name));
    if(!entry->Count) return nullptr;
    const auto id=entry->Objects[0]->ID;
    auto* context=*engine::modes::Manager_Field<GameContext*,0x38>();
    return collision::Find_Object_By_Id(context->ObjectRegistry,id);
}
REIMPL_REPLACE(0x140706d30,Find_Named_Ability_Object_CY);
void* Get_Movement_Target_Value_CY(void* self) {
    auto* target=static_cast<MovementStatus*>(self)->Target;
    return target?reinterpret_cast<void*>(tiny::Get_Qword_Field<0x60>(target)):nullptr;
}
REIMPL_REPLACE(0x14071f980,Get_Movement_Target_Value_CY);
std::uint32_t Query_Movement_Complete_CY(void* self) {
    auto* status=static_cast<MovementStatus*>(self);
    if(status->RefreshPending) leaf::Get_Free_Store_Next_Hop_UQ(self);
    return status->Complete;
}
REIMPL_REPLACE(0x14071fbe0,Query_Movement_Complete_CY);
void* Find_Plan_Group_CY(void* self,std::uint32_t key) {
    auto* manager=static_cast<PlanManager*>(self);
    const auto seed=(key^0xdeadbeefU)&0x7fffffffU;
    auto hash=std::int64_t(seed%127773U)*16807-std::int64_t(seed/127773U)*2836;
    if(hash<0) hash+=0x7fffffff;
    auto* head=manager->Head;
    auto* bucket=&manager->Buckets[std::uint64_t(hash)&manager->Mask];
    auto* node=bucket->Last;
    if(node==head) return nullptr;
    const auto signed_key=std::bit_cast<std::int32_t>(key);
    while(signed_key<node->Key) {
        if(node==bucket->First) return nullptr;
        node=node->Previous;
    }
    if(signed_key>node->Key) return nullptr;
    if(!node) node=head;
    return node==head?nullptr:node->Value;
}
REIMPL_REPLACE(0x140722020,Find_Plan_Group_CY);
std::uint32_t Load_Point_Micro_Chunks_CY(void*,ChunkReaderClass* reader,void* output) {
    auto* points=static_cast<std::vector<Point>*>(output);
    std::uint8_t success=1;
    while(reader->Open_Micro_Chunk()) {
        const float sentinel=std::bit_cast<float>(std::uint32_t{0x5d5e0b6b});
        Point point{sentinel,sentinel,sentinel};
        if(reader->Cur_Micro_Chunk_Id()==14) {
            success&=std::uint8_t(reader->Read(&point.X,4,nullptr));
            success&=std::uint8_t(reader->Read(&point.Y,4,nullptr));
            success&=std::uint8_t(reader->Read(&point.Z,4,nullptr));
        } else success=0;
        // Invalid IDs and read failures still append their partial/sentinel point.
        points->push_back(point);
        reader->Close_Micro_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14073fe90,Load_Point_Micro_Chunks_CY);
}
