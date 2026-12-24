#include "mouse_state.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "core/hook.hpp"
namespace engine::input {
std::array<std::int32_t,2>& Mouse_Position() noexcept {
 static std::array<std::int32_t,2> position{};return position;
}
}
namespace leaf {
float* Ratio_Int_Pair_To_Float_Pair(float* out,const std::int32_t* in){
 // Retain original read/write ordering, including unsupported overlapping input.
 const std::int32_t x=in[0];out[0]=0;out[1]=0;
 std::uint32_t width=0;Get_Render_Dimensions_LL(&width,nullptr,nullptr);
 out[0]=static_cast<float>(x)/static_cast<float>(static_cast<std::int32_t>(width));
 const std::int32_t y=in[1];std::uint32_t height=0;Get_Render_Dimensions_LL(nullptr,&height,nullptr);
 out[1]=static_cast<float>(y)/static_cast<float>(static_cast<std::int32_t>(height));return out;
}
}
REIMPL_REPLACE(0x14026cc00,leaf::Ratio_Int_Pair_To_Float_Pair);
