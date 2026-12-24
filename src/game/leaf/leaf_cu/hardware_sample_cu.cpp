#include "game/render/multisample_quality.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/window_state.hpp"
#include "core/hook.hpp"
#include <bit>
namespace engine::graphics {
namespace {
std::uint32_t texture_memory=0;
std::int32_t Maximum_Quality() noexcept {
    const bool windowed=*Display_Field<std::uint8_t>()!=0;
    auto* combination=*(windowed?Display_Field<Display_Combination*,0x18>():Display_Field<Display_Combination*,0x60>());
    if(!combination)return 0;
    for(std::uint32_t i=0;i<combination->Samples->Count;++i){
        auto* type=static_cast<std::uint32_t*>(foundation::Mode_Array_Element(combination->Samples,i));
        if(*type!=D3DMULTISAMPLE_NONMASKABLE)continue;
        auto quality=*static_cast<std::int32_t*>(foundation::Mode_Array_Element(combination->Qualities,i));
        if(quality<2)quality=2;
        return Device_Texture_Memory()<100000000u?0:quality;
    }
    return 0;
}
}
std::uint32_t Device_Texture_Memory() noexcept {return texture_memory;}
std::uint32_t* Device_Texture_Memory_Storage() noexcept {return &texture_memory;}
void Capture_Device_Texture_Memory(IDirect3DDevice9& device) noexcept {texture_memory=device.GetAvailableTextureMem();}
std::int32_t Multisample_Quality_Levels() noexcept {
    // Recovered LEA adds in32 bits, including wrap for malformed large quality.
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(Maximum_Quality())+1u);
}
std::uint32_t Set_Multisample_Quality(std::int32_t requested) noexcept {
    const auto maximum=Maximum_Quality();
    if(requested<0)requested=0;else if(requested>maximum)requested=maximum;
    const bool windowed=*Display_Field<std::uint8_t>()!=0;
    auto* sample=windowed?Display_Field<std::uint32_t,0x34>():Display_Field<std::uint32_t,0x7c>();
    auto* quality=windowed?Display_Field<std::uint32_t,0x38>():Display_Field<std::uint32_t,0x80>();
    if(!requested){*sample=D3DMULTISAMPLE_NONE;*quality=0;return 0;}
    const auto selected=static_cast<std::uint32_t>(requested)-1u;
    if(windowed){*quality=selected;*sample=D3DMULTISAMPLE_NONMASKABLE;}
    else{*sample=D3DMULTISAMPLE_NONMASKABLE;*quality=selected;}
    // Native ABI leaves the quality arithmetic in EAX but always clears AL.
    return selected&0xffffff00u;
}
REIMPL_REPLACE(0x1401791e0,engine::graphics::Device_Texture_Memory);
REIMPL_REPLACE(0x14013f2f0,engine::graphics::Device_Texture_Memory);
REIMPL_REPLACE(0x14025e400,engine::graphics::Multisample_Quality_Levels);
REIMPL_REPLACE(0x14025fb70,engine::graphics::Set_Multisample_Quality);
}
