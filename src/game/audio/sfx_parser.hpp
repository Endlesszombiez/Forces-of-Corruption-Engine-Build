#pragma once
#include "sfx_definition.hpp"
#include "game/xml/document.hpp"
#include <string_view>
namespace audio {
struct SFXProperty {const char* Name;std::uint32_t Kind,Reserved;std::uintptr_t Offset,Auxiliary;};
struct SFXPropertyIndex {std::uint32_t Hash,Index;};
static_assert(sizeof(SFXProperty)==32 && sizeof(SFXPropertyIndex)==8);
inline constexpr std::size_t SFX_Property_Count=34;
const SFXProperty* SFX_Properties() noexcept;
SFXPropertyIndex* Build_SFX_Property_Index();
bool Assign_SFX_Property(SFXDefinition&,std::string_view key,std::string_view value,bool clear=false);
// Parses only the selected event's subtree. The document cursor is borrowed and
// unchanged. On allocation failure the previous complete definition is retained.
// Presets use the existing manager's name map at+10; null means none available.
void Parse_SFX_Definition(SFXDefinition&,engine_xml::Document&,void* presets);
}
