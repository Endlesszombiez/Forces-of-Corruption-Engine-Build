#pragma once
#include "terrain_track_effect.hpp"
#include "game/foundation/allocator.hpp"
#include "game/xml/document.hpp"
#include <map>
#include <memory>
#include <string_view>
namespace engine::graphics {
struct Track_Property_Descriptor {const char* Name;std::uint32_t Type,Reserved;std::uintptr_t Offset,Auxiliary;};
struct Track_Property_Index {std::uint32_t Hash,Index;};
static_assert(sizeof(Track_Property_Descriptor)==32&&sizeof(Track_Property_Index)==8);
const Track_Property_Descriptor* Terrain_Track_Properties()noexcept;
Track_Property_Index* Build_Terrain_Track_Property_Index();
struct Track_Definition_Delete {void operator()(Terrain_Track_Effect*)const noexcept;};
using Track_Definition_Ptr=std::unique_ptr<Terrain_Track_Effect,Track_Definition_Delete>;
using Track_Definition_Map=std::map<std::uint32_t,Track_Definition_Ptr,std::less<std::uint32_t>,foundation::Allocator<std::pair<const std::uint32_t,Track_Definition_Ptr>>>;
// Keep the recovered flag/name/tree offsets for remaining legacy consumers.
struct Track_Effect_Registry {
 std::uint8_t Loaded=0;std::byte Reserved01[7]{};game_stl::String Filename{{},0,15};std::byte Reserved28[8]{};
 Track_Definition_Map Definitions;
 Track_Effect_Registry()=default;~Track_Effect_Registry();
 Track_Effect_Registry(const Track_Effect_Registry&)=delete;Track_Effect_Registry& operator=(const Track_Effect_Registry&)=delete;
 static void* operator new(std::size_t);static void operator delete(void*)noexcept;
 void Clear();void Reset();
};
static_assert(sizeof(Track_Definition_Map)==0x10&&sizeof(Track_Effect_Registry)==0x40&&offsetof(Track_Effect_Registry,Filename)==8&&offsetof(Track_Effect_Registry,Definitions)==0x30);
Track_Effect_Registry& Track_Effects();void Destroy_Track_Effects()noexcept;
// Parser preserves the cursor and publishes a complete definition on success.
bool Assign_Terrain_Track_Property(Terrain_Track_Effect&,std::string_view key,std::string_view value);
void Parse_Terrain_Track_Definition(Terrain_Track_Effect&,engine_xml::Document&);
void* Construct_Terrain_Track_Definition(void*,engine_xml::Document*);
// Atomic load/merge: first definition for each recovered name hash wins.
bool Load_Terrain_Track_Definitions(Track_Effect_Registry&,const game_stl::String&);
const Terrain_Track_Effect* Find_Terrain_Track_Definition(const Track_Effect_Registry&,std::string_view);
// Explicit detail while the shared graphics-settings owner is unresolved.
Terrain_Track_Effect* Create_Terrain_Track_Effect(const Track_Effect_Registry&,std::string_view,float detail);
}
