#include "radar_overlay.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/color_conversion.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
#include <cstdint>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::gameobject {
namespace {
template<class T>T& At(void* p,unsigned offset){return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);}
template<class F>F Slot(void* p,unsigned index){return reinterpret_cast<F>((*static_cast<void***>(p))[index]);}
template<class R,class... A>R Call(std::uintptr_t address,A... args){return reimpl::original<R(*)(A...)>(address)(args...);}
#pragma pack(push,4)
struct Shape {std::uint32_t Kind;float Position[3],Center[3],Extent[3];void* Resource;void* Context;std::uint32_t Color;std::uint8_t Mode,Enabled,Padding[2];float Scale[2],Rotation[3];};
#pragma pack(pop)
static_assert(sizeof(Shape)==0x54&&offsetof(Shape,Color)==0x38&&offsetof(Shape,Rotation)==0x48);
void Position(Shape& shape,void* object){std::memcpy(shape.Position,&At<float>(object,0x78),12);}
void Color(float (&out)[4],const void* from){std::memcpy(out,from,16);}
void* Query(void* object,int kind){return Slot<void*(*)(void*,int)>(object,2)(object,kind);}
bool Related(void* object){return Call<std::uint8_t>(0x14039a450,object,Call<std::int32_t>(0x140294a70,players::Primary_Storage()),std::uint8_t{0})!=0;}
}
void Queue_Radar_Overlay(GameObjectClass* raw){
 void* object=raw;auto* type=At<void*>(object,0x298);if(!type)return;
 auto& radar=graphics::Radar_Database();auto* minimap=radar.Minimap;
 // The original reads unwritten stack bounds when its minimap is absent.
 // No radar exists to receive these shapes in that state.
 if(!minimap)return;
 if(At<int>(type,0x16dc)!=1){
  const float ey=At<float>(minimap,0x98),ex=At<float>(minimap,0x94),ez=At<float>(minimap,0x9c);
  if(ey*ey+ex*ex+ez*ez!=0.0f){if(ex<std::fabs(At<float>(object,0x78)-At<float>(minimap,0x88)))return;if(ey<std::fabs(At<float>(object,0x7c)-At<float>(minimap,0x8c)))return;}
 }
 if(At<std::uint8_t>(object,0x3a7))return;
 Shape shape;leaf::Construct_Shape_Record_KL(&shape);
 const bool related=Related(object);
 if(!At<std::uint8_t>(type,0x52))return;
 if(!At<std::uint8_t>(type,0x53)){if(related)return;}
 else if(related&&(Call<bool>(0x14039b2f0,object)||Call<bool>(0x14039b140,object)))return;
 if(!radar.Enabled&&At<std::int8_t>(object,0x36f)==-1&&Related(object))return;
 if(At<std::uint8_t>(type,0x54)||At<std::uint8_t>(type,0x56)||At<std::uint8_t>(type,0x57)||(At<std::uint8_t>(object,0x3a0)&0x40))return;
 const bool replay=*events::Scheduled_Field<std::uint8_t,0xbe>()!=0;
 auto* render=At<void*>(object,0x2a0);
 if(render&&Call<bool>(0x140264cb0,render)&&!At<std::uint8_t>(type,0xdf)&&!replay)return;
 if(related&&At<void*>(object,0xf0)&&Call<bool>(0x140380bb0,At<void*>(object,0xf0)))return;
 if(!replay){
  void* cloaked=nullptr;
  if(At<std::int8_t>(object,0x34b)!=-1)cloaked=Query(object,0x19);
  else if(At<std::int8_t>(object,0x348)!=-1){auto* parent=Call<void*>(0x1404ec820,At<void*>(object,0x110));if(parent&&At<std::int8_t>(parent,0x34b)!=-1)cloaked=Query(parent,0x19);}
  if(cloaked&&!At<std::uint8_t>(cloaked,0x55)&&!At<std::uint8_t>(type,0xdf))return;
 }
 float low[2],high[2];std::memcpy(low,&At<float>(minimap,0x60),8);std::memcpy(high,&At<float>(minimap,0x68),8);
 auto* player=collision::Find_Owner_By_Index(players::Primary_Storage(),At<int>(object,0x58));if(!player)return;
 float color[4]{1,1,1,1};auto* manager=modes::Manager_Storage();
 const bool multiplayer=Call<bool>(0x14028af60,manager);
 if(!multiplayer&&!Call<bool>(0x14028b060,manager))Color(color,Call<void*>(0x14033e340,At<void*>(player,0x68),std::uint8_t{0}));
 else if(multiplayer&&*config::Game_Constants_Field<std::uint8_t,0x11e54>()&&Related(object))Color(color,config::Game_Constants_Field<float,0x11e58>());
 else if(Call<bool>(0x14028afb0,manager)&&At<std::uint8_t>(type,0x27))Color(color,Call<void*>(0x140396190,object,static_cast<void*>(nullptr)));
 else Color(color,Call<void*>(0x140281940,player));
 if(::gameobject::Has_Selection_Flag(raw)&&*config::Game_Constants_Field<std::uint8_t,0x11e40>())Color(color,config::Game_Constants_Field<float,0x11e44>());
 std::uint8_t red,green,blue,alpha;graphics::Float_Color_To_Bytes(color,&red,&green,&blue,&alpha);
 float special[4];
 if(At<std::int8_t>(object,0x37b)==-1){if(At<std::int8_t>(object,0x36f)!=-1)if(auto* behavior=Query(object,0x3d)){auto* result=Call<void*>(0x1405013b0,behavior,special);graphics::Float_Color_To_Bytes(static_cast<float*>(result),&red,&green,&blue,&alpha);}}
 else if(auto* behavior=Query(object,0x49)){auto* result=Call<void*>(0x14053d600,behavior,special);graphics::Float_Color_To_Bytes(static_cast<float*>(result),&red,&green,&blue,&alpha);}
 auto* data=At<void*>(object,0x200);if(!data)data=Call<void*>(0x140390d90,object);if(!data)return;
 if(At<std::int8_t>(data,8)>0){alpha=128;--At<std::int8_t>(data,8);}
 const std::uint32_t packed=(std::uint32_t(alpha)<<24)|(std::uint32_t(red)<<16)|(std::uint32_t(green)<<8)|blue;
 const bool ground=At<std::uint8_t>(type,0x3e)&&At<std::uint8_t>(type,0xdd);
 if(At<std::int8_t>(object,0x37e)!=-1||ground){
  leaf::Construct_Shape_Record_KL(&shape);shape.Kind=1;
  shape.Enabled=!At<std::uint8_t>(type,0xdb);shape.Mode=At<std::uint8_t>(type,0xd6);shape.Scale[0]=At<float>(type,0x1d60);shape.Scale[1]=At<float>(type,0x1d64);
  if(render){using Bounds=std::uintptr_t(*)(void*,void*);auto writer=Slot<Bounds>(render,12);if(writer==&leaf::ModelClass_Get_Render_Bounds_LY&&!At<void*>(render,0x48))throw std::runtime_error("Radar overlay requires actual model bounds");writer(render,shape.Center);}
  else std::memset(shape.Center,0,24);
  Position(shape,object);
  if(At<std::uint8_t>(type,0xde)){
   const float x=shape.Position[0],y=shape.Position[1];shape.Position[0]=low[0]+400.f;if(low[0]+400.f<=x){shape.Position[0]=high[0]-400.f;if(x<=high[0]-400.f)shape.Position[0]=x;}
   shape.Position[1]=low[1]+400.f;if(low[1]+400.f<=y){shape.Position[1]=high[1]-400.f;if(y<=high[1]-400.f)shape.Position[1]=y;}
  }
 }else{
  if(!Call<bool>(0x14039b950,object,int{3},std::uint8_t{1})&&!At<std::uint8_t>(object,0x39f))return;
  if(!At<std::uint64_t>(type,0x1708)){float position[3];std::memcpy(position,&At<float>(object,0x78),12);Call<void>(0x140359a90,static_cast<void*>(&radar),position,_mm_cvtt_ss2si(_mm_set_ss(At<float>(type,0x1d5c))),packed);return;}
  leaf::Construct_Shape_Record_KL(&shape);shape.Kind=2;shape.Mode=At<std::uint8_t>(type,0xd6);
  const int kind=modes::Manager_Field<void*,0x38>()[0]?Slot<int(*)(void*)>(*modes::Manager_Field<void*,0x38>(),28)(*modes::Manager_Field<void*,0x38>()):*modes::Manager_Field<int,0x1c>();
  const float scale=At<float>(type,kind==2?0x1d58:0x1d54);
  if(!render){
   auto* team=Query(object,0x16);if(!team||Call<int>(0x140405300,team)<1)return;object=Call<void*>(0x1404052d0,team,int{0});if(!object)return;
   float center[3];auto* found=Call<float*>(0x140404aa0,team,center);std::memcpy(shape.Center,found,12);shape.Extent[0]=shape.Extent[1]=scale;shape.Extent[2]=0;
   found=Call<float*>(0x140404aa0,team,center);std::memcpy(shape.Position,found,12);
  }else{
   const float* bounds=Slot<const float*(*)(void*)>(static_cast<char*>(object)+0x28,1)(static_cast<char*>(object)+0x28);std::memcpy(shape.Center,bounds,12);for(unsigned i=0;i<3;++i)shape.Extent[i]=bounds[3+i]*scale;Position(shape,object);
  }
  shape.Enabled=!At<std::uint8_t>(type,0xdb);shape.Scale[0]=At<float>(type,0x1d60);shape.Scale[1]=At<float>(type,0x1d64);
 }
 shape.Resource=At<void*>(type,0x1718);shape.Context=At<void*>(type,0x1720);
 if(At<std::uint8_t>(type,0xdc))std::memcpy(shape.Rotation,&At<float>(object,0x84),12);else {shape.Rotation[0]=0;shape.Rotation[1]=90;shape.Rotation[2]=0;}
 auto* station=Query(object,0x39);auto* special_behavior=Query(object,0x49);float halo=0;bool extra=false;
 auto* station_owner=station?At<void*>(station,0x28):nullptr;auto* station_data=station_owner?At<void*>(station_owner,0x1c8):nullptr;
 if(station_data&&At<int>(station_data,8)==1){if(At<void*>(type,0x1738)){extra=true;halo=At<float>(type,0x21f4);}}
 else if(special_behavior&&Call<bool>(0x14053d830,special_behavior)){extra=true;halo=At<float>(At<void*>(object,0x298),0x1e20);}
 if(extra&&0.0001f<std::fabs(halo)){
  Shape ring=shape;ring.Resource=At<void*>(type,0x1748);ring.Context=At<void*>(type,0x1750);ring.Color=(100u<<24)|(std::uint32_t(red)<<16)|(std::uint32_t(green)<<8)|blue;ring.Extent[2]=0;ring.Enabled=0;ring.Scale[0]=ring.Scale[1]=halo;leaf::Append_Grouped_Shape_SW(&radar,&ring);
 }
 shape.Color=packed;leaf::Append_Grouped_Shape_SW(&radar,&shape);
}
void Queue_Type_Radar_Overlay(GameObjectTypeClass* raw,int player_id,void* render_object_ref){
 if(!render_object_ref)throw std::invalid_argument("Type radar overlay lacks render reference");
 void* render=*static_cast<void**>(render_object_ref);if(!render)return;
 // The caller adds one reference. Every exit consumes it; the borrowed holder is unchanged.
 struct Release {void* Object;~Release(){Slot<void(*)(void*)>(Object,1)(Object);}} release{render};
 const float* matrix=Slot<const float*(*)(void*)>(render,7)(render);
 if(!matrix)throw std::runtime_error("Type radar overlay lacks actual render transform");
 auto& radar=graphics::Radar_Database();void* minimap=radar.Minimap;
 // No receiver exists without a minimap. The original leaves its clip bounds unwritten.
 if(!minimap)return;
 const float ex=At<float>(minimap,0x94),ey=At<float>(minimap,0x98),ez=At<float>(minimap,0x9c);
 if(ey*ey+ex*ex+ez*ez!=0.f&&(ex<std::fabs(matrix[3]-At<float>(minimap,0x88))||ey<std::fabs(matrix[7]-At<float>(minimap,0x8c))))return;
 void* type=raw;if(!type)return;auto* player=collision::Find_Owner_By_Index(players::Primary_Storage(),player_id);if(!player)return;
 const auto related=[&](){return Call<std::uint8_t>(0x1402824d0,player,Call<int>(0x140294a70,players::Primary_Storage()))==1;};
 if((!At<std::uint8_t>(type,0x53)&&related())||(!radar.Enabled&&related())||!At<void*>(player,0x68)||At<std::uint8_t>(type,0x54)||At<std::uint8_t>(type,0x56)||At<std::uint8_t>(type,0x57))return;
 float color[4]{1,1,1,1};void* selected=nullptr;
 if(Call<bool>(0x140370320,type,int{0x3d},int{-1})){
  // The neutral overlay uses the faction database (0x140a172d0).
  auto* neutral=leaf::First_Element_With_Flag_108(&engine::factions::Primary());
  if(!neutral)return;
  selected=Call<void*>(0x14033e340,neutral,std::uint8_t{0});
 }
 else if(!Call<bool>(0x14028afb0,modes::Manager_Storage()))selected=Call<void*>(0x14033e340,At<void*>(player,0x68),std::uint8_t{0});
 else selected=Call<void*>(0x140294dc0,At<int>(player,0x50));
 if(!selected)throw std::runtime_error("Type radar overlay lacks actual owner color");Color(color,selected);
 std::uint8_t red,green,blue,alpha;graphics::Float_Color_To_Bytes(color,&red,&green,&blue,&alpha);const std::uint32_t packed=(std::uint32_t(alpha)<<24)|(std::uint32_t(red)<<16)|(std::uint32_t(green)<<8)|blue;
 if(!At<std::uint64_t>(type,0x1708)){float point[3]{};const auto* position=Slot<const float*(*)(void*,void*)>(render,8)(render,point);if(!position)throw std::runtime_error("Type radar overlay lacks actual render position");Call<void>(0x140359a90,static_cast<void*>(&radar),const_cast<float*>(position),_mm_cvtt_ss2si(_mm_set_ss(At<float>(type,0x1d5c))),packed);return;}
 Shape shape;leaf::Construct_Shape_Record_KL(&shape);shape.Kind=2;shape.Mode=At<std::uint8_t>(type,0xd6);shape.Enabled=!At<std::uint8_t>(type,0xdb);
 const int kind=*modes::Manager_Field<void*,0x38>()?Slot<int(*)(void*)>(*modes::Manager_Field<void*,0x38>(),28)(*modes::Manager_Field<void*,0x38>()):*modes::Manager_Field<int,0x1c>();const float scale=At<float>(type,kind==2?0x1d58:0x1d54);
 matrix=Slot<const float*(*)(void*)>(render,7)(render);if(!matrix)throw std::runtime_error("Type radar overlay lost render transform");Call<void>(0x140264ab0,render,static_cast<void*>(shape.Center));for(unsigned i=0;i<3;++i){shape.Position[i]=matrix[i*4+3];shape.Extent[i]*=scale;}
 shape.Resource=At<void*>(type,0x1718);shape.Context=At<void*>(type,0x1720);shape.Color=packed;shape.Scale[0]=At<float>(type,0x1d60);shape.Scale[1]=At<float>(type,0x1d64);
 if(At<std::uint8_t>(type,0xdc)){const float x=matrix[1]*0.f+matrix[0]+matrix[2]*0.f,y=matrix[5]*0.f+matrix[4]+matrix[6]*0.f;const float angle=static_cast<float>(std::atan2(double(y),double(x)));shape.Rotation[0]=0;shape.Rotation[1]=0;shape.Rotation[2]=angle*57.295776f+90.f;}
 else {shape.Rotation[0]=0;shape.Rotation[1]=90;shape.Rotation[2]=0;}
 leaf::Append_Grouped_Shape_SW(&radar,&shape);
}
}
REIMPL_REPLACE(0x14035b4d0,engine::gameobject::Queue_Radar_Overlay);
REIMPL_REPLACE(0x14035c000,engine::gameobject::Queue_Type_Radar_Overlay);
