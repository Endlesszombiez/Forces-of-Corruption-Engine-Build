#pragma once
#include <cstdint>
namespace engine::ai {
const char* Task_Event_Name(std::int32_t);
void Set_Task_Event_Name(std::int32_t,const char*);
void Reset_Task_Event_Names() noexcept;
void Install_Land_Task_Force_Tables(void*);
const void* Land_Task_Force_Descriptor(void*);
void Install_Space_Task_Force_Tables(void*);
const void* Space_Task_Force_Type() noexcept;
const void* Space_Task_Force_Descriptor(void*);
void Install_Task_Force_Tables(void*,bool galactic=false);
void Install_Task_Force_Listener_Base(void*) noexcept;
const void* Task_Force_Type(bool galactic=false) noexcept;
const void* Task_Force_Descriptor(void*);
const void* Galactic_Task_Force_Descriptor(void*);
void Bind_Task_Force_Member(void*,const char*,std::uintptr_t);
void Retire_Plan_Task_Force(void* task,void* plan);
void* Delete_Task_Force(void*,std::uint32_t);
void* Destroy_Task_Force(void*);
void* New_Task_Force_Diagnostic(void*);
}
namespace leaf {void* Destroy_Task_Force_Contents_WL(void*);}
