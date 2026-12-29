#include "hyper_jump.hpp"
#include "game/application/development_session.hpp"
#include "game/datapack/dp_b/fleet_data_pack.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/events/queue.hpp"
#include "game/foundation/random_hash.hpp"
#include "hyper_jump_returns.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/modes/manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/profile/enhancements.hpp"
#include "game/simulation/random_state.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/ui/enhancements.hpp"
#include <bit>
#include <cstdio>
#include <unordered_set>
#include <vector>

namespace engine::hyper_jump {
namespace {
using Object = GameObjectClass;
struct Planet {
    char Pad[0xc0];
    DynamicVectorClass<Object*> Fleets;
    char Gap[0x1f0];
    std::uint8_t Destroyed, Revealed;
};
static_assert(offsetof(Planet,Destroyed)==0x2c8 && offsetof(Planet,Revealed)==0x2c9);
const Planet& World(Object* object) {
    return *reinterpret_cast<const Planet*>(object->PlanetaryData);
}
struct Type {
    char Pad[0xf8];
    game_stl::String Name;
    int Reserved;
    std::uint32_t Key;
    char Gap[0x20];
    game_stl::WString Display;
};
static_assert(offsetof(Planet,Fleets)==0xc0 && offsetof(Type,Key)==0x11c && offsetof(Type,Display)==0x140);

int Local() { return leaf::Current_Pointer_Field_4C(players::Primary_Field<void>()); }

bool Single_Player() {
    return !leaf_c::Kind_Is_1_2_Or_4(modes::Manager_Field<leaf_c::Kind18Object,0>());
}

void* Registry() {
    auto* mode = *modes::Manager_Field<char*,0x38>();
    if (!mode || mode != leaf::Find_Child_By_Id(modes::Manager_Field<void,0>(),0)) return nullptr;
    return *reinterpret_cast<void**>(mode + 0x18);
}

bool Live(Object* object) {
    return object && object->Type && !(object->Flags3A0 & 0x42);
}

std::wstring Name(Object* planet) {
    if (!World(planet).Revealed) return L"Uncharted planet";
    const auto* type = static_cast<Type*>(planet->Type);
    if (type->Display.Size) return type->Display.c_str();
    const char* text = type->Name.c_str();
    return {text, text + type->Name.Size};
}

bool Blocked(Object* fleet, Object* from, Object* to) {
    auto* player = leaf::Current_Pointer(players::Primary_Field<void>());
    if (!player || !Eligible(fleet,from,to)) return false;
    game_stl::Vector<void*> path{};
    const bool normal = leaf::Find_Fleet_Path_XA(nullptr,from,to,fleet,player,&path);
    if (path.First) game_stl::Free_Storage(&path);
    return !normal;
}

// The first orbital icon can represent several parked fleets. Snapshot them
// together, including nested squadrons and transports, for one shared roll.
struct Group {
    std::vector<Object*> Fleets, Members;
    std::unordered_set<Object*> Seen;
    std::uint32_t Roster = 2166136261u;

    bool Collect(Object* unit, int owner) {
        if (!Live(unit) || unit->OwnerIndex != owner || !Seen.insert(unit).second) return false;
        Roster = (Roster ^ static_cast<unsigned>(unit->Unknown50)) * 16777619u;
        if (unit->FleetData) {
            auto& members = unit->FleetData->Objects;
            for (int i=0; i<members.Count(); ++i) {
                if (!members[i] || members[i]->Unknown2B0 != unit || !Collect(members[i],owner)) return false;
            }
        }
        if (auto* cargo = ::gameobject::Get_Transport_Objects(unit)) {
            for (int i=0; i<cargo->Count(); ++i) {
                auto* passenger = static_cast<Object*>((*cargo)[i]);
                if (!passenger || passenger->Unknown2B0 != unit || !Collect(passenger,owner)) return false;
            }
        }
        Members.push_back(unit); // Children must be released before their carrier.
        return true;
    }

    bool Resolve(Object* fleet, Object* from, Object* to) {
        if (!Blocked(fleet,from,to)) return false;
        const auto& parked = World(from).Fleets;
        for (int i=0; i<parked.Count(); ++i) {
            auto* other = parked[i];
            if (!Live(other) || other->OwnerIndex != fleet->OwnerIndex || !other->FleetData) continue;
            if (other != fleet && (fleet->FleetData->Saved_48 || other->FleetData->Saved_48)) continue;
            if (other != fleet && !Eligible(other,from,to)) return false;
            if (!Collect(other,fleet->OwnerIndex)) return false;
            Fleets.push_back(other);
        }
        return Seen.contains(fleet);
    }
};

void Notify(const std::wstring& message) {
    auto* bar = ui::Peek_Command_Bar();
    if (!bar) return;
    game_stl::WString text{};
    text.Capacity = 7;
    leaf::Assign_Wide_Text_TC(&text,message.c_str(),message.size());
    const float gold[]{1.f,.81f,.47f,1.f};
    leaf::Queue_Text_Message_TI(bar,&text,gold,0,nullptr);
    game_stl::Tidy(&text);
}

bool Roll(int percent) {
    return foundation::random_integer(simulation::Random_State_Field<std::uint32_t>(),0,99) < percent;
}

// Story flags are scoped to one campaign and already serialized in chunk 0x1c.
// Use the native type name CRC, never an object ID or pointer from a prior run.
void Remember(Type* type, int owner, int chance) {
    char key[32];
    Hero_Flag(key,owner,type->Key);
    leaf::Set_Story_Flag_QB(key,Pending_Hero(chance));
    if (development::Background())
        std::fprintf(stderr,"Hyper jump pending hero=%s owner=%d\n",type->Name.c_str(),owner);
}

void Lose(Group& group, int chance) {
    for (auto* unit : group.Members) {
        if (!Live(unit)) continue;
        if (::gameobject::Has_Type_Flags_13_14(unit)) {
            auto* type = static_cast<Type*>(leaf::Hero_Return_Type_ZI(unit));
            // A standalone mod hero may have no company or squadron entry.
            if (!type) type = static_cast<Type*>(unit->Type);
            Remember(type,unit->OwnerIndex,chance);
            leaf::Hero_Lost_In_Jump_ZI(unit);
        }
        leaf::Destroy_Object_ZI(unit,1);
    }
}
}

bool Enabled() {
    return enhancements::Enabled(enhancements::Feature::Hyper_Jumping) && Single_Player();
}

bool Eligible(void* object, void* origin, void* destination, bool orbitalSlot) {
    auto* fleet = static_cast<Object*>(object);
    auto* from = static_cast<Object*>(origin);
    auto* to = static_cast<Object*>(destination);
    if (!Enabled() || !Live(fleet) || !Live(from) || !Live(to) || from == to ||
        !from->PlanetaryData || !to->PlanetaryData || fleet->OwnerIndex != Local() ||
        !leaf::Can_Follow_Fleet_Route_AAM(fleet,{from,to,to}) ||
        fleet->FleetData->Saved_50 || fleet->FleetData->Objects.Count() <= 0) return false;
    auto* registry = Registry();
    if (!registry || fleet->Mode != registry || from->Mode != registry || to->Mode != registry) return false;
    // A pickable world behind hostile lines may be outside the revealed
    // lane network. Don't change its reveal state or disclose its identity.
    if ((orbitalSlot && !World(to).Revealed) || !World(from).Revealed ||
        World(from).Destroyed || World(to).Destroyed ||
        leaf::Check_Enabled_Plots_QE(*modes::Manager_Field<char*,0x38>()+0xa0,to,nullptr)) return false;
    auto* behavior = fleet->Get_Interface(4);
    return behavior && leaf::Containment_Can_Leave_CI(behavior);
}

bool Try_Drop(void* object, void* origin, void* destination) {
    if (!Enabled() || ui::enhancements::Is_Open()) return false;
    auto* fleet = static_cast<Object*>(object);
    auto* from = static_cast<Object*>(origin);
    auto* to = static_cast<Object*>(destination);
    Group group;
    if (!group.Resolve(fleet,from,to)) return false;
    ui::enhancements::Ask_Jump({fleet->Unknown50,from->Unknown50,to->Unknown50,Local(),
                                group.Roster,Read_Odds(),Name(from),Name(to)});
    return true;
}

void Confirm(const Offer& offer) {
    if (!Enabled() || !Registry() || Local() != offer.Owner) return;
    auto* event = new FleetManagementEventClass;
    event->Operation = Operation;
    event->Unknown_0x48 = offer.Fleet;
    event->Unknown_0x50 = offer.Origin;
    event->Unknown_0x54 = offer.Destination;
    event->Unknown_0x4c = offer.Chances.Loss | (offer.Chances.Hero << 8);
    event->Unknown_0x58 = std::bit_cast<int>(offer.Roster);
    event->Unknown_0x5c = 0;
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}

void Execute(int player, int fleetId, int origin, int destination, int odds, std::uint32_t roster) {
    if (!Enabled() || Local() != player || odds < 0 || (odds & 255) > 100 || (odds >> 8) > 100) return;
    auto* registry = Registry();
    if (!registry) return;
    auto* fleet = static_cast<Object*>(collision::Find_Object_By_Id(registry,fleetId));
    auto* from = static_cast<Object*>(leaf::Resolve_Fleet_Planet_AAM(registry,origin));
    auto* to = static_cast<Object*>(leaf::Resolve_Fleet_Planet_AAM(registry,destination));
    Group group;
    if (!group.Resolve(fleet,from,to) || group.Roster != roster) {
        Notify(L"Hyper jump cancelled. The fleet or route changed.");
        return;
    }
    const bool lost = Roll(odds & 255);
    if (lost) {
        Lose(group,odds >> 8);
        Notify(L"Hyper jump failed. Fleet lost en route to " + Name(to) + L".");
    }
    else {
        std::uint32_t stops[]{unsigned(origin),unsigned(destination)};
        game_stl::Vector<std::uint32_t> path{stops,stops+2,stops+2};
        bool sent = true;
        for (auto* ship : group.Fleets) sent &= leaf::Send_Fleet_Along_Path_AAM(ship,&path);
        Notify(sent ? L"Hyper jump successful. Bound for " + Name(to) + L"."
                    : L"Some ships could not enter hyperspace.");
    }
    if (development::Background())
        std::fprintf(stderr,"Hyper jump fleet=%d from=%d to=%d lost=%d members=%zu\n",
                     fleetId,origin,destination,int(lost),group.Members.size());
}

void On_Conquest(void* planet, int owner) {
    if (!Enabled() || owner != Local()) return;
    auto* behavior = static_cast<Object*>(planet)->Get_Interface(3);
    if (!behavior) return;
    auto& flags = ::story::Get();
    ::story::Operation guard(&flags);
    auto roll = [&](int chance) {
        const bool returned = Roll(chance);
        if (development::Background())
            std::fprintf(stderr,"Hyper jump hero roll planet=%s chance=%d returned=%d\n",
                         static_cast<Type*>(static_cast<Object*>(planet)->Type)->Name.c_str(),chance,int(returned));
        return returned;
    };
    Release_Heroes(flags,owner,roll,[&](std::uint32_t key) {
        auto* type = foundation::Find_Type_Directory_Key(foundation::Type_Directory_Data(),key);
        if (!type) return false;
        if (development::Background())
            std::fprintf(stderr,"Hyper jump hero return scheduled owner=%d type=%08x\n",owner,key);
        // Reuse the planet's ordinary return queue, due on its next update.
        reimpl::original<void(*)(void*,float,void*,int,int)>(0x1403fe0a0)(behavior,0.f,type,owner,-1);
        return true;
    });
}
}
