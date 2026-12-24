#include "game/render/ref_count.hpp"
#include "game/ai/planet_target.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ability/radioactive_contaminate_runtime.hpp"
#include "game/ability/planet_bonus_runtime.hpp"
#include "game/ability/neutralize_runtime.hpp"
#include "game/config/production.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/modes/manager.hpp"
// Virtual leaf group lm. RTTI names and member offsets verified against the
// assigned vtables and disassembly; descriptive method names are recovered.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_lm/leaf_api_lm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/net/bit_stream.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf_f { void Push_Pointer_Pair(void* first, void* second); }

namespace {
#define LM_OFFSET(T, F, O) static_assert(offsetof(T, F) == O)

// MovingVsMovingCollisionClass: two object IDs, cached speeds and flags.
struct MovingCollision {
    std::uint8_t Pad00[0x78];
    std::int32_t Active, FirstId, SecondId;
    float FirstSpeed, SecondSpeed;
    std::uint8_t Pad8c[0x31];
    std::uint8_t FirstFlag, SecondFlag;
};
LM_OFFSET(MovingCollision, Active, 0x78); LM_OFFSET(MovingCollision, FirstId, 0x7c);
LM_OFFSET(MovingCollision, SecondId, 0x80); LM_OFFSET(MovingCollision, FirstSpeed, 0x84);
LM_OFFSET(MovingCollision, SecondSpeed, 0x88); LM_OFFSET(MovingCollision, FirstFlag, 0xbd);
LM_OFFSET(MovingCollision, SecondFlag, 0xbe);

// Game object views shared by the collision and ability queries.
struct ObjectType { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
LM_OFFSET(ObjectType, Name, 0xf8);
struct TargetState;
struct ObjectView {
    std::uint8_t Pad00[0x50]; std::int32_t Id; std::uint8_t Pad54[4];
    std::int32_t PlayerId; std::uint8_t Pad5c[0x5c]; TargetState* State;
    std::uint8_t Padc0[0x1d8]; ObjectType* Type;
    std::uint8_t Pad2a0[0x95]; std::uint8_t TargetFlag;
};
LM_OFFSET(ObjectView, Id, 0x50); LM_OFFSET(ObjectView, PlayerId, 0x58);
LM_OFFSET(ObjectView, State, 0xb8); LM_OFFSET(ObjectView, Type, 0x298);
LM_OFFSET(ObjectView, TargetFlag, 0x335);
struct KeyNode {
    KeyNode* Next; KeyNode* Prev; std::uint8_t Pad10[0x10]; leaf_h::RecordKey Key;
};
LM_OFFSET(KeyNode, Next, 0); LM_OFFSET(KeyNode, Prev, 8); LM_OFFSET(KeyNode, Key, 0x20);
static_assert(sizeof(KeyNode) == 0x40);
struct TargetState {
    std::uint8_t Pad00[0x58];
    struct PlanetRecord* Records; std::int32_t Count; std::uint32_t CapacityFlags;
    std::uint8_t Pad68[0x200]; KeyNode* Head; std::uint64_t KeyCount;
    std::uint8_t Pad278[0x50]; std::uint8_t Destroyed;
};
LM_OFFSET(TargetState, Records, 0x58); LM_OFFSET(TargetState, Count, 0x60);
LM_OFFSET(TargetState, CapacityFlags, 0x64); LM_OFFSET(TargetState, Head, 0x268);
LM_OFFSET(TargetState, KeyCount, 0x270); LM_OFFSET(TargetState, Destroyed, 0x2c8);
struct PlayerView { std::uint8_t Pad00[0x68]; void* Force; };
LM_OFFSET(PlayerView, Force, 0x68);
struct PlayerIdentity { std::uint8_t Pad00[0xc]; std::int32_t Id; };
LM_OFFSET(PlayerIdentity, Id, 0xc);
struct TargetLocation { std::uint8_t Pad00[0x28]; ObjectView* Object; };
LM_OFFSET(TargetLocation, Object, 0x28);

// NeutralizeHeroAbilityClass owns three 0x28-byte interpolators.
struct Interpolator {
    void* Vtable; std::uint8_t Enabled; std::uint8_t Pad09[7]; game_stl::Vector<void*> Values;
};
LM_OFFSET(Interpolator, Enabled, 8); LM_OFFSET(Interpolator, Values, 0x10);
static_assert(sizeof(Interpolator) == 0x28);
struct NeutralizeAbility {
    void* Vtable; void* Secondary; std::uint8_t Pad10[0x168];
    Interpolator Tracks[3]; std::uint64_t ZeroFields[3]; std::uint16_t ZeroWord;
};
LM_OFFSET(NeutralizeAbility, Secondary, 8); LM_OFFSET(NeutralizeAbility, Tracks, 0x178);
LM_OFFSET(NeutralizeAbility, ZeroFields, 0x1f0); LM_OFFSET(NeutralizeAbility, ZeroWord, 0x208);
struct IncomeAbility {
    void* Vtable; void* Secondary; std::uint8_t Pad10[0x168];
    std::uint64_t Value; std::uint32_t Count; std::uint8_t Pad184[4]; game_stl::String Name;
};
LM_OFFSET(IncomeAbility, Secondary, 8); LM_OFFSET(IncomeAbility, Value, 0x178);
LM_OFFSET(IncomeAbility, Count, 0x180); LM_OFFSET(IncomeAbility, Name, 0x188);
struct ContaminateAbility {
    void* Vtable; void* Secondary; std::uint8_t Pad10[0x178];
    game_stl::String Name; game_stl::String Effect; SFXEventReferenceClass Sound;
};
LM_OFFSET(ContaminateAbility, Secondary, 8); LM_OFFSET(ContaminateAbility, Name, 0x188);
LM_OFFSET(ContaminateAbility, Effect, 0x1a8); LM_OFFSET(ContaminateAbility, Sound, 0x1c8);

// Plan requirements: disassembly uses 0x50-byte records at +0xe8.
struct RequirementType {
    std::uint8_t Pad00[0x9c]; std::int32_t RequiredCount; float RequiredValue;
};
LM_OFFSET(RequirementType, RequiredCount, 0x9c); LM_OFFSET(RequirementType, RequiredValue, 0xa0);
struct RequirementLimit { std::uint8_t Pad00[0x14]; std::int32_t Count, Mode; };
LM_OFFSET(RequirementLimit, Count, 0x14); LM_OFFSET(RequirementLimit, Mode, 0x18);
struct Requirement {
    RequirementType* Type; RequirementLimit* Limit; game_stl::Vector<std::int32_t> Items;
    std::uint8_t Pad28[0x20]; std::int32_t Count; float Value;
};
LM_OFFSET(Requirement, Type, 0); LM_OFFSET(Requirement, Limit, 8); LM_OFFSET(Requirement, Items, 0x10);
LM_OFFSET(Requirement, Count, 0x48); LM_OFFSET(Requirement, Value, 0x4c); static_assert(sizeof(Requirement) == 0x50);
struct PlanChild { std::uint8_t Pad00[0x4b]; std::uint8_t Active; };
LM_OFFSET(PlanChild, Active, 0x4b);
struct PlanDefinition {
    std::uint8_t Pad00[0x28]; game_stl::Vector<PlanChild*> Children;
    std::uint8_t Pad40[0x68]; std::uint8_t FlagA8; std::uint8_t PadA9[0xf];
    game_stl::Vector<std::uint64_t> Masks; std::uint8_t Reinforcements;
};
LM_OFFSET(PlanDefinition, Children, 0x28); LM_OFFSET(PlanDefinition, FlagA8, 0xa8);
LM_OFFSET(PlanDefinition, Masks, 0xb8); LM_OFFSET(PlanDefinition, Reinforcements, 0xd0);
struct ReinforcementPlayer { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x34c]; std::uint8_t Enabled; };
LM_OFFSET(ReinforcementPlayer, Id, 0x4c); LM_OFFSET(ReinforcementPlayer, Enabled, 0x39c);
struct PlanContext { std::uint8_t Pad00[0x28]; ReinforcementPlayer* Player; };
LM_OFFSET(PlanContext, Player, 0x28);
struct Plan {
    std::uint8_t Pad00[0x28]; PlanContext* Context; std::uint8_t Pad30[0x1c]; std::uint8_t Valid;
    std::uint8_t Pad4d[3]; PlanDefinition* Definition; game_stl::Vector<void*> Pending;
    std::uint8_t Pad70[0x48]; std::int32_t* RequirementIndices; std::uint8_t Padc0[0x10];
    void** Types; std::uint8_t Padd8[0x10]; game_stl::Vector<Requirement> Requirements;
    std::uint8_t Pad100[8]; game_stl::Vector<void*> Objects; game_stl::Vector<std::int32_t> ReinforcementIndices;
    std::uint8_t Pad138[0x60]; std::int32_t PlayerId;
};
LM_OFFSET(Plan, Context, 0x28); LM_OFFSET(Plan, Valid, 0x4c); LM_OFFSET(Plan, Definition, 0x50);
LM_OFFSET(Plan, Pending, 0x58); LM_OFFSET(Plan, RequirementIndices, 0xb8); LM_OFFSET(Plan, Types, 0xd0);
LM_OFFSET(Plan, Requirements, 0xe8); LM_OFFSET(Plan, Objects, 0x108);
LM_OFFSET(Plan, ReinforcementIndices, 0x120); LM_OFFSET(Plan, PlayerId, 0x198);

struct Reachability {
    void* Vtable; std::uint8_t Pad08[0x10]; game_stl::Vector<void*> Vectors[11]; AnimationBits Bits[11];
};
LM_OFFSET(Reachability, Vectors, 0x18); LM_OFFSET(Reachability, Bits, 0x120);
struct PlanetRecord { std::int32_t Key; std::uint8_t Payload[0x1c]; };
LM_OFFSET(PlanetRecord, Key, 0); static_assert(sizeof(PlanetRecord) == 0x20);
struct PlayerEvaluator {
    void* Vtable; std::uint8_t Pad08[0x10]; void* Secondary; std::uint8_t Pad20[0x68];
    MultiLinkedListMember Listener; void* Player;
};
LM_OFFSET(PlayerEvaluator, Secondary, 0x18); LM_OFFSET(PlayerEvaluator, Listener, 0x88); LM_OFFSET(PlayerEvaluator, Player, 0x98);
struct PlayerWrapperView { std::uint8_t Pad00[0x28]; void* Player; void* Context; };
LM_OFFSET(PlayerWrapperView, Player, 0x28); LM_OFFSET(PlayerWrapperView, Context, 0x30);
struct PositionWrapperView { std::uint8_t Pad00[0x28]; float Position[3]; };
LM_OFFSET(PositionWrapperView, Position, 0x28);
struct SignalSource { std::uint8_t Prefix[0x38]; std::uint8_t Generator; };
LM_OFFSET(SignalSource, Generator, 0x38);

std::int32_t Player_Count() {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() -
        *::players::Primary_Field<std::uintptr_t>())) >> 3);
}
bool Contains_Force(void* forces, void* player, bool friendly) {
    for (std::int32_t i = 0; i < Player_Count(); ++i) {
        auto* other = static_cast<PlayerView*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), i));
        if (other && (friendly ? leaf::Flag_Table_Is_Clear_For_Entry(player, other) : collision::Owners_Related(player, other)) &&
            leaf::List_Contains_Pointer(forces, other->Force)) return true;
    }
    return false;
}
bool Remove_Income_Keys(void* self, void* source, TargetState* state) {
    leaf_h::RecordKey key;
    auto* match = static_cast<leaf_h::RecordKey*>(leaf::Init_Object_Key_From_Name(self, &key, source, 0));
    std::int32_t removed = 0;
    for (KeyNode* node = state->Head->Next; node != state->Head;) {
        const bool equal = leaf_h::Record_Key_Equal(&node->Key, match);
        KeyNode* next = node->Next;
        if (equal) {
            node->Prev->Next = next;
            node->Next->Prev = node->Prev;
            --state->KeyCount;
            leaf::Clear_Object_Key_Record(&node->Key);
            game_stl::Game_Delete(node, 0x40);
            ++removed;
        }
        node = next;
    }
    leaf::Clear_Object_Key_Record(&key);
    return removed > 0;
}
bool Valid_Income_Target(void* source, ObjectView* target) {
    return source && target && target->TargetFlag != 0xff && target->State;
}
} // namespace

namespace leaf {
float MovingVsMovingCollisionClass_Get_Speed(void* self, void* object, std::uint8_t* flag) {
    auto* collision = static_cast<MovingCollision*>(self);
    auto* target = static_cast<ObjectView*>(object);
    if (target->Id == collision->SecondId) *flag = collision->SecondFlag;
    else if (target->Id == collision->FirstId) *flag = collision->FirstFlag;
    // RDX retains the entry object at this call; the speed helper reads it.
    const float speed = collision::Collision_Type_Speed(target->Type, object);
    if (collision->FirstId != 0x3fffff && collision->SecondId != 0x3fffff &&
        collision::Collision_Select_Peer(self, object)) {
        if ((target->Id == collision->FirstId || target->Id == collision->SecondId) && collision->Active) {
            if (target->Id == collision->FirstId) return collision->FirstSpeed;
            if (target->Id == collision->SecondId) return collision->SecondSpeed;
        }
    }
    return speed;
}
REIMPL_REPLACE(0x140680d00, leaf::MovingVsMovingCollisionClass_Get_Speed);

void* NeutralizeHeroAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<NeutralizeAbility*>(self);
    engine::abilities::Install_Neutralize_Table(self);
    ability->Tracks[0].Enabled = 0;
    ability->Tracks[0].Values.Last = ability->Tracks[0].Values.First;
    ability->Tracks[1].Values.Last = ability->Tracks[1].Values.First;
    ability->Tracks[2].Values.Last = ability->Tracks[2].Values.First;
    ability->ZeroFields[0] = ability->ZeroFields[1] = ability->ZeroFields[2] = 0;
    ability->ZeroWord = 0;
    ability->Tracks[1].Enabled = 0;
    ability->Tracks[2].Enabled = 0;
    Linear_Interpolator_Destroy_JL(&ability->Tracks[2]);
    Linear_Interpolator_Destroy_JL(&ability->Tracks[1]);
    Linear_Interpolator_Destroy_JL(&ability->Tracks[0]);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x210);
    return self;
}
REIMPL_REPLACE(0x140615c50, leaf::NeutralizeHeroAbilityClass_Delete);


void PlanInstantiationMarshallerClass_Check_Requirements(void*, void* plan) {
    auto* p = static_cast<Plan*>(plan);
    if (((reinterpret_cast<std::uintptr_t>(p->Pending.Last) - reinterpret_cast<std::uintptr_t>(p->Pending.First)) & ~std::uintptr_t{7}) == 0) {
        const auto count = static_cast<std::int32_t>(p->Definition->Children.Last - p->Definition->Children.First);
        std::int32_t i = 0;
        for (; i < count; ++i) if (p->Definition->Children.First[i]->Active) break;
        if (i >= count) p->Valid = 0;
    }
    const auto count = static_cast<std::int32_t>(p->Requirements.Last - p->Requirements.First);
    for (std::int32_t i = 0; i < count; ++i) {
        auto& r = p->Requirements.First[i];
        if ((r.Limit->Mode == 0 && static_cast<std::int32_t>(r.Items.Last - r.Items.First) < r.Limit->Count) ||
            r.Type->RequiredValue > r.Value || r.Type->RequiredCount > r.Count) {
            p->Valid = 0;
            return;
        }
    }
    const auto masks = static_cast<std::uint32_t>(p->Definition->Masks.Last - p->Definition->Masks.First);
    for (std::uint32_t i = 0; i < masks; ++i) {
        if ((p->Definition->Masks.First[static_cast<std::int32_t>(i)] & *engine::ai::Selection_Cache_Value<std::uint64_t>(engine::ai::Selection_Value::CategoryMask)) == 0) {
            p->Valid = 0;
            return;
        }
    }
}
REIMPL_REPLACE(0x14072a060, leaf::PlanInstantiationMarshallerClass_Check_Requirements);

void* PlanetAITargetLocationClass_Get_Name(void* self, void* out) {
    auto* location = static_cast<TargetLocation*>(self);
    if (location->Object && location->Object->Type) {
        auto* type = location->Object->Type;
        if (reinterpret_cast<std::uintptr_t>(type) != std::uintptr_t{0} - offsetof(ObjectType, Name))
            return Copy_String_Construct(out, &type->Name);
    }
    auto* text = static_cast<game_stl::String*>(out);
    text->Pointer = nullptr; text->Capacity = 15; text->Size = 14;
    std::memmove(text, "Unknown Target", 14);
    text->Buffer[14] = 0;
    return out;
}
REIMPL_REPLACE(0x140665690, leaf::PlanetAITargetLocationClass_Get_Name);

bool PlanetDestructionAbilityClass_Can_Target(void*, void* source, void* target) {
    auto* object = static_cast<ObjectView*>(target);
    if (!Valid_Income_Target(source, object) || object->State->Destroyed == 1) return false;
    const auto id = static_cast<PlayerIdentity*>(Get_Cached_Owner_Value_KR(target))->Id;
    if (id != -1) {
        void* player = collision::Find_Owner_By_Index(collision::Owner_Manager(), static_cast<ObjectView*>(source)->PlayerId);
        if (Flag_Table_Is_Clear(player, id) == true) return false;
    }
    return true;
}
REIMPL_REPLACE(0x1407079c0, leaf::PlanetDestructionAbilityClass_Can_Target);
bool PlanetEnemyForcePerceptualEvaluatorClass_Contains_Force(void*, void* forces, void* player) { return Contains_Force(forces, player, false); }
REIMPL_REPLACE(0x1406de230, leaf::PlanetEnemyForcePerceptualEvaluatorClass_Contains_Force);
bool PlanetFriendlyForcePerceptualEvaluatorClass_Contains_Force(void*, void* forces, void* player) { return Contains_Force(forces, player, true); }
REIMPL_REPLACE(0x1406de2d0, leaf::PlanetFriendlyForcePerceptualEvaluatorClass_Contains_Force);

void* PlanetIncomeBonusAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<IncomeAbility*>(self);
    engine::abilities::Install_Planet_Bonus_Table(self);
    ability->Value = 0;
    ability->Count = 0;
    game_stl::Tidy(&ability->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1a8);
    return self;
}
REIMPL_REPLACE(0x140707ac0, leaf::PlanetIncomeBonusAbilityClass_Delete);
bool PlanetIncomeBonusAbilityClass_Remove(void* self, void* source, void* target) {
    auto* object = static_cast<ObjectView*>(target);
    if (!Valid_Income_Target(source, object)) return false;
    const bool removed = Remove_Income_Keys(self, source, object->State);
    Remove_Named_Object_Effect(self, source, target, 0);
    return removed;
}
REIMPL_REPLACE(0x140708020, leaf::PlanetIncomeBonusAbilityClass_Remove);
bool PlanetIncomeGamblingAbilityClass_Remove(void* self, void* source, void* target) {
    auto* object = static_cast<ObjectView*>(target);
    if (!Valid_Income_Target(source, object)) return false;
    return Remove_Income_Keys(self, source, object->State);
}
REIMPL_REPLACE(0x140708330, leaf::PlanetIncomeGamblingAbilityClass_Remove);

void* PlanetReachabilityClass_Delete(void* self, std::uint32_t flags) {
    auto* reach = static_cast<Reachability*>(self);
    for (int i = 10; i >= 0; --i) clear_animation_auxiliary_storage(&reach->Bits[i]);
    for (int i = 10; i >= 0; --i) if (reach->Vectors[i].First) game_stl::Free_Storage(&reach->Vectors[i]);
    RefCountClass base;std::memcpy(self,&base,sizeof(void*));
    if (flags & 1) game_stl::Game_Delete(self, 0x208);
    return self;
}
REIMPL_REPLACE(0x140663720, leaf::PlanetReachabilityClass_Delete);

void PlanetaryBehaviorClass_Remove_Duplicate_Keys(void*, void* object) {
    auto* state = static_cast<ObjectView*>(object)->State;
    if (!state) return;
    for (;;) {
        const auto count = state->Count;
        if (count <= 1) return;
        bool found = false;
        std::int32_t duplicate = 0;
        for (std::int32_t i = 0; i < count; ++i) {
            const auto key = state->Records[i].Key;
            for (std::int32_t j = i + 1; j < count; ++j) {
                if (key == state->Records[j].Key) { found = true; duplicate = i; }
            }
        }
        if (!found) return;
        if (duplicate >= 0 && duplicate < state->Count) {
            const auto remaining = state->Count - duplicate - 1;
            if (remaining) {
                if (state->CapacityFlags & 0x80000000U) {
                    std::memmove(state->Records + duplicate, state->Records + duplicate + 1,
                        static_cast<std::size_t>(remaining) * sizeof(PlanetRecord));
                } else if (remaining > 0) {
                    for (std::int32_t j = 0; j < remaining; ++j) state->Records[duplicate + j] = state->Records[duplicate + j + 1];
                }
            }
            --state->Count;
        }
    }
}
REIMPL_REPLACE(0x1403f7b70, leaf::PlanetaryBehaviorClass_Remove_Duplicate_Keys);

void* PlayerPerceptualEvaluatorClass_Delete(void* self, std::uint32_t flags) {
    return engine::ai::Delete_Player_Evaluator(self,flags);
}
REIMPL_REPLACE(0x1406dfc80, leaf::PlayerPerceptualEvaluatorClass_Delete);

std::uint32_t PlayerWrapper_Load(void* self, void* context, void* reader) {
    auto* object = static_cast<PlayerWrapperView*>(self);
    auto* input = static_cast<ChunkReaderClass*>(reader);
    std::uint8_t ok = 1;
    while (input->Open_Micro_Chunk()) {
        if (input->Cur_Micro_Chunk_Id() == 0) {
            ok &= static_cast<std::uint8_t>(input->Read(&object->Player, 8, nullptr));
            if (object->Player) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->Player),
                reinterpret_cast<std::uint64_t>(object->Player), 0, 0);
        }
        input->Close_Micro_Chunk();
    }
    object->Context = context;
    leaf_f::Push_Pointer_Pair(reinterpret_cast<void*>(&leaf::Register_Player_Result_QQ), self);
    return ok;
}
REIMPL_REPLACE(0x140602580, leaf::PlayerWrapper_Load);
std::uint32_t PositionWrapper_Load(void* self, void*, void* reader) {
    auto* object = static_cast<PositionWrapperView*>(self);
    auto* input = static_cast<ChunkReaderClass*>(reader);
    std::uint32_t ok = 1;
    while (input->Open_Micro_Chunk()) {
        if (input->Cur_Micro_Chunk_Id() == 0) input->Read(object->Position, 12, nullptr);
        else ok = 0;
        input->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14060f090, leaf::PositionWrapper_Load);

void PotentialPlanClass_Receive_Signal(void* self, void* generator, std::int32_t signal) {
    auto* p = static_cast<Plan*>(self);
    void* object = generator ? reinterpret_cast<SignalSource*>(static_cast<std::uint8_t*>(generator) - offsetof(SignalSource, Generator)) : nullptr;
    if (signal == 0x10 || signal == 0x1a) {
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), generator, self, 0x1a);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), generator, self, 0x10);
        void** end = p->Objects.Last;
        for (void** entry = p->Objects.First; entry != end; ++entry) if (*entry == object) { *entry = nullptr; return; }
    }
}
REIMPL_REPLACE(0x1406c2280, leaf::PotentialPlanClass_Receive_Signal);
bool ProduceObjectClass_Load(void*, void*, void* reader) {
    auto* input = static_cast<ChunkReaderClass*>(reader);
    while (input->Open_Micro_Chunk()) {
        if (input->Cur_Micro_Chunk_Id() == 7) input->Read(&engine::lua::Next_Production_Request(), 4, nullptr);
        input->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x1406965d0, leaf::ProduceObjectClass_Load);
bool ProductionInstantiationMarshallerClass_Update_Counters(void*, std::int32_t index, void* plan) {
    auto* p = static_cast<Plan*>(plan);
    void* type = p->Types[index];
    if (p->Objects.Last[-1] == nullptr && engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap)
        *engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::PopulationCapacity) -= static_cast<std::uint32_t>(Field_Pair_By_Index(type, p->PlayerId));
    auto* bits = static_cast<leaf_c::BitTableOwner*>(type);
    if (leaf_c::Bit_Test_Table(bits, 0x5f, -1)) ++*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::Kind0Count);
    const bool result = leaf_c::Bit_Test_Table(bits, 0x60, -1);
    if (result) ++*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::Kind1Count);
    return result;
}
REIMPL_REPLACE(0x140726390, leaf::ProductionInstantiationMarshallerClass_Update_Counters);

void* RadioactiveContaminateAbilityClass_Delete(void* self, std::uint32_t flags) {
    auto* ability = static_cast<ContaminateAbility*>(self);
    engine::abilities::Install_Radioactive_Contaminate_Table(self);
    ability->Sound.~SFXEventReferenceClass();
    game_stl::Tidy(&ability->Effect);
    game_stl::Tidy(&ability->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1d8);
    return self;
}
REIMPL_REPLACE(0x1407124e0, leaf::RadioactiveContaminateAbilityClass_Delete);
} // namespace leaf

namespace {
// ProjectileDataPackClass: save chunks reveal the pointer/index handles,
// vector triples and scalar fields. Unidentified scalar meanings retain
// their chunk IDs as names rather than inventing game semantics.
struct ProjectilePack {
    void* Vtable; void* Handle6; std::int32_t Handle6Index; std::uint8_t Pad14[4];
    void* Handle1; std::int32_t Handle1Index; std::uint32_t Value14A, Value14B, Value14C;
    std::uint8_t* Spline; std::uint32_t ValueA; std::uint32_t TripleD[3];
    std::uint8_t Pad48[8]; std::uint8_t Flag10; std::uint8_t Pad51[3];
    std::uint32_t Value11, Value0, Value2, Value3, Value12, Value13, ValueC, Value15;
    std::uint8_t Pad74[0x18]; std::uint32_t ValueF, Value8, Value9, TripleE[3];
};
LM_OFFSET(ProjectilePack, Handle6, 8); LM_OFFSET(ProjectilePack, Handle6Index, 0x10);
LM_OFFSET(ProjectilePack, Handle1, 0x18); LM_OFFSET(ProjectilePack, Handle1Index, 0x20);
LM_OFFSET(ProjectilePack, Value14A, 0x24); LM_OFFSET(ProjectilePack, Value14B, 0x28); LM_OFFSET(ProjectilePack, Value14C, 0x2c);
LM_OFFSET(ProjectilePack, Spline, 0x30); LM_OFFSET(ProjectilePack, ValueA, 0x38); LM_OFFSET(ProjectilePack, TripleD, 0x3c);
LM_OFFSET(ProjectilePack, Flag10, 0x50); LM_OFFSET(ProjectilePack, Value11, 0x54); LM_OFFSET(ProjectilePack, Value0, 0x58);
LM_OFFSET(ProjectilePack, Value2, 0x5c); LM_OFFSET(ProjectilePack, Value3, 0x60); LM_OFFSET(ProjectilePack, Value12, 0x64);
LM_OFFSET(ProjectilePack, Value13, 0x68); LM_OFFSET(ProjectilePack, ValueC, 0x6c); LM_OFFSET(ProjectilePack, Value15, 0x70);
LM_OFFSET(ProjectilePack, ValueF, 0x8c); LM_OFFSET(ProjectilePack, Value8, 0x90); LM_OFFSET(ProjectilePack, Value9, 0x94);
LM_OFFSET(ProjectilePack, TripleE, 0x98);
struct HandleIdentity { std::uint8_t Pad00[0x20]; std::uint32_t Id; };
LM_OFFSET(HandleIdentity, Id, 0x20);
struct HandleEntry { std::uint8_t Pad00[0x20]; HandleIdentity* Identity; };
LM_OFFSET(HandleEntry, Identity, 0x20);

// ReinforcementInstantiationMarshallerClass uses the following global
// records: candidate status (stride 0xb8), and live objects (stride 0x18).
struct CandidateStatus {
    std::uint8_t Pad00[4]; std::int32_t Existing, Selected; std::uint8_t Pad0c[4];
    std::int32_t RequirementIndex; std::uint8_t Pad14[0xa4];
};
LM_OFFSET(CandidateStatus, Existing, 4); LM_OFFSET(CandidateStatus, Selected, 8);
LM_OFFSET(CandidateStatus, RequirementIndex, 0x10); static_assert(sizeof(CandidateStatus) == 0xb8);
struct ReinforcementType {
    std::uint8_t Pad00[0x13]; std::uint8_t IsTeam; std::uint8_t Pad14[0x53];
    std::uint8_t IsTeamMember; std::uint8_t Pad68[0x8f0];
    ReinforcementType** Members; std::int32_t MemberCount;
};
LM_OFFSET(ReinforcementType, IsTeam, 0x13); LM_OFFSET(ReinforcementType, IsTeamMember, 0x67);
LM_OFFSET(ReinforcementType, Members, 0x958); LM_OFFSET(ReinforcementType, MemberCount, 0x960);
struct ReinforcementRecord { std::uint64_t Unknown; ReinforcementType* Type; std::uint64_t Extra; };
LM_OFFSET(ReinforcementRecord, Type, 8); static_assert(sizeof(ReinforcementRecord) == 0x18);
struct RegistryView { std::uint8_t Pad00[0x18]; void* PlayerValues; };
LM_OFFSET(RegistryView, PlayerValues, 0x18);
}

namespace leaf {
std::uint8_t ProjectileDataPackClass_Save(void* self, void* writer) {
    auto* pack = static_cast<ProjectilePack*>(self);
    auto* output = static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok = 1;
    const auto write = [&](std::uint8_t id, const void* data, std::int32_t bytes) {
        ok &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(id));
        ok &= static_cast<std::uint8_t>(output->Write(data, bytes, nullptr));
        ok &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    };
    write(0, &pack->Value0, 4);
    write(1, &pack->Handle1, 8);
    write(6, &pack->Handle6, 8);
    write(2, &pack->Value2, 4);
    write(3, &pack->Value3, 4);
    write(8, &pack->Value8, 4);
    write(9, &pack->Value9, 4);
    write(0x12, &pack->Value12, 4);
    write(0x13, &pack->Value13, 4);
    write(0xc, &pack->ValueC, 4);
    write(0xf, &pack->ValueF, 4);
    write(0x10, &pack->Flag10, 1);
    write(0x15, &pack->Value15, 4);
    if (pack->Handle1 && pack->Handle1Index != -1) {
        auto* entry = static_cast<HandleEntry*>(Vector_Element_Or_Null(pack->Handle1, pack->Handle1Index));
        if (entry) { const auto id = entry->Identity->Id; write(5, &id, 4); }
    }
    if (pack->Handle6 && pack->Handle6Index != -1) {
        auto* entry = static_cast<HandleEntry*>(Vector_Element_Or_Null(pack->Handle6, pack->Handle6Index));
        if (entry) { const auto id = entry->Identity->Id; write(7, &id, 4); }
    }
    write(0xa, &pack->ValueA, 4);
    if (pack->Spline) {
        std::int32_t i = 0;
        auto count = static_cast<std::int32_t>(statics::Vector_Size_Divided<0x10, 0xc>(pack->Spline));
        while (i < count) {
            std::uint32_t point[3];
            Copy_Vec3_At_Index(pack->Spline, point, static_cast<std::uint32_t>(i));
            write(0xb, point, 12);
            ++i;
            count = static_cast<std::int32_t>(statics::Vector_Size_Divided<0x10, 0xc>(pack->Spline));
        }
    }
    write(0xd, pack->TripleD, 12);
    write(0xe, pack->TripleE, 12);
    write(0x11, &pack->Value11, 4);
    ok &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(0x14));
    ok &= static_cast<std::uint8_t>(output->Write(&pack->Value14A, 4, nullptr));
    ok &= static_cast<std::uint8_t>(output->Write(&pack->Value14B, 4, nullptr));
    ok &= static_cast<std::uint8_t>(output->Write(&pack->Value14C, 4, nullptr));
    ok &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    return ok;
}
REIMPL_REPLACE(0x14055b980, leaf::ProjectileDataPackClass_Save);

float ReinforcementInstantiationMarshallerClass_Evaluate(void*, std::int32_t index, void* plan) {
    auto* p = static_cast<Plan*>(plan);
    auto* type = static_cast<ReinforcementType*>(p->Types[index]);
    if (p->Definition->FlagA8 || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), 0x2a, -1) ||
        !p->Definition->Reinforcements) return 0.0f;
    auto* statuses = *engine::ai::Selection_Cache_Buffer<CandidateStatus*>(engine::ai::Selection_Buffer::GoalRecords);
    const auto existing = statuses[index].Existing;
    auto* player = p->Context->Player;
    if (!player->Enabled) return existing == -1 ? 1.0e18f : 0.0f;
    auto* first = *engine::ai::Selection_Cache_Buffer<ReinforcementRecord*>(engine::ai::Selection_Buffer::ProductionRecords);
    auto* last = *engine::ai::Selection_Cache_Buffer<ReinforcementRecord*>(engine::ai::Selection_Buffer::ProductionRecords,0x8);
    const auto fallback = [&]() { return statuses[index].Existing == -1 ? 1.0e18f : 0.0f; }; // 0x140800804
    if (last - first == 0) return existing == -1 ? 1.0e18f : 0.0f;
    auto* registry = *engine::modes::Manager_Field<RegistryView*,0x38>();
    const auto available = Index_Result_Minus_Clamped_Entry(registry->PlayerValues, player->Id);
    const auto cost = static_cast<std::int32_t>(static_cast<std::uint32_t>(Field_Pair_By_Index(type, p->PlayerId)) +
        *engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::ProductionCount));
    if (cost > available) {
        statuses = *engine::ai::Selection_Cache_Buffer<CandidateStatus*>(engine::ai::Selection_Buffer::GoalRecords);
        return fallback();
    }
    // The original snapshots these bounds after both helper calls.
    first = *engine::ai::Selection_Cache_Buffer<ReinforcementRecord*>(engine::ai::Selection_Buffer::ProductionRecords);
    last = *engine::ai::Selection_Cache_Buffer<ReinforcementRecord*>(engine::ai::Selection_Buffer::ProductionRecords,0x8);
    statuses = *engine::ai::Selection_Cache_Buffer<CandidateStatus*>(engine::ai::Selection_Buffer::GoalRecords);
    const auto count = static_cast<std::int32_t>(last - first);
    for (std::int32_t i = 0; i < count; ++i) {
        auto* candidate = first[i].Type;
        if (!candidate || !type) continue;
        auto* effective = candidate;
        bool matches;
        if (candidate->MemberCount == 0) matches = type == candidate;
        else {
            effective = candidate->Members[1];
            matches = ((effective->IsTeamMember || type->IsTeam) && type == candidate) || type == effective;
        }
        if (!matches) continue;
        const auto indices = static_cast<std::int32_t>(p->ReinforcementIndices.Last - p->ReinforcementIndices.First);
        std::int32_t j = 0;
        for (; j < indices; ++j) if (p->ReinforcementIndices.First[j] == i) break;
        if (j < indices && p->Requirements.First[statuses[index].RequirementIndex].Type !=
            p->Requirements.First[p->RequirementIndices[j]].Type) continue;
        if (i == -1) break;
        if (existing != -1 && 300.0f > (*engine::ai::Selection_Cache_Buffer<float*>(engine::ai::Selection_Buffer::Scores))[existing]) return 0.0f; // 0x14086996c
        statuses[index].Existing = -1;
        (*engine::ai::Selection_Cache_Buffer<CandidateStatus*>(engine::ai::Selection_Buffer::GoalRecords))[index].Selected = i;
        return 2.0f; // 0x1408007d4
    }
    return fallback();
}
REIMPL_REPLACE(0x1407276a0, leaf::ReinforcementInstantiationMarshallerClass_Evaluate);
} // namespace leaf
