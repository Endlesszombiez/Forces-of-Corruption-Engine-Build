#include "game/events/fleet_runtime.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/memory.hpp"
namespace {
struct Type {std::uint64_t Reserved;const void* Parent;};
struct Table {const void*(*Descriptor)(void*);void*(*Delete)(void*,std::uint32_t) noexcept;};
const void* Descriptor(void*){return events::Fleet_Result_Type();}
const Table methods{Descriptor,events::Delete_Fleet_Result};
}
const void* events::Fleet_Result_Type() noexcept{static const Type type{0,engine::production::Signal_Data_Type()};return &type;}
void events::Install_Fleet_Result(void* p) noexcept{*static_cast<const Table**>(p)=&methods;}
void* events::Delete_Fleet_Result(void* p,std::uint32_t flags) noexcept{engine::production::Install_Signal_Data_Table(p);if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
std::uint32_t& events::Fleet_Name_Sequence() noexcept{static std::uint32_t value=0;return value;}
events::Fleet_Notification& events::Fleet_Changed_Callback() noexcept{static Fleet_Notification callback=nullptr;return callback;}

#include "game/events/ev_c/fleet_management_event.hpp"
#include <cstdlib>
#include <new>
namespace {
alignas(FleetManagementEventClass) unsigned char staticFleet[sizeof(FleetManagementEventClass)]{};
bool fleetLive=false,fleetExit=false;
}
FleetManagementEventClass* events::Peek_Static_Fleet_Event() noexcept {return fleetLive?reinterpret_cast<FleetManagementEventClass*>(staticFleet):nullptr;}
void events::Shutdown_Static_Fleet_Event() noexcept {if(fleetLive){reinterpret_cast<FleetManagementEventClass*>(staticFleet)->~FleetManagementEventClass();fleetLive=false;}}
std::int32_t events::Initialize_Static_Fleet_Event(){if(fleetLive)return 0;::new(staticFleet)FleetManagementEventClass();fleetLive=true;if(!fleetExit){const auto error=std::atexit(Shutdown_Static_Fleet_Event);if(error){Shutdown_Static_Fleet_Event();return error;}fleetExit=true;}return 0;}

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/modes/mode_vectors.hpp"
namespace {
struct Landing_Ids {
 DynamicVectorClass<std::int32_t> Value{};
 Landing_Ids(){Value.IsAllocated=-1;engine::modes::Install_Vector_Table(&Value,engine::modes::Vector_Kind::Indices);}
 ~Landing_Ids(){foundation::free_dynamic_vector_storage(&Value);}
};
Landing_Ids& Landing_State(){static Landing_Ids state;return state;}
}
DynamicVectorClass<std::int32_t>* events::Pending_Landing_Unit_Ids() noexcept{return &Landing_State().Value;}
void events::Clear_Pending_Landing_Unit_Ids(){foundation::free_dynamic_vector_storage(Pending_Landing_Unit_Ids());}

bool events::Land_Company(void* transport, void* unit, void* planet, void* fleet, Release_Company release) {
    if (!transport || !unit || !planet || (fleet && !release) ||
        static_cast<GameObjectClass*>(unit)->Unknown2B0 != fleet) return false;
    // The story callback inside Attach_Unowned_Object_WI can start an
    // invasion synchronously. Install the ID first, then withdraw it on failure.
    const std::int32_t id = static_cast<GameObjectClass*>(unit)->Unknown50;
    leaf::Append_Global_Dword_Vector_OA(nullptr, 0);
    leaf::Append_Global_Dword_Vector_OA(&id, 1);
    try {
        if (leaf::Attach_Company_WI(transport, unit, planet, fleet, release)) return true;
    } catch (...) {
        Clear_Pending_Landing_Unit_Ids();
        throw;
    }
    Clear_Pending_Landing_Unit_Ids();
    return false;
}
