#include "game/modes/land_search.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <string>
#include <cstring>
#include <cstddef>
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
namespace {
struct NamedGoalCP { std::uint8_t Pad0[0x28];std::string Name; };
struct GoalCollectionCP { std::uint8_t Pad0[0x28];NamedGoalCP** Begin;NamedGoalCP** End; };
struct PathTypeCP { std::uint8_t Pad0[0x1688];std::int32_t Passability; };
struct PathObjectCP { std::uint8_t Pad0[0x298];PathTypeCP* Type; };
struct WeightedEntryCP { void* Value;float CumulativeWeight;std::uint32_t Padding; };
struct WeightedCollectionCP { WeightedEntryCP* Begin;WeightedEntryCP* End;WeightedEntryCP* Capacity; };
struct PositionCP { float X,Y,Z; };
struct ReservedPositionCP { std::uint8_t Pad0[0x58];PositionCP Position; };
static_assert(offsetof(NamedGoalCP, Name)==0x28);
static_assert(offsetof(GoalCollectionCP, Begin)==0x28);
static_assert(offsetof(GoalCollectionCP, End)==0x30);
static_assert(offsetof(PathObjectCP, Type)==0x298);
static_assert(offsetof(PathTypeCP, Passability)==0x1688);
static_assert(sizeof(WeightedEntryCP)==16);
static_assert(offsetof(WeightedEntryCP,CumulativeWeight)==8);
static_assert(offsetof(ReservedPositionCP,Position)==0x58);
std::int64_t Byte_Span_CP(const void* end,const void* begin) {
    return std::bit_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end)-reinterpret_cast<std::uintptr_t>(begin));
}
}
namespace leaf {
// Original name unknown. The native vector storage and count are captured.
void* Find_Goal_By_Name_CP(void* object, const void* name) {
    auto* self=static_cast<GoalCollectionCP*>(object);
    auto* entries=self->Begin;
    const auto count=static_cast<std::uint64_t>(Byte_Span_CP(self->End,entries)>>3);
    if (!count) return nullptr;
    const auto& key=*static_cast<const std::string*>(name);
    const auto size=key.size();
    for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
        const auto& candidate=entries[i]->Name;
        if (candidate.size()==size && std::memcmp(candidate.data(),key.data(),size)==0)
            return entries[i];
    }
    return nullptr;
}
REIMPL_REPLACE(0x14066f010, Find_Goal_By_Name_CP);
// Original name unknown. A cell outside the signed grid bounds fails before
// touching the current path object or constructing the singleton.
bool Current_Path_Cell_Is_Passable_CP(const std::int32_t* cell) {
    if (cell[0]<0 || cell[1]<0 || cell[0]>=engine::modes::Terrain_Grid().Width ||
        cell[1]>=engine::modes::Terrain_Grid().Height) return false;
    const auto passability=(static_cast<PathObjectCP*>(engine::pathfinding::Query().Object))->Type->Passability;
    const auto required=static_cast<std::uint32_t>(leaf::Query_Regional_Path_Flags_CS(&engine::modes::Collision_Grid(),cell,0));
    auto* classes=foundation::Get_Movement_Class_Manager();
    const auto allowed=static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(classes,passability));
    return (required&allowed)==required;
}
REIMPL_REPLACE(0x14067cd80, Current_Path_Cell_Is_Passable_CP);
// Original name unknown. The random draw uses the final cumulative weight as
// its upper limit. NaNs follow the unordered native comparison branches.
void* Pick_Cumulative_Weighted_Entry_CP(void* object) {
    auto* self=static_cast<WeightedCollectionCP*>(object);
    const auto initial_count=Byte_Span_CP(self->End,self->Begin)>>4;
    const auto low_count=static_cast<std::uint32_t>(initial_count);
    if (!low_count) return nullptr;
    const auto last_index=low_count-1u;
    const float last_weight=self->Begin[last_index].CumulativeWeight;
    if (0.0f>=last_weight || !initial_count) return nullptr;
    const double sample=leaf_h::Random_Float_Between(0.0f,last_weight);
    auto* entries=self->Begin;
    const auto last=static_cast<std::uint32_t>(Byte_Span_CP(self->End,entries)>>4)-1u;
    std::uint32_t low=0,high=last;
    for (;;) {
        const std::uint32_t middle=(high+low)>>1;
        const double previous=middle ? entries[middle-1u].CumulativeWeight : 0.0f;
        if (previous>=sample) {
            if (!middle) return entries[0].Value;
            high=middle-1u;
        } else {
            const double current=entries[middle].CumulativeWeight;
            if (!(sample>current)) return entries[middle].Value;
            if (middle>=last) return entries[last].Value;
            low=middle+1u;
        }
    }
}
REIMPL_REPLACE(0x140698de0, Pick_Cumulative_Weighted_Entry_CP);
// Original name unknown. Remove only the first exact XYZ match. Component
// assignments retain the original leftward overlapping-copy order.
void Remove_Reserved_Position_CP(void* object) {
    auto* self=static_cast<ReservedPositionCP*>(object);
    auto* begin=*reimpl::at<PositionCP*>(0x140b3a2d0);
    auto* end=*reimpl::at<PositionCP*>(0x140b3a2d8);
    const auto count=static_cast<std::int32_t>(Byte_Span_CP(end,begin)/12);
    if (count>0) {
        const float x=self->Position.X;
        for (std::int32_t i=0;i<count;++i) {
            if (x==begin[i].X && self->Position.Y==begin[i].Y && self->Position.Z==begin[i].Z) {
                auto* source=begin+static_cast<std::int64_t>(i)+1;
                for (;source!=end;++source) {
                    source[-1].X=source->X;
                    source[-1].Y=source->Y;
                    source[-1].Z=source->Z;
                }
                *reimpl::at<PositionCP*>(0x140b3a2d8)=*reimpl::at<PositionCP*>(0x140b3a2d8)-1;
                break;
            }
        }
    }
    self->Position.X=std::bit_cast<float>(0x5d5e0b6bu);
    self->Position.Y=std::bit_cast<float>(0x5d5e0b6bu);
    self->Position.Z=std::bit_cast<float>(0x5d5e0b6bu);
}
REIMPL_REPLACE(0x1406a1930, Remove_Reserved_Position_CP);
}
