#include "mode_fonts.hpp"
#include "startup_fonts.hpp"
#include "font_manager.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include <array>
#include <cstring>
#include <stdexcept>
namespace engine::text {
namespace {
struct Entry {void* Owner;std::array<void*,3> Fonts{};Entry* Next;};
struct Registry {Entry* Head=nullptr;Entry* Active=nullptr;};
Registry& Bindings(){static Registry state;return state;}
Entry* Find(void* owner){for(auto* p=Bindings().Head;p;p=p->Next)if(p->Owner==owner)return p;return nullptr;}
void Mirror(Entry& entry){auto* bytes=static_cast<unsigned char*>(entry.Owner);for(unsigned i=0;i<3;++i)std::memcpy(bytes+(i==0?0x58:i==1?0x88:0x90),&entry.Fonts[i],sizeof(void*));}
game_stl::String Borrow(const std::string& text){game_stl::String result{};result.Size=text.size();result.Capacity=15;if(result.Size<16)std::memcpy(result.Buffer,text.c_str(),text.size()+1);else{result.Pointer=const_cast<char*>(text.c_str());result.Capacity=text.size();}return result;}
struct Pending {
 Entry* New=nullptr;std::array<void*,3> Fonts{};game_stl::String Directory{};
 Pending(){Directory.Capacity=15;}
 ~Pending(){for(auto* font:Fonts)if(font)Release_Font(Font_Manager(),font);game_stl::Tidy(&Directory);if(New){New->~Entry();foundation::Deallocate_Sized(New,sizeof(Entry));}}
};
}
void* Mode_Font(Mode_Font_Kind kind) noexcept {auto* active=Bindings().Active;return active?active->Fonts[static_cast<unsigned>(kind)]:nullptr;}
void* Current_Mode_Context_Font() noexcept {return Mode_Font(Mode_Font_Kind::Context);}
bool Initialize_Mode_Fonts(void* owner,std::uint32_t mode,void* context_font){
 if(!owner)throw std::invalid_argument("Mode font owner");
 const auto& config=Current_Startup_Font_Configuration();auto* existing=Find(owner);Pending pending;
 if(!existing){pending.New=new(foundation::Allocate(sizeof(Entry))) Entry{owner,{},nullptr};existing=pending.New;}
 // Retain first, including same-pointer replacement; all publications follow success.
 if(context_font){if(!Retain_Font(Font_Manager(),context_font))throw std::invalid_argument("Mode context font is not cached");pending.Fonts[0]=context_font;}
 const std::string* names[]={&config.Win_Lose_Name,&config.Battle_Pending_Name};const int heights[]={config.Win_Lose_Size,config.Battle_Pending_Size};
 for(unsigned i=1;i<3;++i)if(!existing->Fonts[i]){auto name=Borrow(*names[i-1]);pending.Fonts[i]=Acquire_Font(Font_Manager(),&name,heights[i-1],1,0,0,1);if(!pending.Fonts[i])return false;}
 pending.Directory.Capacity=31;pending.Directory.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(32));pending.Directory.Size=16;std::memcpy(pending.Directory.Pointer,".\\Data\\Art\\Maps\\",17);
 // Preserve field zero: this routine historically only configures protocol fields1..11.
 auto& table=net::Event_Quantizers();auto range=net::Initialize_Float_Range;
 for(unsigned i=1;i<=3;++i)range(&table[i],-10000,10000,.1f);
 range(&table[4],-1000000,1000000,.1f);range(&table[5],0,86400,.01f);range(&table[6],-360,360,.1f);range(&table[7],0,2,.1f);range(&table[8],0,1000000,.1f);
 for(unsigned i=9;i<=11;++i)range(&table[i],-360,360,.1f);
 auto& state=Bindings();if(pending.New){existing->Next=state.Head;state.Head=existing;pending.New=nullptr;}
 auto* previous=existing->Fonts[0];existing->Fonts[0]=pending.Fonts[0];pending.Fonts[0]=nullptr;
 for(unsigned i=1;i<3;++i)if(pending.Fonts[i]){existing->Fonts[i]=pending.Fonts[i];pending.Fonts[i]=nullptr;}
 auto* bytes=static_cast<unsigned char*>(owner);std::memcpy(bytes+0x18,&mode,4);auto& directory=*reinterpret_cast<game_stl::String*>(bytes+0x60);const auto old=directory;directory=pending.Directory;pending.Directory=old;
 Mirror(*existing);state.Active=existing;if(previous)Release_Font(Font_Manager(),previous);return true;
}
void Release_Mode_Auxiliary_Fonts(void* owner) noexcept {if(auto* entry=Find(owner)){for(unsigned i=1;i<3;++i)if(entry->Fonts[i]){Release_Font(Font_Manager(),entry->Fonts[i]);entry->Fonts[i]=nullptr;}Mirror(*entry);}}
void Shutdown_Mode_Fonts(void* owner) noexcept {
 auto& state=Bindings();for(auto** p=&state.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){auto* entry=*p;*p=entry->Next;if(state.Active==entry)state.Active=nullptr;for(auto*& font:entry->Fonts)if(font){Release_Font(Font_Manager(),font);font=nullptr;}Mirror(*entry);entry->~Entry();foundation::Deallocate_Sized(entry,sizeof(Entry));return;}
}
void Shutdown_All_Mode_Fonts() noexcept {while(Bindings().Head)Shutdown_Mode_Fonts(Bindings().Head->Owner);}
}
namespace leaf {
bool Initialize_Editor_Context_WU(void* self,std::uint32_t mode,void* font){
 if(!engine::text::Initialize_Mode_Fonts(self,mode,font))throw std::runtime_error("Unable to initialize mode fonts");
 return true;
}
}
REIMPL_REPLACE(0x14028ab50,leaf::Initialize_Editor_Context_WU);
