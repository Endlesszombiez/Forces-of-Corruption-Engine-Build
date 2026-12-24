#include "render_diagnostics.hpp"
#include "device.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
namespace engine::graphics {
Render_Diagnostics_State& Render_Diagnostics() noexcept {static Render_Diagnostics_State state;return state;}
int Request_Render_Diagnostics(std::uint32_t level) noexcept {
 auto& s=Render_Diagnostics();s.Level=level;s.Pending=1;
 return std::snprintf(s.Frame_Log_Name,sizeof s.Frame_Log_Name,"_Frame_Log_%03d.txt",static_cast<std::int32_t>(s.Completed));
}
void Advance_Render_Diagnostics() noexcept {
 auto& s=Render_Diagnostics();if(s.Active){++s.Completed;s.Active=0;}
 if(s.Pending){s.Active=1;s.Pending=0;}
}
std::uint8_t Render_Diagnostics_Active() noexcept {return Render_Diagnostics().Active;}
std::uint8_t Render_Diagnostics_Pending() noexcept {return Render_Diagnostics().Pending;}
std::uint32_t Render_Diagnostics_Level() noexcept {auto& s=Render_Diagnostics();return s.Active?s.Level:0;}
const char* Render_State_Name(std::uint32_t state) noexcept {
 switch(state){
 case D3DRS_ZENABLE:return "D3DRS_ZENABLE";
 case D3DRS_FILLMODE:return "D3DRS_FILLMODE";
 case D3DRS_SHADEMODE:return "D3DRS_SHADEMODE";
 case D3DRS_ZWRITEENABLE:return "D3DRS_ZWRITEENABLE";
 case D3DRS_ALPHATESTENABLE:return "D3DRS_ALPHATESTENABLE";
 case D3DRS_LASTPIXEL:return "D3DRS_LASTPIXEL";
 case D3DRS_SRCBLEND:return "D3DRS_SRCBLEND";
 case D3DRS_DESTBLEND:return "D3DRS_DESTBLEND";
 case D3DRS_CULLMODE:return "D3DRS_CULLMODE";
 case D3DRS_ZFUNC:return "D3DRS_ZFUNC";
 case D3DRS_ALPHAREF:return "D3DRS_ALPHAREF";
 case D3DRS_ALPHAFUNC:return "D3DRS_ALPHAFUNC";
 case D3DRS_DITHERENABLE:return "D3DRS_DITHERENABLE";
 case D3DRS_ALPHABLENDENABLE:return "D3DRS_ALPHABLENDENABLE";
 case D3DRS_FOGENABLE:return "D3DRS_FOGENABLE";
 case D3DRS_SPECULARENABLE:return "D3DRS_SPECULARENABLE";
 case D3DRS_FOGCOLOR:return "D3DRS_FOGCOLOR";
 case D3DRS_FOGTABLEMODE:return "D3DRS_FOGTABLEMODE";
 case D3DRS_FOGSTART:return "D3DRS_FOGSTART";
 case D3DRS_FOGEND:return "D3DRS_FOGEND";
 case D3DRS_FOGDENSITY:return "D3DRS_FOGDENSITY";
 case D3DRS_RANGEFOGENABLE:return "D3DRS_RANGEFOGENABLE";
 case D3DRS_STENCILENABLE:return "D3DRS_STENCILENABLE";
 case D3DRS_STENCILFAIL:return "D3DRS_STENCILFAIL";
 case D3DRS_STENCILZFAIL:return "D3DRS_STENCILZFAIL";
 case D3DRS_STENCILPASS:return "D3DRS_STENCILPASS";
 case D3DRS_STENCILFUNC:return "D3DRS_STENCILFUNC";
 case D3DRS_STENCILREF:return "D3DRS_STENCILREF";
 case D3DRS_STENCILMASK:return "D3DRS_STENCILMASK";
 case D3DRS_STENCILWRITEMASK:return "D3DRS_STENCILWRITEMASK";
 case D3DRS_TEXTUREFACTOR:return "D3DRS_TEXTUREFACTOR";
 case D3DRS_WRAP0:return "D3DRS_WRAP0";
 case D3DRS_WRAP1:return "D3DRS_WRAP1";
 case D3DRS_WRAP2:return "D3DRS_WRAP2";
 case D3DRS_WRAP3:return "D3DRS_WRAP3";
 case D3DRS_WRAP4:return "D3DRS_WRAP4";
 case D3DRS_WRAP5:return "D3DRS_WRAP5";
 case D3DRS_WRAP6:return "D3DRS_WRAP6";
 case D3DRS_WRAP7:return "D3DRS_WRAP7";
 case D3DRS_CLIPPING:return "D3DRS_CLIPPING";
 case D3DRS_LIGHTING:return "D3DRS_LIGHTING";
 case D3DRS_AMBIENT:return "D3DRS_AMBIENT";
 case D3DRS_FOGVERTEXMODE:return "D3DRS_FOGVERTEXMODE";
 case D3DRS_COLORVERTEX:return "D3DRS_COLORVERTEX";
 case D3DRS_LOCALVIEWER:return "D3DRS_LOCALVIEWER";
 case D3DRS_NORMALIZENORMALS:return "D3DRS_NORMALIZENORMALS";
 case D3DRS_DIFFUSEMATERIALSOURCE:return "D3DRS_DIFFUSEMATERIALSOURCE";
 case D3DRS_SPECULARMATERIALSOURCE:return "D3DRS_SPECULARMATERIALSOURCE";
 case D3DRS_AMBIENTMATERIALSOURCE:return "D3DRS_AMBIENTMATERIALSOURCE";
 case D3DRS_EMISSIVEMATERIALSOURCE:return "D3DRS_EMISSIVEMATERIALSOURCE";
 case D3DRS_VERTEXBLEND:return "D3DRS_VERTEXBLEND";
 case D3DRS_CLIPPLANEENABLE:return "D3DRS_CLIPPLANEENABLE";
 case D3DRS_POINTSIZE:return "D3DRS_POINTSIZE";
 case D3DRS_POINTSIZE_MIN:return "D3DRS_POINTSIZE_MIN";
 case D3DRS_POINTSPRITEENABLE:return "D3DRS_POINTSPRITEENABLE";
 case D3DRS_POINTSCALEENABLE:return "D3DRS_POINTSCALEENABLE";
 case D3DRS_POINTSCALE_A:return "D3DRS_POINTSCALE_A";
 case D3DRS_POINTSCALE_B:return "D3DRS_POINTSCALE_B";
 case D3DRS_POINTSCALE_C:return "D3DRS_POINTSCALE_C";
 case D3DRS_MULTISAMPLEANTIALIAS:return "D3DRS_MULTISAMPLEANTIALIAS";
 case D3DRS_MULTISAMPLEMASK:return "D3DRS_MULTISAMPLEMASK";
 case D3DRS_PATCHEDGESTYLE:return "D3DRS_PATCHEDGESTYLE";
 case D3DRS_DEBUGMONITORTOKEN:return "D3DRS_DEBUGMONITORTOKEN";
 case D3DRS_POINTSIZE_MAX:return "D3DRS_POINTSIZE_MAX";
 case D3DRS_INDEXEDVERTEXBLENDENABLE:return "D3DRS_INDEXEDVERTEXBLENDENABLE";
 case D3DRS_COLORWRITEENABLE:return "D3DRS_COLORWRITEENABLE";
 case D3DRS_TWEENFACTOR:return "D3DRS_TWEENFACTOR";
 case D3DRS_BLENDOP:return "D3DRS_BLENDOP";
 case D3DRS_POSITIONDEGREE:return "D3DRS_POSITIONDEGREE";
 case D3DRS_NORMALDEGREE:return "D3DRS_NORMALDEGREE";
 case D3DRS_SCISSORTESTENABLE:return "D3DRS_SCISSORTESTENABLE";
 case D3DRS_SLOPESCALEDEPTHBIAS:return "D3DRS_SLOPESCALEDEPTHBIAS";
 case D3DRS_ANTIALIASEDLINEENABLE:return "D3DRS_ANTIALIASEDLINEENABLE";
 case D3DRS_MINTESSELLATIONLEVEL:return "D3DRS_MINTESSELLATIONLEVEL";
 case D3DRS_MAXTESSELLATIONLEVEL:return "D3DRS_MAXTESSELLATIONLEVEL";
 case D3DRS_ADAPTIVETESS_X:return "D3DRS_ADAPTIVETESS_X";
 case D3DRS_ADAPTIVETESS_Y:return "D3DRS_ADAPTIVETESS_Y";
 case D3DRS_ADAPTIVETESS_Z:return "D3DRS_ADAPTIVETESS_Z";
 case D3DRS_ADAPTIVETESS_W:return "D3DRS_ADAPTIVETESS_W";
 case D3DRS_ENABLEADAPTIVETESSELLATION:return "D3DRS_ENABLEADAPTIVETESSELLATION";
 case D3DRS_TWOSIDEDSTENCILMODE:return "D3DRS_TWOSIDEDSTENCILMODE";
 case D3DRS_CCW_STENCILFAIL:return "D3DRS_CCW_STENCILFAIL";
 case D3DRS_CCW_STENCILZFAIL:return "D3DRS_CCW_STENCILZFAIL";
 case D3DRS_CCW_STENCILPASS:return "D3DRS_CCW_STENCILPASS";
 case D3DRS_CCW_STENCILFUNC:return "D3DRS_CCW_STENCILFUNC";
 case D3DRS_COLORWRITEENABLE1:return "D3DRS_COLORWRITEENABLE1";
 case D3DRS_COLORWRITEENABLE2:return "D3DRS_COLORWRITEENABLE2";
 case D3DRS_COLORWRITEENABLE3:return "D3DRS_COLORWRITEENABLE3";
 case D3DRS_BLENDFACTOR:return "D3DRS_BLENDFACTOR";
 case D3DRS_SRGBWRITEENABLE:return "D3DRS_SRGBWRITEENABLE";
 case D3DRS_DEPTHBIAS:return "D3DRS_DEPTHBIAS";
 case D3DRS_WRAP8:return "D3DRS_WRAP8";
 case D3DRS_WRAP9:return "D3DRS_WRAP9";
 case D3DRS_WRAP10:return "D3DRS_WRAP10";
 case D3DRS_WRAP11:return "D3DRS_WRAP11";
 case D3DRS_WRAP12:return "D3DRS_WRAP12";
 case D3DRS_WRAP13:return "D3DRS_WRAP13";
 case D3DRS_WRAP14:return "D3DRS_WRAP14";
 case D3DRS_WRAP15:return "D3DRS_WRAP15";
 case D3DRS_SEPARATEALPHABLENDENABLE:return "D3DRS_SEPARATEALPHABLENDENABLE";
 case D3DRS_SRCBLENDALPHA:return "D3DRS_SRCBLENDALPHA";
 case D3DRS_DESTBLENDALPHA:return "D3DRS_DESTBLENDALPHA";
 case D3DRS_BLENDOPALPHA:return "D3DRS_BLENDOPALPHA";
 default:return "";
 }
}
HRESULT Dump_Render_States(std::FILE* output) noexcept {
 if(!output)return E_POINTER;auto* device=Device();if(!device)return D3DERR_INVALIDCALL;
 HRESULT status=S_OK;
 for(std::uint32_t id=0;id<0xd2;++id){
  const auto* name=Render_State_Name(id);if(!*name)continue;
  DWORD value=0;const auto hr=device->GetRenderState(static_cast<D3DRENDERSTATETYPE>(id),&value);
  if(FAILED(hr)&&SUCCEEDED(status))status=hr;
  const auto written=SUCCEEDED(hr)?std::fprintf(output,"%s = %d\n",name,static_cast<std::int32_t>(value)):
   std::fprintf(output,"%s = <HRESULT 0x%08x>\n",name,static_cast<unsigned>(hr));
  if(written<0&&SUCCEEDED(status))status=E_FAIL;
 }
 return status;
}
}
namespace leaf {
std::uint32_t Get_Enabled_Global_Value_SB(){return engine::graphics::Render_Diagnostics_Level();}
}
namespace {
void* Lookup_Render_State_Name(std::uint32_t id){return const_cast<char*>(engine::graphics::Render_State_Name(id));}
void Dump_Render_States_Legacy(){engine::graphics::Dump_Render_States();}
}
REIMPL_REPLACE(0x1401ab930,engine::graphics::Request_Render_Diagnostics);
REIMPL_REPLACE(0x1401ab960,leaf::Get_Enabled_Global_Value_SB);
REIMPL_REPLACE(0x1401ab980,engine::graphics::Advance_Render_Diagnostics);
REIMPL_REPLACE(0x1401ab9c0,engine::graphics::Render_Diagnostics_Active);
REIMPL_REPLACE(0x1401ab9d0,engine::graphics::Render_Diagnostics_Pending);
REIMPL_REPLACE(0x1401abc90,Lookup_Render_State_Name);
REIMPL_REPLACE(0x140178bc0,Dump_Render_States_Legacy);
