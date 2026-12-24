#include "game/application/development_session.hpp"
#include "game/profile/registry_profile.hpp"

#include <windows.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "core/hook.hpp"

namespace {

constexpr char kProfilesKey[] = "Software\\Petroglyph\\StarWars FOC\\Profiles";
constexpr DWORD kKeyAllAccessWow32 = 0xf023f;  // KEY_ALL_ACCESS | KEY_WOW64_32KEY (create)
constexpr DWORD kKeyReadWow32 = 0x20219;       // KEY_READ | KEY_WOW64_32KEY (open when wow flag set)
constexpr int kRegistryStringBytes = 0x400;
constexpr int kRegistryWideStringBytes = 0x800;

// Owned process state. Profiles are non-owning registrations; their lifetime
// must cover manager Load/Save, just as in the recovered implementation.
int& Current_Profile_Index() { static int index = 0; return index; }
int& Profile_Index_Override() { static int index = 0; return index; }
std::vector<RegistryProfileClass*>& Profile_List() {
    static std::vector<RegistryProfileClass*> profiles;
    return profiles;
}
std::string& Empty_Section_Name() { static std::string name; return name; }

class Scoped_Key {
public:
    void* value = nullptr;
    ~Scoped_Key() { profile_registry::Close_Key(&value); }
    Scoped_Key() = default;
    Scoped_Key(const Scoped_Key&) = delete;
    Scoped_Key& operator=(const Scoped_Key&) = delete;
};

}  // namespace

namespace profile_registry {

void** Open_Key(void** key, const char* subkey, char create, unsigned char current_user,
                char wow64_32) {
    *key = nullptr;
    if (subkey == nullptr) return key;

    const auto session_key=engine::development::Registry_Key(subkey,current_user!=0);subkey=session_key.c_str();

    // current_user == 0 selects HKLM, otherwise HKCU. The arithmetic mirrors the
    // original (value ^ 1) - 0x7fffffff, which yields the sign-extended root keys.
    const HKEY root = reinterpret_cast<HKEY>(
        static_cast<ULONG_PTR>(current_user ^ 1) - 0x7fffffffULL);
    const REGSAM desired = wow64_32 != '\0' ? kKeyReadWow32 : kKeyAllAccessWow32;

    if (RegOpenKeyExA(root, subkey, 0, desired, reinterpret_cast<PHKEY>(key)) != ERROR_SUCCESS &&
        create != '\0') {
        // Quirk kept: the create uses KEY_ALL_ACCESS even when the wow flag is set,
        // and its result is ignored.
        RegCreateKeyExA(root, subkey, 0, nullptr, 0, kKeyAllAccessWow32, nullptr,
                        reinterpret_cast<PHKEY>(key), nullptr);
    }
    return key;
}

void Close_Key(void** key) {
    if (*key != nullptr) {
        RegCloseKey(static_cast<HKEY>(*key));
        *key = nullptr;
    }
}

std::uint32_t Read_Dword(void** key, const char* name, std::uint32_t def) {
    DWORD size = 4;
    DWORD value = def;
    if (*key != nullptr) {
        RegQueryValueExA(static_cast<HKEY>(*key), name, nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(&value), &size);
    }
    return value;
}

void Write_Dword(void** key, const char* name, std::uint32_t value) {
    if (*key != nullptr) {
        DWORD data = value;
        RegSetValueExA(static_cast<HKEY>(*key), name, 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&data), 4);
    }
}

// Stored as a DWORD; any nonzero value reads back as true.
bool Read_Bool(void** key, const char* name, unsigned char def) {
    DWORD size = 4;
    DWORD value = def;
    if (*key != nullptr) {
        RegQueryValueExA(static_cast<HKEY>(*key), name, nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(&value), &size);
    }
    return value != 0;
}

// Stored as a DWORD holding the low byte of `value`.
void Write_Bool(void** key, const char* name, unsigned int value) {
    if (*key != nullptr) {
        DWORD data = value & 0xff;
        RegSetValueExA(static_cast<HKEY>(*key), name, 0, REG_DWORD,
                       reinterpret_cast<const BYTE*>(&data), 4);
    }
}

// Quirk kept: `def` is copied into `out` first, but the query result (or "" when
// the key is null or the value is missing) always overwrites it.
void Read_Narrow_String(void** key, const char* name, std::string& out, const std::string* def) {
    char buffer[kRegistryStringBytes];
    buffer[0] = '\0';
    if (def != nullptr && &out != def) out.assign(def->data(), def->size());
    DWORD size = kRegistryStringBytes;
    if (*key != nullptr) {
        RegQueryValueExA(static_cast<HKEY>(*key), name, nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(buffer), &size);
    }
    out.assign(buffer);
}

// Quirk kept: unlike the narrow reader, a missing value leaves `out` as it was
// (after the default copy).
void Read_Wide_String(void** key, const char* name, std::wstring& out, const std::wstring* def) {
    wchar_t buffer[kRegistryWideStringBytes / sizeof(wchar_t)];
    buffer[0] = L'\0';
    if (def != nullptr && &out != def) out.assign(def->data(), def->size());
    DWORD size = kRegistryWideStringBytes;
    if (*key != nullptr) {
        RegQueryValueExA(static_cast<HKEY>(*key), name, nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(buffer), &size);
        if (buffer[0] != L'\0') out.assign(buffer);
    }
}

// REG_SZ including the terminating NUL.
void Write_Narrow_String(void** key, const char* name, const std::string& value) {
    if (*key != nullptr) {
        const char* data = value.c_str();
        const DWORD length = static_cast<DWORD>(std::strlen(data));
        RegSetValueExA(static_cast<HKEY>(*key), name, 0, REG_SZ,
                       reinterpret_cast<const BYTE*>(data), length + 1);
    }
}

void Write_Wide_String(void** key, const char* name, const void* string_object) {
    if (*key != nullptr) {
        const auto* object = static_cast<const unsigned char*>(string_object);
        const std::uint64_t capacity = *reinterpret_cast<const std::uint64_t*>(object + 0x18);
        const std::uint64_t size = *reinterpret_cast<const std::uint64_t*>(object + 0x10);
        const unsigned char* data =
            capacity > 7 ? *reinterpret_cast<const unsigned char* const*>(object) : object;
        // Byte count is (size * 2 + 2) computed in int, as in the original.
        const int bytes = static_cast<int>(size) * 2 + 2;
        RegSetValueExA(static_cast<HKEY>(*key), name, 0, REG_BINARY, data, bytes);
    }
}

void Set_Profile_Index_Override(int index) noexcept { Profile_Index_Override() = index; }

RegistryProfileClass& Manager() noexcept {
    static RegistryProfileClass manager;
    return manager;
}

int Active_Profile_Index() noexcept {
    const int override_index = Profile_Index_Override();
    return override_index != 0 ? override_index : Current_Profile_Index();
}

void Register_Profile(void* unused_owner, RegistryProfileClass* profile) {
    (void)unused_owner;
    auto& list = Profile_List();
    if (std::find(list.begin(), list.end(), profile) != list.end()) return;
    if (list.size() == list.capacity()) {
        list.reserve(list.capacity() + std::max<std::size_t>(list.capacity() / 10, 10));
    }
    list.push_back(profile);
}

// The old initializer and exit entries use the same owned storage as native
// callers. Swapping releases allocations and leaves repeat cleanup safe.
void Release_Profile_List() { std::vector<RegistryProfileClass*>().swap(Profile_List()); }
int Initialize_Profile_List() {
    (void)Profile_List();
    return std::atexit(Release_Profile_List);
}
void Release_Empty_Section_Name() { std::string().swap(Empty_Section_Name()); }

}  // namespace profile_registry

REIMPL_REPLACE(0x14021f740, profile_registry::Open_Key);
REIMPL_REPLACE(0x14021f810, profile_registry::Close_Key);
REIMPL_REPLACE(0x14021f840, profile_registry::Read_Dword);
REIMPL_REPLACE(0x14021fb30, profile_registry::Write_Dword);
REIMPL_REPLACE(0x14021f890, profile_registry::Read_Bool);
REIMPL_REPLACE(0x14021fb70, profile_registry::Write_Bool);
REIMPL_REPLACE(0x14021f940, profile_registry::Read_Narrow_String);
REIMPL_REPLACE(0x14021fa10, profile_registry::Read_Wide_String);
REIMPL_REPLACE(0x14021fbf0, profile_registry::Write_Narrow_String);
REIMPL_REPLACE(0x14021fc40, profile_registry::Write_Wide_String);
REIMPL_REPLACE(0x14021f300, profile_registry::Register_Profile);
REIMPL_REPLACE(0x140014e90, profile_registry::Initialize_Profile_List);
REIMPL_REPLACE(0x1407ed970, profile_registry::Release_Profile_List);
REIMPL_REPLACE(0x1407ed9e0, profile_registry::Release_Empty_Section_Name);

std::string& RegistryProfileClass::Get_Section_Name() {
    return Empty_Section_Name();
}
REIMPL_METHOD(0x14021f5f0, RegistryProfileClass, Get_Section_Name);

void RegistryProfileClass::Profile_Key_Path(int index, std::string& key) {
    key = std::string("Software\\Petroglyph\\StarWars FOC\\Profiles\\Profile") + std::to_string(index);
}
REIMPL_METHOD(0x14021f540, RegistryProfileClass, Profile_Key_Path);

void RegistryProfileClass::Open_Current_Profile_Key(std::string& key) {
    Profile_Key_Path(profile_registry::Active_Profile_Index(), key);
    Scoped_Key existing;
    profile_registry::Open_Key(&existing.value, key.c_str(), 0, 1, 0);
    if (existing.value == nullptr) {
        Scoped_Key created;
        profile_registry::Open_Key(&created.value, key.c_str(), 1, 1, 0);
        Save();
    }
}
REIMPL_METHOD(0x14021f490, RegistryProfileClass, Open_Current_Profile_Key);

void RegistryProfileClass::Get_Section_Key(std::string& key) {
    Open_Current_Profile_Key(key);
    key += '\\';
    key += Get_Section_Name();
}
REIMPL_METHOD(0x14021f3b0, RegistryProfileClass, Get_Section_Key);

void RegistryProfileClass::Load() {
    Scoped_Key profiles;
    profile_registry::Open_Key(&profiles.value, kProfilesKey, 1, 1, 0);
    Current_Profile_Index() =
        static_cast<int>(profile_registry::Read_Dword(&profiles.value, "CurrentProfile", 0));

    std::string key;
    Profile_Key_Path(profile_registry::Active_Profile_Index(), key);
    Scoped_Key current;
    profile_registry::Open_Key(&current.value, key.c_str(), 0, 1, 0);
    if (current.value == nullptr) {
        Scoped_Key created;
        profile_registry::Open_Key(&created.value, key.c_str(), 1, 1, 0);
        Save();
    }
    profile_registry::Close_Key(&current.value);

    for (std::size_t i = 0; i < Profile_List().size(); ++i) Profile_List()[i]->Load();
}
REIMPL_METHOD(0x14021eef0, RegistryProfileClass, Load);

void RegistryProfileClass::Save() {
    Scoped_Key profiles;
    profile_registry::Open_Key(&profiles.value, kProfilesKey, 1, 1, 0);
    profile_registry::Write_Dword(&profiles.value, "CurrentProfile",
                                  static_cast<std::uint32_t>(Current_Profile_Index()));

    std::string key;
    Profile_Key_Path(profile_registry::Active_Profile_Index(), key);
    Scoped_Key profile;
    profile_registry::Open_Key(&profile.value, key.c_str(), 1, 1, 0);
    for (std::size_t i = 0; i < Profile_List().size(); ++i) Profile_List()[i]->Save();
}
REIMPL_METHOD(0x14021f120, RegistryProfileClass, Save);
