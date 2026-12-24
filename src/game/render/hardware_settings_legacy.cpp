#include "hardware_detection.hpp"
#include "graphics_profiles.hpp"
#include "device_state.hpp"
#include "hardware_capture.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace leaf {
// The original overwrites one local buffer for each record and does not publish it.
// Keep these actual formatting operations; no file output is added here.
void Format_Hardware_Settings_YF(void* self) {
    auto* settings=static_cast<engine::graphics::Graphics_Detail*>(self);
    char computer[16]{};char output[0x1000];DWORD size=16;
    GetComputerNameA(computer,&size);
    Format_Narrow_Unbounded_Flagged_IY(output,"%s Autodetection:\015\012-------------------------------\015\012Hardware Config:\015\012",computer);
    const auto* graphics=engine::graphics::Selected_Adapter_Description();
    Format_Narrow_Unbounded_Flagged_IY(output,"Graphics Hardware: %s\015\012",graphics);
    Format_Narrow_Unbounded_Flagged_IY(output,"Tex Mem: %f\015\012",engine::graphics::Captured_Hardware_Profile().Texture_Megabytes);
    Format_Narrow_Unbounded_Flagged_IY(output,"CPU Speed: %f\015\012",engine::graphics::Captured_Hardware_Profile().Cpu_GHz);
    Format_Narrow_Unbounded_Flagged_IY(output,"Fill Rate Mps (Fixed Function): %f\015\012",engine::graphics::Captured_Hardware_Profile().Fill[0]);
    Format_Narrow_Unbounded_Flagged_IY(output,"Fill Rate Mps (ps13): %f\015\012",engine::graphics::Captured_Hardware_Profile().Fill[1]);
    Format_Narrow_Unbounded_Flagged_IY(output,"Fill Rate Mps (ps14): %f\015\012",engine::graphics::Captured_Hardware_Profile().Fill[2]);
    Format_Narrow_Unbounded_Flagged_IY(output,"Fill Rate Mps (ps20): %f\015\012",engine::graphics::Captured_Hardware_Profile().Fill[3]);
    Format_Narrow_Unbounded_Flagged_IY(output,"Vertex Rate Mvs (vs11): %f\015\012",engine::graphics::Captured_Hardware_Profile().Vertex_Rate);
    auto* config=engine::graphics::Selected_Hardware_Profile();
    Format_Narrow_Unbounded_Flagged_IY(output,"Closest XML Hardware Config: %s\015\012",config->Name.c_str());
    config=engine::graphics::Selected_Hardware_Profile();
    Format_Narrow_Unbounded_Flagged_IY(output,"Selected Detail Set: %s\015\012",config->Names[config->Default_Detail].c_str());
    Format_Narrow_Unbounded_Flagged_IY(output,"res( %d x %d)\015\012",settings->Screen_Width,settings->Screen_Height);
    Format_Narrow_Unbounded_Flagged_IY(output,"AA level: %d\015\012",settings->Screen_AA);
    Format_Narrow_Unbounded_Flagged_IY(output,"Shader LOD: %d\015\012",settings->Shader);
}
REIMPL_REPLACE(0x14025ef20,leaf::Format_Hardware_Settings_YF);
void Detect_Graphics_Settings_YL(std::uint32_t* index,void* output) {
    engine::graphics::Hardware_Profile profile;
    if(Capture_Hardware_Profile_VC(&profile)) {
        auto* adapter=engine::graphics::Selected_Hardware_Profile();
        if(adapter) {
            const auto selected=adapter->Default_Detail;
            if(index) *index=selected;
            if(output) {
                Get_Graphics_Detail_VH(selected,output);
                Set_Default_Hardware_Options_CU(output);
                engine::graphics::Limit_Detail_To_Desktop(*static_cast<engine::graphics::Graphics_Detail*>(output));
                Format_Hardware_Settings_YF(output);
            }
        }
    }

}
REIMPL_REPLACE(0x14025e740,leaf::Detect_Graphics_Settings_YL);
}
