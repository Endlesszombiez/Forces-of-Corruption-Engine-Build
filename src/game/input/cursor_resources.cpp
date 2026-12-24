#include "cursor_resources.hpp"
#include "game/application/background_cursor.hpp"
#include "game/application/background_pointer.hpp"
#include "mouse_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_acq/leaf_api_acq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/render/texture.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/device.hpp"
#include "game/render/display_enumeration.hpp"
#include "game/render/device_state.hpp"
#include "game/io/file_class.hpp"
#include "game/profile/player_profile.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/foundation/ansi_buffer.hpp"
#include "game/foundation/string_case.hpp"
#include "core/hook.hpp"
#include "game/render/window_state.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
#include <string>
#include <windows.h>
#include <d3d9.h>
namespace engine::input {
namespace {
struct Frames {
 std::array<graphics::Texture_References,53> Values;
 Frames(){for(auto& v:Values)graphics::Initialize_Texture_References(v);}
 ~Frames(){for(auto& v:Values)graphics::Tidy_Texture_References(&v);}
};
struct Release {void operator()(TextureClass* p)const{if(p)p->Release();}};
bool Exists(const char* name){FileClass file(name);return file.Open(FILE_ACCESS_READ,false)!=0;}
bool Frame_Exists(const char* name){
 std::string path=".\\Data\\Art\\Textures\\";path+=name;
 for(auto& c:path)if(c>='a' && c<='z')c=static_cast<char>(c-'a'+'A');
 if(Exists(path.c_str()))return true;
 const auto extension=path.find(".TGA");if(extension==std::string::npos)return false;
 path.replace(extension,std::string::npos,".DDS");return Exists(path.c_str());
}
void Stage_Record(graphics::Texture_References& target,const graphics::Texture_References& source){
 const auto capacity=static_cast<std::int32_t>(source.Flags&0x7fffffffu);
 if(capacity){graphics::Resize_Texture_References(&target,capacity,0,0);
  const auto count=(source.Flags&0x80000000u)?source.Count:capacity;
  for(int i=0;i<count;++i)if(auto* p=static_cast<TextureClass*>(source.Data[i])){p->AddRef();target.Data[i]=p;}
  target.Count=source.Count;
 }
}
}
Cursor_Animation_Clock& Cursor_Frame_Clock() noexcept {static Cursor_Animation_Clock clock;return clock;}
void Update_Cursor_Frame(void* raw,Cursor_Input& input,Cursor_Animation_Clock& clock,std::uint32_t now){
 auto& m=*static_cast<Cursor_Manager*>(raw);
 // Preserve the recovered visibility gate, including deferred hide remaining
 // pending while invisible. Explicit visibility requests can service it.
 if(!m.Initialized || !m.Active || !m.Visible)return;
 if(m.Pending_Visibility && GetCurrentThreadId()==input.Main_Thread)Request_Cursor_Visibility(raw,m.Visible,input.Main_Thread);
 if(m.Pending_Selection && GetCurrentThreadId()==input.Main_Thread)Select_Cursor_Resources(raw,m.Requested_Selection,1,&input);
 if(static_cast<std::uint32_t>(m.Selection)>52)return;
 if(*graphics::Windowed_Field() && !graphics::Windows().Current)return;
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 if(!width || !height)return;
 CURSORINFO info{};info.cbSize=sizeof info;POINT position{};
 if(!engine::application::Read_Background_Pointer(*graphics::Window_Main_Field<HWND>(),position)){
  if(GetCursorInfo(&info))position=info.ptScreenPos;
  ScreenToClient(*graphics::Window_Main_Field<HWND>(),&position);
 }
 input.X=(std::max)(0L,(std::min)(position.x,static_cast<LONG>(width-1)));
 input.Y=(std::max)(0L,(std::min)(position.y,static_cast<LONG>(height-1)));
 if(!m.Texture)return;
 auto& record=m.Records[m.Selection];
 if(record.Frames.Count>1){
  if(!clock.Initialized){clock.Last=now;clock.Initialized=true;}
  if(now-clock.Last>=16){
   if(m.Delay>0){--m.Delay;clock.Last=now;}
   else {
    auto frame=m.Frame+1;if(frame>=record.Frames.Count)frame=0;
    auto* texture=static_cast<TextureClass*>(record.Frames.Data[frame]);
    void* drawable=nullptr;
    if(!m.Hardware){
     auto* memory=foundation::Allocate(sizeof(graphics::Texture_Rect));
     try{drawable=graphics::Construct_Texture_Rect_Resource(memory,
      static_cast<float>(input.X)/width,static_cast<float>(input.Y)/height,
      static_cast<float>(texture->Width)/width,static_cast<float>(texture->Height)/height,texture);}
     catch(...){foundation::Deallocate(memory);throw;}
    }else leaf::Set_Texture_Cursor_PG(record.Hotspot_X,record.Hotspot_Y,texture->Resource);
    // Commit only after successful allocation/construction; same tick can retry.
    if(m.Drawable){using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(m.Drawable))[0](m.Drawable,1);}
    m.Drawable=drawable;m.Texture=texture;m.Frame=frame;m.Delay=record.Delay;clock.Last=now;
   }
  }
 }
 if(m.Hardware&&engine::application::Desktop_Cursor_Allowed()){
  if(auto* device=graphics::Device();device && device->TestCooperativeLevel()==D3D_OK){
   device->ShowCursor(TRUE);info={};info.cbSize=sizeof info;
   if(GetCursorInfo(&info))device->SetCursorPosition(info.ptScreenPos.x,info.ptScreenPos.y,0);
   else device->SetCursorPosition(0,0,0);
  }
 }else if(m.Drawable)graphics::Set_Draw_Position(m.Drawable,
  static_cast<float>(input.X)/width-static_cast<float>(record.Hotspot_X)/width,
  static_cast<float>(input.Y)/height-static_cast<float>(record.Hotspot_Y)/height);
}
void Draw_Cursor_Frame(void* raw){
 auto& m=*static_cast<Cursor_Manager*>(raw);
 if(m.Initialized && m.Active && m.Visible && !m.Hardware && m.Drawable){
  graphics::Queue_Draw_Primitive(m.Drawable);graphics::Flush_Draw_Queue(graphics::Shader_Quality());
 }
}
void Initialize_Cursor_Resources(void* raw){
 auto& m=*static_cast<Cursor_Manager*>(raw);if(m.Initialized==1)return;
 auto requested=player_profile::Global().HardwareCursor;
 if(*Force_Software_Cursor_Field()){requested=0;player_profile::Global().HardwareCursor=0;player_profile::Global().PlayerProfileClass::Save();}
 const auto available=static_cast<std::uint8_t>(*graphics::Device_Info_Field<std::uint8_t,0x18>()&1u);
 const auto effective=static_cast<std::uint8_t>(available && requested);
 if(!m.Texture){
  Frames pending;
  for(unsigned i=0;i<53;++i){auto& v=pending.Values[i];Stage_Record(v,m.Records[i].Frames);
   // Owned counted storage replaces strdup and permits the original first-zero
   // rule safely even when the first zero is the final character.
   std::string name=m.Records[i].Texture.c_str();const auto digit=name.find('0');
   if(digit!=std::string::npos && digit+1==name.size())name.push_back('0');
   for(unsigned frame=0;frame<100;++frame){
    if(digit!=std::string::npos){name[digit]=static_cast<char>('0'+frame/10);name[digit+1]=static_cast<char>('0'+frame%10);}
    if(!Frame_Exists(name.c_str()))break;
    auto* loaded=static_cast<TextureClass*>(leaf::Load_Texture_Wrapper_BT(name.c_str(),0,0));if(!loaded)break;
    loaded->AddRef();std::unique_ptr<TextureClass,Release> reference(loaded);
    const auto capacity=static_cast<std::int32_t>(v.Flags&0x7fffffffu);
    if(v.Count>=capacity)graphics::Resize_Texture_References(&v,capacity+(std::max)(capacity/10,10),0,1);
    // The destination slot can own a dormant reference outside Count.
    auto*& slot=v.Data[v.Count];if(slot)static_cast<TextureClass*>(slot)->Release();slot=reference.release();++v.Count;
   }
  }
  // No throwing allocation or loading occurs after publication.
  for(unsigned i=0;i<53;++i){auto& v=m.Records[i].Frames;graphics::Tidy_Texture_References(&v);v=pending.Values[i];graphics::Initialize_Texture_References(pending.Values[i]);}
  m.Existing=requested;m.Device=available;m.Hardware=effective;
  Show_Cursor_Visibility(effective!=0);m.Selection=-1;
  // Original selection happens before Initialized/Active and is guarded out.
  Select_Cursor_Resources(raw,0,0,nullptr);
 }else{m.Existing=requested;m.Device=available;m.Hardware=effective;}
 m.Active=1;m.Initialized=1;
}
std::uintptr_t Select_Cursor_Resources(void* raw,std::int32_t index,std::uint8_t force,const Cursor_Input* input){
 auto& m=*static_cast<Cursor_Manager*>(raw);if(!m.Initialized || !m.Active)return 0;
 if(!input)throw std::invalid_argument("Active cursor selection needs input state");
 if(GetCurrentThreadId()!=input->Main_Thread){m.Pending_Selection=1;m.Requested_Selection=index;return 0;}
 m.Pending_Selection=0;if(m.Selection==index && !force)return 0;
 if(index<0 || index>=53)throw std::out_of_range("Cursor mode index");
 auto& entry=m.Records[index];auto* texture=entry.Frames.Count && entry.Frames.Data?static_cast<TextureClass*>(entry.Frames.Data[0]):nullptr;
 if(!texture){m.Selection=index;m.Frame=0;m.Delay=entry.Delay;m.Texture=nullptr;return 0;}
 void* drawable=nullptr;std::uintptr_t result=0;
 if(!m.Hardware){
  std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
  if(!width || !height)throw std::runtime_error("Cursor render dimensions are zero");
  auto* storage=foundation::Allocate(sizeof(graphics::Texture_Rect));
  try{drawable=graphics::Construct_Texture_Rect_Resource(storage,
   static_cast<float>(input->X)/static_cast<float>(width)-static_cast<float>(entry.Hotspot_X)/static_cast<float>(width),static_cast<float>(input->Y)/static_cast<float>(height)-static_cast<float>(entry.Hotspot_Y)/static_cast<float>(height),
   static_cast<float>(texture->Width)/static_cast<float>(width),static_cast<float>(texture->Height)/static_cast<float>(height),texture);}
  catch(...){foundation::Deallocate(storage);throw;}
  result=reinterpret_cast<std::uintptr_t>(drawable);
 }else result=leaf::Set_Texture_Cursor_PG(static_cast<std::uint32_t>(entry.Hotspot_X),static_cast<std::uint32_t>(entry.Hotspot_Y),texture->Resource);
 if(m.Drawable){using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(m.Drawable))[0](m.Drawable,1);}
 m.Drawable=drawable;m.Texture=texture;m.Selection=index;m.Frame=0;m.Delay=entry.Delay;return result;
}
}
namespace leaf {
void Update_Cursor_Render_ACQ(void* self){
 auto& position=engine::input::Mouse_Position();
 engine::input::Cursor_Input input{*engine::threading::Main_Id_Field<std::uint32_t>(),position[0],position[1]};
 try{engine::input::Update_Cursor_Frame(self,input,engine::input::Cursor_Frame_Clock(),engine::timing::Clock_Elapsed());}
 catch(...){position={input.X,input.Y};throw;}
 position={input.X,input.Y};
}
std::uintptr_t Select_Cursor_PO(void* self,std::int32_t index,std::uint8_t force){
 auto& m=*static_cast<engine::input::Cursor_Manager*>(self);if(!m.Initialized || !m.Active)return 0;
 engine::input::Cursor_Input input{*engine::threading::Main_Id_Field<std::uint32_t>(),0,0};
 // Worker requests do not read coordinates concurrently with engine sampling.
 if(GetCurrentThreadId()==input.Main_Thread){const auto& position=engine::input::Mouse_Position();input.X=position[0];input.Y=position[1];}
 return engine::input::Select_Cursor_Resources(self,index,force,&input);
}
void Initialize_Mouse_Cursors_SN(void* p){engine::input::Initialize_Cursor_Resources(p);}
std::uintptr_t Set_Texture_Cursor_PG(std::uint32_t x,std::uint32_t y,void* raw){
 if(!engine::application::Desktop_Cursor_Allowed())return 0;
 if(!raw || !engine::graphics::Device())return 0;
 auto* texture=static_cast<alD3dTexture*>(raw);const auto kind=texture->Kind();if(kind)return kind;
 auto* resource=static_cast<IDirect3DTexture9*>(texture->Native_Texture());if(!resource)return 0;
 IDirect3DSurface9* surface=nullptr;const auto result=resource->GetSurfaceLevel(0,&surface);
 if(result!=0)return static_cast<std::uint32_t>(result);
 engine::graphics::Device()->SetCursorProperties(x,y,surface);return surface->Release();
}
}
REIMPL_REPLACE(0x1402625a0,leaf::Initialize_Mouse_Cursors_SN);
REIMPL_REPLACE(0x14013e9e0,leaf::Set_Texture_Cursor_PG);

REIMPL_REPLACE(0x140262b80,leaf::Update_Cursor_Render_ACQ);
REIMPL_REPLACE(0x140263070,leaf::Select_Cursor_PO);
