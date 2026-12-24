#include "game/config/multiplayer.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>
namespace engine::config {
namespace {
struct Entry {void* Owner;Multiplayer_Configuration Value;Entry* Next;};
struct Owner {
    Entry* Head=nullptr;Entry* Bound=nullptr;
    ~Owner(){while(Head){auto* next=Head->Next;Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}
};
Owner& Configurations(){static Owner owner;return owner;}
Entry& Get(void* owner){
    if(!owner)throw std::invalid_argument("Multiplayer configuration requires GameConstants owner");
    auto& entries=Configurations();for(auto* p=entries.Head;p;p=p->Next)if(p->Owner==owner)return *p;
    auto* entry=::new(foundation::Allocate(sizeof(Entry))) Entry{owner,{},entries.Head};entries.Head=entry;return *entry;
}
constexpr std::string_view victories[]={
 "Galactic_All_Planets_Controlled","Galactic_Opponent_Controls_No_Planets","Galactic_Credits_Accrued",
 "Galactic_Super_Weapon_Destruction","Galactic_Percentage_Control","Galactic_Conquer_Enemy_Homeworld_And_Leader",
 "Galactic_Super_Weapon_Destroys_Last_Enemy_Planet","Galactic_Super_Weapon_Kills_Enemy_Leader","Galactic_Kill_Enemy_Leader",
 "Galactic_Control_Named_Planets","Galactic_Cycles_Elapsed","SUB_TACTICAL_ALL_ENEMY_UNITS_DESTROYED",
 "SUB_TACTICAL_ALL_CAPABLE_ENEMY_UNITS_RETREATED","SUB_TACTICAL_LAND_ALL_ROGUE_FACTION_BASE_COMPONENTS_DESTROYED",
 "SUB_TACTICAL_LAND_ALL_ENEMY_BASE_COMPONENTS_DESTROYED","SUB_TACTICAL_SPACE_ENEMY_STARBASE_DESTROYED",
 "SUB_TACTICAL_STORY_MODE_TRIGGERED_VICTORY","SUB_TACTICAL_ENEMY_LEADER","SKIRMISH_ALL_ENEMY_UNITS_DESTROYED",
 "SKIRMISH_ALL_ENEMY_BASE_COMPONENTS_DESTROYED","SKIRMISH_ENEMY_COMMAND_HQ_DESTROYED","SKIRMISH_CONTROL_POINT_DOMINATION",
 "SKIRMISH_SPACE_ENEMY_STARBASE_DESTROYED"};
bool Victory(std::string_view text,std::uint32_t& output){
    const auto first=text.find_first_not_of(" \t\r\n");if(first==text.npos)return false;
    text=text.substr(first,text.find_last_not_of(" \t\r\n")-first+1);
    for(std::uint32_t id=0;id<sizeof(victories)/sizeof(*victories);++id){
        const auto name=victories[id];if(name.size()!=text.size())continue;bool same=true;
        for(std::size_t i=0;i<text.size();++i)if(std::toupper(static_cast<unsigned char>(text[i]))!=std::toupper(static_cast<unsigned char>(name[i]))){same=false;break;}
        if(same){output=id;return true;}
    }
    return false;
}
enum class Kind {Integer,Floating,Boolean,Victory};
struct Property {const char* Name;std::size_t Offset;Kind Type;};
constexpr Property properties[]={
 {"MP_Default_Credits",0x00,Kind::Integer},{"MP_Default_Start_Tech_Level",0x04,Kind::Integer},
 {"MP_Default_Max_Tech_Level",0x08,Kind::Integer},{"MP_Default_Allow_Auto_Resolve",0x0c,Kind::Integer},
 {"MP_Default_Game_Timer",0x10,Kind::Integer},{"MP_Default_Win_Condition",0x14,Kind::Integer},
 {"MP_Default_Win_Condition_Int_Param",0x18,Kind::Integer},{"MP_Default_Win_Condition_Float_Param",0x1c,Kind::Floating},
 {"MP_Default_Allow_Heroes",0x20,Kind::Boolean},{"MP_Default_Allow_SuperWeapons",0x21,Kind::Boolean},
 {"MP_Default_Pre_Built_Base",0x22,Kind::Boolean},{"MP_Default_Allow_Random_Events",0x23,Kind::Boolean},
 {"MP_Default_Free_Starting_Units",0x24,Kind::Boolean},{"MP_Default_Land_Tactical_Win_Condition",0x28,Kind::Victory},
 {"MP_Default_Space_Tactical_Win_Condition",0x2c,Kind::Victory}};
void Copy_Values(Multiplayer_Options& out,const Multiplayer_Values& values){
    // Preserve every numeric/float bit and leave trailing option padding untouched.
    std::memcpy(&out,&values,0x20);
    const auto flags=(values.Heroes&1u)|((values.Free_Units&1u)<<1)|((values.Superweapons&1u)<<2)|((values.Prebuilt_Base&1u)<<3)|((values.Random_Events&1u)<<4);
    out.Flags=static_cast<std::uint8_t>((out.Flags&0xc0u)|flags); // Original mask also clears bit5.
}
}
void Construct_Multiplayer_Configuration(void* owner){Get(owner).Value={};}
void Reset_Multiplayer_Configuration(void* owner){Get(owner).Value={};}
void Destroy_Multiplayer_Configuration(void* owner) noexcept{
    auto& entries=Configurations();for(auto** link=&entries.Head;*link;link=&(*link)->Next)if((*link)->Owner==owner){
        auto* entry=*link;*link=entry->Next;if(entries.Bound==entry)entries.Bound=nullptr;
        entry->~Entry();foundation::Deallocate_Sized(entry,sizeof(Entry));return;
    }
}
void Bind_Multiplayer_Configuration(void* owner){Configurations().Bound=&Get(owner);}
void Publish_Multiplayer_Configuration(void* owner){Get(owner).Value.Loaded=true;}
const Multiplayer_Configuration& Multiplayer_Configuration_For(void* owner){return Get(owner).Value;}
const Multiplayer_Configuration* Current_Multiplayer_Configuration() noexcept{const auto* entry=Configurations().Bound;return entry?&entry->Value:nullptr;}
Multiplayer_Property Apply_Multiplayer_Property(void* owner,const game_stl::String& key,const game_stl::String& value){
    const Property* property=nullptr;for(const auto& p:properties)if(!foundation::Compare_Case_Insensitive(key.c_str(),p.Name)){property=&p;break;}
    if(!property)return Multiplayer_Property::Unknown;
    if(!value.Size || (value.Size==3 && !std::memcmp(value.c_str(),"TBD",3)))return Multiplayer_Property::Ignored;
    std::uint32_t parsed=0;std::size_t bytes=4;
    switch(property->Type){
    case Kind::Integer:parsed=static_cast<std::uint32_t>(foundation::Parse_Integer(value.c_str()));break;
    case Kind::Floating:{const auto number=static_cast<float>(std::atof(value.c_str()));std::memcpy(&parsed,&number,4);break;}
    case Kind::Boolean:bytes=1;parsed=(value.Size==1 && value.c_str()[0]=='1') || value.c_str()[0]=='Y' || value.c_str()[0]=='y' || value.c_str()[0]=='T' || value.c_str()[0]=='t';break;
    case Kind::Victory:if(!Victory({value.c_str(),static_cast<std::size_t>(value.Size)},parsed))return Multiplayer_Property::Invalid;break;
    }
    auto& values=Get(owner).Value.Values;
    std::memcpy(reinterpret_cast<unsigned char*>(&values)+property->Offset,&parsed,bytes);
    // Remaining member-based consumers still read the per-GameConstants layout.
    std::memcpy(static_cast<unsigned char*>(owner)+0x590+property->Offset,&parsed,bytes);
    return Multiplayer_Property::Applied;
}
void* Snapshot_Multiplayer_Options(void* out){
    auto& result=*static_cast<Multiplayer_Options*>(out);
    const std::uint32_t unloaded[]={0,0,5,2,0,0,0,0};std::memcpy(&result,unloaded,sizeof unloaded);result.Flags=0x1f;
    const auto* config=Current_Multiplayer_Configuration();if(config && config->Loaded)Copy_Values(result,config->Values);
    return out;
}
void Apply_Multiplayer_Overrides(void* out,std::int32_t mode,std::uint8_t preserve){
    const auto* config=Current_Multiplayer_Configuration();if(!config || !config->Loaded)return;
    auto& result=*static_cast<Multiplayer_Options*>(out);const auto& values=config->Values;
    if(!preserve)Copy_Values(result,values);
    if(mode!=1)result.Win_Condition=mode==4?21:mode==2?values.Land_Victory:values.Space_Victory;
}
}
namespace leaf {
void* Snapshot_Render_Selection_BX(void* out){return engine::config::Snapshot_Multiplayer_Options(out);}
REIMPL_REPLACE(0x1404acc60,Snapshot_Render_Selection_BX);
void Apply_Global_Option_Overrides_CC(void* out,std::int32_t mode,std::uint8_t preserve){engine::config::Apply_Multiplayer_Overrides(out,mode,preserve);}
REIMPL_REPLACE(0x1404acf00,Apply_Global_Option_Overrides_CC);
}
