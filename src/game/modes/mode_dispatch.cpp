#include "game/camera/tactical_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_api.hpp"
namespace leaf {void Get_Transform_Translation_Entry(void*,float*);}
#include "game/modes/mode_dispatch.hpp"
#include "game/modes/mode_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <string>
namespace engine::modes {
namespace {
// Canonical target identities from the existing exported FoC tables. Original
// binary SHA256 07daeeaec9d1e751383b1db3f5847b6c66f68785440a6c52c87b85f723d018a4.
constexpr std::array<std::uintptr_t,89> Base_Targets{
    0x14035b2a0ull,0x14035e560ull,0x140365300ull,0x14076af38ull,0x14035cc10ull,0x14076af38ull,
    0x14035b2e0ull,0x14076af38ull,0x14076af38ull,0x14076af38ull,0x14076af38ull,0x14076af38ull,
    0x140362f60ull,0x14035f970ull,0x14013b7d0ull,0x14013b7d0ull,0x14017dc70ull,0x14017dc70ull,
    0x140360970ull,0x14001fa90ull,0x14001fa90ull,0x140362c30ull,0x14076af38ull,0x14076af38ull,
    0x140364ea0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14076af38ull,0x14076af38ull,
    0x14076af38ull,0x14076af38ull,0x14076af38ull,0x14017d070ull,0x14017d070ull,0x14017d070ull,
    0x14035deb0ull,0x14035deb0ull,0x14035deb0ull,0x14035deb0ull,0x140047940ull,0x14076af38ull,
    0x14076af38ull,0x14076af38ull,0x140361470ull,0x1403613a0ull,0x14017dc70ull,0x14017dc70ull,
    0x14017d070ull,0x14017d070ull,0x14017d070ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14017d070ull,0x140364ef0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14076af38ull,0x14001fa90ull,0x14035e390ull,0x14001fa90ull,0x14035e390ull,
    0x14017d070ull,0x14035e440ull,0x14076af38ull,0x14017d070ull,0x14017d070ull,0x14017d070ull,
    0x14013b7d0ull,0x14035eb40ull,0x140365540ull,0x14035cf20ull,0x14076af38ull,0x140365150ull,
    0x140364f30ull,0x14001fa90ull,0x14013b7d0ull,0x14001fa90ull,0x14013b7d0ull,0x14001fa90ull,
    0x14035d540ull,0x14035e7f0ull,0x14035f140ull,0x140362580ull,0x140365a80ull,
};
constexpr std::array<std::uintptr_t,89> Land_Targets{
    0x1403b58b0ull,0x1403b81b0ull,0x1403bbd70ull,0x1403b5e10ull,0x14035cc10ull,0x1403b7aa0ull,
    0x1403b5a40ull,0x1403ba3b0ull,0x1403baed0ull,0x1403b8940ull,0x14001fa90ull,0x14001fa90ull,
    0x1403baf10ull,0x1403b8950ull,0x1403bafd0ull,0x1403b8cd0ull,0x1403ba070ull,0x1403b9ed0ull,
    0x140360970ull,0x14001fa90ull,0x1403ba400ull,0x1403bac70ull,0x1403bb440ull,0x1403bad20ull,
    0x1403bb6a0ull,0x1403bb840ull,0x1403bbcd0ull,0x1403bbb30ull,0x14018ceb0ull,0x1403b8060ull,
    0x14017dc70ull,0x14013b7d0ull,0x1403b81a0ull,0x14017d070ull,0x14017d070ull,0x14017d070ull,
    0x1403b7f10ull,0x1403b7f10ull,0x14035deb0ull,0x14035deb0ull,0x140047940ull,0x1403b86c0ull,
    0x1403b7ff0ull,0x1403b5e20ull,0x140361470ull,0x1403613a0ull,0x1403b8bc0ull,0x1403baf20ull,
    0x1403b7f50ull,0x1403b7fd0ull,0x1403b7f40ull,0x1403b5a60ull,0x1403baaf0ull,0x1403ba8d0ull,
    0x1403bb3d0ull,0x1403b7c10ull,0x1403bbb60ull,0x1403bc760ull,0x1403b7540ull,0x1403bc1c0ull,
    0x1403bac00ull,0x1403b8190ull,0x14001fa90ull,0x1403b8020ull,0x1403bbcc0ull,0x1403b8150ull,
    0x1403b7f30ull,0x14035e440ull,0x1403b7d40ull,0x1403b8070ull,0x1403b7f20ull,0x1403b8080ull,
    0x14017dc70ull,0x1403b86f0ull,0x140365540ull,0x1403b7a70ull,0x1403ba180ull,0x140365150ull,
    0x140364f30ull,0x14001fa90ull,0x1403b5f60ull,0x1403bc590ull,0x1403b88f0ull,0x1403b8780ull,
    0x1403b7af0ull,0x14035e7f0ull,0x14035f140ull,0x140362580ull,0x140365a80ull,
};
constexpr std::array<std::uintptr_t,89> Space_Targets{
    0x1404d6ea0ull,0x1404d7820ull,0x1404d97a0ull,0x1403b5e10ull,0x14035cc10ull,0x1404d7540ull,
    0x1403b5a40ull,0x1403ba3b0ull,0x1403baed0ull,0x1403b8940ull,0x14001fa90ull,0x14001fa90ull,
    0x1403baf10ull,0x1404d7da0ull,0x1404d9300ull,0x1404d80b0ull,0x1404d89a0ull,0x1404d8750ull,
    0x140360970ull,0x14001fa90ull,0x1404d8de0ull,0x1404d8fa0ull,0x1404d95a0ull,0x1404d9110ull,
    0x1404d9710ull,0x1404d9750ull,0x1404d9790ull,0x1404d9760ull,0x14018cec0ull,0x1404d77c0ull,
    0x14017dc70ull,0x14013b7d0ull,0x1403b81a0ull,0x1404b2070ull,0x14017d070ull,0x14017d070ull,
    0x1404d7730ull,0x1404d7730ull,0x1404d7740ull,0x1404d7740ull,0x140047940ull,0x1404d7ce0ull,
    0x1404d7750ull,0x1404b1600ull,0x140361470ull,0x1403613a0ull,0x14017dc70ull,0x14017dc70ull,
    0x14017d070ull,0x14017d070ull,0x14017d070ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14017d070ull,0x140364ef0ull,0x14001fa90ull,0x14001fa90ull,0x1404d98c0ull,
    0x1403bac00ull,0x1403b8190ull,0x1404d9770ull,0x1404d7780ull,0x1404d9780ull,0x1404d77e0ull,
    0x14017d070ull,0x14035e440ull,0x1404d7610ull,0x1404d77d0ull,0x14017d070ull,0x1403b8070ull,
    0x14017dc70ull,0x1404d7d10ull,0x1404d9850ull,0x14035cf20ull,0x1404d8ae0ull,0x140365150ull,
    0x140364f30ull,0x14001fa90ull,0x1404d6fd0ull,0x1404d9c20ull,0x14013b7d0ull,0x14001fa90ull,
    0x1404d75a0ull,0x14035e7f0ull,0x14035f140ull,0x140362580ull,0x140365a80ull,
};

constexpr std::array<std::uintptr_t,89> Galactic_Targets{
    0x1404b1490ull,0x1404b21f0ull,0x1404b3350ull,0x1403b5e10ull,0x14035cc10ull,0x1404b1fb0ull,
    0x1403b5a40ull,0x14001fa90ull,0x14001fa90ull,0x1404b2360ull,0x1404b25f0ull,0x1404b2c70ull,
    0x1404b2d60ull,0x1404b23c0ull,0x14013b7d0ull,0x14013b7d0ull,0x14017dc70ull,0x14017dc70ull,
    0x140360970ull,0x14001fa90ull,0x14001fa90ull,0x1404b2bc0ull,0x1404b2ef0ull,0x1404b2c00ull,
    0x1404b32e0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,0x14017d070ull,0x1404b2060ull,
    0x14013b7d0ull,0x14017dc70ull,0x1404b2070ull,0x1403b81a0ull,0x1403b8190ull,0x1404b2050ull,
    0x14035deb0ull,0x14035deb0ull,0x14035deb0ull,0x14035deb0ull,0x140047940ull,0x1404b2330ull,
    0x1404b2020ull,0x1404b1600ull,0x140361470ull,0x1403613a0ull,0x14017dc70ull,0x14017dc70ull,
    0x14017d070ull,0x14017d070ull,0x14017d070ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14017d070ull,0x140364ef0ull,0x14001fa90ull,0x14001fa90ull,0x14001fa90ull,
    0x14001fa90ull,0x14017d070ull,0x14001fa90ull,0x14035e390ull,0x14001fa90ull,0x14035e390ull,
    0x14017d070ull,0x14035e440ull,0x14017d070ull,0x14017d070ull,0x14017d070ull,0x14017d070ull,
    0x14013b7d0ull,0x14035eb40ull,0x140365540ull,0x14035cf20ull,0x14001fa90ull,0x14001fa90ull,
    0x140364f30ull,0x14001fa90ull,0x14013b7d0ull,0x14001fa90ull,0x14013b7d0ull,0x14001fa90ull,
    0x14035d540ull,0x14035e7f0ull,0x14035f140ull,0x140362580ull,0x140365a80ull,
};

[[noreturn]] void Abstract_Mode_Call(){throw std::logic_error("Abstract GameModeClass virtual call");}
void* Resolve(std::uintptr_t target){
 if(target==0x14076af38)return reinterpret_cast<void*>(Abstract_Mode_Call);
 // The protected legacy wrapper still contains an original-address call.
 if(target==0x1404b1600)return reinterpret_cast<void*>(Sample_Clamped_Camera_Vectors);
 void* result=nullptr;
 for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==target){
  if(result&&result!=entry->target)throw std::logic_error("Conflicting native mode target "+std::to_string(target));
  result=entry->target;
 }
 if(!result)throw std::runtime_error("Missing native mode target "+std::to_string(target));
 return result;
}
struct Tables {
 Mode_Dispatch Base{},Land{},Space{};
 Tables(){for(std::size_t i=0;i<Base.size();++i){Base[i]=Resolve(Base_Targets[i]);Land[i]=Resolve(Land_Targets[i]);Space[i]=Resolve(Space_Targets[i]);}}
};
Tables& State(){static Tables tables;return tables;}
const Mode_Dispatch& Galactic_State(){
 static const Mode_Dispatch table=[] {Mode_Dispatch result{};for(std::size_t i=0;i<result.size();++i)result[i]=Resolve(Galactic_Targets[i]);return result;}();
 return table;
}
}
void Sample_Clamped_Camera_Vectors(void* self,float* point,float* origin,float* direction){
 struct Mode_Camera_View {void** Table;std::byte Padding08[0x88];void* Camera;};
 static_assert(offsetof(Mode_Camera_View,Camera)==0x90);
 auto* mode=static_cast<Mode_Camera_View*>(self);auto* camera=mode->Camera;
 if(!camera){point[0]=point[1]=point[2]=0;origin[0]=origin[1]=0;origin[2]=1;direction[0]=0;direction[1]=1;direction[2]=0;return;}
 if(*engine::camera::Motion_Field<std::uint8_t,0x34a>()==1){
  float local[3];leaf::Get_Transform_Translation_Entry(camera,local);point[0]=local[0];point[2]=local[2];point[1]=local[1];
 }else{
  const float depth=reinterpret_cast<float(*)(void*)>(mode->Table[42])(self);
  engine::camera::Clamped_Point_At_Depth(camera,depth,point);
 }
 leaf::Get_Camera_Origin_And_Direction_Entry(camera,origin,direction);
}
const char* Land_Mode_Name() noexcept{return "LandMode";}
const char* Space_Mode_Name() noexcept{return "SpaceMode";}
const char* Galactic_Mode_Name() noexcept{return "GalacticMode";}
const Mode_Dispatch& Native_Mode_Table(Mode_Kind kind){
 if(kind==Mode_Kind::Galactic)return Galactic_State();
 auto& tables=State();
 switch(kind){case Mode_Kind::Base:return tables.Base;case Mode_Kind::Land:return tables.Land;case Mode_Kind::Space:return tables.Space;}
 throw std::invalid_argument("Unknown mode kind");
}
void* Delete_Base_Mode(void* self,std::uint32_t flags){
 Destroy_Base_Mode_Storage(self,Native_Mode_Table(Mode_Kind::Base).data());
 if(flags&1)game_stl::Game_Delete(self,0x320);return self;
}
void* Allocate_Mode(Mode_Kind kind){
 Native_Mode_Table(kind);
 const auto bytes=kind==Mode_Kind::Base?0x320u:kind==Mode_Kind::Land?0x430u:kind==Mode_Kind::Galactic?0x378u:0x3c8u;
 void* raw=game_stl::Game_New(bytes);
 try{
  switch(kind){case Mode_Kind::Base:return leaf::Construct_Game_Mode_SR(raw);case Mode_Kind::Land:return leaf::Construct_Land_Mode_TB(raw);case Mode_Kind::Space:return leaf::Construct_Space_Mode_TA(raw);case Mode_Kind::Galactic:return Construct_Galactic_Mode(raw);}
 }catch(...){game_stl::Game_Delete(raw,bytes);throw;}
 game_stl::Game_Delete(raw,bytes);throw std::invalid_argument("Unknown mode kind");
}
}
