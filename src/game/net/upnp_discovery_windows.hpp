#pragma once
// Windows COM types are isolated here so the engine discovery interface does
// not export RPC macros into unrelated engine headers.
#include "game/net/upnp_discovery.hpp"
#include <windows.h>
#include <upnp.h>
namespace net {
struct UpnpDiscoveryApi {
    HRESULT (WINAPI* Create)(REFCLSID,LPUNKNOWN,DWORD,REFIID,LPVOID*);
    BSTR (WINAPI* AllocateString)(const OLECHAR*);
    void (WINAPI* FreeString)(BSTR);
    HRESULT (WINAPI* ClearVariant)(VARIANTARG*);
    void (WINAPI* Wait)(DWORD);
};
}
