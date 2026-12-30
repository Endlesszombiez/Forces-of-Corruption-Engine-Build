#include "game/video/playback.hpp"
#include "game/video/hud_hint.hpp"
#include "game/application/development_session.hpp"
#include <windows.h>
#include <filesystem>
#include <system_error>
#include <array>
#include <atomic>
#include <algorithm>
#include <cstdio>
#include "game/foundation/movie_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/render/texture.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/music_database.hpp"
#include "game/text/font_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::video {
namespace {
struct Session {
 Playback_State Value{};game_stl::String Name{};
 // Session provenance expires on replacement, including same-name story playback.
 void* Hint_Owner=nullptr;
 void* Loop_Owner=nullptr;
 Node Heads[2]{};void* Scene=nullptr;engine::resources::Movie_Database* Database=nullptr;
 void(*After_Cleanup)()=nullptr;Session* Next=nullptr;HANDLE Decoder_File=INVALID_HANDLE_VALUE;bool Attached=false,Restore_Mode=false,Published=false;
 Session(){game_stl::Construct_Empty(&Name);for(auto& h:Heads)h.Next=h.Prev=&h;Value.Subtitles.Head=reinterpret_cast<game_stl::ListNode*>(&Heads[0]);Value.Credits.Head=reinterpret_cast<game_stl::ListNode*>(&Heads[1]);}
 ~Session(){game_stl::Tidy(&Name);}
};
struct Owner {
 Session Idle;Session* Current=&Idle;Session* View=nullptr;Session* Pending=nullptr;Session* Completed=nullptr;
 bool Busy=false;Session* Stop_Requested=nullptr;std::uint8_t Sound_Initialized=0;
 Owner(){if(std::atexit([]{Shutdown();}))throw std::runtime_error("Movie shutdown registration");}
};
Owner& owner(){alignas(Owner)static unsigned char backing[sizeof(Owner)];static Owner* value=::new(backing)Owner;return *value;}
struct Guard {Owner& O;Guard():O(owner()){if(O.Busy)throw std::logic_error("Movie synchronous mutation reentry");O.Busy=true;}~Guard(){O.Busy=false;}};
struct View {Owner& O;Session* Prior;View(Session* s):O(owner()),Prior(O.View){O.View=s;}~View(){O.View=Prior;}};
template<class F>F slot(void* p,int n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void release(void*& raw){if(raw){graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(raw));raw=nullptr;}}
void release_rectangle(Session& s){
 auto* p=static_cast<graphics::Texture_Rect*>(s.Value.Rectangle);if(!p)return;
 if(s.Attached){leaf::Remove_From_Six_Render_Lists_CE(s.Scene,p);s.Attached=false;}
 const auto before=p->References;auto* ref=&p->Reference_Vtable;
 try{slot<std::uint32_t(*)(void*)>(ref,1)(ref);}
 catch(...){if(before && p->References==before-1)slot<std::uint32_t(*)(void*)>(ref,0)(ref);throw;}
 s.Value.Rectangle=nullptr;
}
void purge_list(Session& s,game_stl::List& list){
 auto* head=reinterpret_cast<Node*>(list.Head);
 while(head->Next!=head){auto* node=head->Next;if(node->Object){leaf::Remove_From_Six_Render_Lists_CE(s.Scene,node->Object);slot<void*(*)(void*,std::uint32_t)>(node->Object,0)(node->Object,1);node->Object=nullptr;}
  head->Next=node->Next;node->Next->Prev=head;if(list.Size)--list.Size;foundation::Deallocate_Sized(node,0x18);
 }
 head->Prev=head;list.Size=0;
}
void cleanup(Session& s){
 View view(&s);auto& v=s.Value;
 // Release the per-playback scene and textures before retiring the movie.
 if(s.Published && v.Definition && static_cast<resources::Movie_Definition*>(v.Definition)->Crawl){
  reimpl::original<void(*)(void*)>(0x1405db3d0)(static_cast<resources::Movie_Definition*>(v.Definition)->Crawl);
  reimpl::original<void(*)(void*)>(0x1405dac10)(static_cast<resources::Movie_Definition*>(v.Definition)->Crawl);
 }
 if(v.Handle){(*reimpl::at<void(*)(void*)>(reimpl::Import::bink2w64_BinkClose))(v.Handle);v.Handle=nullptr;}
 if(s.Decoder_File!=INVALID_HANDLE_VALUE){if(!CloseHandle(s.Decoder_File))throw std::system_error(GetLastError(),std::system_category(),"Movie temporary close");s.Decoder_File=INVALID_HANDLE_VALUE;}
 if(v.File){auto* file=static_cast<FileClass*>(v.File);file->~FileClass();foundation::Deallocate_Sized(file,sizeof(FileClass));v.File=nullptr;}
 release_rectangle(s);release(v.Wrapper);release(v.Texture);
 leaf::Clear_Global_Render_Objects_QW();
 if(v.Timed_Text)leaf::Clear_Global_Render_Objects_RH();
 purge_list(s,v.Subtitles);purge_list(s,v.Credits);
 if(v.Credits_Raster){leaf::Release_Cached_Raster_QJ(engine::text::Font_Manager(),v.Credits_Raster);v.Credits_Raster=nullptr;}
 if(s.Restore_Mode){if(void* mode=*engine::modes::Manager_Field<void*,0x38>())slot<void(*)(void*)>(mode,8)(mode);s.Restore_Mode=false;}
 v.Definition=nullptr;v.Completion=nullptr;v.Suspend_Gameplay=0;
}
void destroy(Session* p){p->~Session();foundation::Deallocate_Sized(p,sizeof(Session));}
void retain(Session* p)noexcept{p->Next=owner().Pending;owner().Pending=p;}
void completed(Session* p){if(p->After_Cleanup){p->Next=owner().Completed;owner().Completed=p;}else destroy(p);}
void drain_completed(){auto& o=owner();while(o.Completed){auto* p=o.Completed;o.Completed=p->Next;auto callback=p->After_Cleanup;destroy(p);callback();}}
void cancel_completions()noexcept{auto& o=owner();for(auto* p=o.Pending;p;p=p->Next)p->After_Cleanup=nullptr;while(o.Completed){auto* p=o.Completed;o.Completed=p->Next;destroy(p);}}
bool retry_pending()noexcept{
 auto& o=owner();auto** link=&o.Pending;
 while(*link){auto* p=*link;try{cleanup(*p);}catch(...){return false;}*link=p->Next;completed(p);}return true;
}
void retire(Session* p){if(p==&owner().Idle)return;try{cleanup(*p);}catch(...){retain(p);throw;}completed(p);}
struct Candidate {
 Session* P;
 Candidate(){void* raw=foundation::Allocate(sizeof(Session));try{P=::new(raw)Session;}catch(...){foundation::Deallocate(raw);throw;}}
 ~Candidate(){if(P){try{cleanup(*P);destroy(P);}catch(...){retain(P);}}}
 Session* take(){return std::exchange(P,nullptr);}
};
struct Bink {std::uint32_t Width,Height,Frames,Frame;std::uint8_t Padding[0x634-0x10];std::uint32_t Start;};
void* decoder_input(Session& s,FileClass& file){
 if(!file.InArchive)return file.Get_OS_Handle();
 // A MEG member's raw OS handle addresses the whole archive. Give the decoder
 // its own bounded zero-origin stream, keeping all shared assets read-only.
 const auto& dev=engine::development::Current();
 auto directory=dev.Enabled?dev.Root/"cache"/"movies":std::filesystem::temp_directory_path();
 std::filesystem::create_directories(directory);
 static std::atomic<std::uint64_t> sequence{0};
 for(unsigned attempt=0;attempt<32;++attempt){
  auto name=directory/(L"EAM-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64())+L"-"+std::to_wstring(sequence.fetch_add(1))+L".tmp");
  s.Decoder_File=CreateFileW(name.c_str(),GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_DELETE,nullptr,CREATE_NEW,FILE_ATTRIBUTE_TEMPORARY|FILE_FLAG_DELETE_ON_CLOSE,nullptr);
  if(s.Decoder_File!=INVALID_HANDLE_VALUE)break;
  const auto error=GetLastError();if(error!=ERROR_FILE_EXISTS&&error!=ERROR_ALREADY_EXISTS)throw std::system_error(error,std::system_category(),"Movie temporary create");
 }
 if(s.Decoder_File==INVALID_HANDLE_VALUE)throw std::runtime_error("Movie temporary name collisions");
 const auto size=file.Size();if(size==UINT32_MAX||file.Seek(0,FILE_SEEK_SET)!=0)throw std::runtime_error("Movie archive size/seek");
 std::array<unsigned char,65536> buffer{};std::uint32_t remaining=size;
 while(remaining){const auto count=(std::min)(remaining,static_cast<std::uint32_t>(buffer.size()));if(file.Read(buffer.data(),count)!=static_cast<int>(count))throw std::runtime_error("Movie archive truncated");DWORD written=0;if(!WriteFile(s.Decoder_File,buffer.data(),count,&written,nullptr)||written!=count)throw std::runtime_error("Movie temporary write");remaining-=count;}
 LARGE_INTEGER zero{};if(!SetFilePointerEx(s.Decoder_File,zero,nullptr,FILE_BEGIN))throw std::runtime_error("Movie temporary rewind");
 std::fprintf(stderr,"Movie archive staged: %s bytes=%u private bounded delete-on-close stream\n",file.Get_Filename(),size);
 return s.Decoder_File;
}
bool prepare(Session& s,const char* name,std::uint8_t loop,void(*callback)(),std::uint8_t suspend,std::uint8_t suppress){
 auto& db=resources::Movies();auto* definition=resources::Find_Movie(db,name);
 if(!definition||!definition->File.Size){std::fprintf(stderr,"Movie unavailable: %s definition/file absent\n",name);return false;}
 s.Database=&db;s.Value.Definition=definition;s.Scene=engine::ui::Movie_UI_Scene<void*>();
 leaf::Assign_String_TA(&s.Name,name,std::strlen(name));
 void* raw=foundation::Allocate(sizeof(FileClass));
 try{s.Value.File=::new(raw)FileClass(definition->File.c_str());}catch(...){foundation::Deallocate(raw);throw;}
 if(!static_cast<FileClass*>(s.Value.File)->Open(FILE_ACCESS_READ,false)){std::fprintf(stderr,"Movie unavailable: %s file open failed: %s\n",name,definition->File.c_str());return false;}
 void* input=decoder_input(s,*static_cast<FileClass*>(s.Value.File));
 auto& o=owner();
 if(!o.Sound_Initialized && *audio::Primary_Audio_Field<void*,0xff0>())o.Sound_Initialized=(*reimpl::at<int(*)(void*,void*)>(reimpl::Import::bink2w64_BinkSetSoundSystem))(*reimpl::at<void*>(reimpl::Import::bink2w64_BinkOpenMiles),*audio::Primary_Audio_Field<void*,0xff0>())!=0;
 (*reimpl::at<void(*)(std::uint32_t,std::uint32_t)>(reimpl::Import::bink2w64_BinkSetFrameRate))(30,1);
 s.Value.Handle=(*reimpl::at<void*(*)(void*,std::uint32_t)>(reimpl::Import::bink2w64_BinkOpen))(input,(loop?0x803000u:0x801000u)+(definition->Alpha?0x100000u:0));
 if(!s.Value.Handle){using Error=const char*(*)();auto module=GetModuleHandleW(L"bink2w64.dll");auto error=module?reinterpret_cast<Error>(GetProcAddress(module,"BinkGetError")):nullptr;std::fprintf(stderr,"Movie unavailable: %s decoder open failed: %s\n",name,error?error():"decoder diagnostic unavailable");return false;}
 auto* b=static_cast<Bink*>(s.Value.Handle);const auto start=static_cast<std::uint32_t>(definition->Start)+1;
 if(start>1&&start<b->Frames)(*reimpl::at<void(*)(void*,std::uint32_t,std::uint32_t)>(reimpl::Import::bink2w64_BinkGoto))(b,start,0x1000);
 b->Start=static_cast<std::uint32_t>(definition->Start);
 auto* texture=static_cast<RefCountClass*>(leaf::Create_Texture2D_For_Format_BY(static_cast<int>(b->Width),b->Height,nullptr,definition->Alpha?0:1));
 if(!texture)throw std::runtime_error("Movie GPU texture unavailable");s.Value.Texture=texture;texture->AddRef();
 auto* wrapper=new TextureClass(static_cast<alD3dTexture*>(s.Value.Texture));s.Value.Wrapper=wrapper;wrapper->AddRef();
 raw=foundation::Allocate(sizeof(graphics::Texture_Rect));
 try{s.Value.Rectangle=graphics::Construct_Texture_Rect_Resource(raw,0,0,1,1,wrapper);}catch(...){foundation::Deallocate(raw);throw;}
 auto* rectangle=static_cast<graphics::Texture_Rect*>(s.Value.Rectangle);slot<std::uint32_t(*)(void*)>(&rectangle->Reference_Vtable,0)(&rectangle->Reference_Vtable);
 rectangle->Base.Blend=definition->Alpha?2:0;for(auto& color:rectangle->Base.Color)color=1.0f;
 s.Value.Loop=loop;s.Value.Suppress_Append=suppress;s.Value.Suspend_Gameplay=suspend;s.Value.Completion=callback;
 return true;
}
}
void* Storage_At(std::uintptr_t address){auto& o=owner();auto* s=o.View?o.View:o.Current;if(address==0x140a28ca0)return &s->Name;if(address==0x140b306dc)return &o.Sound_Initialized;if(address<0x140b30688||address>=0x140b30718)throw std::out_of_range("Movie state address");return reinterpret_cast<unsigned char*>(&s->Value)+(address-0x140b30688);}
void* Receiver(){return Field<void,0x140b306dd>();}
static bool Play_Session(const char* name,std::uint8_t loop,void(*callback)(),std::uint8_t suspend,std::uint8_t suppress,void* hint_owner,void* loop_owner=nullptr){
 if(!name)throw std::invalid_argument("Movie name");bool accepted=false,invoke=false;
 {Guard guard;if(!retry_pending())throw std::runtime_error("Movie cleanup pending");}
 drain_completed();
 {
  Guard guard;auto& o=owner();if(!retry_pending())throw std::runtime_error("Movie cleanup pending");
  if(!engine::ui::Movie_UI_Scene<void*>())return false;
  Candidate candidate;auto& s=*candidate.P;
  accepted=prepare(s,name,loop,callback,suspend,suppress);invoke=!accepted;
  if(accepted){
   auto* d=static_cast<resources::Movie_Definition*>(s.Value.Definition);
   if(!suppress){if(!d->Overlay&&!d->Alpha)engine::ui::Append_UI_Primitive(s.Scene,s.Value.Rectangle);else reimpl::original<void(*)(void*,void*)>(0x14025c220)(s.Scene,s.Value.Rectangle);s.Attached=true;}
   auto* old=std::exchange(o.Current,&o.Idle);if(old!=&o.Idle)old->Value.Completion=nullptr;retire(old);
   s.Hint_Owner=hint_owner;
   s.Loop_Owner=hint_owner?hint_owner:loop_owner;
   o.Current=candidate.take();o.Current->Published=true;o.Stop_Requested=nullptr;
   // From here the published session owns all resources even if a later service throws.
   if(d->Credits){leaf::Initialize_Credits_VZ();leaf::Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),0);}
   if(d->Pause){if(void* mode=*engine::modes::Manager_Field<void*,0x38>()){o.Current->Restore_Mode=true;slot<void(*)(void*)>(mode,7)(mode);}}
   if(d->Clear_Music==1)leaf::Clear_Stream_Entry_List(audio::Music_Field<void,0>());
  }
 }
 // Failed-open candidates are gone and the mutation guard is released before chaining.
 if(invoke&&callback)callback();return accepted;
}
bool Play(const char* name,std::uint8_t loop,void(*callback)(),std::uint8_t suspend,std::uint8_t suppress){
 return Play_Session(name,loop,callback,suspend,suppress,nullptr);
}
bool Play_Hud_Hint(void* bar){
 return bar && Play_Session(kLightLoopMovie,1,nullptr,0,1,bar);
}
bool Play_Bar_Loop(void* bar,const char* name,std::uint8_t loop){
 return bar && loop && Play_Session(name,loop,nullptr,0,1,nullptr,bar);
}
// Recording permission is separate from the Light_Loop exception for
// campaign scoring. Check again inside the guarded movie update.
bool Owns_Bar_Loop(void* bar,void* wrapper,const game_stl::String& displayed,bool updating){
 const auto& o=owner();
 if(o.Busy!=updating||o.View||o.Pending||o.Completed||o.Stop_Requested||o.Current==&o.Idle)return false;
 const auto& s=*o.Current;
 const auto& movie=s.Value;
 if(!bar||s.Loop_Owner!=bar||!s.Published||s.Restore_Mode||s.Attached||!movie.Handle||
    !movie.Texture||!wrapper||wrapper!=movie.Wrapper||!movie.Loop||!movie.Suppress_Append||
    movie.Suspend_Gameplay||movie.Completion||movie.Timed_Text||!s.Name.Size||
    s.Name.Size!=displayed.Size||std::memcmp(s.Name.c_str(),displayed.c_str(),displayed.Size))return false;
 const auto* definition=static_cast<const resources::Movie_Definition*>(movie.Definition);
 if(!definition||definition->Pause||definition->Credits||definition->Clear_Music||
    definition->Cannot_Skip||definition->Crawl||definition->Crawl_Name.Size)return false;
 for(const auto& events:definition->Events)if(events.Size)return false;
 return true;
}
bool Owns_Hud_Hint(void* bar,void* draw_wrapper,const game_stl::String& displayed){
 const auto& o=owner();
 if(o.Busy || o.View || o.Pending || o.Completed || o.Stop_Requested || o.Current==&o.Idle)return false;
 const auto& s=*o.Current;
 return s.Published && !s.Restore_Mode && !s.Attached &&
        Is_Cosmetic_Hint(s.Value,s.Name,s.Hint_Owner,bar,draw_wrapper,displayed);
}
std::uintptr_t Stop(bool invoke){
 {
  Guard guard;auto& o=owner();if(!invoke)cancel_completions();
  if(!retry_pending())throw std::runtime_error("Movie cleanup pending");
  auto* old=std::exchange(o.Current,&o.Idle);o.Stop_Requested=nullptr;
  if(old!=&o.Idle){old->After_Cleanup=invoke?old->Value.Completion:nullptr;old->Value.Completion=nullptr;retire(old);}
 }
 drain_completed();return 0; // Recovered callback return register is unspecified.
}
void Request_Stop()noexcept{auto& o=owner();o.Stop_Requested=o.Current==&o.Idle?nullptr:o.Current;}
void Update(void(*body)()){
 {Guard guard;try{body();}catch(...){owner().Stop_Requested=nullptr;throw;}}
 auto& o=owner();if(o.Stop_Requested==o.Current&&o.Stop_Requested)Stop();
}
bool Shutdown()noexcept{try{Stop(false);return true;}catch(...){return false;}}
bool Release_Database(resources::Movie_Database& db)noexcept{auto& o=owner();if(o.Busy)return false;bool borrowed=o.Current->Database==&db;for(auto* p=o.Pending;p;p=p->Next)borrowed=borrowed||p->Database==&db;return !borrowed||Shutdown();}
std::size_t Pending_Cleanup()noexcept{std::size_t n=0;for(auto* p=owner().Pending;p;p=p->Next)++n;return n;}
int Initialize_Lists(){(void)owner();return 0;}
void Destroy_Subtitle_List(){Shutdown();}
void Destroy_Credits_List(){Shutdown();}
void Destroy_Name(){Shutdown();}
void Release_Texture(){Shutdown();}
void Release_Wrapper(){Shutdown();}
}
