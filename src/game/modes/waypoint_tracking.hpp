#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::modes::tracking {
struct Collection {game_stl::Vector<void*> Elements;std::int64_t Marker;std::uint32_t Id;std::uint8_t Enabled,Padding25[3];std::uint32_t E,F;std::uint8_t G,H,Padding32[6];};
struct Manager {void** Table;void* Chain;foundation::IdentityMap Map;game_stl::Vector<void*> Collections;std::uint32_t Value;std::int32_t Timer[2];std::uint8_t Padding74[4];};
struct Triple {float Value[3];};
struct Path {std::int32_t Id;std::uint32_t Padding;game_stl::Vector<Triple> Triples;game_stl::Vector<void*> First,Second;std::uint32_t Count;std::uint8_t Active,Padding55[3];};
struct Holder {void* Line;void* Scene;void* Model;};
static_assert(sizeof(Collection)==0x38&&offsetof(Collection,Marker)==0x18&&offsetof(Collection,Id)==0x20&&offsetof(Collection,G)==0x30);
static_assert(sizeof(Manager)==0x78&&offsetof(Manager,Map)==0x10&&offsetof(Manager,Collections)==0x50&&offsetof(Manager,Value)==0x68&&offsetof(Manager,Timer)==0x6c);
static_assert(sizeof(Path)==0x58&&offsetof(Path,First)==0x20&&offsetof(Path,Second)==0x38&&offsetof(Path,Count)==0x50&&sizeof(Holder)==0x18);
// Allocation-free guards span callbacks and reject same-owner recursive mutation.
class Operation {public:explicit Operation(void*);~Operation();static void Check(void*);Operation(const Operation&)=delete;Operation& operator=(const Operation&)=delete;private:void* Object;Operation* Previous;static thread_local Operation* Active;};
void* Construct_Collection(void*,std::uint32_t); // Existing indexed constructor.
void* Construct(void*);
void* Create();
void* Replace(void*);
void Clear(void*);
void* Delete(void*,std::uint32_t);
void Clear_Pairs(void*);
void* Delete_Path(void*,std::uint32_t);
std::uintptr_t Destroy_Holder(void*);
}
