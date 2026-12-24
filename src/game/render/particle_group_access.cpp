#include "game/render/particles.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include <cstdint>
namespace {
struct Group {std::uint8_t Prefix[0xd0];engine::graphics::Particles** First;engine::graphics::Particles** Last;};
std::size_t Count(const Group& g){return g.First?static_cast<std::size_t>(g.Last-g.First):0;}
}
void* Select_Slot_Address_By_Index(void* self,std::uint32_t index){
    auto* p=static_cast<unsigned char*>(self);
    switch(index){case 0:return p+0x2d0;case 1:return p+0x2a8;case 2:return p+0x2bc;case 4:return p+0x2e4;default:return nullptr;}
}
REIMPL_REPLACE(0x140173400,Select_Slot_Address_By_Index);
void* Find_Holder_Index_By_Id(void* self,std::int32_t id,std::uint32_t* output){
    auto& g=*static_cast<Group*>(self);
    for(std::size_t i=0;i<Count(g);++i)if(static_cast<std::int32_t>(g.First[i]->Definition->Flags)==id){if(output)*output=static_cast<std::uint32_t>(i);return g.First[i];}
    if(output)*output=0xffffffffu;return nullptr;
}
REIMPL_REPLACE(0x140172d60,Find_Holder_Index_By_Id);
namespace leaf {
void* Select_Slot_Address_By_Index_Entry(void* self,std::uint32_t index){return ::Select_Slot_Address_By_Index(self,index);}
void* Find_Holder_Index_By_Id(void* self,std::int32_t id,std::uint32_t* output){return ::Find_Holder_Index_By_Id(self,id,output);}
void* Get_Particle_Linked_Definition(void* self,std::int32_t which){
    auto* d=static_cast<engine::graphics::Particles*>(self)->Definition;
    if(which==1)return reinterpret_cast<void*>(d->Zero1108);if(which==2)return reinterpret_cast<void*>(d->Zero1110);return nullptr;
}
REIMPL_REPLACE(0x1401614e0,leaf::Get_Particle_Linked_Definition);
void* Find_Particle_Linked_Definition_CN(void* self,void* definition){
    auto& g=*static_cast<Group*>(self);
    for(std::size_t i=0;i<Count(g);++i){auto* entry=g.First[i];if(Get_Particle_Linked_Definition(entry,2)==definition || Get_Particle_Linked_Definition(entry,1)==definition)return entry;}
    return nullptr;
}
REIMPL_REPLACE(0x140173f60,leaf::Find_Particle_Linked_Definition_CN);
}
