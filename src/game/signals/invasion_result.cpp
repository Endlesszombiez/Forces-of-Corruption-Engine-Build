#include "invasion_result.hpp"
#include "game/production/construction_record.hpp"
#include "game/events/fleet_runtime.hpp"
#include <cstring>
namespace engine::signals {
namespace {
struct Type_Link {std::uintptr_t Reserved;const void* Parent;};
struct Methods {const void*(*Descriptor)(void*);void*(*Delete)(void*,std::uint32_t) noexcept;};
// Both original 16-byte payloads use the same deleting destructor29b960.
const Methods table{Invasion_Result_Descriptor,events::Delete_Fleet_Result};
}
const void* Invasion_Result_Type() noexcept {static const Type_Link type{0,engine::production::Signal_Data_Type()};return &type;}
const void* Invasion_Result_Descriptor(void*) noexcept {return Invasion_Result_Type();}
void Install_Invasion_Result(void* p) noexcept {const void* methods=&table;std::memcpy(p,&methods,sizeof methods);}
}
