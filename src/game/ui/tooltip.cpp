#include "tooltip.hpp"
#include "targeting_hud.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/config/game_constants.hpp"
#include "game/text/font_manager.hpp"
#include "game/text/text_record.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include <memory>
#include <stdexcept>
namespace engine::ui {
namespace {
std::uint64_t font_generation=0;
void* Delete_Trivial_Vector(void* raw,std::uint32_t flags){foundation::free_dynamic_vector_storage(raw);if(flags&1)foundation::Deallocate_Sized(raw,0x18);return raw;}
void* trivial_table[]={reinterpret_cast<void*>(&Delete_Trivial_Vector)};
void Tables(Tooltip_State& s){
 Install_HUD_Vector(&s.Text,HUD_Vector::Draw);Install_HUD_Vector(&s.Icons,HUD_Vector::Draw);
 gameobject::Install_Type_Vector_Table(&s.Offsets,gameobject::Type_Vector_Kind::Floats);
 s.Coordinates.VTable=trivial_table;s.Rows.VTable=trivial_table;
}
void Destroy(Tooltip_State& s){
 leaf::Clear_Tooltip_Drawings_OH(&s);Release_Tooltip_Fonts(&s);
 for(void* v:{static_cast<void*>(&s.Rows),static_cast<void*>(&s.Coordinates),static_cast<void*>(&s.Icons),static_cast<void*>(&s.Offsets),static_cast<void*>(&s.Text)})foundation::free_dynamic_vector_storage(v);
 s.Scene=nullptr;
}
struct Owner {
 Tooltip_State Value;
 Owner(){Tables(Value);Value.Text.IsAllocated=Value.Offsets.IsAllocated=Value.Icons.IsAllocated=Value.Rows.IsAllocated=-1;}
 ~Owner(){Destroy(Value);}
};
Owner& Current(){(void)engine::text::Font_Manager();(void)engine::text::Text_Records();static Owner owner;return owner;}
}
void* Tooltip_Storage(){return &Current().Value;}
int Initialize_Tooltip(){(void)Tooltip_Storage();return 0;}
void Release_Tooltip_Fonts(void* raw){
 ++font_generation;auto& s=*static_cast<Tooltip_State*>(raw);auto* manager=engine::text::Font_Manager();
 if(s.Font){engine::text::Release_Font(manager,s.Font);s.Font=nullptr;}
 if(s.Small_Font){engine::text::Release_Font(manager,s.Small_Font);s.Small_Font=nullptr;}
}
void Initialize_Tooltip_Fonts(void* raw){
 auto* manager=engine::text::Font_Manager();auto release=[manager](void* p){if(p)engine::text::Release_Font(manager,p);};
 using Lease=std::unique_ptr<void,decltype(release)>;
 Lease font(engine::text::Acquire_Font(manager,engine::config::Game_Constants_Field<void,0x470>(),*engine::config::Game_Constants_Field<std::int32_t,0x490>(),0,0,0,1),release);
 Lease small(engine::text::Acquire_Font(manager,engine::config::Game_Constants_Field<void,0x498>(),*engine::config::Game_Constants_Field<std::int32_t,0x4b8>(),0,0,0,1),release);
 auto& s=*static_cast<Tooltip_State*>(raw);
 // Text records borrow fonts. Preserve previous bindings on acquisition failure;
 // remove drawings before successful replacement can release their old font.
 if(s.Font!=font.get()||s.Small_Font!=small.get())leaf::Clear_Tooltip_Drawings_OH(raw);
 Release_Tooltip_Fonts(raw);s.Font=font.release();s.Small_Font=small.release();
}
Tooltip_Font_Acquisition Acquire_Tooltip_Fonts(){
 auto& s=Current().Value;auto* manager=engine::text::Font_Manager();
 auto release=[manager](void* p){if(p)engine::text::Release_Font(manager,p);};using Lease=std::unique_ptr<void,decltype(release)>;
 Lease previous(nullptr,release),small(nullptr,release);
 if(s.Font){if(!engine::text::Retain_Font(manager,s.Font))throw std::logic_error("Unknown tooltip font lease");previous.reset(s.Font);}
 if(s.Small_Font){if(!engine::text::Retain_Font(manager,s.Small_Font))throw std::logic_error("Unknown tooltip small font lease");small.reset(s.Small_Font);}
 Initialize_Tooltip_Fonts(&s);return {previous.release(),small.release(),font_generation,true};
}
void Commit_Tooltip_Fonts(Tooltip_Font_Acquisition& acquired){
 if(!acquired.Active)return;auto* manager=engine::text::Font_Manager();
 if(acquired.Font)engine::text::Release_Font(manager,acquired.Font);if(acquired.Small_Font)engine::text::Release_Font(manager,acquired.Small_Font);acquired={};
}
void Rollback_Tooltip_Fonts(Tooltip_Font_Acquisition& acquired){
 if(!acquired.Active)return;
 if(acquired.Generation!=font_generation){Commit_Tooltip_Fonts(acquired);return;}
 auto& s=Current().Value;
 if(s.Font!=acquired.Font||s.Small_Font!=acquired.Small_Font)leaf::Clear_Tooltip_Drawings_OH(&s);
 Release_Tooltip_Fonts(&s);s.Font=acquired.Font;s.Small_Font=acquired.Small_Font;acquired={};
}
void Shutdown_Tooltip(){Destroy(Current().Value);}
}
