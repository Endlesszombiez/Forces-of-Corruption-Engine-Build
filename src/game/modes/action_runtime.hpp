#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/name_references.hpp"
namespace engine::modes {
enum class Action_Kind {Base,Attack,Move,Special};
struct Action_Curve {void* Table;std::uint8_t Flag,Padding[7];game_stl::Vector<std::uint64_t> Points;};
struct Action {void* Table;game_stl::String Name;foundation::Name_Reference Object,Target;std::int32_t Relevance;float Constant;Action_Curve Curves[2];void* LiveObject;void* LiveTarget;game_stl::Vector<void*> Objects;};
struct Attack_Action {Action Base;foundation::Name_Reference Projectile;std::int32_t Animation,Subindex;float Speed;std::int32_t Shots;float Accuracy;std::uint32_t Padding;game_stl::String Bone;std::uint8_t Sound[16];std::uint8_t Finished,Pad121[3];std::uint32_t State;std::uint64_t Ids;};
struct Move_Action {Action Base;std::uint32_t Type;float Speed;std::int32_t Animation,Subindex;float Speedup,MinDistance,MaxDistance;std::uint8_t Flags[6],Padding[2];std::int32_t Counter,State;std::uint32_t Tail;};
struct Special_Action {Action Base;game_stl::String Ability;float Cooldown;std::int32_t Counter;std::uint8_t Finished,Padding[7];};
static_assert(sizeof(Action)==0xc8&&offsetof(Action,Objects)==0xb0&&sizeof(Action_Curve)==0x28);
static_assert(sizeof(Attack_Action)==0x130&&offsetof(Attack_Action,Sound)==0x110);
static_assert(sizeof(Move_Action)==0xf8&&sizeof(Special_Action)==0xf8);
void Install_XML_Loadable_Table(void*) noexcept;
void* Delete_XML_Loadable(void*,std::uint32_t);
void Clear_Action_Objects(game_stl::Vector<void*>&);
bool Load_Action_Children(void* cursor,game_stl::Vector<void*>&);
bool Append_Action_Children(void* cursor,game_stl::Vector<void*>&,bool first);
void Install_Action_Table(void*,Action_Kind) noexcept;
void* Construct_Action(void*,Action_Kind);
void* Copy_Construct_Base_Action(void*,const void*);
void* Clone_Action(const void*,Action_Kind);
void* New_Action(Action_Kind);
void* New_Attack_Action();
void* New_Move_Action();
void* New_Special_Action();
void Parse_Action(void*,void*);
}
