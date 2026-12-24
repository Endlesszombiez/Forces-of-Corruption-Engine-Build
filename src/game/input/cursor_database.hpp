#pragma once
#include "game/render/atlas_index.hpp"
#include <string>
#include <vector>
namespace engine::input {
struct Cursor_Definition {
 std::string Name;std::uint32_t Crc=0,Padding=0;std::string Texture;
 std::int32_t Hot_X=0,Hot_Y=0,Delay=1,Padding54=0;
};
static_assert(sizeof(Cursor_Definition)==0x58 && offsetof(Cursor_Definition,Texture)==0x28 && offsetof(Cursor_Definition,Delay)==0x50);
struct Cursor_File {std::uint32_t Crc;std::string Name;std::uint64_t Time;};
struct Cursor_Database {
 bool Loaded=false;std::string Filename;
 std::vector<Cursor_Definition,atlas::Allocator<Cursor_Definition>> Entries;
 std::vector<Cursor_File,atlas::Allocator<Cursor_File>> Files;
 // Preserve the recovered lookup/vector-count gate for duplicate CRC entries.
 std::size_t Count()const noexcept;
 void Clear()noexcept;
 void Swap(Cursor_Database&)noexcept;
};
Cursor_Database& Mouse_Database();
const std::string& Mouse_Database_Filename();
// Strong publication guarantee. Missing listed files skip; malformed present XML
// fails without replacing the last valid database. Load appends; Reload replaces.
bool Load_Cursor_Database(Cursor_Database&,const std::string&);
bool Reload_Cursor_Database(Cursor_Database&,void* manager);
void Parse_Cursor_Definition(Cursor_Definition&,void* cursor);
void Configure_Cursor_Mode(void*,const char*,const char*,std::int32_t,std::int32_t,std::int32_t);
// Configuration string allocation stages all changed records before publication.
bool Apply_Cursor_Database(const Cursor_Database&,void*);
void Initialize_Configured_Cursors(const Cursor_Database&,void*);
}
