#include "game/ai/perception_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/factions/database_runtime.hpp"
#include "bitfield_enums.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "property_registry.hpp"
#include "memory.hpp"
#include "enum_conversion.hpp"
#include "game/audio/sfx_parser.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/render/terrain_track_definitions.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
namespace leaf_hc {std::int32_t Compare_Uint32_Pointers_Three_Way(const void*,const void*) noexcept;}
namespace foundation {
namespace {
#include "property_tables.inc"
struct Owner{void* Indexes[Property_Table_Count]{};bool Ready=false;~Owner(){Release_Property_Indexes(Indexes);}};
Owner& State(){static Owner state;return state;}
void** Converter_Slot(std::uintptr_t identity){
 switch(identity){
 case 0x140b30fd0:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Victory);
 case 0x140b30fe0:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Arrangement);
 case 0x140b30fe8:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Force_Alignment);
 case 0x140b30ff0:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Formation_Formup_Wait));
 case 0x140b30ff8:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Formation_Grouping));
 case 0x140b31008:return &engine::ai::Targeting_Priority_Registry_Slot();
 case 0x140b31020:return &Object_Bitfield_Slot(Object_Bitfield::Category);
 case 0x140b31028:return &foundation::Movement_Class_Enum_Slot();
 case 0x140b31030:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Layer));
 case 0x140b31038:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Visibility);
 case 0x140b31040:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Collision));
 case 0x140b31048:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Occupation);
 case 0x140b31050:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Damage);
 case 0x140b31058:return reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Weather_Category));
 case 0x140b31060:return &Surface_Enum_Slot();
 case 0x140b31068:return &Object_Bitfield_Slot(Object_Bitfield::Property);
 case 0x140b31070:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Production_Queue);
 case 0x140b31080:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_Application);
 case 0x140b31088:return reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
 case 0x140b31090:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Sellable);
 case 0x140b310a0:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Hardpoint);
 case 0x140b310b0:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);
 case 0x140b310b8:return &engine::factions::Converter_Slot();
 case 0x140b310c8:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Cell_Passability);
 case 0x140b310d8:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Map_Environment);
 case 0x140b310e0:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Action_Relevance);
 case 0x140b310f0:return &engine::ai::Perception_Manager_Slot();
 case 0x140b31108:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Clash_Type);
 case 0x140b31110:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Corruption_Type);
 case 0x140b31118:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Light_Effect));
 case 0x140b31120:return &engine::ai::Goal_Registry_Slot();
 case 0x140b31128:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Reachability));
 case 0x140b31130:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Ability_Activation);
 case 0x140b31138:return &foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Move_Action);
 case 0x140b31140:return (&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Model_Animation));
 default:throw std::logic_error("Unknown property converter identity");
 }
}
template<unsigned Offset,unsigned Mask>void Set_Flag(void* p,std::uint32_t enabled,void*,void*){
 auto& byte=static_cast<std::uint8_t*>(p)[Offset];byte=enabled?static_cast<std::uint8_t>(byte|Mask):static_cast<std::uint8_t>(byte&~Mask);
}
void Set_Drag(void* p,std::uint32_t enabled,void*,void*){auto& byte=static_cast<std::uint8_t*>(p)[0x3e0];byte=static_cast<std::uint8_t>((byte&0xfe)|static_cast<std::uint8_t>(enabled));}
}
std::int32_t Compare_Property_Hashes(const void* a,const void* b) noexcept{return leaf_hc::Compare_Uint32_Pointers_Three_Way(a,b);}
std::span<const Property_Table,Property_Table_Count> Property_Tables(){
 static const auto tables=[]{std::array<Property_Table,Property_Table_Count> result{};
  for(const auto& t:Recovered_Tables)result[t.Slot]=t;
  result[2]={0x140a33250,2,34,reinterpret_cast<const Property_Descriptor*>(audio::SFX_Properties())};
  result[5]={0x140a33a50,5,9,reinterpret_cast<const Property_Descriptor*>(engine::graphics::Terrain_Track_Properties())};
  result[9]={0x140a38970,9,35,reinterpret_cast<const Property_Descriptor*>(audio::Audio_Constant_Properties())};
  result[85]={0x140a414b0,85,15,reinterpret_cast<const Property_Descriptor*>(engine::graphics::Graphics_Properties(false))};
  result[86]={0x140a41690,86,12,reinterpret_cast<const Property_Descriptor*>(engine::graphics::Graphics_Properties(true))};
  return result;
 }();return tables;
}
const Property_Descriptor* Property_Descriptors(std::uintptr_t identity){for(const auto& t:Property_Tables())if(t.Identity==identity)return t.Data;throw std::logic_error("Unknown property descriptor table");}
Property_Callback Resolve_Property_Callback(std::uintptr_t identity){switch(identity){
 case 0x140512e70:return Set_Drag;
 case 0x140512e80:return Set_Flag<0x3e0,0x2>;
 case 0x140512eb0:return Set_Flag<0x3e0,0x4>;
 case 0x140512ee0:return Set_Flag<0x3e0,0x8>;
 case 0x140512f10:return Set_Flag<0x3e0,0x10>;
 case 0x140512f40:return Set_Flag<0x3e0,0x20>;
 case 0x140512f70:return Set_Flag<0x3e0,0x40>;
 case 0x140512fa0:return Set_Flag<0x3e0,0x80>;
 case 0x140512fd0:return Set_Flag<0x3e1,0x1>;
 case 0x140513000:return Set_Flag<0x3e1,0x2>;
 case 0x140513030:return Set_Flag<0x3e1,0x4>;
 case 0x140513060:return Set_Flag<0x3e1,0x8>;
 case 0x140513090:return Set_Flag<0x3e1,0x10>;
 case 0x1405130c0:return Set_Flag<0x3e1,0x20>;
 case 0x1405130f0:return Set_Flag<0x3e1,0x40>;
 case 0x140513120:return Set_Flag<0x3e1,0x80>;
 case 0x140513150:return Set_Flag<0x3e2,0x1>;
 case 0x140513180:return Set_Flag<0x3e2,0x2>;
 case 0x1405131b0:return Set_Flag<0x3e2,0x4>;
 case 0x1405131e0:return Set_Flag<0x3e2,0x8>;
 case 0x140513210:return Set_Flag<0x3e2,0x10>;
 case 0x140513240:return Set_Flag<0x3e2,0x20>;
 case 0x140513270:return Set_Flag<0x3e2,0x40>;
 case 0x1405132a0:return Set_Flag<0x3e2,0x80>;
 case 0x1405132d0:return Set_Flag<0x3e3,0x1>;
 case 0x140513300:return Set_Flag<0x3e3,0x2>;
 case 0x140513330:return Set_Flag<0x3e3,0x4>;
 case 0x140513360:return Set_Flag<0x3e3,0x8>;
 case 0x140513390:return Set_Flag<0x3e3,0x10>;
 case 0x1405133c0:return Set_Flag<0x3e3,0x20>;
 case 0x1405133f0:return Set_Flag<0x3e3,0x40>;
 case 0x140513420:return Set_Flag<0x3e3,0x80>;
 case 0x140513450:return Set_Flag<0x3e4,0x1>;
 case 0x140513480:return Set_Flag<0x3e4,0x2>;
 case 0x1405134b0:return Set_Flag<0x3e4,0x4>;
 case 0x1405134e0:return Set_Flag<0x3e4,0x8>;
 case 0x140513510:return Set_Flag<0x3e4,0x10>;
 case 0x140513540:return Set_Flag<0x3e4,0x20>;
 case 0x140513570:return Set_Flag<0x3e4,0x40>;
 case 0x1405135a0:return Set_Flag<0x3e4,0x80>;
 case 0x1405135d0:return Set_Flag<0x3e5,0x1>;
 case 0x140513600:return Set_Flag<0x3e5,0x2>;
 case 0x140513630:return Set_Flag<0x3e5,0x10>;
 case 0x140513660:return Set_Flag<0x3e5,0x20>;
 case 0x140513690:return Set_Flag<0x3e5,0x40>;
 case 0x1405136c0:return Set_Flag<0x3e5,0x80>;
 case 0x1405136f0:return Set_Flag<0x3e6,0x1>;
 case 0x140513720:return Set_Flag<0x3e6,0x2>;
 default:throw std::logic_error("Unknown property callback identity");}}
Property_Descriptor Resolve_Property_Descriptor(const Property_Descriptor* source){
 auto out=*source;const auto address=reinterpret_cast<std::uintptr_t>(source);bool owned=false;
 for(const auto& t:Property_Tables()){const auto first=reinterpret_cast<std::uintptr_t>(t.Data);if(address>=first&&address-first<t.Count*sizeof(Property_Descriptor)&&(address-first)%sizeof(Property_Descriptor)==0){owned=true;break;}}
 if(!owned)return out;
 if(out.Type==0x50)out.Member=reinterpret_cast<std::uintptr_t>(Resolve_Property_Callback(out.Member));
 else if(out.Auxiliary>=0x140000000ull)out.Auxiliary=reinterpret_cast<std::uintptr_t>(Converter_Slot(out.Auxiliary));
 return out;
}
void Construct_Property_Indexes(void* self){
 void* staged[Property_Table_Count]{};
 try{for(const auto& t:Property_Tables())staged[t.Slot]=leaf::Build_Uppercase_Name_Index_KS(nullptr,t.Data,static_cast<std::int32_t>(t.Count*sizeof(Property_Descriptor)));}
 catch(...){Release_Property_Indexes(staged);throw;}
 std::memcpy(self,staged,sizeof staged);
}
void Release_Property_Indexes(void* self) noexcept {auto** slots=static_cast<void**>(self);for(unsigned i=0;i<Property_Table_Count;++i){auto* current=slots[i];slots[i]=nullptr;Deallocate(current);}}
void* Property_Indexes(){auto& state=State();if(!state.Ready){Construct_Property_Indexes(state.Indexes);state.Ready=true;}return state.Indexes;}
std::int32_t Initialize_Property_Indexes(){Property_Indexes();return 0;}
void Destroy_Property_Indexes() noexcept {auto& state=State();Release_Property_Indexes(state.Indexes);state.Ready=false;}
}
REIMPL_REPLACE(0x14001a8e0,foundation::Initialize_Property_Indexes);
REIMPL_REPLACE(0x1407f4d50,foundation::Destroy_Property_Indexes);
REIMPL_REPLACE(0x140512e70,foundation::Set_Drag);
REIMPL_REPLACE(0x140512e80,(foundation::Set_Flag<0x3e0,0x2>));
REIMPL_REPLACE(0x140512eb0,(foundation::Set_Flag<0x3e0,0x4>));
REIMPL_REPLACE(0x140512ee0,(foundation::Set_Flag<0x3e0,0x8>));
REIMPL_REPLACE(0x140512f10,(foundation::Set_Flag<0x3e0,0x10>));
REIMPL_REPLACE(0x140512f40,(foundation::Set_Flag<0x3e0,0x20>));
REIMPL_REPLACE(0x140512f70,(foundation::Set_Flag<0x3e0,0x40>));
REIMPL_REPLACE(0x140512fa0,(foundation::Set_Flag<0x3e0,0x80>));
REIMPL_REPLACE(0x140512fd0,(foundation::Set_Flag<0x3e1,0x1>));
REIMPL_REPLACE(0x140513000,(foundation::Set_Flag<0x3e1,0x2>));
REIMPL_REPLACE(0x140513030,(foundation::Set_Flag<0x3e1,0x4>));
REIMPL_REPLACE(0x140513060,(foundation::Set_Flag<0x3e1,0x8>));
REIMPL_REPLACE(0x140513090,(foundation::Set_Flag<0x3e1,0x10>));
REIMPL_REPLACE(0x1405130c0,(foundation::Set_Flag<0x3e1,0x20>));
REIMPL_REPLACE(0x1405130f0,(foundation::Set_Flag<0x3e1,0x40>));
REIMPL_REPLACE(0x140513120,(foundation::Set_Flag<0x3e1,0x80>));
REIMPL_REPLACE(0x140513150,(foundation::Set_Flag<0x3e2,0x1>));
REIMPL_REPLACE(0x140513180,(foundation::Set_Flag<0x3e2,0x2>));
REIMPL_REPLACE(0x1405131b0,(foundation::Set_Flag<0x3e2,0x4>));
REIMPL_REPLACE(0x1405131e0,(foundation::Set_Flag<0x3e2,0x8>));
REIMPL_REPLACE(0x140513210,(foundation::Set_Flag<0x3e2,0x10>));
REIMPL_REPLACE(0x140513240,(foundation::Set_Flag<0x3e2,0x20>));
REIMPL_REPLACE(0x140513270,(foundation::Set_Flag<0x3e2,0x40>));
REIMPL_REPLACE(0x1405132a0,(foundation::Set_Flag<0x3e2,0x80>));
REIMPL_REPLACE(0x1405132d0,(foundation::Set_Flag<0x3e3,0x1>));
REIMPL_REPLACE(0x140513300,(foundation::Set_Flag<0x3e3,0x2>));
REIMPL_REPLACE(0x140513330,(foundation::Set_Flag<0x3e3,0x4>));
REIMPL_REPLACE(0x140513360,(foundation::Set_Flag<0x3e3,0x8>));
REIMPL_REPLACE(0x140513390,(foundation::Set_Flag<0x3e3,0x10>));
REIMPL_REPLACE(0x1405133c0,(foundation::Set_Flag<0x3e3,0x20>));
REIMPL_REPLACE(0x1405133f0,(foundation::Set_Flag<0x3e3,0x40>));
REIMPL_REPLACE(0x140513420,(foundation::Set_Flag<0x3e3,0x80>));
REIMPL_REPLACE(0x140513450,(foundation::Set_Flag<0x3e4,0x1>));
REIMPL_REPLACE(0x140513480,(foundation::Set_Flag<0x3e4,0x2>));
REIMPL_REPLACE(0x1405134b0,(foundation::Set_Flag<0x3e4,0x4>));
REIMPL_REPLACE(0x1405134e0,(foundation::Set_Flag<0x3e4,0x8>));
REIMPL_REPLACE(0x140513510,(foundation::Set_Flag<0x3e4,0x10>));
REIMPL_REPLACE(0x140513540,(foundation::Set_Flag<0x3e4,0x20>));
REIMPL_REPLACE(0x140513570,(foundation::Set_Flag<0x3e4,0x40>));
REIMPL_REPLACE(0x1405135a0,(foundation::Set_Flag<0x3e4,0x80>));
REIMPL_REPLACE(0x1405135d0,(foundation::Set_Flag<0x3e5,0x1>));
REIMPL_REPLACE(0x140513600,(foundation::Set_Flag<0x3e5,0x2>));
REIMPL_REPLACE(0x140513630,(foundation::Set_Flag<0x3e5,0x10>));
REIMPL_REPLACE(0x140513660,(foundation::Set_Flag<0x3e5,0x20>));
REIMPL_REPLACE(0x140513690,(foundation::Set_Flag<0x3e5,0x40>));
REIMPL_REPLACE(0x1405136c0,(foundation::Set_Flag<0x3e5,0x80>));
REIMPL_REPLACE(0x1405136f0,(foundation::Set_Flag<0x3e6,0x1>));
REIMPL_REPLACE(0x140513720,(foundation::Set_Flag<0x3e6,0x2>));
