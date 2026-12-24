#pragma once
namespace game_stl {struct String;}
namespace engine::logging {
game_stl::String* Stack_Log_Message();
game_stl::String* Stack_Log_Stack();
void Clear_Stack_Log_Message() noexcept;
void Clear_Stack_Log_Stack() noexcept;
void Set_Random_History_Name(const char*);
const char* Random_History_Name();
}
