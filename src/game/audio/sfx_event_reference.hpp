#pragma once
#include <cstddef>
#include <cstdint>
#include <string>

// RTTI confirms the owning registry is DynamicVectorClass<SFXEventReferenceClass*>.
class SFXEventReferenceClass {
public:
    SFXEventReferenceClass(); // 0x1404c3ee0
    SFXEventReferenceClass(const SFXEventReferenceClass& source);
    SFXEventReferenceClass& operator=(const SFXEventReferenceClass& source);
    ~SFXEventReferenceClass(); // 0x1404c47c0

    void* Event;
    char* Name;
};
static_assert(sizeof(SFXEventReferenceClass) == 0x10);
static_assert(offsetof(SFXEventReferenceClass, Name) == 8);

// The registry owns pointer storage only; reference objects retain their names.
template<class T> class DynamicVectorClass;
namespace audio {
DynamicVectorClass<SFXEventReferenceClass*>* Sound_References();
void Initialize_Sound_References();
void Clear_Sound_References();
void* Construct_SFX_Reference(void* storage);
void* Copy_SFX_Reference(void* storage, const void* source);
void Destroy_SFX_Reference(void* storage);
void* Assign_SFX_Reference(void* destination, const void* source);
void Set_SFX_Reference_Name(void* reference, const std::string& name);
void Set_SFX_Reference_Name(void* reference, const char* name);
}
