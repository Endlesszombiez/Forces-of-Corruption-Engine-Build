#pragma once
#include "game/foundation/memory.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::ui {
struct Video_Resolution {std::int32_t Width,Height,Refresh;};
static_assert(sizeof(Video_Resolution)==12&&offsetof(Video_Resolution,Width)==0&&offsetof(Video_Resolution,Height)==4&&offsetof(Video_Resolution,Refresh)==8);
// Original independent defaults, shared by every producer and consumer.
struct Video_Options_State {
 std::uint8_t Active=0,Detail_Dirty=0,Apply_Dirty=0;
 Video_Resolution* Resolutions=nullptr;
 std::int32_t Resolution_Count=0,Previous_Width=0,Previous_Height=0,Previous_Refresh=0;
 std::uint8_t Confirm_Pending=0,Revert_Requested=0,Close_After_Confirm=0;
 float Confirm_Start=0;
 std::int32_t Id=-1;
 std::uint8_t Initial_Windowed=1;
 float Saved_Gamma=1.0f;
 Video_Options_State() noexcept=default;
 Video_Options_State(const Video_Options_State&)=delete;
 Video_Options_State& operator=(const Video_Options_State&)=delete;
 ~Video_Options_State(){foundation::Deallocate(Resolutions);}
};
inline Video_Options_State& Video_Options() noexcept {static constinit Video_Options_State state;return state;}
Video_Resolution* Collect_Video_Resolutions(std::int32_t* count);
void Close_Video_Options();
}
