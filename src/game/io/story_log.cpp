#include "story_log.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include <windows.h>
#include <array>
namespace leaf_ec {bool LogWindowItem_Assign_Text_From_Member_80(void*,void*);}
namespace engine::story_log {
namespace {
std::uint32_t AddRef(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){if(p){using F=void*(*)(void*,std::uint32_t);reinterpret_cast<F>((*static_cast<const void* const**>(p))[2])(p,1);}}
void Noop(void*){}
void Enable(void* p){static_cast<Window*>(p)->Enabled=1;}
void* Descriptor(void*){return Type_Descriptor();}
void* Delete_Reference(void*,std::uint32_t);
void* Delete_Debug(void*,std::uint32_t);
#define ENTRY(f) reinterpret_cast<const void*>(f)
const void* const reference_table[]={ENTRY(AddRef),ENTRY(Release),ENTRY(Delete_Reference),ENTRY(Destroy)};
const void* const debug_table[]={ENTRY(AddRef),ENTRY(Release),ENTRY(Delete_Debug),ENTRY(Destroy),ENTRY(Descriptor),ENTRY(_purecall),ENTRY(Noop),ENTRY(Noop),ENTRY(Noop),ENTRY(Noop)};
const void* const base_table[]={ENTRY(AddRef),ENTRY(Release),ENTRY(Delete_Window),ENTRY(Destroy),ENTRY(Descriptor),ENTRY(leaf_ec::LogWindowItem_Assign_Text_From_Member_80),ENTRY(leaf::Append_Unread_Text_UJ),ENTRY(Enable),ENTRY(Noop),ENTRY(Noop)};
const void* const story_table[]={ENTRY(AddRef),ENTRY(Release),ENTRY(Delete_Story_Window),ENTRY(Destroy),ENTRY(Descriptor),ENTRY(leaf_ec::LogWindowItem_Assign_Text_From_Member_80),ENTRY(leaf::Append_Unread_Text_UJ),ENTRY(Enable),ENTRY(Noop),ENTRY(Noop)};
#undef ENTRY
void Destroy_Debug(Window& p){
 p.Table=debug_table;game_stl::Tidy(&p.Name);leaf::Tidy_Reference_Vector_MC(&p.Children);
 if(p.Parent){using F=std::uint32_t(*)(void*);reinterpret_cast<F>((*static_cast<const void* const**>(p.Parent))[1])(p.Parent);}
 p.Table=reference_table;
}
void* Delete_Reference(void* p,std::uint32_t flags){*static_cast<const void* const**>(p)=reference_table;if(flags&1)game_stl::Game_Delete(p,0x10);return p;}
void* Delete_Debug(void* p,std::uint32_t flags){Destroy_Debug(*static_cast<Window*>(p));if(flags&1)game_stl::Game_Delete(p,0x58);return p;}
struct State {
 Window Storage{};
 Window* Ring=nullptr;
 bool Constructed=false;
 bool DeletePending=true;
 std::array<char,0x400> Buffer{}; // Inferred native extent: b30740..b30b40.
 ~State(){Shutdown();}
};
State& Get(){static State state;return state;}
}
void* Type_Descriptor() noexcept{alignas(8) static std::uint64_t descriptor[2]{};return descriptor;}
Window* Published() noexcept{return Get().Ring;}
bool& Delete_Pending() noexcept{return Get().DeletePending;}
char* Scratch() noexcept{return Get().Buffer.data();}
void* Construct_Window(void* self){
 auto& p=*static_cast<Window*>(self);p.Table=debug_table;p.References=0;p.Parent=nullptr;p.Children={};p.Auxiliary=0;p.Name.Pointer=nullptr;game_stl::Construct_Empty(&p.Name);
 p.Enabled=1;p.Write=0;p.Oldest=0;p.Table=base_table;p.Lines={};p.Text.Pointer=nullptr;game_stl::Construct_Empty(&p.Text);p.Capacity=5000;
 try{
  leaf::Resize_Strings_UA(&p.Lines,0);leaf::Resize_Strings_UA(&p.Lines,static_cast<std::uint64_t>(p.Capacity));
  for(std::int32_t i=0;i<p.Capacity;++i){auto& line=p.Lines.First[i];const auto size=line.Size;if(size<=0x50 && line.Capacity<=0x4f){leaf::Grow_String_Preserving_Terminator_SN(&line,0x50-size);line.Size=size;}}
 }catch(...){Destroy_Window(self);throw;}
 p.Oldest=p.Capacity-1;p.Write=0;return self;
}
void Destroy_Window(void* self){auto& p=*static_cast<Window*>(self);p.Table=base_table;game_stl::Tidy(&p.Text);leaf::Tidy_Vector_Of_Strings_IY(&p.Lines);Destroy_Debug(p);}
void* Delete_Window(void* self,std::uint32_t flags){Destroy_Window(self);if(flags&1)game_stl::Game_Delete(self,0xa0);return self;}
void* Delete_Story_Window(void* self,std::uint32_t flags){
 auto& state=Get();auto& p=*static_cast<Window*>(self);p.Table=story_table;p.References=0;state.Ring=nullptr;
 if(self==&state.Storage)state.Constructed=false;
 return Delete_Window(self,flags);
}
int Initialize(){
 auto& state=Get();if(state.Constructed)return 0;
 Construct_Window(&state.Storage);state.Constructed=true;state.Ring=&state.Storage;state.Storage.Table=story_table;
 // Publication precedes title assignment/AddRef, as in VY. A failed title is
 // still a live owner and is released by Shutdown/the supported CRT lifetime.
 leaf::Assign_String_TA(&state.Storage.Text,"Story Log",9);AddRef(&state.Storage);return 0;
}
void Shutdown(){auto& state=Get();if(!state.Constructed){state.Ring=nullptr;return;}Delete_Story_Window(&state.Storage,0);}
std::uintptr_t Append(const char* text,std::int32_t length){
 auto* ring=Get().Ring;if(!ring)return 0; // Native null path has undefined residual RAX.
 auto& p=*ring;const auto index=p.Write;p.Write=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);
 leaf::Assign_String_TA(p.Lines.First+index,text,static_cast<std::uint64_t>(static_cast<std::int64_t>(length)));
 if(p.Write>=p.Capacity)p.Write=0;
 auto oldest=p.Oldest;if(p.Write==oldest){oldest=static_cast<std::int32_t>(static_cast<std::uint32_t>(oldest)+1);p.Oldest=oldest;}
 if(oldest>=p.Capacity)p.Oldest=0;
 return static_cast<std::uint32_t>(oldest);
}
std::uintptr_t Finish_Print(std::uintptr_t result){auto& state=Get();if(state.DeletePending){result=static_cast<std::uint32_t>(DeleteFileA("StoryLog.txt"));state.DeletePending=false;}return result;}
}

namespace engine::event_log {
namespace {
std::uint32_t AddRef(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){if(p){using F=void*(*)(void*,std::uint32_t);reinterpret_cast<F>((*static_cast<const void* const**>(p))[2])(p,1);}}
void* Descriptor(void*){return Type_Descriptor();}
void Enable(void* p){static_cast<Window*>(p)->Enabled=1;}
void Noop(void*){}
#define EVENT_ENTRY(f) reinterpret_cast<const void*>(f)
const void* const table[]={EVENT_ENTRY(AddRef),EVENT_ENTRY(Release),EVENT_ENTRY(Delete_Window),EVENT_ENTRY(Destroy),EVENT_ENTRY(Descriptor),EVENT_ENTRY(leaf_ec::LogWindowItem_Assign_Text_From_Member_80),EVENT_ENTRY(leaf::Append_Unread_Text_UJ),EVENT_ENTRY(Enable),EVENT_ENTRY(Noop),EVENT_ENTRY(Noop)};
#undef EVENT_ENTRY
struct Event_State {
 Window Storage{};Window* Ring=nullptr;bool Constructed=false;
 // Private unbounded-format workspace; deliberately separate from StoryLog.
 std::array<char,0x10000> Buffer{};
 ~Event_State(){Shutdown();}
};
Event_State& Get(){static Event_State state;return state;}
}
Window* Published() noexcept{return Get().Ring;}
char* Scratch() noexcept{return Get().Buffer.data();}
void* Type_Descriptor() noexcept{alignas(8)static std::uint64_t descriptor[2]{};return descriptor;}
int Initialize(){
 auto& state=Get();if(state.Constructed)return 0;
 engine::story_log::Construct_Window(&state.Storage);state.Constructed=true;
 state.Ring=&state.Storage;state.Storage.Table=table;
 leaf::Assign_String_TA(&state.Storage.Text,"Story Event Log",15);AddRef(&state.Storage);return 0;
}
void* Delete_Window(void* raw,std::uint32_t flags){
 auto& state=Get();auto& p=*static_cast<Window*>(raw);p.References=0;state.Ring=nullptr;
 if(raw==&state.Storage)state.Constructed=false;
 engine::story_log::Destroy_Window(raw);if(flags&1)game_stl::Game_Delete(raw,0xa0);return raw;
}
void Shutdown(){auto& state=Get();if(!state.Constructed){state.Ring=nullptr;return;}engine::event_log::Delete_Window(&state.Storage,0);}
void Append(const char* text,std::int32_t length){
 auto* ring=Get().Ring;if(!ring)return;auto& p=*ring;const auto index=p.Write;
 p.Write=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);
 leaf::Assign_String_TA(p.Lines.First+index,text,static_cast<std::uint64_t>(static_cast<std::int64_t>(length)));
 if(p.Write>=p.Capacity)p.Write=0;
 if(p.Write==p.Oldest){p.Oldest=static_cast<std::int32_t>(static_cast<std::uint32_t>(p.Oldest)+1);if(p.Oldest>=p.Capacity)p.Oldest=0;}
}
}
