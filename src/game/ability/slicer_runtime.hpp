#pragma once
namespace engine::abilities {
void Install_Slicer_Table(void*) noexcept;
void Allocate_Slicer_Vector(void*);
void* New_Slicer();
void* Delete_Slicer(void*,unsigned flags);
void* Delete_Slicer_Adjusted(void*,unsigned flags);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {
void Fail_Slicer_Vector_After(int successes) noexcept;
void Disable_Slicer_Vector_Failure() noexcept;
void* Last_Slicer_Vector_Allocation() noexcept;
}
#endif
}
