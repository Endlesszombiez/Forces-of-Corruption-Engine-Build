#include "campaign_commands.hpp"
#include "campaign_session.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "development_session.hpp"
#include "game/application/runtime.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/foundation/campaign_record.hpp"
#include "game/leaf/leaf_abh/leaf_api_abh.hpp"
#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/players/registry_access.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/frame_completion.hpp"
#include "game/render/frame_handoff.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/audio/lifecycle.hpp"
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <exception>
namespace engine::application {
namespace { std::exception_ptr probe_failure; }
void Rethrow_Fork_Campaign_Failure() {
 if(probe_failure)std::rethrow_exception(probe_failure);
}
void Trace_Fork_Campaign_Loop(const char* stage,bool repeat) {
 if(!engine::development::Background())return;
 struct Restore_Errors {
  DWORD Win;int C;unsigned long Dos;
  ~Restore_Errors(){(void)_set_doserrno(Dos);errno=C;SetLastError(Win);}
 } saved{GetLastError(),errno,0};(void)_get_doserrno(&saved.Dos);
 static const bool enabled=engine::development::Background()&&!engine::development::Environment("EAW_FORK_CAMPAIGN").empty();
 if(!enabled||probe_failure)return;
 static const char* seen[32]{};static unsigned size=0,updates=0,renders=0;
 if(std::strcmp(stage,"UpdateReturned")==0)++updates;
 if(std::strcmp(stage,"RenderReturned")==0)++renders;
 bool known=false;for(unsigned i=0;i<size;++i)if(std::strcmp(seen[i],stage)==0){known=true;break;}
 if(known&&!repeat)return;if(!known&&size<32)seen[size++]=stage;
 auto* mode=*engine::modes::Manager_Field<const unsigned char*,0x38>();std::uint32_t mode_frame=0;
 if(mode)std::memcpy(&mode_frame,mode+0x10,sizeof mode_frame);
 std::fprintf(stderr,"Fork campaign loop: stage=%s updates=%u renders=%u sync_frame=%u mode_frame=%u application_active=%u\n",stage,updates,renders,*engine::simulation::Synchronizer_Field<std::uint32_t,0>(),mode_frame,unsigned(engine::application::Current().Active));std::fflush(stderr);
 try {
  static const bool ending=engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1" &&
      engine::development::Environment("EAW_FORK_CAMPAIGN")=="SANDBOX_HEART_OF_THE_MAW_REBEL";
  if(ending || Captured_Continuation_Active()) {
   if(std::strcmp(stage,"RenderReturned")==0)Probe_Campaign_End(updates,renders);
   return;
  }
  if(Observe_Fork_Tactical(stage,updates,renders))return;
  if(std::strcmp(stage,"UpdateReturned")==0)Probe_Fork_Campaign_Commands(updates);
  if(std::strcmp(stage,"RenderReturned")==0) {
   Probe_Fork_Story_Dialog(renders);
   Probe_Fork_Campaign_Controls(updates,renders);
  }
 }catch(const std::exception& error){
  // A failed assertion must not strand live modes until CRT destruction.
  probe_failure=std::current_exception();
  std::fprintf(stderr,"Fork campaign probe failed: %s\n",error.what());std::fflush(stderr);
  Current().Quit=1;
 }
}
bool Start_Optional_Fork_Campaign() {
 const auto requested=engine::development::Environment("EAW_FORK_CAMPAIGN");
 if(requested.empty())return false;
 const bool manual=engine::development::Current().Enabled&&engine::development::Environment("EAW_FORK_MANUAL_CAMPAIGN")=="1";
 if(!engine::development::Background()&&!manual)throw std::runtime_error("Fork campaign requires an explicit development session");
 const auto frames_text=engine::development::Environment("EAW_FORK_CAMPAIGN_FRAMES");
 if(frames_text.empty()||frames_text.find_first_not_of("0123456789")!=std::string::npos)throw std::runtime_error("Invalid campaign frame count");
 const auto frames=std::stoul(frames_text);
 if(frames>600)throw std::runtime_error("Campaign frame count must be 0..600");
 const bool render=engine::development::Environment("EAW_FORK_CAMPAIGN_RENDER")=="1";
 if(manual&&(frames||render))throw std::runtime_error("Manual campaign cannot inject diagnostic ticks or renders");
 auto* manager=engine::modes::Manager_Field<void,0>();
 if(*engine::modes::Manager_Field<void*,0x38>()||*engine::modes::Manager_Field<std::uint32_t,0x50>()||players::Primary_Count())
  throw std::runtime_error("Campaign boot requires a genuinely empty mode/player registry");
 auto* database=engine::resources::Campaigns();
 if(!database||!database->Ready||!database->Objects.Head)throw std::runtime_error("Campaign database is unavailable");
 auto* head=database->Objects.Head;
 engine::resources::Campaign_Record* selected=nullptr;
 for(auto* node=head->Left;node!=head;) {
  auto* record=static_cast<engine::resources::Campaign_Record*>(reinterpret_cast<engine::resources::Campaign_Object_Node*>(node)->Value);
  if(record&&requested==record->Name.c_str()){selected=record;break;}
  if(!node->Right->Is_Nil){node=node->Right;while(!node->Left->Is_Nil)node=node->Left;}
  else {auto* parent=node->Parent;while(!parent->Is_Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
 }
 if(!selected)throw std::runtime_error("Requested campaign was not found in shipped data");
 if(engine::development::Background()){const float silent[4]{};audio::Initialize_Driver_Volumes(audio::Primary_Audio_Field<void,0>(),silent);}
 std::fprintf(stderr,"Fork campaign begin: name=%s; native context0/adjustment1; manual=%u background=%u\n",requested.c_str(),unsigned(manual),unsigned(engine::development::Background()));std::fflush(stderr);
 if(!leaf::Initialize_Campaign_ABH(manager,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name),selected,0,1,nullptr))
  throw std::runtime_error("Native campaign initialization failed");
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 using Kind=std::int32_t(*)(void*);
 if(!mode||reinterpret_cast<Kind>((*static_cast<void***>(mode))[28])(mode)!=0||players::Primary_Count()<=0)
  throw std::runtime_error("Campaign startup did not publish a galactic mode and players");
 auto* graph=static_cast<unsigned char*>(engine::modes::Peek_Galactic_Pathfinder());
 if(!graph||graph[0x12c]!=1)throw std::runtime_error("Galactic graph is not naturally ready");
 const auto& nodes=*reinterpret_cast<const game_stl::Vector<void*>*>(graph+0x40);
 if(!nodes.size())throw std::runtime_error("Galactic graph is empty");
 struct Edge {std::uint32_t Index,Padding;void* Connection;};
 std::uint64_t edges=0;
 for(auto** node=nodes.First;node!=nodes.Last;++node) {
  if(!*node||!*static_cast<void**>(*node))throw std::runtime_error("Null galactic graph node");
  const auto& links=*reinterpret_cast<const game_stl::Vector<Edge>*>(static_cast<unsigned char*>(*node)+8);
  edges+=links.size();
  for(auto* link=links.First;link!=links.Last;++link)if(link->Index>=nodes.size()||!nodes.First[link->Index])throw std::runtime_error("Invalid galactic graph edge");
 }
 std::fprintf(stderr,"Fork campaign initialized: players=%d nodes=%llu directed_edges=%llu ready=1\n",players::Primary_Count(),static_cast<unsigned long long>(nodes.size()),static_cast<unsigned long long>(edges));std::fflush(stderr);
 auto observe_state=[&](const char* stage) {
  std::uint32_t frame;std::uint8_t active;auto* bytes=static_cast<const unsigned char*>(mode);
  std::memcpy(&frame,bytes+0x10,sizeof frame);std::memcpy(&active,bytes+0x98,sizeof active);
  using Paused=std::uint8_t(*)(void*);
  const auto paused=reinterpret_cast<Paused>((*static_cast<void***>(mode))[9])(mode);
  std::fprintf(stderr,"Fork campaign state %s: mode_frame=%u active=%u paused=%u sync_frame=%u sync_error=%u\n",stage,frame,unsigned(active),unsigned(paused),*engine::simulation::Synchronizer_Field<std::uint32_t,0>(),unsigned(*engine::simulation::Synchronizer_Field<std::uint8_t,0x35>()));std::fflush(stderr);
 };
 if(engine::development::Background()&&engine::development::Environment("EAW_FORK_SCALE_TIMING")=="1") {
  const auto* registry=*reinterpret_cast<const void* const*>(static_cast<const unsigned char*>(mode)+0x18);
  if(!registry)throw std::runtime_error("Missing campaign registry for scale diagnostic");
  leaf::Trace_Scale_Registry_KX(registry);
 }
 observe_state("before");
 auto render_frame=[&](unsigned index) {
  engine::graphics::frames::Complete("campaign_render");
  const auto before=engine::graphics::Completed_Render_Frames();leaf::Render_Frame_ACQ(0);
  if(engine::graphics::Completed_Render_Frames()!=before+1)throw std::runtime_error("Campaign render did not complete a native frame");
  std::fprintf(stderr,"Fork campaign render returned: %u\n",index);std::fflush(stderr);
 };
 // Observe the genuine initial scene before updates, then each updated scene.
 if(render)render_frame(0);
 for(unsigned i=0;i<frames;++i) {
  using Tick=void(*)(void*,std::uint32_t);
  reinterpret_cast<Tick>((*static_cast<void***>(mode))[22])(mode,*engine::simulation::Synchronizer_Field<std::uint32_t,0>());
  leaf::Advance_Current_Mode_Counter_LY(manager);
  std::fprintf(stderr,"Fork campaign update returned: %u\n",i+1);std::fflush(stderr);
  if(render)render_frame(i+1);
 }
 observe_state("after");
 if(engine::development::Background()&&(engine::development::Environment("EAW_FORK_CLICK_PLANETS")=="1"||engine::development::Environment("EAW_FORK_BASE_ATTACK")=="1")){RECT client{};if(!GetClientRect(Current().Window,&client))throw std::runtime_error("Cannot initialize private probe pointer");const int x=client.right/2,y=client.bottom/2;SendMessageA(Current().Window,WM_MOUSEMOVE,0,MAKELPARAM(x,y));std::fprintf(stderr,"Fork private pointer initialized: x=%d y=%d application_active=%u\n",x,y,unsigned(Current().Active));std::fflush(stderr);}
 std::fprintf(stderr,"Fork campaign diagnostic complete: updates=%lu; selection/travel/normal shutdown remain unverified\n",frames);std::fflush(stderr);
 return true;
}
}
