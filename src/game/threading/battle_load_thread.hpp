#pragma once
#include "game/threading/thread.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::threading {
struct Battle_Load_Thread {
    Thread Base;
    void* Reference=nullptr;
    std::int32_t First=0,Second=0;
    std::uint8_t Flag=0,Pad39[7]{};
    game_stl::String Map{{},0,15};
    std::int32_t Kind=0;
    std::uint8_t Pad64[4]{};
    std::uint64_t Extra=0;
};
static_assert(sizeof(Battle_Load_Thread)==0x70);
static_assert(offsetof(Battle_Load_Thread,Reference)==0x28 && offsetof(Battle_Load_Thread,Map)==0x40);
static_assert(offsetof(Battle_Load_Thread,First)==0x30 && offsetof(Battle_Load_Thread,Second)==0x34);
static_assert(offsetof(Battle_Load_Thread,Flag)==0x38 && offsetof(Battle_Load_Thread,Kind)==0x60);
static_assert(offsetof(Battle_Load_Thread,Extra)==0x68 && offsetof(Thread,Finished)==9);
void Install_Battle_Load_Thread_Table(void* thread);
// Fork loading creates/destroys renderer-owned UI and GPU resources. Execute
// the real loading body synchronously on its owner; exceptions propagate.
void Run_Battle_Load_On_Render_Thread(void* thread);
}
