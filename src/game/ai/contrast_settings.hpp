#pragma once
#include "game/foundation/identity_map.hpp"
#include <cstddef>
namespace engine::ai {
// Shared original b396a0..b396ef storage. Bounds remain double bits for ZW's ABI.
struct Contrast_State {
 std::uint64_t MinimumBits{},MaximumBits{};
 foundation::IdentityMap Map{};
};
static_assert(offsetof(Contrast_State,Map)==0x10 && sizeof(Contrast_State)==0x50);
Contrast_State& Global_Contrast();
void Initialize_Global_Contrast();
void Shutdown_Global_Contrast();
std::uintptr_t Clear_Global_Contrast();
template<class T,std::uintptr_t Address>T* Contrast_Field(){
 static_assert(Address>=0x140b396a0 && Address<0x140b396f0);
 return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Global_Contrast())+Address-0x140b396a0);
}
// Reads authored fields. Missing/invalid fields fail; partial map updates remain.
bool Read_Contrast_Settings(void* map,void* script,double* minimum,double* maximum);
}
