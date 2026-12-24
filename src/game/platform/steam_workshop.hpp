#pragma once
#include "game/platform/steam_call_result.hpp"
#include "game/platform/steam_context.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::steam {
struct Workshop_Item {
    game_stl::String Path,Title;
    std::uint64_t Id;
    std::uint32_t Timestamp;
    std::uint8_t Padding4c[4];
    std::uint64_t Disk_Bytes;
    std::uint8_t Eaw,Foc,Padding5a[6];
};
static_assert(sizeof(Workshop_Item)==0x60 && offsetof(Workshop_Item,Title)==0x20 && offsetof(Workshop_Item,Id)==0x40);
static_assert(offsetof(Workshop_Item,Timestamp)==0x48 && offsetof(Workshop_Item,Disk_Bytes)==0x50 && offsetof(Workshop_Item,Eaw)==0x58 && offsetof(Workshop_Item,Foc)==0x59);
using Workshop_Items=game_stl::Vector<Workshop_Item>;
// ABI view of the existing lobby; ownership of its remaining fields is separate.
struct Workshop_Lobby {
    std::uint8_t Prefix[0x138];
    Call_Result Query_Result;
    std::uint8_t Middle[0x1c8];
    Workshop_Items Items;
    std::uint8_t Flags340[9],Complete;
};
static_assert(offsetof(Workshop_Lobby,Query_Result)==0x138 && offsetof(Workshop_Lobby,Items)==0x328 && offsetof(Workshop_Lobby,Complete)==0x349);
struct Workshop_Query {std::uint64_t Handle;std::int32_t Result;std::uint32_t Count,Total;std::uint8_t Cached;};
static_assert(sizeof(Workshop_Query)==24 && offsetof(Workshop_Query,Count)==0xc);
// These arrays intentionally span the intervening SteamUGCDetails_t fields;
// actual string reads are bounded at the recovered title/tag offsets.
struct Workshop_Details {std::uint64_t Id;std::uint8_t Padding8[0x10];char Title[0x1fe3];char Tags[0x635];};
static_assert(sizeof(Workshop_Details)==0x2630 && offsetof(Workshop_Details,Title)==0x18 && offsetof(Workshop_Details,Tags)==0x1ffb);
struct Workshop_Runtime {Interfaces*(*Context)();Callback_Service&(*Registration)();};
const Workshop_Runtime& Workshop_Services();
std::uintptr_t Request_Workshop(void* lobby);
void Request_Workshop_Details(void* lobby,const std::uint32_t* event);
void Complete_Workshop(void* lobby,void* payload,std::uint8_t failed);
bool Add_Workshop_Item(void* lobby,std::uint64_t id);
void Clear_Workshop_Items(Workshop_Items&) noexcept;
void Destroy_Workshop_Items(Workshop_Items&) noexcept;
}
