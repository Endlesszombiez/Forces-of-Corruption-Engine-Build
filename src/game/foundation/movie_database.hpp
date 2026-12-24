#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::resources {
inline constexpr char Movie_Filename[]="./Data/XML/Movies.xml";
struct Movie_Definition {
 game_stl::String Name;std::int32_t Start;std::uint8_t Padding24[4];
 game_stl::String File;game_stl::List Events[5];float Commandbar_Offset[2];
 void* Crawl;game_stl::String Crawl_Name;std::int32_t Crawl_Start,Crawl_End;
 std::uint8_t Credits,Overlay,Alpha,Pause,Clear_Music,Cannot_Skip,PaddingD6[2];
};
struct Movie_Node {foundation::StringTreeLinks Links;std::uint32_t Key,Padding;Movie_Definition* Value;};
struct Movie_Tree {foundation::StringTreeLinks* Head;std::uint64_t Size;};
struct Movie_Database {std::uint8_t Enabled,Padding[7];game_stl::String Filename;Movie_Tree Objects;};
static_assert(sizeof(Movie_Definition)==0xd8 && offsetof(Movie_Definition,Events)==0x48 && offsetof(Movie_Definition,Crawl)==0xa0 && offsetof(Movie_Definition,Credits)==0xd0);
static_assert(sizeof(Movie_Node)==0x30 && offsetof(Movie_Node,Value)==0x28);
static_assert(sizeof(Movie_Database)==0x38 && offsetof(Movie_Database,Objects)==0x28);
void* Construct_Movie_Definition(void*,void*);
void Destroy_Movie_Definition(void*) noexcept;
void Parse_Movie_Definition(void*,void*);
int Movie_Parse_Depth() noexcept;
void Construct_Movie_Database(Movie_Database&);
void Clear_Movie_Database(Movie_Database&) noexcept;
void Destroy_Movie_Database(Movie_Database&) noexcept;
Movie_Database& Movies();
void Shutdown_Movies() noexcept;
Movie_Definition* Find_Movie(Movie_Database&,const char*);
bool Load_Movies(Movie_Database&,const game_stl::String&);
}
