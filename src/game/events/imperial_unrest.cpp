#include "imperial_unrest.hpp"
#include "unrest_rules.hpp"
#include "game/application/development_session.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/profile/enhancements.hpp"
#include "game/simulation/random_state.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <Windows.h>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <vector>

namespace leaf { std::uint32_t Lookup_Upper_Name_Value(const char*); }

namespace engine::unrest {
namespace {
using Object = GameObjectClass;
using Name = std::string_view;
using Table = std::map<std::string,int,std::less<>>;
struct Options : Rules {
    Table Ships, Heroes, Worlds, Structures;
};
Options rules;
Report selected;
bool mapReady = false;

constexpr char Defaults[] =
    "; Imperial Unrest - reload by applying Enhancements again.\r\n"
    "[General]\r\nBaseUnrest=4\r\nConquestUnrest=4\r\nConquestDuration=5\r\n"
    "EnableSabotage=1\r\nEnableBuildingDestruction=1\r\nEnablePlanetaryDefection=1\r\n"
    "EnableDeathStarEffects=1\r\nAIAffected=1\r\n"
    "[OrbitalSuppression]\r\nFrigate=50\r\nAcclamator=50\r\nVictoryDestroyer=75\r\nStarDestroyer=100\r\n"
    "[Heroes]\r\nGenericHero=25\r\nTarkin=75\r\nVader=90\r\n"
    "[Uprising]\r\nSabotageThreshold=60\r\nResponseDays=2\r\n"
    "; Optional overrides by XML type name, one per line.\r\n"
    "[Ships]\r\n; MY_FRIGATE=50\r\n[HeroTypes]\r\n; MY_HERO=40\r\n"
    "[Planets]\r\n; KASHYYYK=4\r\n[Buildings]\r\n; Only list ordinary destructible structures. 0 excludes a type.\r\n";

std::string Trim(std::string s) {
    auto i=s.find_first_not_of(" \t\r");
    if (i==s.npos) return {};
    s=s.substr(i,s.find_last_not_of(" \t\r")-i+1);
    for (auto& c:s) if (c>='a' && c<='z') c=char(c-32);
    return s;
}

void Read_Settings(std::istream& file) {
    std::string line, section;
    while (std::getline(file,line)) {
        line=Trim(line.substr(0,line.find_first_of(";#")));
        if (line.empty()) continue;
        if (line.front()=='[' && line.back()==']') { section=Trim(line.substr(1,line.size()-2)); continue; }
        const auto eq=line.find('=');
        if (eq==line.npos) continue;
        auto k=Trim(line.substr(0,eq)), v=Trim(line.substr(eq+1));
        int n;
        auto end=v.data()+v.size();
        auto parsed=std::from_chars(v.data(),end,n);
        if (k.empty() || parsed.ec!=std::errc{} || parsed.ptr!=end) continue;
        if (section=="PLANETS" && n>=-20 && n<=20) rules.Worlds[k]=n;
        if (n<0 || n>100) continue;
        if (section=="SHIPS") rules.Ships[k]=n;
        if (section=="HEROTYPES") rules.Heroes[k]=n;
        if (section=="BUILDINGS" && n<=1) rules.Structures[k]=n;
        if (section=="GENERAL") {
            if (k=="BASEUNREST") rules.Base=n;
            if (k=="CONQUESTUNREST") rules.Conquest=n;
            if (k=="CONQUESTDURATION" && n<=63) rules.ConquestDays=n;
            if (n>1) continue;
            if (k=="ENABLESABOTAGE") rules.Sabotage=n!=0;
            if (k=="ENABLEBUILDINGDESTRUCTION") rules.Destruction=n!=0;
            if (k=="ENABLEPLANETARYDEFECTION") rules.Defection=n!=0;
            if (k=="ENABLEDEATHSTAREFFECTS") rules.DeathStar=n!=0;
            if (k=="AIAFFECTED") rules.AI=n!=0;
        } else if (section=="ORBITALSUPPRESSION") {
            if (k=="FRIGATE") rules.Frigate=n;
            if (k=="ACCLAMATOR") rules.Acclamator=n;
            if (k=="VICTORYDESTROYER") rules.Victory=n;
            if (k=="STARDESTROYER") rules.Destroyer=n;
        } else if (section=="HEROES") {
            if (k=="GENERICHERO") rules.Hero=n;
            if (k=="TARKIN") rules.Tarkin=n;
            if (k=="VADER") rules.Vader=n;
        } else if (section=="UPRISING") {
            if (k=="RESPONSEDAYS" && n>=1 && n<=15) rules.Response=n;
            if (k=="SABOTAGETHRESHOLD" && n>=40 && n<70) rules.Threshold=n;
        }
    }
}

bool Enabled() { return enhancements::Enabled(enhancements::Feature::Imperial_Unrest); }
bool Campaign() {
    return Enabled() && !leaf_c::Kind_Is_1_2_Or_4(modes::Manager_Field<leaf_c::Kind18Object,0>()) &&
        !*tutorial::Field<std::uint8_t>(0x72) && !*tutorial::Field<std::uint8_t>(0x70);
}
template<class T> T& Field(void* p, size_t offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);
}
struct Player {
    char Pad[0x4c]; int Id;
    char Gap[0x12]; unsigned char Human; char Gap2[5];
    game_stl::String* Faction;
    Name Kind() const { return Faction ? Faction->c_str() : ""; }
};
static_assert(offsetof(Player,Faction)==0x68 && offsetof(Player,Human)==0x62);
Player* Owner(int id) {
    return id<0 ? nullptr : static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id));
}
bool Local(Object* p) { return p->OwnerIndex==leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()); }
bool Live(Object* p) { return p && p->Type && !(p->Flags3A0 & 0x42); }
bool Eligible(Object* p) {
    if (!Live(p) || !p->PlanetaryData || !Field<game_stl::String>(p->Type,0x690).Size ||
        !static_cast<unsigned char>(leaf::Flag_B9_Or_Linked_2C8_Entry(p->Type,p))) return false;
    auto* player=Owner(p->OwnerIndex);
    return player && player->Kind()=="EMPIRE" && (rules.AI || player->Human);
}
Name Type(void* t) { return Field<game_stl::String>(t,0xf8).c_str(); }
std::wstring Display(Object* object) {
    auto& s=Field<game_stl::WString>(object->Type,0x140);
    if (s.Size) return s.c_str();
    auto name=Type(object->Type);
    return {name.begin(),name.end()};
}
unsigned Key(Object* p) { return Field<unsigned>(p->Type,0x11c); }

// Use the stock flag lookup (missing value 0xfa0a1f01) and the existing save traversal.
struct Flags {
    char meter[32], effects[32];
    explicit Flags(Object* p) {
        std::snprintf(meter,sizeof meter,"__FOC_UNREST_%08X",Key(p));
        std::snprintf(effects,sizeof effects,"__FOC_UNREST_FX_%08X",Key(p));
    }
    State Read() const {
        return State::Decode(leaf::Lookup_Upper_Name_Value(meter),leaf::Lookup_Upper_Name_Value(effects));
    }
    void Write(const State& old,const State& next) const {
        if (old.Pack()!=next.Pack()) leaf::Set_Story_Flag_QB(meter,next.Pack());
        if (old.Effects()!=next.Effects()) leaf::Set_Story_Flag_QB(effects,next.Effects());
    }
};

using List=DynamicVectorClass<Object*>;
List& Fleets(Object* p) { return Field<List>(p->PlanetaryData,0xc0); }
List& Ground(Object* p) { return Field<List>(p->PlanetaryData,0xd8); }
List& Buildings(Object* p) { return Field<List>(p->PlanetaryData,0x150); }
struct Edge { unsigned Index, Padding; void* Link; };
struct Node { Object* Planet; game_stl::Vector<Edge> Edges; };
using Nodes=game_stl::Vector<Node*>;
Nodes& Graph() { return Field<Nodes>(modes::Get_Galactic_Pathfinder(),0x40); }
template<class Visit> void Neighbors(Object* p, Visit visit) {
    if (!modes::Peek_Galactic_Pathfinder()) return;
    const auto& nodes=Graph();
    for (auto i=nodes.First; i!=nodes.Last; ++i) if (*i && (*i)->Planet==p) {
        auto& links=(*i)->Edges;
        for (auto e=links.First; e!=links.Last; ++e) {
            if (e->Index>=nodes.size()) continue;
            auto* other=nodes.First[e->Index];
            if (other && Live(other->Planet) && other->Planet->PlanetaryData) visit(other->Planet);
        }
        break;
    }
}
int Disposition(Name name) {
    if (auto i=rules.Worlds.find(name); i!=rules.Worlds.end()) return i->second;
    if (name=="CORUSCANT" || name=="CARIDA" || name=="KUAT") return -3;
    if (name=="CORELLIA" || name=="ANAXES") return -1;
    if (name=="ALDERAAN" || name=="RYLOTH") return 2;
    if (name=="KASHYYYK" || name=="MONCALIMARI" || name=="MON_CALAMARI") return 4;
    return 0;
}
bool HeroType(void* t) { return Field<unsigned char>(t,0x13) || Field<unsigned char>(t,0x14); }
bool Emperor(Name n) { return n=="EMPEROR_PALPATINE" || n=="EMPEROR_PALPATINE_TEAM"; }
int Ship(void* t) {
    const Name n=Type(t);
    if (auto i=rules.Ships.find(n); i!=rules.Ships.end()) return i->second;
    if (n=="ACCLAMATOR_ASSAULT_SHIP") return rules.Acclamator;
    if (n=="VICTORY_DESTROYER" || n=="VICTORY_DESTROYER_NO_FIGHTERS") return rules.Victory;
    if (n=="INTERDICTOR_CRUISER") return 30;
    if (n=="TARTAN_PATROL_CRUISER" || n=="BROADSIDE_CLASS_CRUISER") return 5;
    if (n.starts_with("EXECUTOR_SUPER_STAR_DESTROYER") || n=="DEATH_STAR" || n=="DEATH_STAR_II") return 100;
    if (n=="STAR_DESTROYER" || n=="GENERIC_STAR_DESTROYER" || n=="ACCUSER_STAR_DESTROYER") return rules.Destroyer;
    // Resolve the mod's own category bit, never assume a fixed mask or match AntiFrigate.
    auto* slot=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
    if (!slot) return 0;
    game_stl::String label{};
    game_stl::Construct_Empty(&label);
    std::memcpy(label.Buffer,"Frigate",8);
    label.Size=7;
    std::uint64_t mask=0;
    foundation::Parse_UInt64_Mask(slot,&label,&mask);
    return (Field<std::uint64_t>(t,0x1648)&mask) ? rules.Frigate : 0;
}

bool Command(Forces& f,void* type) {
    const Name n=Type(type);
    if (Emperor(n)) f.Emperor=true;
    else if (auto i=rules.Heroes.find(n); i!=rules.Heroes.end()) f.Hero(i->second,2);
    else if (n.starts_with("DARTH_TEAM") || n.starts_with("DARTH_VADER") || n.starts_with("EXECUTOR_SUPER_")) f.Hero(rules.Vader,10);
    else if (n.starts_with("GRAND_MOFF_TARKIN")) f.Hero(rules.Tarkin,5);
    else if (n=="GENERAL_VEERS_TEAM" || n=="VEERS_AT_AT_WALKER") f.Hero(40,3);
    else if (n=="ACCUSER_STAR_DESTROYER" || n=="ADMIRAL_PIETT") f.Hero(35,2);
    else if (n=="FIELD_COM_EMPIRE_TEAM") f.Hero(15,3);
    else if (n=="FLEET_COM_EMPIRE_TEAM" || Field<unsigned char>(type,0x14)) f.Hero(15,1);
    else if (HeroType(type)) f.Hero(rules.Hero,2);
    else return false;
    return true;
}

bool Parked(Object* fleet,Object* p) {
    return Live(fleet) && fleet->Unknown2B0==p && fleet->FleetData &&
           !fleet->FleetData->Saved_50 && fleet->FleetData->Objects.Count()>0;
}

// A company is a transport containing individual soldiers. Count the company
// once, but look inside unmarked transports for an embarked named hero.
void Unit(Forces& f,Object* unit,int owner,bool surface,int depth=0,bool presenceOnly=false) {
    if (depth>8 || !Live(unit) || unit->OwnerIndex!=owner) return;
    if (unit->FleetData) {
        auto& members=unit->FleetData->Objects;
        for (int j=0;j<members.Count();++j) {
            auto* member=members[j];
            if (member && member->Unknown2B0==unit) Unit(f,member,owner,false,depth+1,presenceOnly);
            if (f.Emperor) return;
        }
        return;
    }
    auto* type=leaf::GameObject_Get_Effective_Type_OV(unit);
    if (!type) return;
    bool hero=Command(f,type);
    if (!hero && type!=unit->Type) hero=Command(f,unit->Type);
    if (!hero) if (auto* cargo=gameobject::Get_Transport_Objects(unit)) {
        for (int j=0;j<cargo->Count();++j) {
            auto* passenger=static_cast<Object*>((*cargo)[j]);
            if (Live(passenger) && passenger->OwnerIndex==owner && passenger->Unknown2B0==unit &&
                Command(f,passenger->Type)) { hero=true; break; }
        }
    }
    if (presenceOnly) return;
    const Name n=Type(type);
    if (!surface) {
        if (!unit->TransportData) f.Ship(Ship(type));
    } else if (!hero) {
        if (n=="IMPERIAL_HEAVY_ASSAULT_COMPANY") f.Ground+=4;
        else if (n.find("STORMTROOPER")!=Name::npos || n=="IMPERIAL_HEAVY_SCOUT_SQUAD" ||
                 n=="IMPERIAL_ARMOR_GROUP" || n=="IMPERIAL_ANTI_INFANTRY_BRIGADE") f.Ground+=2;
        else ++f.Ground;
    }
}

Forces Inspect(Object* p,const State& s,Object* omit=nullptr) {
    Forces f;
    f.Pressure=rules.Base+Disposition(Type(p->Type))+(s.Occupied ? rules.Conquest : 0)+
        (s.Spread ? 3 : 0)+(rules.DeathStar && s.Outrage ? 5 : 0);
    if (rules.DeathStar && s.Fear) f.Orbit=0;
    if (Field<int>(p->PlanetaryData,0x2f4)!=-1) f.Pressure+=2;
    int rebels=0;
    Neighbors(p,[&](Object* other) {
        auto* owner=Owner(other->OwnerIndex);
        if (owner && owner->Kind()=="REBEL") ++rebels;
    });
    f.Pressure+=std::min(3,rebels);
    bool occupied=false, blockade=false;
    for (int i=0;i<Ground(p).Count();++i) {
        auto* unit=Ground(p)[i];
        if (!Live(unit) || unit->OwnerIndex!=p->OwnerIndex || unit->Unknown2B0!=p) continue;
        occupied=true;
        Unit(f,unit,p->OwnerIndex,true);
    }
    if (!occupied) f.Pressure+=2;
    for (int i=0;i<Fleets(p).Count();++i) {
        auto* fleet=Fleets(p)[i];
        if (fleet==omit || !Parked(fleet,p)) continue;
        if (fleet->OwnerIndex==p->OwnerIndex) Unit(f,fleet,p->OwnerIndex,false);
        else if (fleet->FleetData->Flag_94 && !leaf::Get_Object_Gate(fleet) &&
                 Owner(fleet->OwnerIndex) && collision::Owners_Related(Owner(p->OwnerIndex),Owner(fleet->OwnerIndex))) blockade=true;
    }
    if (blockade) f.Pressure+=3;
    for (int i=0;i<Buildings(p).Count();++i) {
        auto* b=Buildings(p)[i];
        if (!Live(b) || b->OwnerIndex!=p->OwnerIndex) continue;
        auto n=Type(b->Type);
        if (n=="E_GROUND_BARRACKS" || n=="E_GROUND_HEAVY_VEHICLE_FACTORY") ++f.Buildings;
        if (n=="E_GROUND_OFFICER_ACADEMY") f.Buildings+=2;
        if (n=="EMPIRE_GROUND_MINING_FACILITY") ++f.Pressure;
    }
    return f;
}

// A local stream gives identical results on replay without advancing the game's
// RNG. The campaign's already-saved state, date and planet distinguish rolls.
struct Dice {
    unsigned Seed;
    int operator()(int bound) {
        Seed=Seed*1664525u+1013904223u;
        return int((std::uint64_t(Seed)*unsigned(bound))>>32);
    }
};
bool Destructible(Object* b, int owner) {
    if (!Live(b) || b->OwnerIndex!=owner || HeroType(b->Type) || b->TacticalUnderConstructionData) return false;
    auto n=Type(b->Type);
    if (auto i=rules.Structures.find(n); i!=rules.Structures.end()) return i->second!=0;
    // An unknown mod structure may be a unique objective. Require explicit opt-in.
    return n=="E_GROUND_BARRACKS" || n=="E_GROUND_LIGHT_VEHICLE_FACTORY" ||
           n=="E_GROUND_HEAVY_VEHICLE_FACTORY" || n=="E_GROUND_ADVANCED_VEHICLE_FACTORY" ||
           n=="E_GROUND_OFFICER_ACADEMY" || n=="E_GROUND_RESEARCH_FACILITY" ||
           n=="E_GROUND_BASE_SHIELD" || n=="E_GROUND_BASE_SHIELD_SMALL" ||
           n=="E_GROUND_TURBOLASER_TOWER" || n=="EMPIRE_GROUND_MINING_FACILITY" ||
           n=="EMPIRE_GROUND_SHUTTER_SHIELD";
}
std::wstring Damage(Object* p,int count,bool spareLast,Dice& roll) {
    std::wstring names;
    if (!rules.Destruction) return names;
    for (int k=0;k<count;++k) {
        std::vector<Object*> targets;
        auto& buildings=Buildings(p);
        if (spareLast && buildings.Count()<=1) break;
        for (int j=0;j<buildings.Count();++j)
            if (Destructible(buildings[j],p->OwnerIndex)) targets.push_back(buildings[j]);
        if (targets.empty()) break;
        auto* victim=targets[roll(int(targets.size()))];
        auto name=Display(victim);
        if (!leaf::Set_Sub_150_Object_Value(p->PlanetaryData,victim,p,-1)) break;
        if (auto* production=p->Get_Interface(6))
            leaf::Reevaluate_Ground_Production_UT(production,p,Field<unsigned>(p->PlanetaryData,0x130));
        if (!names.empty()) names+=L", ";
        names+=name;
    }
    return names;
}
std::wstring Apply_Incident(Object* p,State& s,Incident event,Dice& roll) {
    switch (event) {
    case Incident::Strike: return L"Workers on strike for one day";
    case Incident::Theft: return L"Supplies stolen. Next payment lost";
    case Incident::Sabotage: return L"Sabotage halts production for two days";
    case Incident::Destroy:
    case Incident::Coordinated: {
        const bool two=event==Incident::Coordinated;
        auto damage=Damage(p,two ? 2 : 1,two,roll);
        if (!damage.empty()) return L"Destroyed " + damage;
        s.Strike=2;
        return L"Sabotage halts production for two days";
    }
    default: return {};
    }
}

void Notify(const std::wstring& message) {
    auto* bar=ui::Peek_Command_Bar();
    if (!bar || message.empty()) return;
    game_stl::WString text{};
    text.Capacity=7;
    leaf::Assign_Wide_Text_TC(&text,message.c_str(),message.size());
    const float color[]{1.f,.74f,.36f,1.f};
    leaf::Queue_Text_Message_TI(bar,&text,color,1,nullptr);
    game_stl::Tidy(&text);
}
Player* Recipient(Dice& roll) {
    Player* neutral=static_cast<Player*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
    Player *rebel=nullptr,*crime=nullptr;
    auto** entries=*::players::Primary_Field<Player**,0x20>();
    const int count=*::players::Primary_Field<int,0x28>();
    for (int i=0;i<count;++i) {
        auto* other=entries[i];
        if (!other || !Field<unsigned char>(other,0x180)) continue;
        if (other->Kind()=="REBEL") rebel=other;
        if (other->Kind()=="UNDERWORLD") crime=other;
    }
    const int value=roll((rebel?60:0)+(neutral?30:0)+(crime?10:0));
    if (rebel && value<60) return rebel;
    if (neutral && value<(rebel?90:30)) return neutral;
    return crime;
}

bool Trace();
bool Revolt(Object* p,void* registry,Dice& roll) {
    auto* next=Recipient(roll);
    auto* behavior=p->Get_Interface(3);
    if (!next || !behavior || next->Id==p->OwnerIndex) return false;
    const int old=p->OwnerIndex;
    const int buildings=Buildings(p).Count();
    Damage(p,1+roll(2),false,roll);
    const int destroyed=buildings-Buildings(p).Count();
    leaf::Retreat_Surface_Objects_AAD(registry,p,old,0);
    leaf::Evacuate_Owner_Fleets_AAM(registry,p,old);
    auto* data=p->PlanetaryData;
    if (Field<int>(data,0x13c)==old) leaf::Update_Production_Owner_VX(behavior,p,0,nullptr);
    std::vector<Object*> survivors;
    for (int i=0;i<Buildings(p).Count();++i) {
        auto* b=Buildings(p)[i];
        if (Live(b) && b->OwnerIndex==old) survivors.push_back(b);
    }
    for (auto* b:survivors) leaf::Change_Object_Owner_ZH(b,next->Id,nullptr);
    Field<int>(data,0x124)=next->Id;
    leaf::Reset_Planet_Control_AAV(behavior,p,next->Id);
    if (p->OwnerIndex!=next->Id) return false;
    const char* militia=next->Kind()=="REBEL" ? "REBEL_INFANTRY_SQUAD" :
                        next->Kind()=="UNDERWORLD" ? "UNDERWORLD_MERC_SQUAD" : "PIRATE_SOLDIER_SQUAD";
    auto* type=leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0>(),militia);
    if (type && leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5d,-1))
        leaf::Create_Ground_Company_ZY(nullptr,type,p,next->Id);
    if (Trace()) std::fprintf(stderr,"Unrest transfer planet=%s destroyed=%d remaining=%d\n",
        Type(p->Type).data(),destroyed,Buildings(p).Count());
    return true;
}

// Move at most one spare patrol per day. A donor must stay stable without it.
// Only a normal, direct, friendly path qualifies. Never recall a fleet in transit.
bool Reinforce(Object* target,const std::vector<Object*>& worlds) {
    Object* best=nullptr;
    Object* origin=nullptr;
    int score=0;
    auto* paths=modes::Peek_Galactic_Pathfinder();
    if (!paths) return false;
    for (auto* p:worlds) {
        if (p==target || p->OwnerIndex!=target->OwnerIndex || !Eligible(p) ||
            !modes::Galactic_Pathfinder_Has_Keyed_Member(paths,p,target)) continue;
        auto state=Flags(p).Read();
        if (state.Level()>=40 || state.Occupied) continue;
        for (int i=0;i<Fleets(p).Count();++i) {
            auto* fleet=Fleets(p)[i];
            if (!Parked(fleet,p) || fleet->OwnerIndex!=p->OwnerIndex || fleet->FleetData->Saved_48 ||
                !leaf::Can_Follow_Fleet_Route_AAM(fleet,{p,target,target})) continue;
            Forces spare;
            Unit(spare,fleet,p->OwnerIndex,false);
            if (spare.Emperor || (spare.Heroes && Flags(target).Read().Level()<80)) continue;
            const int strength=int((1-spare.Orbit*spare.Command)*100)+spare.Heroes;
            if (strength<=score || Inspect(p,state,fleet).Change()>0) continue;
            score=strength;
            origin=p;
            best=fleet;
        }
    }
    if (!best) return false;
    game_stl::Vector<void*> path{};
    bool legal=leaf::Find_Fleet_Path_XA(nullptr,origin,target,best,Owner(best->OwnerIndex),&path);
    if (path.First) game_stl::Free_Storage(&path);
    if (!legal) return false;
    unsigned ids[]{unsigned(origin->Unknown50),unsigned(target->Unknown50)};
    game_stl::Vector<unsigned> stops{ids,ids+2,ids+2};
    return leaf::Send_Fleet_Along_Path_AAM(best,&stops);
}

constexpr const wchar_t* Stages[]{L"Order",L"Discontent",L"Civil unrest",L"Resistance",L"Insurgency",L"Uprising"};
bool Trace() {
    static const bool enabled=development::Background() && development::Environment("EAW_FORK_UNREST")=="1";
    return enabled;
}
}

void Configure() {
    mapReady=false;
    if (!Enabled()) return;
    rules={};
    wchar_t path[32768];
    auto length=GetModuleFileNameW(nullptr,path,DWORD(std::size(path)));
    if (!length || length>=std::size(path)) return;
    auto file=std::filesystem::path(path).parent_path()/L"ImperialUnrest.ini";
    auto handle=CreateFileW(file.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (handle!=INVALID_HANDLE_VALUE) {
        DWORD written;
        WriteFile(handle,Defaults,sizeof Defaults-1,&written,nullptr);
        CloseHandle(handle);
    }
    std::ifstream input(file);
    Read_Settings(input);
}

void Day(void* registry,void* const* planets,int count,unsigned cycle) {
    if (!Campaign() || !registry || !planets) return;
    // Filter_Objects_KX is scratch storage. Ownership, damage and story callbacks
    // can replace its contents, so finish the snapshot before changing any world.
    std::vector<Object*> worlds;
    for (int i=0;i<count;++i) {
        auto* p=static_cast<Object*>(planets[i]);
        if (Eligible(p)) worlds.push_back(p);
    }
    std::vector<Object*> lost;
    Object* priority=nullptr;
    int urgency=0;
    std::vector<std::wstring> warnings;
    for (auto* p:worlds) {
        if (!Eligible(p)) continue;
        Flags flags(p);
        const auto old=flags.Read();
        auto state=old;
        const auto f=Inspect(p,state);
        Dice roll{simulation::Random_State() ^ Key(p) ^ (cycle*0x9e3779b9u)};
        const auto result=Advance(state,rules,f,roll);
        const bool local=Local(p);
        auto message=Apply_Incident(p,state,result.Event,roll);
        if (result.Revolt) {
            if (rules.Defection && Revolt(p,registry,roll)) {
                lost.push_back(p);
                if (local) Notify(Display(p)+L" has revolted. Imperial forces are withdrawing.");
                if (Trace()) std::fprintf(stderr,"Unrest revolt planet=%s owner=%d\n",Type(p->Type).data(),p->OwnerIndex);
                continue;
            }
            state.Points=5000;
            state.Strike=2;
            message=L"Uprising halts production for two days";
        }
        flags.Write(old,state);
        if (Trace()) std::fprintf(stderr,"Unrest day=%u planet=%s before=%d after=%d pressure=%d orbit=%.3f ground=%d heroes=%d emperor=%d event=%d buildings=%d strike=%d deadline=%d penalty=%d\n",
            cycle,Type(p->Type).data(),old.Points,state.Points,f.Pressure,f.Orbit,f.Ground,f.Heroes,
            int(f.Emperor),int(result.Event),Buildings(p).Count(),state.Strike,state.Deadline,state.Penalty());
        if (local) {
            if (!message.empty()) Notify(Display(p)+L" - "+message);
            if (state.Deadline && !f.Suppressed())
                Notify(Display(p)+L" - Uprising in "+std::to_wstring(state.Deadline)+(state.Deadline==1 ? L" day" : L" days"));
            else if (old.Deadline && !state.Deadline) Notify(Display(p)+L" - Uprising averted");
            else if (Stage(state.Level())>Stage(old.Level()) && message.empty())
                warnings.push_back(Display(p)+L" - "+Stages[Stage(state.Level())]);
        } else if (rules.AI && !f.Suppressed() && state.Level()>=40 && f.Change()>=0) {
            const int score=state.Level()*1000+std::clamp(Field<int>(p->Type,0x7c8),0,999);
            if (score>urgency) { priority=p; urgency=score; }
        }
    }
    for (auto* p:lost) Neighbors(p,[](Object* other) {
        if (!Eligible(other)) return;
        Flags flags(other);
        auto s=flags.Read(), next=s;
        next.Spread=3;
        flags.Write(s,next);
    });
    if (Trace()) std::fflush(stderr);
    if (priority && Eligible(priority)) Reinforce(priority,worlds);
    if (!warnings.empty()) {
        auto text=warnings.front();
        if (warnings.size()>1) text+=L"  (+"+std::to_wstring(warnings.size()-1)+L" more)";
        Notify(text);
    }
}

void Ownership(void* planet) {
    if (!Campaign()) return;
    auto* p=static_cast<Object*>(planet);
    Flags flags(p);
    State next;
    if (Eligible(p)) next.Occupied=rules.ConquestDays;
    flags.Write(flags.Read(),next);
}

void Destroyed(void* planet) {
    if (!Campaign() || !rules.DeathStar || !modes::Peek_Galactic_Pathfinder()) return;
    auto* p=static_cast<Object*>(planet);
    auto& nodes=Graph();
    for (auto it=nodes.First;it!=nodes.Last;++it) {
        auto* other=*it ? (*it)->Planet : nullptr;
        if (other==p || !Eligible(other)) continue;
        Flags flags(other);
        auto old=flags.Read(), next=old;
        if (modes::Galactic_Pathfinder_Has_Keyed_Member(modes::Peek_Galactic_Pathfinder(),p,other)) next.Fear=3;
        else next.Outrage=3;
        flags.Write(old,next);
    }
}

void Presence(void* planet) {
    if (!Campaign()) return;
    auto* p=static_cast<Object*>(planet);
    if (!Eligible(p)) return;
    Flags flags(p);
    const auto old=flags.Read();
    if (!old.Pack() && !old.Effects()) return;
    // Presence is checked between fiscal ticks. Skip adjacency, economy and ship classification.
    Forces f;
    for (int i=0;i<Ground(p).Count() && !f.Emperor;++i) {
        auto* unit=Ground(p)[i];
        if (Live(unit) && unit->Unknown2B0==p) Unit(f,unit,p->OwnerIndex,true,0,true);
    }
    for (int i=0;i<Fleets(p).Count() && !f.Emperor;++i) {
        auto* fleet=Fleets(p)[i];
        if (Parked(fleet,p)) Unit(f,fleet,p->OwnerIndex,false,0,true);
    }
    if (f.Emperor) {
        flags.Write(old,{});
        if (Local(p) && old.Points>=4000) Notify(Display(p)+L" - The Emperor has restored order");
    }
}
float Income(void* planet,float value) {
    auto* p=static_cast<Object*>(planet);
    if (!Campaign() || value<=0 || !Eligible(p)) return value;
    const int penalty=Flags(p).Read().Penalty();
    return penalty ? value*(100-penalty)/100.f : value;
}
bool Striking(void* planet) {
    auto* p=static_cast<Object*>(planet);
    return Campaign() && Eligible(p) && Flags(p).Read().Strike>0;
}

void Begin_Map() { mapReady=false; }

void Map_Planet(void* planet,bool current,float* color) {
    auto* p=static_cast<Object*>(planet);
    if (!Campaign() || !Local(p) || !Eligible(p) || !Field<unsigned char>(p->PlanetaryData,0x2c9)) return;
    const State s=Flags(p).Read();
    const int stage=Stage(s.Level());
    constexpr float colors[][3]={{.35f,.89f,.62f},{1,.85f,.3f},{1,.6f,.21f},
                                 {1,.35f,.22f},{1,.15f,.13f},{1,.08f,.12f}};
    std::copy_n(colors[stage],3,color);
    if (s.Deadline && (GetTickCount64()/500)%2) color[1]=color[2]=.85f;
    if (!current) return;
    auto f=Inspect(p,s);
    selected.Planet=Display(p);
    selected.Level=s.Level();
    selected.Status=Stages[stage];
    wchar_t line[128];
    const int delta=f.Emperor ? -s.Points : std::max(-s.Points,f.Change());
    swprintf_s(line,L"%+.2f/day    Income -%d%%    Fear %.0f%%",delta/100.,s.Penalty(),
               f.Emperor ? 100. : 100*(1-f.Orbit*f.Command));
    selected.Detail=line;
    if (f.Emperor) selected.Forecast=L"Order enforced by the Emperor";
    else if (s.Deadline) selected.Forecast=f.Suppressed() ? L"Uprising held by orbital control" :
        L"Uprising in "+std::to_wstring(s.Deadline)+(s.Deadline==1 ? L" day" : L" days");
    else if (s.Strike) selected.Forecast=L"Production halted for "+std::to_wstring(s.Strike)+(s.Strike==1 ? L" day" : L" days");
    else {
        swprintf_s(line,L"Pressure %+d    Garrison -%d    Heroes -%d",std::max(f.Pressure,0),
                   std::min(f.Ground,10)+f.Buildings,f.Heroes);
        selected.Forecast=line;
    }
    mapReady=true;
}
const Report* Selection() {
    if (!mapReady || !Enabled()) return nullptr;
    mapReady=false; // Show only on frames in which the galactic map supplied a selection.
    return &selected;
}
}
