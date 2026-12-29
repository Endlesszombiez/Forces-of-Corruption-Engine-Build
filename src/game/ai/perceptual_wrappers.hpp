#pragma once
#include <cstdint>
#include <span>
namespace engine::ai {
struct Perception_Context;
bool Try_Literal_Type(const Perception_Context*,const std::int32_t*,std::int32_t,std::span<const double>,double&);
void* Construct_Tactical_Location_Evaluator(void*);
void Install_Location_Evaluator_Tables(void*,bool space) noexcept;
void* New_Space_Location_Evaluator();
// Borrowed target; detaches/attaches listener88 before storing targetA8.
void Set_Location_Target(void* self,void* next);
void* Delete_Location_Evaluator(void*,std::uint32_t);
void Destroy_Location_Evaluator_Contents(void*);
void* New_Root_Lookup_Evaluator();
void* Delete_Root_Lookup_Evaluator(void*,std::uint32_t);
void Set_Root_Lookup_Id(void*,std::uint32_t) noexcept;
void Initialize_Game_Object_Evaluator(void*);
void Install_Space_Ship_Evaluator_Tables(void*) noexcept;
void* Delete_Space_Ship_Evaluator(void*,std::uint32_t);
void Install_Tactical_Unit_Evaluator_Tables(void*) noexcept;
void* Construct_Tactical_Unit_Evaluator(void*,void*,std::uint64_t third=0,std::uint64_t fourth=0);
void Install_Tactical_Object_Evaluator_Tables(void*) noexcept;
void* Delete_Tactical_Object_Evaluator(void*,std::uint32_t);
void Install_Game_Object_Evaluator_Tables(void*) noexcept;
void* Delete_Game_Object_Evaluator(void*,std::uint32_t);
void Destroy_Game_Object_Evaluator_Contents(void*);
void Install_Space_Game_Evaluator_Tables(void*) noexcept; // primary8c0c98/secondary8c0ce8
void Install_Derived_Player_Evaluator_Tables(void*,bool land) noexcept;
void Install_Tactical_Player_Evaluator_Tables(void*) noexcept; // primary8cec80/secondary8ced08/listener8ced20
void Install_Player_Evaluator_Tables(void*) noexcept; // primary8c1828/secondary8c1898/listener8c18b0
void* Delete_Player_Evaluator(void*,std::uint32_t);
void Install_Base_Evaluator_Tables(void*) noexcept;
void* Delete_Base_Evaluator(void*,std::uint32_t);
void* Delete_Function_Evaluator(void*,std::uint32_t);
void* New_Function_Evaluator(void* borrowed_function);
void* New_Script_Evaluator(void* borrowed_script);
void* Delete_Script_Evaluator(void*,std::uint32_t);
enum class Cached_Evaluator_Kind { Visible,Type,Planet,Game,TacticalGame,Player,TacticalPlayer,TacticalObject,TacticalUnit,TacticalLocation,Ship,GalacticGame,GameForce };
void Install_Type_Evaluator_Tables(void*,bool planet=false) noexcept;
void* Construct_Type_Evaluator(void*);
void* New_Type_Evaluator(void* borrowed_type,bool planet=false);
void* Delete_Type_Evaluator(void*,std::uint32_t);
void* Delete_Cached_Evaluator(void*,std::uint32_t);
void* New_Cached_Evaluator(Cached_Evaluator_Kind,std::uintptr_t callback,std::int32_t age);
// Consumes a newly allocated child on success,duplicate or exception.
bool Publish_New_Child_Evaluator(void* parent,std::uint32_t token,void* child);
void Tidy_Evaluator_Diagnostics_Node(void*);
void* Delete_Evaluator_Diagnostics_Node(void*,std::uint32_t);
void Install_Evaluator_Diagnostics_Node_Table(void*) noexcept;
// Consumes a newly allocated wrapper on success,duplicate or exception.
bool Publish_New_Evaluator(std::uint32_t token,void* wrapper);
}
