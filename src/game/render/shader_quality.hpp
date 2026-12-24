#pragma once
#include <cstdint>
namespace engine::graphics {
struct Shader_Quality_State {
    std::int32_t Current=3;
    std::int32_t Pending=-1;
};
Shader_Quality_State& Shader_Quality_Settings() noexcept;
std::int32_t Shader_Quality() noexcept;
std::uint32_t Shader_Capability_Level_For(std::uint16_t version) noexcept;
std::uint32_t Shader_Capability_Level() noexcept;
void Request_Shader_Quality(std::int32_t requested) noexcept;
// Explicit storage overload also supports independently owned caller transactions.
// Commit both values before the actual effect reload, then clear both pending
// fields after it returns, including on HRESULT failure. -1 is the no-request
// sentinel. Returns the signed32-bit HRESULT from the actual reload.
std::int32_t Apply_Pending_Effect_Quality(std::int32_t& water_current,std::int32_t& water_pending) noexcept;

// Water quality retains the original initial value2 and no-request sentinel.
Shader_Quality_State& Water_Quality_Settings() noexcept;
std::int32_t Water_Quality() noexcept;
std::int32_t Apply_Pending_Owned_Effect_Quality() noexcept;
// These two functions retain the original unwritten-stack capability boundary.
void Request_Water_Quality(std::int32_t);
std::int32_t Held_Water_Capability_Level();
namespace quality_detail {
template<class T> class Borrow_Field {
    T& Field;T Saved;
public:
    Borrow_Field(T& field,T value):Field(field),Saved(field){Field=value;}
    ~Borrow_Field(){Field=Saved;}
    Borrow_Field(const Borrow_Field&)=delete;
    Borrow_Field& operator=(const Borrow_Field&)=delete;
};
// The held setter has no calls/callbacks. Keep its native state publication
// separate from the borrowed image slots, restoring both slots after the call.
template<class F> void Borrow_Request(std::int32_t& native_pending,std::uint16_t native_device,
    std::int32_t& image_pending,std::uint16_t& image_device,F boundary){
    Borrow_Field pending(image_pending,native_pending);
    Borrow_Field device(image_device,native_device);
    boundary();native_pending=image_pending;
}
template<class F> std::int32_t Borrow_Capability(std::uint16_t native_device,std::uint16_t& image_device,F boundary){
    Borrow_Field device(image_device,native_device);return boundary();
}
}
}
