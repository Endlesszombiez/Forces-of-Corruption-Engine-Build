#pragma once
#include <cstdint>
namespace leaf {
void Recompute_Planner_Budgets_QT(void* self); // 0x140614590
void Mark_Persistent_Group_QT(void* self,std::uint32_t key); // 0x1402a6840
void* Construct_Planet_Target_QT(void* owner,void* planet,void* context); // 0x140665530
void Subscribe_Force_Objects_QT(void* self,void* wrapper,void* table,void* generator); // 0x1406ad960
void* Add_Force_With_Signals_QT(void* self,void* script,void* parameters); // 0x1406e4e30
void Add_Team_Member_QT(void* self,void* object); // 0x140404190
float Object_Modifier_Scale_QT(void* self,void* opponent); // 0x14038e0c0
std::uint32_t Load_Perceptual_Evaluator_QT(void* self, void* input); // 0x14064e0f0
void Evaluate_Plan_Priorities_QT(void* self, void* state); // 0x1407222c0
}
namespace leaf {
std::uint8_t Dispatch_Planet_Fleet_Events_QT(void* self,void* object); // 0x140433eb0
bool Resolve_Movement_Conflict_QT(void* self,std::uint32_t* reason,std::int32_t* firstId,std::int32_t* secondId,std::uint32_t* action,std::uint8_t* allow); // 0x14067f7b0
}
