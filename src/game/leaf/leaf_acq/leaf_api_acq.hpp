#pragma once
#include <cstdint>

namespace engine::timing {class Presentation_Wait;}
namespace leaf {
bool Device_Is_Ready_ACQ(); // 0x14013ee10
std::uint32_t Copy_Indexed_View_Vectors_ACQ(std::int32_t index, void* first, void* second, void* third, std::uint32_t* fourth); // 0x14013d8c0
void Render_Frame_ACQ(std::uint8_t allow_capture); // 0x140060330
// Local loop policy only. The registered Render_Frame_ACQ entry keeps its native signature.
struct Frame_Dispatch_ACQ {
    bool Record=false;
    const char* Reason="legacy";
    const void* Galaxy=nullptr; // ACT stack only, never part of the packet
    unsigned long long Generation=0;
    long long Repeat=0; // Optional same-sync publication stamp, ACT only.
};
void* Tactical_Layer_ACT();
bool Can_Draw_Galaxy_ACT(const void* sampled,unsigned long long generation);
// True only when this call submitted a packet and returned without a splash transition.
bool Render_Loop_Frame_ACQ(std::uint8_t allow_capture, bool midpoint, engine::timing::Presentation_Wait* wait=nullptr, bool scheduled=false, Frame_Dispatch_ACQ dispatch={});
void Play_Second_Logo_ACQ(); // 0x140065780
void Play_Intro_Or_Demo_ACQ(); // 0x1400662f0
std::uint32_t Orient_Skeleton_Bone_ACQ(void* self, std::int32_t index, void* context); // 0x140147390
void Update_Model_Billboards_ACQ(void* self, void* context); // 0x14012e8d0
void Update_Cursor_Render_ACQ(void* self); // 0x140262b80
void Render_Hierarchy_Model_ACQ(void* self, void* context, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14012be50
}
