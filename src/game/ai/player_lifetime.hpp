#pragma once
namespace engine::ai {
void Install_AIPlayer_Table(void*) noexcept;
void* New_AIPlayer(void* player);
void* New_AIPlayer_Diagnostic(void*);
void* Delete_AIPlayer_Diagnostic(void*,unsigned);
}
