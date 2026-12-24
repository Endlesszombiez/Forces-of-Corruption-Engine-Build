#pragma once
namespace engine::ai {
// ReferenceListClass<PlanBehaviorClass>: shared list identity and the existing
// deleting entry. Construction and reference draining retain their own routines.
void Install_Plan_Reference_List_Table(void* list) noexcept;
}
