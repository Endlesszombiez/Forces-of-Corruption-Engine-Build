#include "menu_background.hpp"
#include "ui_scenes.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/draw_queue.hpp"
#include "game/foundation/memory.hpp"
#include <exception>
#include <stdexcept>
namespace engine::ui {
namespace {
enum class Phase {Idle,Owner,UI,Scene};
struct State {
 void* Published=nullptr;void* Candidate=nullptr;TextureClass* Temporary=nullptr;
 Phase Active=Phase::Idle;void* DeleteGrant=nullptr;bool Destroying=false,Clearing=false,ClearGrant=false;
};
State& Current(){static State state;return state;}
struct Operation {
 Operation(){Require_Menu_Background_Idle();Current().Active=Phase::Owner;}
 ~Operation(){Current().Active=Phase::Idle;}
};
void Release_Temporary(){auto& texture=Current().Temporary;if(texture){graphics::Release_Owned_Render_Reference(texture);texture=nullptr;}}
void Delete_Owned(void* p){auto& s=Current();s.DeleteGrant=p;try{graphics::Delete_Texture_Rect(p,1);}catch(...){s.DeleteGrant=nullptr;throw;}s.DeleteGrant=nullptr;}
void Cleanup(){
 auto& s=Current();Release_Temporary();
 if(s.Candidate){auto* p=s.Candidate;Delete_Owned(p);if(s.Candidate==p)s.Candidate=nullptr;}
 if(s.Published){auto* p=s.Published;Delete_Owned(p);if(s.Published==p)s.Published=nullptr;}
}
void Ready(){auto& s=Current();if(s.Candidate || s.Temporary)throw std::logic_error("Menu background has pending cleanup");if(!Primary_UI_Scene_Pointer())throw std::logic_error("Menu background requires primary UI scene");graphics::Require_Draw_Queue_Mutation();}
void Create(void* raw){
 auto& s=Current();auto* texture=static_cast<TextureClass*>(raw);
 try {
  if(texture){texture->AddRef();s.Temporary=texture;}
  s.Candidate=foundation::Allocate(sizeof(graphics::Texture_Rect));
  // Compose native initialization so this owner alone controls rollback and
  // preserves the first error even if later resource cleanup also throws.
  graphics::Construct_Texture_Rect(s.Candidate);
  graphics::Set_Texture_Rect_Resource(s.Candidate,texture);
  graphics::Set_Texture_Rect_Geometry(s.Candidate,0,0,1,1);
  Release_Temporary();
  graphics::Require_Draw_Queue_Mutation();
  Append_UI_Primitive(Primary_UI_Scene_Pointer(),s.Candidate);
  s.Published=s.Candidate;s.Candidate=nullptr;
 }catch(...){
  auto original=std::current_exception();
  // Failed cleanup remains explicitly owned for Release_Menu_Background retry.
  // Never abandon a rectangle or temporary reference when a release throws.
  try{Cleanup();}catch(...){}
  std::rethrow_exception(original);
 }
}
}
void* Menu_Background() noexcept{return Current().Published;}
void Require_Menu_Background_Idle(){if(Current().Active!=Phase::Idle)throw std::logic_error("Menu background lifecycle reentry");}
void Create_Menu_Background(void* texture){Operation op;if(Current().Published)return;Ready();Create(texture);}
void Ensure_Menu_Background(void* (*loader)()){Operation op;if(Current().Published)return;Ready();auto* texture=loader();Create(texture);}
void Release_Menu_Background(){Operation op;auto& s=Current();if(!s.Published && !s.Candidate && !s.Temporary)return;graphics::Require_Draw_Queue_Mutation();Cleanup();}
void Forget_Menu_Background(void* p) noexcept {auto& s=Current();if(s.Published==p)s.Published=nullptr;if(s.Candidate==p)s.Candidate=nullptr;}
Menu_Rectangle_Destruction::Menu_Rectangle_Destruction(void* p){
 auto& s=Current();if(p!=s.Published && p!=s.Candidate)return;
 if(s.Destroying || (s.Active==Phase::Owner && s.DeleteGrant!=p))throw std::logic_error("Recursive menu rectangle destruction");
 s.DeleteGrant=nullptr;
 graphics::Require_Draw_Queue_Mutation();Tracked=true;OwnsOperation=s.Active==Phase::Idle;
 if(OwnsOperation)s.Active=Phase::Owner;s.Destroying=true;
}
Menu_Rectangle_Destruction::~Menu_Rectangle_Destruction(){if(Tracked){auto& s=Current();s.Destroying=false;if(OwnsOperation)s.Active=Phase::Idle;}}
Menu_UI_Operation::Menu_UI_Operation(){Require_Menu_Background_Idle();Current().Active=Phase::UI;}
Menu_UI_Operation::~Menu_UI_Operation(){Current().ClearGrant=false;Current().Active=Phase::Idle;}
void Menu_UI_Operation::Delete_Primary(void* p){
 auto& s=Current();s.ClearGrant=true;try{graphics::Delete_Scene2D(p,1);}catch(...){s.ClearGrant=false;throw;}s.ClearGrant=false;
}
Menu_Scene_Clear::Menu_Scene_Clear(void* p){
 if(p!=Primary_UI_Scene_Pointer())return;auto& s=Current();
 if(s.Clearing || (s.Active!=Phase::Idle && !(s.Active==Phase::UI && s.ClearGrant)))throw std::logic_error("Menu primary scene cleanup reentry");
 graphics::Require_Draw_Queue_Mutation();Tracked=true;OwnsOperation=s.Active==Phase::Idle;s.ClearGrant=false;s.Clearing=true;if(OwnsOperation)s.Active=Phase::Scene;
}
Menu_Scene_Clear::~Menu_Scene_Clear(){if(Tracked){auto& s=Current();s.Clearing=false;if(OwnsOperation)s.Active=Phase::Idle;}}
}
