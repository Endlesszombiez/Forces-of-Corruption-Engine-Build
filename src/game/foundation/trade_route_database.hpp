#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::resources {
struct RegisteredName {std::uint8_t Data[0x10];};static_assert(sizeof(RegisteredName)==0x10);
struct TradeRoute {game_stl::String Name;std::uint32_t CRC;std::uint8_t Pad24[4];RegisteredName First,Second;std::uint32_t A,B,C,D;game_stl::String Category;void* Type;};static_assert(sizeof(TradeRoute)==0x80);static_assert(offsetof(TradeRoute,Name)==0);static_assert(offsetof(TradeRoute,CRC)==0x20);static_assert(offsetof(TradeRoute,First)==0x28);static_assert(offsetof(TradeRoute,Second)==0x38);static_assert(offsetof(TradeRoute,A)==0x48);static_assert(offsetof(TradeRoute,B)==0x4c);static_assert(offsetof(TradeRoute,C)==0x50);static_assert(offsetof(TradeRoute,D)==0x54);static_assert(offsetof(TradeRoute,Category)==0x58);static_assert(offsetof(TradeRoute,Type)==0x78);
struct TradeFile {game_stl::String Name;std::uint64_t Time;};static_assert(sizeof(TradeFile)==0x28);static_assert(offsetof(TradeFile,Time)==0x20);
template<class T>struct TradeNode {TradeNode* Left;TradeNode* Parent;TradeNode* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uint32_t Key;std::uint8_t Pad24[4];T Value;};
static_assert(offsetof(TradeNode<TradeFile>,Left)==0);static_assert(offsetof(TradeNode<TradeFile>,Parent)==8);static_assert(offsetof(TradeNode<TradeFile>,Right)==0x10);static_assert(offsetof(TradeNode<TradeFile>,Nil)==0x19);static_assert(offsetof(TradeNode<TradeFile>,Key)==0x20);static_assert(offsetof(TradeNode<TradeFile>,Value)==0x28);static_assert(sizeof(TradeNode<TradeFile>)==0x50);static_assert(sizeof(TradeNode<TradeRoute*>)==0x30);
template<class T>struct TradeTree {TradeNode<T>* Head;std::uint64_t Size;};
struct TradeDatabase {std::uint8_t Loaded;std::uint8_t Pad01[7];game_stl::String Filename;TradeTree<TradeRoute*> Routes;TradeTree<TradeFile> Files;};static_assert(offsetof(TradeDatabase,Loaded)==0);static_assert(offsetof(TradeDatabase,Filename)==8);static_assert(offsetof(TradeDatabase,Routes)==0x28);static_assert(offsetof(TradeDatabase,Files)==0x38);
static_assert(sizeof(TradeDatabase)==0x48);
// Shared native database. Route-line style storage is a separate prerequisite.
void* Construct_Trade_Route(void*,void*);
TradeRoute* New_Trade_Route(void*);
void Parse_Trade_Route(void*,void*);
std::int32_t Trade_Route_Parse_Depth() noexcept;
void Construct_Trade_Database(TradeDatabase&);
void Clear_Trade_Database(TradeDatabase&) noexcept;
void Destroy_Trade_Database(TradeDatabase&) noexcept;
TradeDatabase* Trade_Routes();
void Destroy_Trade_Routes() noexcept;
inline constexpr char Trade_Route_Manifest[]=".\\Data\\XML\\TradeRouteFiles.xml";
inline constexpr char Trade_Route_Root[]=".\\Data\\XML\\";
}
