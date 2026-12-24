#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
namespace foundation {
enum class Named_Reference_Kind {Speech,Faction};
struct Named_Reference {game_stl::String Name;void* Value;};
static_assert(sizeof(Named_Reference)==0x28 && offsetof(Named_Reference,Value)==0x20);
DynamicVectorClass<Named_Reference*>* Named_References(Named_Reference_Kind kind);
void Initialize_Speech_References();
void Initialize_Faction_References();
void Clear_Speech_References();
void Invalidate_Live_Speech_References(void* event) noexcept;
void Clear_Faction_References();
void* Construct_Named_Reference(void* storage,Named_Reference_Kind kind);
void* Copy_Speech_Reference(void* storage,const void* source);
void Destroy_Named_Reference(void* storage,Named_Reference_Kind kind);
using Named_Reference_Lookup=void*(*)(void* context,const game_stl::String& name);
void Resolve_Named_References(Named_Reference_Kind kind,void* context,Named_Reference_Lookup lookup);
// Real production lookups, with caller-owned database storage.
void Resolve_Speech_References(void* manager);
void Resolve_Faction_References(void* manager);
// Explicit retained original database boundaries; registry storage is owned.
void Resolve_Primary_Speech_References();
void Resolve_Primary_Faction_References();
}
