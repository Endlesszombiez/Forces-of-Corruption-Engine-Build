#pragma once
#include <Windows.h>
#include <OleAuto.h>
#include <cstddef>
#include <string_view>
namespace engine::application
{
inline constexpr GUID Executable_Access_Id{
    0x9a5ea990, 0x3034, 0x4d6f, {0x91, 0x28, 0x01, 0xf3, 0xc6, 0x10, 0x22, 0xbc}};
struct Access_Verifier;
struct Access_Verifier_Vtable
{
    HRESULT(STDMETHODCALLTYPE *Query_Interface)(Access_Verifier *, REFIID, void **);
    ULONG(STDMETHODCALLTYPE *Add_Ref)(Access_Verifier *);
    ULONG(STDMETHODCALLTYPE *Release)(Access_Verifier *);
    void *Reserved[3]; // Unknown methods; not called by executable verification.
    HRESULT(STDMETHODCALLTYPE *Verify_Access)(Access_Verifier *, BSTR, BOOL *);
};
struct Access_Verifier
{
    const Access_Verifier_Vtable *Table;
};
static_assert(offsetof(Access_Verifier_Vtable, Verify_Access) == 0x30);
struct Executable_Access_Result
{
    bool Allowed = true, Invoked = false;
    HRESULT Result = S_OK;
    BOOL Has_Access = FALSE;
};
// Borrows a live verifier; preserves recovered UTF8 conversion and BSTR ABI.
Executable_Access_Result Query_Executable_Access(Access_Verifier &, std::string_view path);
// Uses real COM and Win32 APIs. Does not initialize COM on the caller's behalf.
Executable_Access_Result Verify_Executable_Access();
} // namespace engine::application
