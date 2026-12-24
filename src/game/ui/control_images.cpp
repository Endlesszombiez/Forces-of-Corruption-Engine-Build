#include "control_images.hpp"
#include "ui_scenes.hpp"
#include "gui_manager_runtime.hpp"
#include "command_bar_runtime.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/atlas_index.hpp"
#include "game/render/ref_count.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
#include <memory>
#include <limits>
namespace engine::ui {
namespace {
constinit std::int32_t current_dialog=-1;
struct Images_Owner {game_stl::Vector<Control_Image> Images{};~Images_Owner(){Destroy_Control_Images();}};
Images_Owner& Owner(){(void)Primary_UI_Scene();static Images_Owner owner;return owner;}
RefCountClass* Reference(graphics::Texture_Rect* image){return reinterpret_cast<RefCountClass*>(&image->Reference_Vtable);}
void Clear_Range(game_stl::Vector<Control_Image>& images){
 for(auto* p=images.First;p!=images.Last;++p)if(p->Image){
  if(auto* scene=p->Image->Base.Owner)leaf::Remove_From_Six_Render_Lists_CE(scene,p->Image);
  graphics::Release_Owned_Render_Reference(Reference(p->Image));p->Image=nullptr;
 }
 images.Last=images.First;
}
void Resize_Empty(game_stl::Vector<Control_Image>& images,std::size_t count){
 if(count>std::numeric_limits<std::size_t>::max()/sizeof(Control_Image))throw std::length_error("Control image vector too long");
 const auto capacity=images.First?static_cast<std::size_t>(images.End-images.First):0;
 if(count>capacity){
  auto* fresh=static_cast<Control_Image*>(game_stl::Allocate_Bytes(count*sizeof(Control_Image)));
  if(images.First)game_stl::Free_Storage(&images);images={fresh,fresh,fresh+count};
 }
 for(std::size_t i=0;i<count;++i)images.First[i]={};
 images.Last=count?images.First+count:images.First;
}
struct Source_Record{void* Key;void* Object;};
struct Source_Owner{std::uint8_t Prefix[0x128];Source_Record* Records;std::int32_t Count;};
static_assert(offsetof(Source_Owner,Records)==0x128&&offsetof(Source_Owner,Count)==0x130);
float Fraction(float value,float offset,float range){const float f=(value+offset)/range;if(!(f>=0))return 0;return f>1?1:f;}
}
game_stl::Vector<Control_Image>& Control_Images(){return Owner().Images;}
std::int32_t& Current_UI_Dialog() noexcept{return current_dialog;}
std::uintptr_t Clear_Control_Images(){auto& images=Control_Images();const auto count=images.First?images.Last-images.First:0;Clear_Range(images);return static_cast<std::uintptr_t>(count);}
void Destroy_Control_Images(){auto& images=Control_Images();Clear_Range(images);if(images.First)game_stl::Free_Storage(&images);}
int Initialize_Control_Images(){(void)Control_Images();return 0;}
void Notify_Control_Images(){
 for(std::int32_t i=0;;++i){auto& images=Control_Images();const auto count=images.First?images.Last-images.First:0;if(i>=count)return;
  if(auto* image=images.First[i].Image){using Fn=void(*)(void*);reinterpret_cast<Fn>(image->Base.Vtable[11])(image);}
 }
}
void Rebuild_Control_Image_Pairs(void* raw,const Control_Image_Layout& layout){
 auto& source=*static_cast<Source_Owner*>(raw);
 if(source.Count<0)throw std::length_error("Negative control image count");
 auto* scene=Primary_UI_Scene();if(!scene)throw std::runtime_error("Control images require primary UI scene");
 if(!layout.Screen_Width||!layout.Screen_Height)throw std::runtime_error("Control images require render dimensions");
 auto& images=Control_Images();Clear_Range(images);Resize_Empty(images,static_cast<std::size_t>(source.Count));
 try{
  for(std::int32_t i=0;i<source.Count;++i){auto* object=static_cast<unsigned char*>(source.Records[i].Object);if(!object||!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(object),3,-1))continue;
   const auto x=Fraction(*reinterpret_cast<float*>(object+0xdc0),220,440),y=Fraction(*reinterpret_cast<float*>(object+0xdc4),260,520);
   const float width=static_cast<float>(layout.Pixel_Width)/layout.Screen_Width,height=static_cast<float>(layout.Pixel_Height)/layout.Screen_Height;
   const float left=layout.X+layout.Width*x-width*.5f,top=layout.Y+layout.Height*(1-y)-height*.5f;
   auto free_storage=[](void* p){foundation::Deallocate(p);};std::unique_ptr<void,decltype(free_storage)> allocation(foundation::Allocate(sizeof(graphics::Texture_Rect)),free_storage);
   auto* image=static_cast<graphics::Texture_Rect*>(graphics::Construct_Texture_Rect_Resource(allocation.get(),left,top,width,height,layout.Texture));
   Reference(image)->AddRef();allocation.release();images.First[i]={object,image};
   graphics::Set_Texture_Rect_Pixels(image,layout.Left,layout.Top,layout.Pixel_Width,layout.Pixel_Height);graphics::Set_Draw_Color(image,layout.Color);Append_UI_Primitive(scene,image);
  }
 }catch(...){Clear_Range(images);throw;}
}
void Rebuild_Control_Images(void* owner,std::int32_t dialog,const char* control){
 if(!control)throw std::invalid_argument("Null control-image control name");
 if(dialog==-1)dialog=Current_UI_Dialog();
 auto* component=static_cast<unsigned char*>(Named_Binding(0x203));
 // The icon belongs to the bound component's settings, not the widget itself.
 const char* region=component?reimpl::original<const char*(*)(const std::uint8_t*)>(0x14034c340)(component):nullptr;
 Control_Image_Layout layout{};
 // Failed retail lookup leaves unwritten outputs. Define an explicit failure,
 // preserving the prior images; never invent dimensions or successful work.
 if(!region||!atlas::Find(&atlas::Command_Bar(),region,&layout.Left,&layout.Top,&layout.Pixel_Width,&layout.Pixel_Height))throw std::runtime_error(std::string("Missing control-image atlas region for dialog ")+std::to_string(dialog)+", control "+(control?control:"<null>")+", region "+(region?region:"<null>"));
 struct Text{game_stl::String Value{};Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} name;
 leaf::Assign_String_TA(&name.Value,control,std::strlen(control));float origin[2],extent[2];
 leaf::Find_Placed_Offset_JK(Primary_GUI_Manager(),origin,dialog,&name.Value);Query_Control_Extent(Primary_GUI_Manager(),extent,dialog,&name.Value);
 layout.X=origin[0]+extent[0]*.05f;layout.Y=origin[1]+extent[1]*.05f;layout.Width=extent[0]*.9f;layout.Height=extent[1]*.9f;
 leaf::Get_Render_Dimensions_LL(&layout.Screen_Width,&layout.Screen_Height,nullptr);
 leaf::Assign_String_TA(&name.Value,"Neutral",7);auto* faction=leaf::Find_Named_Element_Entry(&factions::Primary(),&name.Value);
 if(!faction)throw std::runtime_error("Control images require Neutral faction");
 std::memcpy(layout.Color,leaf_c::Select_Field_By_Current(static_cast<leaf_c::TaggedNode*>(faction),0),sizeof layout.Color);layout.Texture=atlas::Command_Bar_Texture();
 Rebuild_Control_Image_Pairs(owner,layout);
}
}
REIMPL_REPLACE(0x140102c50,engine::ui::Rebuild_Control_Images);
