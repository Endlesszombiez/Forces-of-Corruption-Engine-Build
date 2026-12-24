#include "planning_system.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
namespace {
auto& Planning_Table() {
 static const auto table=[] {
  const std::uintptr_t ids[]{0x1406bad10,0x1406bae10,0x1406bb550,0x140526110,0x1406bb440,0x1406bb2d0,0x1406bb1a0,0x1406bb7b0};
  std::array<void*,8> result{};
  for(unsigned i=0;i<8;++i){for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==ids[i]){result[i]=entry->target;break;}if(!result[i])throw std::logic_error("Unregistered native PlanningSystem virtual method");}
  return result;
 }();return table;
}
void Install_Planning_Table(void* p){*static_cast<void* const**>(p)=Planning_Table().data();}
float Planning_Interval(){return 0.1f;}
std::uint32_t Update_Planning(void* p){leaf::Update_Production_List_ZP(static_cast<Planning_System*>(p)->Current_List);return leaf::ServicedAISystemClass_Schedule_MM(p);}
}
void* Construct_Planning_System(void* p,void* context) {
 (void)Planning_Table();leaf::Construct_ServicedAI_Object(p,context);Install_Planning_Table(p);
 auto* s=static_cast<Planning_System*>(p);s->Current_List=nullptr;s->Initialized=0;
 auto& m=s->Objects;m.Load=0.0f;m.Head=nullptr;m.Size=0;
 auto* head=static_cast<Planning_Node*>(foundation::Allocate(0x20));head->Next=head;head->Previous=head;m.Head=head;
 m.Buckets={};m.Mask=7;m.Count=8;m.Load=4.0f;
 try{leaf::Assign_Qword_Storage_KO(&m.Buckets,16,reinterpret_cast<std::uint64_t>(head));}
 catch(...){game_stl::Free_Storage(&m.Buckets);foundation::Deallocate_Sized(head,0x20);m.Head=nullptr;throw;}
 // The float at map+0 is deliberate; map+4 remains unwritten padding.
 static_cast<std::uint8_t*>(p)[0x20]=0;return p;
}
void* Delete_Planning_System(void* p,unsigned flags) {
 Install_Planning_Table(p);
 // The separate slot7 preclear owns Current_List. Direct deletion destroys
 // only trivial map storage and the serviced base, as recovered.
 statics::Destroy_Hash_Map_Trivial<0x20>(static_cast<std::uint8_t*>(p)+0x48);
 leaf::Destroy_Serviced_AI_System_WL(p,0,0,0);
 if(flags&1)foundation::Deallocate_Sized(p,0x88);return p;
}
REIMPL_REPLACE(0x1406bad10,engine::ai::Delete_Planning_System);
REIMPL_REPLACE(0x1406bb550,Update_Planning);
REIMPL_REPLACE(0x140526110,Planning_Interval);
}
