#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::graphics {
struct Trade_Line_Style {std::uint32_t Scalars[10];game_stl::String Blend;std::uint32_t Enabled,Pad4c;game_stl::String Texture,Spark;};
struct Trade_Line {Trade_Line_Style Styles[6];game_stl::String Name;std::uint8_t Flag380,Flag381,Pad382[6];game_stl::String Text;std::uint32_t Kind,Pad3ac;void* Holder;Trade_Line_Style* Current;float Alpha;std::uint8_t Visible,Pad3c5[3];};
struct Trade_Line_Node {foundation::StringTreeLinks Links;std::uint32_t CRC,Pad24;Trade_Line* Value;};
struct Trade_Line_Tree {foundation::StringTreeLinks* Head;std::uint64_t Count;};
struct Trade_Line_Manager {std::uint8_t Loaded,Padding[7];game_stl::String Filename;std::uint64_t Timestamp;Trade_Line_Tree Objects;};
static_assert(sizeof(Trade_Line_Style)==0x90&&sizeof(Trade_Line)==0x3c8&&sizeof(Trade_Line_Node)==0x30&&sizeof(Trade_Line_Manager)==0x40);
static_assert(offsetof(Trade_Line,Holder)==0x3b0&&offsetof(Trade_Line,Current)==0x3b8&&offsetof(Trade_Line_Manager,Objects)==0x30);
void Initialize_Trade_Line_Storage(void*) noexcept;
void* Construct_Trade_Line(void*,void*);
void* Allocate_Trade_Line_Copy(void*);
void Construct_Trade_Line_Manager(Trade_Line_Manager&);
void Clear_Trade_Line_Manager(Trade_Line_Manager&);
void Destroy_Trade_Line_Manager(Trade_Line_Manager&);
Trade_Line_Manager& Trade_Line_Database();
void Initialize_Trade_Line_Database();
void Shutdown_Trade_Line_Database();
bool Load_Trade_Line_Database(Trade_Line_Manager&,const game_stl::String&,bool);
void Parse_Trade_Line(void*,void*);
std::int32_t Trade_Line_Parse_Depth() noexcept;
const void* Trade_Line_Parse_Current() noexcept;
void Drain_Pending_Trade_Line_Loads();
}
