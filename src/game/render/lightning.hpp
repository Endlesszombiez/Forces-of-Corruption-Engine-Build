#pragma once
#include "game/render/render_task.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Lightning_Node {Lightning_Node* Left;Lightning_Node* Parent;Lightning_Node* Right;std::uint8_t Color,Nil,Padding[6];std::uint32_t Key,Padding24;void* Effect;};
struct Lightning_Manager {
 game_stl::String Filename;std::uint64_t Timestamp;std::uint8_t Loaded,Padding29[7];
 game_stl::String Name,Texture;std::uint32_t First,Second;float Minimum,Maximum,Noise[3];std::uint32_t Flags;
 float Start_Color[4],End_Color[4],Scale_Min,Scale_Max;std::int32_t Iterations;float Delay_Min,Delay_Max;
 std::uint32_t Tail[3];std::uint8_t Random,Prune,PaddingD2[6];Lightning_Node* Head;std::uint64_t Count;
};
static_assert(sizeof(Lightning_Node)==0x30 && offsetof(Lightning_Node,Effect)==0x28);
static_assert(sizeof(Lightning_Manager)==0xe8 && offsetof(Lightning_Manager,Name)==0x30 && offsetof(Lightning_Manager,Head)==0xd8);
Lightning_Manager& Lightning_Templates();
void Shutdown_Lightning_Templates() noexcept;
void Install_Lightning_Tables(void*);
void Install_Lightning_Bolt_Tables(void*);
struct Lightning_Task {
    Render_Task Base;
    std::int32_t Buffer, Secondary, Indices;
};
static_assert(sizeof(Lightning_Task) == 0x78 && offsetof(Lightning_Task, Buffer) == 0x68 &&
              offsetof(Lightning_Task, Indices) == 0x70);
void Install_Lightning_Task_Table(Lightning_Task*) noexcept;
}

namespace engine::graphics {
inline constexpr char Lightning_Filename[]="./Data/XML/LightningEffectTypes.xml";
void Parse_Lightning_Template(void*,void*);
int Lightning_Parse_Depth() noexcept;
bool Load_Lightning_Templates(Lightning_Manager&,const game_stl::String&,std::uint8_t reload);
}
