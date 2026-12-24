#pragma once
namespace engine::abilities {
void Install_Remote_Bomb_Table(void*) noexcept;
void* New_Remote_Bomb();
void* Delete_Remote_Bomb_Adjusted(void*,unsigned);
const char* Remote_Bomb_Name(void*);
bool Remote_Bomb_Property(void*,void*,void*,void*);
}
