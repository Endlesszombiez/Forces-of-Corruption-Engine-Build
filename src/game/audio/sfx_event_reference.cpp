#include "game/audio/sfx_event_reference.hpp"
#include "core/hook.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/reference_batch.hpp"
#include <cstring>
#include <new>

namespace {
struct SoundRegistry {
    foundation::OwnedTrivialVector<SFXEventReferenceClass*> References;
    bool Initialized = false;
    SoundRegistry() { References.IsAllocated = -1; }
};
SoundRegistry& Registry() {
    static SoundRegistry state;
    return state;
}
void Register(SFXEventReferenceClass* reference) {
    auto& state = Registry();
    state.Initialized = true;
    state.References.Append(reference);
}
void Unregister(SFXEventReferenceClass* reference) {
    foundation::ReferenceBatch<SFXEventReferenceClass>::Remove(Registry().References.Storage(), reference);
}
}

namespace audio {
DynamicVectorClass<SFXEventReferenceClass*>* Sound_References() {
    return foundation::ReferenceBatch<SFXEventReferenceClass>::Expose(Registry().References.Storage());
}
void Initialize_Sound_References() {
    auto& state = Registry();
    if (!state.Initialized) {
        foundation::resize_trivial_vector(state.References.Storage(), 180000, false, false);
        state.Initialized = true;
    }
    // Owned native static lifetime releases storage; no original CRT registration.
}
void Clear_Sound_References() { Registry().References.Clear(); }
void* Construct_SFX_Reference(void* storage) {
    return new (storage) SFXEventReferenceClass;
}
void* Copy_SFX_Reference(void* storage, const void* source) {
    return new (storage) SFXEventReferenceClass(*static_cast<const SFXEventReferenceClass*>(source));
}
void* Assign_SFX_Reference(void* destination, const void* source) {
    *static_cast<SFXEventReferenceClass*>(destination) = *static_cast<const SFXEventReferenceClass*>(source);
    return destination;
}
void Set_SFX_Reference_Name(void* reference, const std::string& name) {
    Set_SFX_Reference_Name(reference, name.c_str());
}
void Set_SFX_Reference_Name(void* reference, const char* text) {
    auto* record = static_cast<SFXEventReferenceClass*>(reference);
    foundation::Deallocate(record->Name);
    record->Name = nullptr;
    const auto bytes = std::strlen(text) + 1;
    record->Name = static_cast<char*>(foundation::Allocate(bytes));
    std::memcpy(record->Name, text, bytes);
}
void Destroy_SFX_Reference(void* storage) {
    static_cast<SFXEventReferenceClass*>(storage)->~SFXEventReferenceClass();
}
}
REIMPL_REPLACE(0x140019ca0, audio::Initialize_Sound_References);
REIMPL_REPLACE(0x1404c5020, audio::Clear_Sound_References);
REIMPL_REPLACE(0x1407f35c0, audio::Clear_Sound_References);
REIMPL_REPLACE(0x1404c3e00, audio::Copy_SFX_Reference);
REIMPL_REPLACE(0x1404c49e0, audio::Assign_SFX_Reference);

SFXEventReferenceClass::SFXEventReferenceClass() : Event(nullptr), Name(nullptr) {
    Register(this);
}
REIMPL_CONSTRUCTOR(0x1404c3ee0, SFXEventReferenceClass);

SFXEventReferenceClass::SFXEventReferenceClass(const SFXEventReferenceClass& source)
    : Event(source.Event), Name(nullptr) {
    Register(this);
    try {
        if (source.Name) {
            const auto bytes = std::strlen(source.Name) + 1;
            Name = static_cast<char*>(foundation::Allocate(bytes));
            std::memcpy(Name, source.Name, bytes);
        }
    } catch (...) {
        // A failed construction must not leave a dead object in the registry.
        Unregister(this);
        throw;
    }
}
SFXEventReferenceClass& SFXEventReferenceClass::operator=(const SFXEventReferenceClass& source) {
    // Native callers can safely assign a reference to itself.
    if (this == &source) return *this;
    Event = source.Event;
    const char* text = source.Name;
    foundation::Deallocate(Name);
    Name = nullptr;
    if (text) {
        const auto bytes = std::strlen(text) + 1;
        Name = static_cast<char*>(foundation::Allocate(bytes));
        std::memcpy(Name, text, bytes);
    }
    return *this;
}
SFXEventReferenceClass::~SFXEventReferenceClass() {
    Unregister(this);
    foundation::Deallocate(Name);
    Name = nullptr;
    // The resolved event pointer deliberately survives destruction.
}
REIMPL_DESTRUCTOR(0x1404c47c0, SFXEventReferenceClass);
