#include "game/production/faction_factors.hpp"
#include "core/hook.hpp"
namespace engine::production {
namespace {
template<unsigned Offset>float Factor(const void* faction,std::int32_t index){
 auto* bytes=static_cast<const unsigned char*>(faction);
 if(index<0 || index>=*reinterpret_cast<const std::int32_t*>(bytes+Offset+8))return 1.0f;
 return (*reinterpret_cast<const float* const*>(bytes+Offset))[index];
}
}
float Faction_Cost_Factor(const void* faction,std::int32_t index){return Factor<0x2ff8>(faction,index);}
float Faction_Time_Factor(const void* faction,std::int32_t index){return Factor<0x2fe0>(faction,index);}
REIMPL_REPLACE(0x14033e3e0,Faction_Cost_Factor);
REIMPL_REPLACE(0x14033e410,Faction_Time_Factor);
}
