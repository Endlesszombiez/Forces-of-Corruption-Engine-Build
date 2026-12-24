#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Clear_Other_Lua_Threads_QV(void* unused,void* script); // 0x140255ef0
std::uint32_t Classify_Candidate_Context_QV(void* self,void* candidate,void* context,void* key); // 0x140690240
std::uintptr_t StoryEventElapsedClass_Activate_QV(void* self,std::uintptr_t arg1,std::uintptr_t arg2,std::uintptr_t arg3); // 0x1404511f0
std::uintptr_t ProductionBlockStatus_Attach_Signals_QV(void* self); // 0x140696b80
std::uintptr_t ButtonComponentClass_Set_Fade_QV(void* self,std::uintptr_t unused,std::uint8_t enabled,float fade,std::uint32_t mode); // 0x14034bac0
std::uintptr_t TextButtonComponentClass_Set_Fade_QV(void* self,std::uint8_t textFlag,std::uint8_t enabled,float fade,std::uint32_t mode); // 0x14034bc60
std::uint8_t StoryEventConquerCountClass_Save_QV(void* self,void* writer); // 0x140463260
std::uint32_t LandModeClass_Save_Hints_QV(void* self,void* writer); // 0x1403baf20
bool Can_Affect_Planet_QV(void* self,void* owner,void* target); // 0x1406fd610
bool Can_Affect_Despawning_Planet_QV(void* self,void* owner,void* target); // 0x140705cd0
bool Can_Affect_Enemy_Planet_QV(void* self,void* owner,void* target); // 0x140712ef0
float MovingVsStoppedCollisionClass_Speed_QV(void* self,void* object,std::uint8_t* flag); // 0x140684660
}
