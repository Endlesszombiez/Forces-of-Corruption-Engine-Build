#pragma once
#include <cstdint>
namespace engine::ui {
// Exact immutable original Advanced Video names;unknown addresses stay unbound.
inline const char* Advanced_Video_Options_Text(std::uintptr_t address) noexcept {
 switch(address){
 case 0x140804448:return "IDC_TEXTURE_MIP_DETAIL_SLIDER";
 case 0x140804468:return "IDC_PARTICLE_DETAIL_SLIDER";
 case 0x140804488:return "IDC_MESH_DETAIL_SLIDER";
 case 0x1408044a0:return "IDC_WATER_DETAIL_SLIDER";
 case 0x1408044b8:return "IDC_SHADER_DETAIL_SLIDER";
 case 0x1408044d8:return "IDC_SHADOW_DETAIL_SLIDER";
 case 0x1408044f8:return "IDC_ENVIRONMENT_DETAIL_SLIDER";
 case 0x140804518:return "IDC_HEAT_DISTORTIONS";
 case 0x140804530:return "IDC_SOFT_SHADOWS";
 case 0x140804548:return "IDC_BLOOM";
 default:return nullptr;
 }
}
}
