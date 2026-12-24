#include "game/ui/menu_background.hpp"
#include "diagnostic_overlays.hpp"
#include "game/video/playback.hpp"
#include <stdexcept>
#include "game/ui/notifications.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/draw_queue.hpp"
#include "ui_scenes.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include <cstring>
#include <memory>
namespace engine::ui {
namespace {
struct Scene_Delete {void operator()(graphics::Scene2D* p) const {if(p)graphics::Delete_Scene2D(p,1);}};
using Scene_Owner=std::unique_ptr<graphics::Scene2D,Scene_Delete>;
Scene_Owner Make_Scene(){
 auto* p=static_cast<graphics::Scene2D*>(foundation::Allocate(sizeof(graphics::Scene2D)));
 try{graphics::Construct_Scene2D(p);}catch(...){foundation::Deallocate(p);throw;}
 return Scene_Owner(p);
}
struct UI_Scenes {
 graphics::Scene2D* Primary=nullptr;
 graphics::Scene2D* Overlay=nullptr;
 void (*Detach_Modal)()=nullptr;
 void** Legacy_Primary=nullptr;
 void* Splash=nullptr;
 void* Tooltip=nullptr;
 void* Movie=nullptr;
 const void* Tooltip_Identity=nullptr;
 std::uint64_t Generation=0;
};
// Deliberately process-stable. Explicit shutdown owns drawable destruction while
// render/font services are alive; no cross-translation-unit CRT teardown order.
UI_Scenes& Scenes(){static UI_Scenes scenes;return scenes;}
// Texture release/new-handler callbacks may synchronously reenter scene APIs.
bool& Splash_Busy(){static bool busy=false;return busy;}
void Require_Splash_Idle(){if(Splash_Busy())throw std::logic_error("Splash synchronous mutation reentry");}
struct Splash_Guard {Splash_Guard(){Require_Splash_Idle();Splash_Busy()=true;}~Splash_Guard(){Splash_Busy()=false;}};
void Release_Splash_Internal(){auto& p=Scenes().Splash;if(p){graphics::Delete_Texture_Rect(p,1);p=nullptr;}}
}
void* Primary_UI_Scene_Pointer() noexcept {return Scenes().Primary;}
void* Overlay_UI_Scene_Pointer() noexcept {return Scenes().Overlay;}
void* Movie_UI_Scene_Pointer() noexcept {return Scenes().Movie;}
void* Tooltip_Scene_For(const void* tooltip) noexcept {
 auto& s=Scenes();
 if(tooltip==s.Tooltip_Identity)return s.Tooltip;
 void* scene=nullptr;
 if(tooltip)std::memcpy(&scene,static_cast<const unsigned char*>(tooltip)+0xa0,sizeof(scene));
 return scene;
}
void Release_UI_Overlay_Internal(){Require_Splash_Idle();Shutdown_Diagnostic_Overlay(Diagnostic_Overlay_Kind::Network);Shutdown_Diagnostic_Overlay(Diagnostic_Overlay_Kind::Profile);auto& p=Scenes().Overlay;if(p){graphics::Delete_Scene2D(p,1);p=nullptr;}}
void Release_UI_Overlay(){Require_Menu_Background_Idle();Release_UI_Overlay_Internal();}
void Clear_UI_Scene_Bindings() noexcept {auto& s=Scenes();s.Tooltip=s.Movie=nullptr;}
void Bind_UI_Modal_Borrower(void* scene,void (*detach)()) noexcept {auto& s=Scenes();if(!scene || scene==s.Primary)s.Detach_Modal=scene?detach:nullptr;}
Splash_Control_State& Splash_Control() noexcept {static Splash_Control_State state;return state;}
void* Splash_Rectangle() noexcept {return Scenes().Splash;}
void Forget_Splash_Rectangle(void* p) noexcept {auto& slot=Scenes().Splash;if(slot==p)slot=nullptr;}
void Release_Splash_Rectangle(){Require_Menu_Background_Idle();Splash_Guard guard;Release_Splash_Internal();}
void Create_Splash_Rectangle(void* raw){
 Require_Menu_Background_Idle();Splash_Guard guard;
 auto* texture=static_cast<TextureClass*>(raw);
 if(texture)texture->AddRef();
 try{Release_Splash_Internal();}catch(...){if(texture)graphics::Release_Owned_Render_Reference(texture);throw;}
 void* storage=nullptr;void* rectangle=nullptr;
 try{
  storage=game_stl::Game_New(sizeof(graphics::Texture_Rect));
  if(storage)rectangle=graphics::Construct_Texture_Rect_Resource(storage,0,0,1,1,texture);
 }catch(...){if(storage)game_stl::Game_Delete(storage,sizeof(graphics::Texture_Rect));if(texture)graphics::Release_Owned_Render_Reference(texture);throw;}
 if(texture)graphics::Release_Owned_Render_Reference(texture);
 try{Append_UI_Primitive(Primary_UI_Scene_Pointer(),rectangle);}
 catch(...){Scenes().Splash=rectangle;Release_Splash_Internal();throw;}
 Scenes().Splash=rectangle;
}
void Release_UI_Primary_Internal(Menu_UI_Operation& operation){Require_Splash_Idle();if(!engine::video::Shutdown())throw std::runtime_error("Movie cleanup blocks scene destruction");Clear_Notification_Scene_Borrowers();{Splash_Guard guard;Release_Splash_Internal();}auto& s=Scenes();if(s.Primary){if(auto detach=s.Detach_Modal){s.Detach_Modal=nullptr;detach();}operation.Delete_Primary(s.Primary);s.Primary=nullptr;}if(s.Legacy_Primary){*s.Legacy_Primary=nullptr;s.Legacy_Primary=nullptr;}}
void Release_UI_Primary(){Require_Splash_Idle();Release_Menu_Background();Menu_UI_Operation operation;Release_UI_Primary_Internal(operation);}
void Shutdown_UI_Scenes(void (*detach_primary)()){
 Require_Splash_Idle();Release_Menu_Background();Menu_UI_Operation operation;
 if(!engine::video::Shutdown())throw std::runtime_error("Movie cleanup blocks scene shutdown");
 auto& s=Scenes();const bool had_primary=bool(s.Primary);
 Release_UI_Overlay_Internal();Clear_UI_Scene_Bindings();
 if(had_primary && detach_primary)detach_primary();
 Release_UI_Primary_Internal(operation);
}
UI_Scene_Startup::UI_Scene_Startup(void (*detach_primary)()):detach_primary_(detach_primary){
 Require_Menu_Background_Idle();
 auto& s=Scenes();if(s.Primary || s.Overlay)return;
 auto primary=Make_Scene();auto overlay=Make_Scene();
 s.Primary=primary.release();s.Overlay=overlay.release();
 // Zero is reserved for scopes that acquired nothing.
 if(++s.Generation==0)++s.Generation;
 generation_=s.Generation;
}
bool UI_Scene_Startup::Acquired() const noexcept {auto& s=Scenes();return generation_ && generation_==s.Generation && s.Primary && s.Overlay;}
void UI_Scene_Startup::Bind_Borrowers(const void* global_tooltip) noexcept {
 if(!Acquired())return;
 auto& s=Scenes();s.Tooltip_Identity=global_tooltip;s.Tooltip=s.Movie=s.Primary;
}
void UI_Scene_Startup::Bind_Legacy_Primary(void** slot) noexcept {
 if(!Acquired() || !slot)return;
 auto& s=Scenes();if(s.Legacy_Primary && s.Legacy_Primary!=slot)return;
 s.Legacy_Primary=slot;*slot=s.Primary;
}
UI_Scene_Startup::~UI_Scene_Startup(){if(!committed_ && generation_ && generation_==Scenes().Generation)Shutdown_UI_Scenes(detach_primary_);}
void Append_UI_Primitive(void* raw,void* primitive){
 if(!primitive)return;
 auto& scene=*static_cast<graphics::Scene2D*>(raw);
 foundation::append_trivial_vector(&scene.Layers[0],primitive);
 std::memcpy(static_cast<unsigned char*>(primitive)+0x38,&raw,sizeof(raw));
}
void Insert_UI_Primitive_After(void* raw,void* primitive,void* after){
 if(!primitive)return;
 graphics::Require_Draw_Queue_Mutation();
 auto& scene=*static_cast<graphics::Scene2D*>(raw);auto& layer=scene.Layers[4];
 int at=layer.ActiveCount;
 if(after)for(int i=0;i<layer.ActiveCount;++i)if(layer.Vector[i]==after){at=i+1;break;}
 foundation::append_trivial_vector(&layer,primitive);
 const auto last=layer.ActiveCount-1;
 if(at<last)std::memmove(layer.Vector+at+1,layer.Vector+at,static_cast<std::size_t>(last-at)*sizeof(void*));
 layer.Vector[at]=primitive;
 std::memcpy(static_cast<unsigned char*>(primitive)+0x38,&raw,sizeof raw);
}
}
