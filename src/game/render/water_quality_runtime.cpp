#include "shader_quality.hpp"
#include "display_enumeration.hpp"
// Win64 assembly preserves the original unwritten entry-stack threshold.
extern "C" void Native_Water_Quality_Request(std::int32_t, std::uint16_t, std::int32_t*);
extern "C" std::int32_t Native_Water_Quality_Capability(std::uint16_t);
namespace engine::graphics {
void Request_Water_Quality(std::int32_t requested){
    Native_Water_Quality_Request(requested,*Device_Info_Field<std::uint16_t,0xcc>(),&Water_Quality_Settings().Pending);
}
std::int32_t Held_Water_Capability_Level(){
    return Native_Water_Quality_Capability(*Device_Info_Field<std::uint16_t,0xcc>());
}
}
