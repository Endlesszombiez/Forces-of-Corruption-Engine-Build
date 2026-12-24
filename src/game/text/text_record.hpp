#pragma once
#include "text_texture.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
namespace engine::text {
// Callers serialize record and registry operations. The owned registry keeps
// its native allocator mode; its public layout is for recovered vector adapters.
using Text_Registry=foundation::OwnedTrivialVector<Text_Record*>;
Text_Registry& Text_Records();
// Explicit association for drawable-owned records. Independent heap/crawl
// records have no observer. Stage before publication; Commit never allocates.
struct Text_Record_Observer;
class Text_Record_Observation {
 Text_Record_Observer* Pending=nullptr;
 Text_Record* Record=nullptr;void* Context=nullptr;
 void(*Rebuilt)(void*)=nullptr;void(*Prepare)(void*)=nullptr;bool Replace=true;
public:
 Text_Record_Observation(Text_Record*,void*,void(*)(void*),void(*)(void*),bool replace=true);
 ~Text_Record_Observation();
 Text_Record_Observation(const Text_Record_Observation&)=delete;
 Text_Record_Observation& operator=(const Text_Record_Observation&)=delete;
 void Commit() noexcept;
};
// Owner callbacks may not construct, replace or destroy observed drawables.
void Require_Text_Record_Observer_Mutation();
void Stop_Observing_Text_Record(Text_Record*);
void Notify_Text_Record_Rebuilt(Text_Record*);
void Mark_Text_Record_Dirty(Text_Record*);
// Renderer-only preparation. Dirty owners update child bounds before queue
// visibility checks, regardless of parent/child order or parent visibility.
void Prepare_Text_Record_Owners();

void* Initialize_Text_Record(void*);
void* Construct_Text_Record(void*,const void*,void*,std::uint8_t,std::uint8_t,std::uint32_t);
void* Copy_Text_Record(void*,const void*);
void* Assign_Text_Record(void*,const void*);
void Set_Text_Record(void*,const void*,void*,std::uint8_t,std::uint8_t,std::uint32_t);
std::uintptr_t Destroy_Text_Record(void*);
void Set_Text_Justification(void*,std::uint32_t);
void Refresh_Text_Records();
// Refresh point-size faces and existing text after a successful display reset.
void Resize_Display_Text();
// Explicit shutdown contract: embedded drawable owners must destroy/unregister
// their members first. Every remaining non-null record must be a 0x50 heap block.
std::int32_t Clear_Heap_Text_Records();
// Frees array storage only; never dereferences records, fonts or GPU resources.
void Finalize_Text_Registry();
}
