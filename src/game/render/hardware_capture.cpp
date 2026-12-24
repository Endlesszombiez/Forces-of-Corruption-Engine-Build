#include "hardware_capture.hpp"
#include "window_state.hpp"
#include "multisample_quality.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
float& Hardware_Processor_GHz() noexcept {static float value=0;return value;}
void Set_Hardware_Processor_MHz(std::uint32_t mhz) noexcept {Hardware_Processor_GHz()=static_cast<float>(static_cast<double>(mhz)*.001);}
const char* Selected_Adapter_Description() noexcept {
 auto* adapter=*Display_Field<Display_Adapter*,0x50>();if(*Display_Field<std::uint8_t,0>())adapter=*Display_Field<Display_Adapter*,8>();
 return adapter?adapter->Identifier.Description:"";
}
void Populate_Hardware_Profile(Hardware_Profile& profile,const D3DCAPS9& caps,const D3DADAPTER_IDENTIFIER9& adapter,float cpu,std::uint32_t bytes,const Graphics_Benchmarks& benchmarks){
 // Append first: allocation failure leaves the existing record intact.
 profile.Devices.push_back(adapter.DeviceId);
 profile.Cpu_GHz=static_cast<double>(cpu);profile.Texture_Megabytes=static_cast<double>(bytes)*1e-6;
 profile.Vendor=static_cast<std::int32_t>(adapter.VendorId);
 profile.Pixel_Version=caps.PixelShaderVersion&0xffff;profile.Vertex_Version=caps.VertexShaderVersion&0xffff;
 for(unsigned i=0;i<4;++i)profile.Fill[i]=static_cast<double>(benchmarks.Fill[i]);profile.Vertex_Rate=static_cast<double>(benchmarks.Vertex);
}
void Capture_Hardware_Profile(Hardware_Profile& profile,const Graphics_Benchmarks& benchmarks){
 Populate_Hardware_Profile(profile,*Device_Info_Field<D3DCAPS9>(),*Device_Info_Field<D3DADAPTER_IDENTIFIER9,0x130>(),Hardware_Processor_GHz(),Device_Texture_Memory(),benchmarks);
}
}
namespace leaf {
void* Hardware_Caps_Alias(){return engine::graphics::Device_Info_Field<void>();}
void* Hardware_Adapter_Alias(){return engine::graphics::Device_Info_Field<void,0x130>();}
}
REIMPL_REPLACE(0x14013f230,engine::graphics::Selected_Adapter_Description);
REIMPL_REPLACE(0x140178b90,engine::graphics::Selected_Adapter_Description);
REIMPL_REPLACE(0x14013f240,leaf::Hardware_Caps_Alias);
REIMPL_REPLACE(0x14013f270,leaf::Hardware_Adapter_Alias);
