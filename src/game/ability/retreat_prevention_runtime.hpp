#pragma once
namespace engine::abilities {
void* Construct_Retreat_Prevention(void*);
void* New_Retreat_Prevention();
void* Delete_Retreat_Prevention(void*,unsigned flags);
void* Delete_Retreat_Prevention_Adjusted(void*,unsigned flags);
void Set_Retreat_State(void*,void*);
}
