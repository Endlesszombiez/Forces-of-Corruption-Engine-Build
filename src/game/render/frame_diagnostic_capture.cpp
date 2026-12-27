#include "game/ui/menu_dialogs.hpp"
#include "game/ui/menu_state.hpp"
#include "frame_diagnostic_capture.hpp"
#include "device.hpp"
#include "render_target.hpp"
#include "startup_targets.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/application/development_session.hpp"
#include <fstream>
#include <limits>
namespace engine::graphics {
namespace {
bool stage_pending=false;unsigned stage_requests=0;
struct Surface {IDirect3DSurface9* Value=nullptr;~Surface(){if(Value)Value->Release();}};
void Check(HRESULT status){if(FAILED(status))throw std::runtime_error("Render-target capture GPU operation failed");}
void Save_Target(std::uint32_t frame,alD3dRenderTarget* reflection=nullptr){
 auto* device=Device();if(!device)throw std::runtime_error("Missing capture device");
 Surface back,resolved,cpu;
 if(reflection){back.Value=reflection->Get_Surface(0);if(!back.Value)throw std::runtime_error("Missing reflection surface");}
 else Check(device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back.Value));
 D3DSURFACE_DESC desc{};Check(back.Value->GetDesc(&desc));
 if (!reflection) {
  Surface color,depth;
  D3DSURFACE_DESC c{},z{};
  if (SUCCEEDED(device->GetRenderTarget(0,&color.Value)) && SUCCEEDED(color.Value->GetDesc(&c)) &&
      SUCCEEDED(device->GetDepthStencilSurface(&depth.Value)) && SUCCEEDED(depth.Value->GetDesc(&z)))
   std::fprintf(stderr,"Capture surfaces: color=%ux%u samples=%u depth=%ux%u samples=%u\n",
       c.Width,c.Height,unsigned(c.MultiSampleType),z.Width,z.Height,unsigned(z.MultiSampleType));
 }
 if(desc.Format!=D3DFMT_X8R8G8B8&&desc.Format!=D3DFMT_A8R8G8B8)throw std::runtime_error("Unsupported capture format");
 const auto bytes=std::uint64_t{desc.Width}*desc.Height*4;
 if(bytes>std::numeric_limits<std::uint32_t>::max()-54)throw std::runtime_error("Capture target too large");
 Check(device->CreateRenderTarget(desc.Width,desc.Height,desc.Format,D3DMULTISAMPLE_NONE,0,FALSE,&resolved.Value,nullptr));
 Check(device->StretchRect(back.Value,nullptr,resolved.Value,nullptr,D3DTEXF_NONE));
 Check(device->CreateOffscreenPlainSurface(desc.Width,desc.Height,desc.Format,D3DPOOL_SYSTEMMEM,&cpu.Value,nullptr));
 Check(device->GetRenderTargetData(resolved.Value,cpu.Value));
 D3DLOCKED_RECT lock{};Check(cpu.Value->LockRect(&lock,nullptr,D3DLOCK_READONLY));
 struct Unlock {IDirect3DSurface9* Value;~Unlock(){Value->UnlockRect();}} unlock{cpu.Value};
 unsigned char header[54]{};header[0]='B';header[1]='M';auto put=[&](unsigned at,std::uint32_t value){std::memcpy(header+at,&value,4);};
 put(2,54+static_cast<std::uint32_t>(bytes));put(10,54);put(14,40);put(18,desc.Width);put(22,0u-desc.Height);header[26]=1;header[28]=32;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 const bool land=engine::development::Environment("EAW_FORK_LAND_TACTICAL")=="1"&&mode&&*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data();
 const bool tactical=engine::development::Environment("EAW_FORK_SPACE_TACTICAL")=="1"&&mode&&*static_cast<void***>(mode)==engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Space).data();
 const auto path=engine::development::Current().Root/((reflection?"reflection-frame-":land?"land-tactical-frame-":tactical?"space-tactical-frame-":"campaign-frame-")+std::to_string(frame)+".bmp");
 std::ofstream output(path,std::ios::binary);output.write(reinterpret_cast<const char*>(header),54);
 for(unsigned y=0;y<desc.Height;++y)output.write(static_cast<const char*>(lock.pBits)+y*lock.Pitch,static_cast<std::streamsize>(desc.Width)*4);
 output.close();if(!output)throw std::runtime_error("Cannot write captured render target");
 if(reflection){std::fprintf(stderr,"Water capture: frame=%u size=%ux%u source=own-reflection\n",frame,desc.Width,desc.Height);return;}
 std::fprintf(stderr,land?"Fork land tactical capture: frame=%u size=%ux%u source=own-backbuffer-before-present\n":tactical?"Fork space tactical capture: frame=%u size=%ux%u source=own-backbuffer-before-present\n":"Fork campaign capture: frame=%u size=%ux%u source=own-backbuffer-before-present\n",frame,desc.Width,desc.Height);std::fflush(stderr);
}
}
void Request_Development_Stage_Capture(){
 if(!engine::development::Background()||engine::development::Environment("EAW_FORK_CAPTURE_FRAME").empty())return;
 const auto enabled=[](const char* key){return engine::development::Environment(key)=="1";};
 // Restoring a postbattle slot still needs an image after the map controls
 // round trip, even if the opening diagnostics used all four short-run slots.
 const bool extended=(enabled("EAW_FORK_POSTBATTLE_SAVE")&&enabled("EAW_FORK_RESTORE_EXISTING"))||
                     engine::development::Environment("EAW_FORK_GUNSHIP")=="load"||
     engine::development::Environment("EAW_FORK_SLICE_SAVE")=="load"||
                     !engine::development::Environment("EAW_FORK_HAVEN").empty()||
                     engine::development::Environment("EAW_FORK_PAID_FLIGHT")=="save"||
                     !engine::development::Environment("EAW_FORK_RETURN_FLIGHT").empty()||enabled("EAW_FORK_QUEUE_RESTORE")||enabled("EAW_FORK_RECRUIT_RESTORE")||enabled("EAW_FORK_SALE_RESTORE")||enabled("EAW_FORK_MERGED_RESTORE")||enabled("EAW_FORK_ARRIVAL_SAVE")||enabled("EAW_FORK_GARRISON_RESTORE")||enabled("EAW_FORK_ARRIVAL_RESTORE")||enabled("EAW_FORK_FRONTIER_CONQUEST")||enabled("EAW_FORK_GROUND_BATTLE")||
                     enabled("EAW_FORK_LAND_RETRY")||enabled("EAW_FORK_SPACE_TACTICAL")||enabled("EAW_FORK_LAND_TACTICAL");
 // Multiple defenses can precede a scheduled hero return or a retreat.
 // Yavin combines campaign travel, a tactical withdrawal and a second load.
 const bool long_run=enabled("EAW_FORK_YAVIN_RETURN_SAVE")||enabled("EAW_FORK_LAND_RESUPPLY")||enabled("EAW_FORK_SAVE_RETREAT")||
                     engine::development::Environment("EAW_FORK_HERO_RETURN")=="save";
 // The briefing, two camera flybys and three planet notices can share one probe.
 const bool corruption=enabled("EAW_FORK_CORRUPTION_INFO")||enabled("EAW_FORK_CORRUPTION_NOTICE_TEST");
 // Keep two final requests available for the score and main menu after AI defenses.
 const bool ending=enabled("EAW_FORK_CAMPAIGN_END") &&
                    (engine::ui::Menu_Dialogs().Campaign_Score || engine::ui::Main_Menu_Active());
 const bool models=engine::development::Environment("EAW_FORK_MENU_INPUT")=="models";
 const unsigned limit=engine::development::Environment("EAW_FORK_MENU_INPUT")=="fidelity"?20u:long_run?48u:extended?32u:(corruption||ending||models)?6u:4u;
 if(stage_requests<limit){stage_pending=true;++stage_requests;}
}
void Capture_Development_Frame(std::uint32_t frame) noexcept {
 if(!engine::development::Background())return;
 struct Restore {DWORD Win=GetLastError();int C=errno;unsigned long Dos=0;Restore(){(void)_get_doserrno(&Dos);}~Restore(){(void)_set_doserrno(Dos);errno=C;SetLastError(Win);}} saved;
 static const auto requested=[](){try{const auto text=engine::development::Environment("EAW_FORK_CAPTURE_FRAME");if(text.empty()||text.find_first_not_of("0123456789")!=std::string::npos)return 0u;auto value=std::stoul(text);return value<=600?static_cast<unsigned>(value):0u;}catch(...){return 0u;}}();
 static bool attempted=false;const bool scheduled=requested&&frame==requested&&!attempted;if(!scheduled&&!stage_pending)return;if(scheduled)attempted=true;stage_pending=false;
 try{
  Save_Target(frame);
  if(scheduled && engine::development::Environment("EAW_FORK_FIDELITY_MAP")=="dagobah")
   if(auto* target=static_cast<alD3dRenderTarget*>(*Startup_Target_Storage(Startup_Target::Reflection))) Save_Target(frame,target);
 }catch(const std::exception& error){std::fprintf(stderr,"Fork campaign capture failed: %s\n",error.what());std::fflush(stderr);}catch(...){std::fputs("Fork campaign capture failed: unknown error\n",stderr);}
}
}
