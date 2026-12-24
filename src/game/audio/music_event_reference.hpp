#pragma once
#include <cstddef>
#include <string>

template<class T> class DynamicVectorClass;
namespace audio {
// Registered records retain stable addresses. The registry owns only its pointer array.
struct MusicEventReference {
    MusicEventReference();
    ~MusicEventReference();
    MusicEventReference(const MusicEventReference&) = delete;
    MusicEventReference& operator=(const MusicEventReference&) = delete;
    std::string Name;
    void* Event;
};
static_assert(sizeof(MusicEventReference) == 0x28);
static_assert(offsetof(MusicEventReference, Event) == 0x20);
DynamicVectorClass<MusicEventReference*>* Music_References();
void Initialize_Music_References();
void Clear_Music_References();
void Invalidate_Live_Music_References(void* event) noexcept;
void* Construct_Music_Reference(void* storage);
void Destroy_Music_Reference(void* storage);
// Pair converters write names with the game string allocator. Native clients
// retain normal std::string storage; provenance belongs to each live reference.
void Assign_Game_Music_Name(void* storage,const char* value,std::size_t size);
using MusicReferenceLookup = void* (*)(void* context, const std::string& name);
void Resolve_Music_References(void* context, MusicReferenceLookup lookup);
// Production adapter retains the existing music-manager database.
void Resolve_Primary_Music_References();
}
