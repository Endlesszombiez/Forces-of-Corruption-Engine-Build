#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <stdexcept>
#include "game/statics/msvc_stl.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include "game/foundation/memory.hpp"
#include <new>

namespace {
struct LiveNode { LiveNode* Next; audio::MusicEventReference* Reference; bool GameName; };
struct MusicRegistry {
    LiveNode* Live = nullptr;
    foundation::OwnedTrivialVector<audio::MusicEventReference*> References;
    bool Initialized = false;
    MusicRegistry() { References.IsAllocated = -1; }
};
MusicRegistry& Registry() {
    static MusicRegistry state;
    return state;
}
}
namespace audio {
DynamicVectorClass<MusicEventReference*>* Music_References() {
    return Registry().References.Storage();
}
void Initialize_Music_References() {
    auto& state = Registry();
    if (!state.Initialized) {
        foundation::resize_trivial_vector(state.References.Storage(), 4200, false, false);
        state.Initialized = true;
    }
}
void Invalidate_Live_Music_References(void* event) noexcept {
    for (auto* node = Registry().Live; node; node = node->Next)
        if (node->Reference->Event == event) node->Reference->Event = nullptr;
}
void Clear_Music_References() {
    Registry().References.Clear();
}
MusicEventReference::MusicEventReference() : Event(nullptr) {
    auto& state = Registry();
    auto* node = static_cast<LiveNode*>(foundation::Allocate(sizeof(LiveNode)));
    try { state.References.Append(this); } catch (...) { foundation::Deallocate(node); throw; }
    node->Next = state.Live; node->Reference = this; node->GameName=false; state.Live = node;
    state.Initialized = true;
}
void Assign_Game_Music_Name(void* storage,const char* value,std::size_t size) {
    auto* node=Registry().Live;
    while(node&&node->Reference!=storage)node=node->Next;
    if(!node)throw std::logic_error("Unregistered music name assignment");
    game_stl::String staged;game_stl::Construct_Empty(&staged);
    try{leaf::Assign_String_TA(&staged,value,size);}catch(...){game_stl::Tidy(&staged);throw;}
    auto& name=node->Reference->Name;
    if(node->GameName)game_stl::Tidy(reinterpret_cast<game_stl::String*>(&name));
    else {std::string old;name.swap(old);}
    *reinterpret_cast<game_stl::String*>(&name)=staged;node->GameName=true;
}
MusicEventReference::~MusicEventReference() {
    bool gameName=false;
    auto** link = &Registry().Live;
    while (*link && (*link)->Reference != this) link = &(*link)->Next;
    if (*link) { auto* node = *link;gameName=node->GameName; *link = node->Next; foundation::Deallocate(node); }
    auto* key = this;
    leaf::Remove_First_Vector_Pointer_BV(Music_References(), &key);
    // The recovered tidy leaves an empty small string and preserves Event.
    if(gameName) game_stl::Tidy(reinterpret_cast<game_stl::String*>(&Name));
    else {std::string empty;Name.swap(empty);}
}
void* Construct_Music_Reference(void* storage) {
    return new (storage) MusicEventReference;
}
void Destroy_Music_Reference(void* storage) {
    static_cast<MusicEventReference*>(storage)->~MusicEventReference();
}
void Resolve_Music_References(void* context, MusicReferenceLookup lookup) {
    auto* references = Music_References();
    const auto count = references->ActiveCount;
    for (int i = 0; i < count; ++i) {
        auto& reference = *references->Vector[i];
        if (reference.Name.empty()) continue;
        if (foundation::Compare_Case_Insensitive(reference.Name.c_str(), "None") == 0)
            reference.Event = nullptr;
        else
            reference.Event = lookup(context, reference.Name);
    }
}
}
REIMPL_REPLACE(0x140019c10, audio::Initialize_Music_References);
REIMPL_REPLACE(0x1404c4fc0, audio::Clear_Music_References);
REIMPL_REPLACE(0x1407f3550, audio::Clear_Music_References);
