#include "hardware_detection.hpp"
#include "hardware_capture.hpp"
#include "texture_policy.hpp"
#include "multisample_quality.hpp"
#include "game/foundation/system_memory.hpp"
#include "game/profile/player_profile.hpp"
#include "game/io/logging.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <bit>
namespace engine::graphics {
Desktop_Dimensions& Detected_Desktop() noexcept{static Desktop_Dimensions value;return value;}
void Capture_Desktop_Dimensions() noexcept{Detected_Desktop()={GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN)};}
bool Capture_And_Match_Hardware_Profile(Hardware_Profile& profile){
    const auto cpu=Hardware_Processor_GHz();
    const auto& caps=*Device_Info_Field<D3DCAPS9>();
    const auto& adapter=*Device_Info_Field<D3DADAPTER_IDENTIFIER9,0x130>();
    const auto bytes=Device_Texture_Memory();const double megabytes=static_cast<double>(bytes)*1e-6;
    const auto log=engine::logging::Write_File;const char* file="_GraphicsInit.txt";
    log(file,"%s (devID = %d, vendorID = %d)\r\n",Selected_Adapter_Description(),adapter.DeviceId,adapter.VendorId);
    log(file," Texture memory: %10.2fMb\r\n",megabytes);
    log(file," Vertex Shader version: 0x%x\r\n",caps.VertexShaderVersion&0xffff);
    log(file," Pixel Shader version: 0x%x\r\n",caps.PixelShaderVersion&0xffff);
    log(file," CPU speed: %fGhz\r\n",static_cast<double>(cpu));
    const auto benchmarks=player_profile::Graphics_Benchmarks();
    log(file," Fill Rate: %f, %f, %f, %f\r\n",static_cast<double>(benchmarks.Fill[0]),static_cast<double>(benchmarks.Fill[1]),static_cast<double>(benchmarks.Fill[2]),static_cast<double>(benchmarks.Fill[3]));
    if(Low_Memory_Mode())log(file," WARNING: LOW-RAM mode enabled (%d Kb), no bump maps, shadow volumes, high-detail meshes, etc!\r\n",foundation::Total_Physical_Memory_Kb());
    Populate_Hardware_Profile(profile,caps,adapter,cpu,bytes,benchmarks);
    return Match_Hardware_Profile(Graphics_Profiles(),&profile);
}
void Apply_Detected_Hardware_Options(Graphics_Detail& detail) {
    detail.Screen_Width=800;detail.Screen_Height=600;detail.Screen_AA=0;
    if(static_cast<std::uint32_t>(detail.Shader)<4){
        const auto rating=Captured_Hardware_Profile().Fill[detail.Shader];
        if(rating>800.0){detail.Screen_Width=1280;detail.Screen_Height=1024;detail.Screen_AA=1;}
        else if(rating>500.0){detail.Screen_Width=1280;detail.Screen_Height=1024;}
        else if(rating>250.0){detail.Screen_Width=1024;detail.Screen_Height=768;}
    }
    const auto memory=Captured_Hardware_Profile().Texture_Megabytes;
    detail.Texture=memory>210.0?0:(!(memory>150.0)?2:1);
}
std::uint32_t Limit_Detail_To_Desktop(Graphics_Detail& detail) noexcept{
    const auto desktop=Detected_Desktop();
    const auto product=static_cast<std::uint32_t>(desktop.Width)*static_cast<std::uint32_t>(desktop.Height);
    const auto pixels=std::bit_cast<std::int32_t>(product);
    const double scaled=static_cast<double>(detail.Screen_Width)*1.3*static_cast<double>(detail.Screen_Height);
    if(!(static_cast<double>(pixels)>=scaled)){detail.Screen_Width=desktop.Width;detail.Screen_Height=desktop.Height;}
    return product;
}
}
namespace leaf {
bool Capture_Hardware_Profile_VC(void* profile){return engine::graphics::Capture_And_Match_Hardware_Profile(*static_cast<engine::graphics::Hardware_Profile*>(profile));}
void Set_Default_Hardware_Options_CU(void* detail){engine::graphics::Apply_Detected_Hardware_Options(*static_cast<engine::graphics::Graphics_Detail*>(detail));}
}
namespace leaf_fb {std::uint32_t Replace_Pair_If_Below_Scaled_Product(void* detail){return engine::graphics::Limit_Detail_To_Desktop(*static_cast<engine::graphics::Graphics_Detail*>(detail));}}
REIMPL_REPLACE(0x14025e080,leaf::Capture_Hardware_Profile_VC);
REIMPL_REPLACE(0x14025d7c0,leaf::Set_Default_Hardware_Options_CU);
REIMPL_REPLACE(0x14025d890,leaf_fb::Replace_Pair_If_Below_Scaled_Product);
