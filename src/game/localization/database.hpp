#pragma once
#include "game/localization/language.hpp"
#include <cstddef>
#include <map>
#include <string_view>
namespace localization {
struct Record {std::uint32_t Index,Key,WideLength,NarrowLength;};
// MSVC release layout matches recovered text arrays and override tree.
// Array allocations retain the 8-byte count cookie expected by old cleanup.
struct Database {
    // The recovered loaded byte stays at+0; its padding carries an unsorted flag.
    std::uint8_t Loaded=0,Unsorted=0;
    std::uint16_t Reserved=0;
    std::uint32_t Count=0;
    Record* Records=nullptr;
    std::wstring* Wide=nullptr;
    std::string* Narrow=nullptr;
    std::map<std::uint32_t,std::wstring> Overrides;
    Database()=default;
    Database(const Database&)=delete;
    Database& operator=(const Database&)=delete;
    ~Database();
};
static_assert(sizeof(Record)==0x10);
static_assert(sizeof(Database)==0x30 && offsetof(Database,Overrides)==0x20);
static_assert(offsetof(Database,Wide)==0x10 && offsetof(Database,Narrow)==0x18);
void Clear_Arrays(Database&) noexcept;
bool Load_Path(Database&,const std::string& path);
bool Load_Localized(Database&,const std::string& base,int language);
const Record* Find_Record(const Database&,std::uint32_t key) noexcept;
std::wstring* Find(Database*,std::uint32_t key,bool* found=nullptr);
void Set(Database&,std::uint32_t key,const std::wstring& text);
std::wstring* Find_Name(Database*,const char* name);
// Hash the NUL-terminated prefix; missing fallback converts the full counted value.
std::wstring* Find_Name_Value(Database*,std::string_view,bool add_missing);
Database& Master_Text();
Database& Credits_Text();
std::uint32_t Row_Count(const void*) noexcept;
std::wstring* Wide_Row(Database&,std::uint32_t) noexcept;
std::string* Narrow_Row(Database&,std::uint32_t) noexcept;
template<class T>T* Credits_As(){return reinterpret_cast<T*>(&Credits_Text());}
template<class T>T* Master_As(){return reinterpret_cast<T*>(&Master_Text());}
bool Initialize_Master_Text(int requested);
bool Load_Configured_Master_Text();
bool Load_Configured_Credits_Text();
void Ensure_Mod_Labels();
bool Load_File(void*,std::int32_t language,const void* base);
}
