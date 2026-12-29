#include "game/simulation/type_index.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/texture_rect.hpp"
#include "game/localization/database.hpp"
// Original names are unknown except for the diagnostic's Get_Local_Player.
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/io/dynamic_vector.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <windows.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"

namespace {
struct Object_Chain_Link {
    std::uint8_t Opaque;
};
struct Filter_Object {
    std::uint8_t Unused[0x18];
    Object_Chain_Link Chain_Link;
    std::uint8_t Unused_19[0x298 - 0x19];
    void* Type;
};
static_assert(offsetof(Filter_Object, Chain_Link) == 0x18);
static_assert(offsetof(Filter_Object, Type) == 0x298);
struct Object_Chain_Node {
    Object_Chain_Node* Next;
    Object_Chain_Node* Previous;
    void* Unused;
    Object_Chain_Link* Object_Link;
};
static_assert(offsetof(Object_Chain_Node, Previous) == 8);
static_assert(offsetof(Object_Chain_Node, Object_Link) == 0x18);
struct Object_Chain {
    void* Unused;
    Object_Chain_Node Sentinel;
};
static_assert(offsetof(Object_Chain, Sentinel) == 8);
struct Object_Filter {
    std::uint8_t Unused[0x38];
    Object_Chain Objects;
    std::uint8_t Unused_60[0x3f0 - 0x60];
    DynamicVectorClass<Filter_Object*> Matches;
};
static_assert(offsetof(Object_Filter, Objects) == 0x38);
static_assert(offsetof(Object_Filter, Matches) == 0x3f0);

Filter_Object* Containing_Filter_Object(Object_Chain_Link* link) {
    if (link == nullptr) {
        return nullptr;
    }
    // The intrusive list stores the address of the embedded +0x18 link.
    return reinterpret_cast<Filter_Object*>(
        reinterpret_cast<std::uint8_t*>(link) - offsetof(Filter_Object, Chain_Link));
}

struct Texture_Rect_Owner {
    std::uint8_t Unused[0x78];
    leaf_f::CachedPairOwner* Texture;
    float Left;
    float Right;
    float Top;
    float Bottom;
};
static_assert(offsetof(Texture_Rect_Owner, Texture) == 0x78);
static_assert(offsetof(Texture_Rect_Owner, Left) == 0x80);
static_assert(offsetof(Texture_Rect_Owner, Right) == 0x84);
static_assert(offsetof(Texture_Rect_Owner, Top) == 0x88);
static_assert(offsetof(Texture_Rect_Owner, Bottom) == 0x8c);

struct Speech_Event {
    std::string Name;
};
struct Queued_Speech {
    Speech_Event* Event;
    std::uint8_t Started;
    std::uint8_t Unused[3];
    std::uint32_t Frame;
    std::int64_t Handle;
};
static_assert(offsetof(Queued_Speech, Event) == 0);
static_assert(offsetof(Queued_Speech, Started) == 8);
static_assert(offsetof(Queued_Speech, Frame) == 0xc);
static_assert(offsetof(Queued_Speech, Handle) == 0x10);
static_assert(sizeof(Queued_Speech) == 0x18);
struct Speech_Queue {
    Queued_Speech** Begin;
    Queued_Speech** End;
    Queued_Speech** Capacity_End;
};
static_assert(offsetof(Speech_Queue, Begin) == 0);
static_assert(offsetof(Speech_Queue, End) == 8);
static_assert(offsetof(Speech_Queue, Capacity_End) == 0x10);
static_assert(sizeof(Speech_Queue) == 0x18);
struct Speech_Manager {
    std::uint8_t Unused[0x60];
    Speech_Queue Queue;
};
static_assert(offsetof(Speech_Manager, Queue) == 0x60);

struct Broadcast_Player {
    std::uint8_t Unused[0xc3];
    std::uint8_t Local;
    std::uint8_t Tail[0x1d8 - 0xc4];
};
static_assert(offsetof(Broadcast_Player, Local) == 0xc3);
static_assert(sizeof(Broadcast_Player) == 0x1d8);
struct Broadcast_Mutex {
    HANDLE Handle;
    const char* Owner;
};
static_assert(offsetof(Broadcast_Mutex, Owner) == 8);
struct Broadcaster {
    std::uint8_t Unused[0xd0];
    Broadcast_Player* Players;
    std::int32_t Player_Count;
    std::uint8_t Unused_DC[0x130 - 0xdc];
    Broadcast_Mutex Mutex;
};
static_assert(offsetof(Broadcaster, Players) == 0xd0);
static_assert(offsetof(Broadcaster, Player_Count) == 0xd8);
static_assert(offsetof(Broadcaster, Mutex) == 0x130);

struct Attachment_Index {
    std::uint8_t Unused[0x18];
    std::uint32_t Index;
};
static_assert(offsetof(Attachment_Index, Index) == 0x18);
struct Target_Attachment {
    std::uint8_t Unused[8];
    void* Target;
    Attachment_Index* Index;
};
static_assert(offsetof(Target_Attachment, Target) == 8);
static_assert(offsetof(Target_Attachment, Index) == 0x10);
struct Target_Search {
    std::uint8_t Unused[0x1f0];
    void* Targets;
};
static_assert(offsetof(Target_Search, Targets) == 0x1f0);
struct Target_Search_Owner {
    std::uint8_t Unused[0xa8];
    Target_Search* Search;
};
static_assert(offsetof(Target_Search_Owner, Search) == 0xa8);
struct Target_Owner {
    std::uint8_t Unused[0xa8];
    Target_Search* Search;
    std::uint8_t Unused_B0[0xf0 - 0xb0];
    Target_Attachment* Attachment;
    std::uint8_t Unused_F8[0x2b0 - 0xf8];
    Target_Search_Owner* Parent;
};
static_assert(offsetof(Target_Owner, Search) == 0xa8);
static_assert(offsetof(Target_Owner, Attachment) == 0xf0);
static_assert(offsetof(Target_Owner, Parent) == 0x2b0);
}

namespace leaf {
void* Collect_Objects_Of_Type_BQ(void* object, void* type, void* list) {
    auto* self = static_cast<Object_Filter*>(object);
    auto& matches = self->Matches;
    matches.ActiveCount = 0;
    if (!type) return &matches;
    auto* chain = list ? static_cast<Object_Chain*>(list) : &self->Objects;
    const auto* sentinel = &chain->Sentinel;
    auto append=[&](Filter_Object* candidate) {
        const auto capacity = matches.VectorMax;
        if (matches.ActiveCount >= capacity) {
            const auto increment = capacity / 10 < 10 ? 10 : capacity / 10;
            leaf::Resize_Pointer_Vector_BV(&matches, capacity + increment,
                                           std::uint8_t{0}, std::uint8_t{1});
        }
        matches.Vector[matches.ActiveCount++] = candidate;
    };

    // Optional caller lists have independent membership and may be stack
    // objects. Never index those. Share the full list only inside one tick.
    using namespace engine::simulation;
    if (!list && current_registry) {
        auto& work=*current_registry;
        auto* index=&work.index;
        const bool reuse=index->Valid(chain);
        if (!reuse && index->Start(chain)) {
            for (auto* node=sentinel->Previous;node!=sentinel;node=node->Previous) {
                auto* candidate=Containing_Filter_Object(node->Object_Link);
                if (candidate && !index->Append(candidate,candidate->Type)) break;
            }
            index->Publish();
        }
        if (index->Select(chain,type,[&](auto handle){
                append(static_cast<Filter_Object*>(index->Resolve(handle)));
            })) {
            if (work.verify) {
                // Compare every occurrence while still on the owner's stack.
                int i=0;
                for (auto* node=sentinel->Previous;node!=sentinel;node=node->Previous) {
                    auto* candidate=Containing_Filter_Object(node->Object_Link);
                    if (!candidate || candidate->Type!=type) continue;
                    if (i>=matches.ActiveCount || matches.Vector[i++]!=candidate) {
                        std::fprintf(stderr,"Fork type index mismatch=1 index=%d\n",i);
                        std::abort();
                    }
                }
                if (i!=matches.ActiveCount) std::abort();
            }
            ++work.queries;
            work.hits+=reuse;
            if (reuse) work.avoided+=index->Size();
            work.returned+=matches.ActiveCount;
            return &matches;
        }
        ++work.fallback;
        matches.ActiveCount=0;
    }
    for (auto* node=sentinel->Previous;node!=sentinel;node=node->Previous) {
        auto* candidate=Containing_Filter_Object(node->Object_Link);
        if (candidate && candidate->Type==type) append(candidate);
    }
    return &matches;
}

REIMPL_REPLACE(0x1402a87d0, Collect_Objects_Of_Type_BQ);

void Set_Texture_Pixel_Rect_BQ(void* object, std::uint32_t left, std::uint32_t top,
                               std::uint32_t width, std::uint32_t height) {
    engine::graphics::Set_Texture_Rect_Pixels(object,left,top,width,height);
}
REIMPL_REPLACE(0x1402606b0, Set_Texture_Pixel_Rect_BQ);

bool Queue_Speech_Event_BQ(void* object, void* event) {
    return audio::Queue_Speech(*static_cast<audio::Speech_Manager*>(object),static_cast<audio::Speech_Event*>(event));
}
REIMPL_REPLACE(0x140321170, Queue_Speech_Event_BQ);

void* Get_Local_Player_Locked_BQ(void* object) {
    auto* self = static_cast<Broadcaster*>(object);
    auto& mutex = self->Mutex;
    using Wait = DWORD (WINAPI*)(HANDLE, DWORD);
    if ((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex.Handle, 10000) == WAIT_OBJECT_0) {
        mutex.Owner = reimpl::at<const char>(0x14085eb28);
    } else {
        Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012", "BroadcasterClass::Get_Local_Player",
                     mutex.Owner != nullptr ? mutex.Owner : "Unknown");
    }
    Broadcast_Player* result = nullptr;
    for (std::int32_t i = 0; i < self->Player_Count; ++i) {
        if (self->Players[i].Local != 0) {
            result = &self->Players[i];
            break;
        }
    }
    const char* owner = mutex.Owner;
    mutex.Owner = nullptr;
    using Release = BOOL (WINAPI*)(HANDLE);
    if ((*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex.Handle) == 0) {
        using Last_Error = DWORD (WINAPI*)();
        const auto error = (*reimpl::at<Last_Error>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012", error,
                     "RunDebugBuild", owner);
    }
    return result;
}
REIMPL_REPLACE(0x1403355d0, Get_Local_Player_Locked_BQ);

void* Find_Attached_Target_BQ(void* object, std::uint32_t* index) {
    auto* self = static_cast<Target_Owner*>(object);
    namespace trace = engine::application::space_trace;
    auto* sample = trace::lookup;
    if (sample) sample->parent = trace::Id(self->Parent);
    Target_Search* search = self->Parent != nullptr ? self->Parent->Search : self->Search;
    if (search != nullptr && search->Targets != nullptr) {
        if (sample) sample->gate = "empty";
        void* result = static_cast<void*>(leaf::Find_Queued_Target_CF(search->Targets, reinterpret_cast<std::int32_t*>(index), -1));
        if (result != nullptr) {
            if (sample) sample->source = "queue";
            return result;
        }
    }
    const auto* attachment = self->Attachment;
    if (attachment == nullptr) {
        return nullptr;
    }
    if (index != nullptr) {
        *index = attachment->Index != nullptr ? attachment->Index->Index : UINT32_MAX;
    }
    if (sample) sample->source = "combat";
    return attachment->Target;
}
REIMPL_REPLACE(0x140397a40, Find_Attached_Target_BQ);
}
