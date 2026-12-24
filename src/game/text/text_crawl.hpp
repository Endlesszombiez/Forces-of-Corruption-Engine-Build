#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::text {
struct Crawl_Vector {void* Table;game_stl::String* Data;std::int32_t Count;std::uint32_t Capacity;};
struct Crawl_Data {
 void* Table;std::uint32_t References;std::uint8_t PaddingC[4],Record[0x50];
 std::int32_t Language;std::uint8_t Padding64[4];Crawl_Vector Lines;
 game_stl::String Font;std::uint32_t ValuesA0[3];std::uint8_t Header,PaddingAD[3];Crawl_Vector HeaderLines;
 game_stl::String HeaderFont;std::uint32_t ValuesE8[3];std::uint8_t PaddingF4[4];
 game_stl::String Shader,TextureParameter,Model,Bone;std::uint32_t Values178[8];
};
struct Crawl_Node {foundation::StringTreeLinks Links;std::uint32_t Key,Padding;void* Value;};
struct Crawl_Tree {foundation::StringTreeLinks* Head;std::uint64_t Count;};
struct Text_Crawl {
 void* Table;std::uint32_t References;std::uint8_t PaddingC[4],Record[0x50];
 void* Render;void* Texture;void* Transform;void* Raster;void* Auxiliary;void* Font;void* Unknown90;void* Pending;
 std::uint8_t Enabled,PaddingA1[3];std::uint32_t Flags;std::int32_t Language;float Pair[2];std::uint8_t PaddingB4[4];
 game_stl::String Name;Crawl_Tree Languages;void* Current;std::uint8_t OwnsItems,PaddingF1[7];
};
struct Crawl_Manager {std::uint8_t Loaded,Padding[7];game_stl::String Filename;std::uint64_t Timestamp;Crawl_Tree Objects;};
static_assert(sizeof(Crawl_Data)==0x198 && offsetof(Crawl_Data,Values178)==0x178);
static_assert(sizeof(Text_Crawl)==0xf8 && offsetof(Text_Crawl,Languages)==0xd8);
static_assert(sizeof(Crawl_Manager)==0x40 && sizeof(Crawl_Node)==0x30);
void* Delete_Text_Crawl(void*,std::uint32_t);
void* Delete_Crawl_Data(void*,std::uint32_t);
void* Construct_Crawl_Data(void*,const void*,void*);
std::uintptr_t Destroy_Crawl_Data(void*);
void* Construct_Text_Crawl(void*,void*);
// Copies own their tree nodes and borrow language data. The source manager
// must outlive every clone; only owning runtimes may be reparsed.
void* Copy_Text_Crawl(void*,const void*);
std::uintptr_t Destroy_Text_Crawl(void*);
void Parse_Crawl_Data(void*,void*);
void Parse_Text_Crawl(void*,void*);
std::int32_t Crawl_Data_Depth() noexcept;
std::int32_t Text_Crawl_Depth() noexcept;
void Construct_Crawl_Manager(Crawl_Manager&);
void Clear_Crawl_Manager(Crawl_Manager&);
void Destroy_Crawl_Manager(Crawl_Manager&);
Crawl_Manager& Text_Crawl_Database();
void Shutdown_Text_Crawl_Database();
bool Load_Text_Crawl(Crawl_Manager&,const game_stl::String&);
Text_Crawl* Find_Text_Crawl(Crawl_Manager&,const char*);
void* Clone_Text_Crawl(Crawl_Manager&,const game_stl::String&);
}
