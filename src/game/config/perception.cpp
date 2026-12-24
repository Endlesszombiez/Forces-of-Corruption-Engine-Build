#include "perception.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include <cstring>
#include <cstdlib>
#include <new>
#include <stdexcept>
namespace engine::config {
namespace {
struct Float_Property {
    const char* Name;std::size_t Offset;float Perception_Configuration::*Member;float Default;
};
constexpr Float_Property properties[]{
    {"AI_SpaceThreatLookAheadTime",0x10e8,&Perception_Configuration::Space_Threat_Look_Ahead_Time,0.0f},
    {"AI_LandThreatLookAheadTime",0x10ec,&Perception_Configuration::Land_Threat_Look_Ahead_Time,0.0f},
    {"AI_SpaceThreatRangeCap",0x1104,&Perception_Configuration::Space_Threat_Range_Cap,1000.0f},
    {"AI_LandThreatRangeCap",0x1108,&Perception_Configuration::Land_Threat_Range_Cap,500.0f},
    {"Garrisoned_Max_Attack_Distance_Multiplier",0x120ac,&Perception_Configuration::Garrisoned_Max_Attack_Distance_Multiplier,1.0f},
    {"Fleeing_Infantry_Speed_Bonus",0x150c,&Perception_Configuration::Fleeing_Infantry_Speed_Bonus,1.5f},
    {"Engines_Disabled_Speed_Modifier",0x1530,&Perception_Configuration::Engines_Disabled_Speed_Modifier,1.0f},
    {"Base_Shield_Speed_Modifier",0x11840,&Perception_Configuration::Base_Shield_Speed_Modifier,1.0f},
    {"AI_SpaceEvaluatorRegionSize",0x10d0,&Perception_Configuration::Space_Evaluator_Region_Size,1000.0f},
    {"AI_LandEvaluatorRegionSize",0x10d4,&Perception_Configuration::Land_Evaluator_Region_Size,1000.0f},
    {"Object_Max_Health_Multiplier_Space",0x15c8,&Perception_Configuration::Object_Max_Health_Multiplier_Space,1.0f},
    {"Object_Max_Health_Multiplier_Land",0x15cc,&Perception_Configuration::Object_Max_Health_Multiplier_Land,1.0f},
    {"Elevated_Vulnerability_Duration",0x1177c,&Perception_Configuration::Elevated_Vulnerability_Duration,15.0f},
    {"Elevated_Vulnerability_Factor",0x11780,&Perception_Configuration::Elevated_Vulnerability_Factor,-3.0f},
    {"Space_Elevated_Vulnerability_Duration",0x11784,&Perception_Configuration::Space_Elevated_Vulnerability_Duration,15.0f},
    {"Space_Elevated_Vulnerability_Factor",0x11788,&Perception_Configuration::Space_Elevated_Vulnerability_Factor,-3.0f}
};
void Publish(void* owner,const Float_Property& p,float value) {
    std::memcpy(static_cast<unsigned char*>(owner)+p.Offset,&value,4);
}
struct Entry {void* Owner;Perception_Configuration Value;Entry* Next;};
struct Store {
    Entry* Head=nullptr;Entry* Bound=nullptr;
    ~Store(){while(Head){auto* next=Head->Next;Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}
};
Store& Configurations(){static Store store;return store;}
Entry& Get(void* owner) {
    if(!owner)throw std::invalid_argument("Perception configuration requires GameConstants owner");
    auto& store=Configurations();for(auto* p=store.Head;p;p=p->Next)if(p->Owner==owner)return *p;
    auto* fresh=::new(foundation::Allocate(sizeof(Entry)))Entry{owner,{},store.Head};store.Head=fresh;return *fresh;
}
void Mirror(void* owner,std::int32_t value) noexcept{std::memcpy(static_cast<unsigned char*>(owner)+0x10f8,&value,4);}
}
void Construct_Perception_Configuration(void* owner){Get(owner).Value={};}
void Reset_Perception_Configuration(void* owner){Get(owner).Value.Fog_Cells_Per_Threat_Cell=1;Mirror(owner,1);}
void Reset_Perception_Float_Setting(void* owner,Perception_Float_Setting setting){
    const auto index=static_cast<unsigned>(setting);
    if(index>=sizeof(properties)/sizeof(*properties))throw std::invalid_argument("Unknown perception setting");
    const auto& p=properties[index];Get(owner).Value.*p.Member=p.Default;Publish(owner,p,p.Default);
}
void* Perception_Configuration_Owner() noexcept {auto* e=Configurations().Bound;return e?e->Owner:nullptr;}
float Evaluator_Region_Size(std::uint32_t mode){const auto& c=Current_Perception_Configuration();return mode==2?c.Space_Evaluator_Region_Size:c.Land_Evaluator_Region_Size;}
float Threat_Look_Ahead_Time(std::uint32_t mode){
    const auto& c=Current_Perception_Configuration();return mode==2?c.Space_Threat_Look_Ahead_Time:c.Land_Threat_Look_Ahead_Time;
}
float Threat_Range_Cap(std::uint32_t mode){
    const auto& c=Current_Perception_Configuration();return mode==2?c.Space_Threat_Range_Cap:c.Land_Threat_Range_Cap;
}
float Garrisoned_Attack_Distance_Multiplier(){return Current_Perception_Configuration().Garrisoned_Max_Attack_Distance_Multiplier;}
float Fleeing_Infantry_Speed_Bonus(){return Current_Perception_Configuration().Fleeing_Infantry_Speed_Bonus;}
float Engines_Disabled_Speed_Modifier(){return Current_Perception_Configuration().Engines_Disabled_Speed_Modifier;}
float Base_Shield_Speed_Modifier(){return Current_Perception_Configuration().Base_Shield_Speed_Modifier;}
namespace {
constexpr const char* fog_names[]{"AIUsesFogOfWarGalactic","AIUsesFogOfWarLand","AIUsesFogOfWarSpace"};
constexpr std::size_t fog_offsets[]{0x2ec,0x2ee,0x2ed};
}
std::uint8_t AI_Uses_Fog_Of_War(std::uint32_t mode){
    if(mode>2)throw std::invalid_argument("Unknown fog mode");
    return Current_Perception_Configuration().AI_Uses_Fog[mode];
}
void Reset_AI_Fog_Setting(void* owner,std::uint32_t mode){
    if(mode>2)throw std::invalid_argument("Unknown fog mode");
    Get(owner).Value.AI_Uses_Fog[mode]=0;
    static_cast<unsigned char*>(owner)[fog_offsets[mode]]=0;
}
void Destroy_Perception_Configuration(void* owner) noexcept {
    auto& store=Configurations();for(auto** p=&store.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){
        auto* old=*p;*p=old->Next;if(store.Bound==old)store.Bound=nullptr;old->~Entry();foundation::Deallocate_Sized(old,sizeof(Entry));return;
    }
}
void Bind_Perception_Configuration(void* owner){Configurations().Bound=&Get(owner);}
const Perception_Configuration& Perception_Configuration_For(void* owner){return Get(owner).Value;}
const Perception_Configuration& Current_Perception_Configuration(){
    const auto* bound=Configurations().Bound;if(!bound)throw std::logic_error("Perception configuration has not been bound");return bound->Value;
}
bool Apply_Perception_Property(void* owner,const game_stl::String& name,const game_stl::String& value) {
    const Float_Property* property=nullptr;
    for(const auto& p:properties)if(!foundation::Compare_Case_Insensitive(name.c_str(),p.Name)){property=&p;break;}
    const bool fog=!foundation::Compare_Case_Insensitive(name.c_str(),"AI_FogCellsPerThreatCell");
    unsigned ai_fog=3;for(unsigned i=0;i<3;++i)if(!foundation::Compare_Case_Insensitive(name.c_str(),fog_names[i])){ai_fog=i;break;}
    if(!fog&&!property&&ai_fog==3)return false;
    if(!value.Size||(value.Size==3&&!std::memcmp(value.c_str(),"TBD",3)))return true;
    if(ai_fog<3){
        const auto c=value.c_str()[0];
        const std::uint8_t parsed=(value.Size==1&&c=='1')||c=='Y'||c=='y'||c=='T'||c=='t';
        Get(owner).Value.AI_Uses_Fog[ai_fog]=parsed;
        static_cast<unsigned char*>(owner)[fog_offsets[ai_fog]]=parsed;
    }else if(property){
        const auto parsed=static_cast<float>(std::atof(value.c_str()));auto& entry=Get(owner);
        entry.Value.*property->Member=parsed;Publish(owner,*property,parsed);
    }else{
        const auto parsed=foundation::Parse_Integer(value.c_str());auto& entry=Get(owner);
        entry.Value.Fog_Cells_Per_Threat_Cell=parsed;Mirror(owner,parsed);
    }
    return true;
}
}
