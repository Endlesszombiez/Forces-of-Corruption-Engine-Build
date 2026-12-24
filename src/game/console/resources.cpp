#include "resources.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/foundation/formatting.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/fill_rect.hpp"
#include "game/render/global_colors.hpp"
#include "game/text/font_manager.hpp"
#include "game/text/raster_font.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <algorithm>
#include <bit>
#include <cctype>
#include <clocale>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>
namespace engine::console {
namespace {
std::uint8_t& Initialized(State& s){return reinterpret_cast<std::uint8_t*>(&s.OpenFlags)[0];}
std::uint8_t& Visible(State& s){return reinterpret_cast<std::uint8_t*>(&s.OpenFlags)[1];}
struct Wide {
 game_stl::WString Value{};
 Wide(){Value.Capacity=7;}
 ~Wide(){game_stl::Tidy(&Value);}
};
void Append_Unit(game_stl::WString& text,wchar_t unit){
 const auto n=text.Size;if(n==0x7ffffffffffffffeULL)throw std::length_error("Console text too long");
 if(n==text.Capacity){Wide copy;foundation::Assign_Wide_String(&copy.Value,text.c_str(),n+1);auto* out=const_cast<wchar_t*>(copy.Value.c_str());out[n]=unit;game_stl::Tidy(&text);text=copy.Value;copy.Value={};copy.Value.Capacity=7;}
 else {auto* out=const_cast<wchar_t*>(text.c_str());out[n]=unit;out[n+1]=0;text.Size=n+1;}
}
void Add_Row(State& s,const game_stl::WString* source=nullptr){
 Wide copy;if(source)foundation::Copy_Wide_String(&copy.Value,source);
 auto& v=s.Text;
 if(v.Last==v.End){const auto count=v.First?static_cast<std::size_t>(v.Last-v.First):0;const auto capacity=v.First?static_cast<std::size_t>(v.End-v.First):0;const auto next=(std::max)(count+1,capacity+capacity/2);
  if(next>SIZE_MAX/sizeof(game_stl::WString))throw std::length_error("Console rows too large");
  auto* storage=static_cast<game_stl::WString*>(game_stl::Allocate_Bytes(next*sizeof(game_stl::WString)));if(count)std::memcpy(storage,v.First,count*sizeof(game_stl::WString));
  if(v.First)game_stl::Free_Storage(&v);v={storage,storage+count,storage+next};
 }
 *v.Last++=copy.Value;copy.Value={};copy.Value.Capacity=7;
}
void Detach(void* value){
 if(!value)return;auto& p=*static_cast<graphics::Draw_Primitive*>(value);if(!p.Owner)return;
 auto& scene=*static_cast<graphics::Scene2D*>(p.Owner);
 for(auto& layer:scene.Layers){int out=0;for(int i=0;i<layer.ActiveCount;++i)if(layer.Vector[i]!=value)layer.Vector[out++]=layer.Vector[i];layer.ActiveCount=out;}p.Owner=nullptr;
}
void Delete_Drawable(void* value){if(value)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(value))[0])(value,1);}
void Release_Render_Resources(State& s){
 if(s.Background){Delete_Drawable(s.Background);s.Background=nullptr;}
 for(auto** p=s.Lines.First;p!=s.Lines.Last;++p)if(*p){Delete_Drawable(*p);*p=nullptr;}s.Lines.Last=s.Lines.First;
 if(s.Font){text::Release_Font(text::Font_Manager(),s.Font);s.Font=nullptr;}
}
bool Graph(std::int8_t c){
 // The original signed-byte call rejects <-1 in a single-byte locale, but
 // delegates those values to _isctype_l in a multibyte locale.
 if(c < -1)return MB_CUR_MAX>1 && _isctype_l(c,0x117,nullptr)!=0;
 return std::isgraph(static_cast<int>(c))!=0;
}
void Remove_Cursor(State& s){if(s.Editing)Set_Cursor(&s,0);}
void Cleanup_Lifetime(State& s){
 if(Initialized(s))Debug_Text_Callback()=nullptr;
 Release_Render_Resources(s);
 for(auto** p=s.Commands.First;p!=s.Commands.Last;++p)if(*p){Delete_Drawable(*p);*p=nullptr;}s.Commands.Last=s.Commands.First;
 Initialized(s)=0;Visible(s)=0;
}
const bool cleanup_installed=[] {Install_Lifetime_Cleanup(Cleanup_Lifetime);return true;}();
void Ensure_Resource_Exit(){
 // Registered after constructing the font manager: cleanup must precede its
 // destructor even when the singleton storage fallback was registered earlier.
 static const bool installed=[] {if(std::atexit([] {if(auto* s=static_cast<State*>(Peek()))Cleanup_Lifetime(*s);})!=0)throw std::runtime_error("Console resource exit registration failed");return true;}();(void)installed;
}
}
void Advance_Row(void* self){
 auto& s=*static_cast<State*>(self);auto& rows=s.Text;const auto count=rows.First?static_cast<std::size_t>(rows.Last-rows.First):0;
 if(count<static_cast<std::uint32_t>(s.Rows)){Add_Row(s);return;}
 if(!count)throw std::logic_error("Console row limit has no storage");
 // Recovered limit behavior removes a row, rather than appending a blank.
 for(auto* p=rows.First+1;p!=rows.Last;++p){game_stl::Tidy(p-1);*(p-1)=*p;*p={};p->Capacity=7;}
 game_stl::Tidy(--rows.Last);
}
void Append_Character(void* self,std::int16_t value){
 if(!value)return;auto& s=*static_cast<State*>(self);
 if(s.Text.First==s.Text.Last || s.FontReady){Advance_Row(self);s.FontReady=0;}
 if(s.Text.First==s.Text.Last)throw std::logic_error("Console row limit removed its only row");
 if(Graph(static_cast<std::int8_t>(value)) || value==32)Append_Unit(*(s.Text.Last-1),static_cast<wchar_t>(value));
 else if(value==10)Advance_Row(self);
}
void Append_Formatted(void* self,const char* format,std::va_list args){
 // Query native CRT length and retain the entire result, avoiding the recovered
 // unbounded write into a1032-byte stack array.
 std::va_list measure;va_copy(measure,args);const auto options=foundation::formatting::Printf_Options();const auto length=foundation::formatting::Narrow(options|2,nullptr,0,format,nullptr,measure);va_end(measure);
 if(length<0)throw std::runtime_error("Console formatting failed");
 std::vector<char> output(static_cast<std::size_t>(length)+1);
 const auto result=foundation::formatting::Narrow(options|1,output.data(),output.size(),format,nullptr,args);if(result<0)throw std::runtime_error("Console formatting failed");
 for(const char* p=output.data();*p;++p)Append_Character(self,static_cast<std::int8_t>(*p));
}
bool Set_Cursor(void* self,std::uint8_t enabled){
 auto& s=*static_cast<State*>(self);if(s.Editing==enabled)return s.Editing!=0;
 // Allocate before publishing the flag so failure preserves input consistency.
 if(enabled)Append_Unit(s.Input,L'_');else {if(!s.Input.Size)throw std::logic_error("Console cursor has no suffix");foundation::Assign_Wide_String(&s.Input,s.Input.c_str(),s.Input.Size-1);}
 s.Editing=enabled;return s.Editing==0;
}
bool Initialize_Resources(void* self,Debug_Callback callback){
 auto& s=*static_cast<State*>(self);if(Initialized(s))return true;
 State staged(s.Columns,s.Rows);staged.FontReady=s.FontReady;
 try {
  for(auto* p=s.Text.First;p!=s.Text.Last;++p)Add_Row(staged,p);
  game_stl::String name{};name.Capacity=15;name.Size=8;std::memcpy(name.Buffer,"FixedSys",9);
  staged.Font=text::Acquire_Font(text::Font_Manager(),&name,9,0,0,0,1.f);if(!staged.Font)return false;
  for(std::int64_t i=0;i<static_cast<std::int64_t>(s.Rows)+1;++i)foundation::Append_Qword(&staged.Lines,0);
  constexpr char banner[]="Console Control\nVersion 1.0 - Tue Aug  8 13:10:42 2023";
  for(char c:banner)if(c)Append_Character(&staged,static_cast<std::int8_t>(c));staged.FontReady=1;
  std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
  auto& font=*static_cast<text::Raster_Font*>(staged.Font);staged.LineHeight=static_cast<float>(font.Height)/static_cast<float>(std::bit_cast<std::int32_t>(height));
  Wide probe;foundation::Assign_Wide_String(&probe.Value,L"W",1);staged.CharacterWidth=static_cast<float>(text::Measure_Wide_Text(&font,&probe.Value))/static_cast<float>(std::bit_cast<std::int32_t>(width));
  Ensure_Resource_Exit();
  void* memory=game_stl::Game_New(sizeof(graphics::Fill_Rect));staged.Background=graphics::Construct_Fill_Rect(memory,0,0,static_cast<float>(s.Columns)*staged.CharacterWidth,static_cast<float>(static_cast<std::uint32_t>(s.Rows+1))*(staged.LineHeight+0.f),graphics::Global_Color_Data(graphics::Global_Color::List_Background));
 }catch(...){Release_Render_Resources(staged);throw;}
 std::swap(s.Text,staged.Text);std::swap(s.Lines,staged.Lines);s.Font=staged.Font;staged.Font=nullptr;s.Background=staged.Background;staged.Background=nullptr;s.FontReady=staged.FontReady;s.LineHeight=staged.LineHeight;s.CharacterWidth=staged.CharacterWidth;
 Debug_Text_Callback()=callback;Initialized(s)=1;return true;
}
void Shutdown_Resources(void* self){
 auto& s=*static_cast<State*>(self);if(Initialized(s)!=1)return;
 Cleanup_Lifetime(s);
}
void Replace_Line(void* self,const void* input,std::int32_t index){
 auto& s=*static_cast<State*>(self);if(!s.Font)return;
 if(index<0 || !s.Lines.First || index>=s.Lines.Last-s.Lines.First)throw std::out_of_range("Console line index");
 const auto& source=*static_cast<const game_stl::WString*>(input);Wide words;foundation::Copy_Wide_String(&words.Value,&source);
 if(static_cast<std::uint32_t>(s.Columns)<words.Value.Size)foundation::Assign_Wide_String(&words.Value,words.Value.c_str(),static_cast<std::uint32_t>(s.Columns));
 using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;Block memory(game_stl::Game_New(sizeof(graphics::Draw_Text)),foundation::Deallocate);
 auto* value=static_cast<graphics::Draw_Text*>(graphics::Construct_Draw_Text_Positioned(memory.get(),&words.Value,0,(s.LineHeight+0.f)*static_cast<float>(index),graphics::Global_Color_Data(graphics::Global_Color::List_Text),s.Font,0,0));
 try{ui::Append_UI_Primitive(ui::Overlay_UI_Scene(),value);}catch(...){graphics::Destroy_Draw_Text(value);throw;}
 memory.release();auto*& slot=s.Lines.First[index];auto* old=slot;slot=value;Delete_Drawable(old);
}
std::uint8_t Set_Visible(void* self,std::uint8_t visible){
 auto& s=*static_cast<State*>(self);if(Visible(s)==visible)return visible;
 if(visible){
  auto* scene=ui::Overlay_UI_Scene<graphics::Scene2D*>();if(!scene)throw std::logic_error("Console has no overlay scene");
  std::uint64_t additions=s.Background?1:0;for(auto** p=s.Lines.First;p!=s.Lines.Last;++p)if(*p)++additions;
  auto& layer=scene->Layers[0];const auto needed=static_cast<std::uint64_t>(layer.ActiveCount)+additions;
  if(needed>static_cast<std::uint64_t>(layer.VectorMax)){if(needed>static_cast<unsigned>(INT32_MAX>>1))throw std::length_error("Console scene capacity");foundation::resize_trivial_vector(&layer,static_cast<std::uint32_t>(needed),false,true);}
 }
 // No fallible work remains after scene capacity is staged.
 Visible(s)=visible;
 if(visible){Remove_Cursor(s);foundation::Assign_Wide_String(&s.Input,L"",0);ui::Append_UI_Primitive(ui::Overlay_UI_Scene(),s.Background);s.Recalled=0;for(auto** p=s.Lines.First;p!=s.Lines.Last;++p)if(*p)ui::Append_UI_Primitive(ui::Overlay_UI_Scene(),*p);}
 else {for(auto** p=s.Lines.First;p!=s.Lines.Last;++p)Detach(*p);Detach(s.Background);Remove_Cursor(s);}
 return Visible(s)==0;
}
}
