#pragma once
// RegistryProfileClass: profiles stored under HKCU\Software\Petroglyph\StarWars
// FOC\Profiles. An engine-owned list stores non-owning profile pointers.
// Vtable 0x1408024b8 has three
// slots (Load, Save, Get_Section_Name) and no virtual destructor; the class has
// no data members, so derived classes start their fields at +0x08.
#include <cstddef>
#include <cstdint>
#include <string>

class RegistryProfileClass;

namespace profile_registry {

// Registry primitives. `key` is the address of an HKEY variable; the original
// takes an HKEY* (same ABI as void**). A null key makes reads return the
// default and writes do nothing.
void** Open_Key(void** key, const char* subkey, char create, unsigned char current_user,
                char wow64_32);
void Close_Key(void** key);
std::uint32_t Read_Dword(void** key, const char* name, std::uint32_t def);
void Write_Dword(void** key, const char* name, std::uint32_t value);
bool Read_Bool(void** key, const char* name, unsigned char def);
void Write_Bool(void** key, const char* name, unsigned int value);
void Read_Narrow_String(void** key, const char* name, std::string& out, const std::string* def);
void Read_Wide_String(void** key, const char* name, std::wstring& out, const std::wstring* def);
void Write_Narrow_String(void** key, const char* name, const std::string& value);
// Writes the value as REG_BINARY of (size * 2 + 2) bytes from the string
// object's buffer. The buffer is the heap pointer when capacity > 7, otherwise
// the object's inline storage. Used on a narrow std::string too (see the
// PlayerProfileClass Save quirk); hence the raw object pointer.
void Write_Wide_String(void** key, const char* name, const void* string_object);

// Adds a profile to the global list unless already present. The first argument
// is ignored by the original; its callers pass the profile twice.
void Register_Profile(void* unused_owner, RegistryProfileClass* profile);
// Shared startup manager with compiler-owned lifetime and vtable.
RegistryProfileClass& Manager() noexcept;
void Set_Profile_Index_Override(int index) noexcept;
int Active_Profile_Index() noexcept;

}  // namespace profile_registry

class RegistryProfileClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408024b8;

    // Slot 0. Reads the current profile index, creates the profile key if
    // missing (calling Save), then Loads every registered profile.
    virtual void Load();
    // Slot 1. Writes the current profile index, then Saves every profile
    // under the active profile key.
    virtual void Save();
    // Slot 2. Subkey name under the profile key; returns a static std::string
    // owned by the engine (empty for this base class).
    virtual std::string& Get_Section_Name();

    // Non-virtual helpers, all named by what they do.
    // Writes "<profile key>\<Get_Section_Name()>" into `key`.
    void Get_Section_Key(std::string& key);
    // Writes the active profile key into `key`; creates it and calls Save if missing.
    void Open_Current_Profile_Key(std::string& key);
    // Writes "Software\Petroglyph\StarWars FOC\Profiles\Profile<index>" into `key`.
    // The `this` argument is unused by the original.
    void Profile_Key_Path(int index, std::string& key);
};
static_assert(sizeof(RegistryProfileClass) == 8);
