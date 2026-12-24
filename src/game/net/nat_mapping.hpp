#pragma once
#include <windows.h>
#include <natupnp.h>
#include <cstdint>
#include <string>
#include <vector>
#include "game/io/dynamic_vector.hpp"
namespace net {
// First 0x50 bytes of the recovered NAT utility. Each tracked port has exactly
// one protocol and one optional retained mapping interface. Calls are serialized
// by the containing utility on the COM apartment that owns these interfaces.
struct NatMappingState {
    IStaticPortMappingCollection* Collection;
    DynamicVectorClass<IStaticPortMapping*> Mappings;
    DynamicVectorClass<std::uint32_t> Ports;
    DynamicVectorClass<std::wstring> Protocols;
};
static_assert(offsetof(NatMappingState,Mappings)==8);
static_assert(offsetof(NatMappingState,Ports)==0x20);
static_assert(offsetof(NatMappingState,Protocols)==0x38 && sizeof(NatMappingState)==0x50);
struct NatMappingApi {
    HRESULT (WINAPI* Create)(REFCLSID,LPUNKNOWN,DWORD,REFIID,LPVOID*);
    BSTR (WINAPI* AllocateString)(const OLECHAR*);
    void (WINAPI* FreeString)(BSTR);
    std::vector<std::wstring> (*Clients)();
};
const NatMappingApi& System_Nat_Mapping_Api();
bool Open_Nat_Mapping(void*,std::uint16_t,const std::wstring&,bool retried=false,
                      const NatMappingApi& = System_Nat_Mapping_Api());
bool Remove_Nat_Mapping(void*,std::uint16_t,const std::wstring&,
                        const NatMappingApi& = System_Nat_Mapping_Api());
// Try every pending removal. Failed records survive for retry, while all COM
// references are retired before the caller uninitializes the owning apartment.
bool Close_Nat_Mappings(void*,const NatMappingApi& = System_Nat_Mapping_Api());
}
