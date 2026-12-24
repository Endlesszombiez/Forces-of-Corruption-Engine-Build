#include "game/story/queued_events.hpp"
#include "mode_resource_cleanup.hpp"
#include "mode_vectors.hpp"
#include "perception_grid.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::modes {
namespace {
struct Buffered_Record {
    void* Buffers[3]; std::uint64_t Value18; std::int32_t Value20;
    std::uint8_t Padding24[8]; std::uint32_t Values2c[6];
    std::uint8_t Padding44[4]; std::int32_t Value48;
    std::uint8_t Padding4c[4]; std::uint8_t Flag50;
};
static_assert(offsetof(Buffered_Record,Values2c)==0x2c);
static_assert(offsetof(Buffered_Record,Flag50)==0x50);
struct Fow_Resources {
    std::byte Prefix[0x350]; void* Sub350; std::uint64_t Dimensions358;
    void* Handle360; void* Handle368; void* Handle370; void* Cells378;
    void* Handle380; void* Handle388;
};
static_assert(offsetof(Fow_Resources,Cells378)==0x378);
static_assert(sizeof(Fow_Resources)==0x390);
void Release(void* object) {
    if(object) (*static_cast<void(***)(void*)>(object))[1](object);
}
void Release_Field(void*& field) {
    if(field) { Release(field); field=nullptr; }
}
}
void Reset_Buffered_Record(void* self) noexcept {
    auto& record=*static_cast<Buffered_Record*>(self);
    foundation::Deallocate(record.Buffers[0]);
    void* next=record.Buffers[1];record.Buffers[0]=nullptr;
    foundation::Deallocate(next);next=record.Buffers[2];record.Buffers[1]=nullptr;
    foundation::Deallocate(next);record.Buffers[2]=nullptr;
    record.Value18=0;record.Value20=0;
    for(auto& value:record.Values2c)value=0;
    record.Value48=-1;record.Flag50=0;
}
REIMPL_REPLACE(0x1404c0ac0,Reset_Buffered_Record);
void Release_Fow_Grid_Resources(void* self) {
    auto& r=*static_cast<Fow_Resources*>(self);
    Release_Field(r.Sub350);Release_Field(r.Handle360);Release_Field(r.Handle370);
    Release_Field(r.Handle368);Release_Field(r.Handle380);Release_Field(r.Handle388);
    // Later releases may repopulate earlier fields. Preserve the recovered
    // second pass, including the conditional reload of388 after freeing cells.
    void* final388=nullptr;
    if(r.Cells378) {
        foundation::Deallocate(r.Cells378);r.Cells378=nullptr;final388=r.Handle388;
    }
    Release(final388);Release(r.Handle380);Release(r.Handle370);
    Release(r.Handle368);Release(r.Handle360);Release(r.Sub350);
}
REIMPL_REPLACE(0x1407da9e0,Release_Fow_Grid_Resources);
}

namespace {
struct Story_String_Record { std::uint64_t Extra; game_stl::String Text; };
static_assert(sizeof(Story_String_Record) == 0x28);
static_assert(offsetof(Story_String_Record, Text) == 8);
struct Story_Members {
    game_stl::String Name;
    game_stl::String Filename;
    std::uint8_t Unused40[8];
    game_stl::Vector<Story_String_Record> Strings;
    foundation::IdentityMap Plots;
    std::uint8_t Objective_Vector[24];
    std::uint8_t Other_Vector[24];
};
static_assert(offsetof(Story_Members, Name) == 0);
static_assert(offsetof(Story_Members, Filename) == 0x20);
static_assert(offsetof(Story_Members, Strings) == 0x48);
static_assert(offsetof(Story_Members, Plots) == 0x60);
static_assert(offsetof(Story_Members, Objective_Vector) == 0xa0);
static_assert(offsetof(Story_Members, Other_Vector) == 0xb8);

}
namespace leaf {
void Destroy_Story_Members_MZ(void* object) {
    auto* self = static_cast<Story_Members*>(object);
    engine::story::Cleanup_Guard queueGuard(*reinterpret_cast<engine::story::Queue*>(self->Objective_Vector));
    // Drop pending events before deleting the borrowed plot/listener owners.
    queueGuard.Clear();
    engine::modes::Install_Vector_Table(self->Objective_Vector,engine::modes::Vector_Kind::Delayed_Events);
    for (auto* node = self->Plots.sentinel->next; node != self->Plots.sentinel; node = node->next) {
        auto* plot = reinterpret_cast<void*>(node->value);
        if (plot != nullptr) {
            // StorySubPlotClass slot 0, 14052e4b0: deleting dtor (self, flags)->self.
            using Delete_Plot = void* (*)(void*, std::uint32_t);
            (*reinterpret_cast<Delete_Plot* const*>(plot))[0](plot, 1);
        }
    }
    foundation::clear_identity_map(&self->Plots);
    engine::modes::Destroy_Objectives(self->Other_Vector);
    // Preserve the original use of +0x80 (bucket end), not +0x88 (capacity).
    game_stl::Deallocate_Bytes(self->Plots.buckets,
        static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(self->Plots.buckets_end) -
                                   reinterpret_cast<std::uintptr_t>(self->Plots.buckets)) & ~std::uint64_t{7});
    self->Plots.buckets = nullptr;
    self->Plots.buckets_end = nullptr;
    self->Plots.buckets_capacity = nullptr;
    auto* head = self->Plots.sentinel;
    head->previous->next = nullptr;
    for (auto* node = head->next; node != nullptr;) {
        auto* next = node->next;
        game_stl::Game_Delete(node, 0x20);
        node = next;
    }
    game_stl::Game_Delete(head, 0x20);
    if (self->Strings.First != nullptr) {
        auto* first = self->Strings.First;
        const auto last = self->Strings.Last;
        for (auto* item = first; item != last; ++item) {
            foundation::Destroy_Value_String8(item);
        }
        game_stl::Free_Storage(&self->Strings);
    }
    game_stl::Tidy(&self->Filename);
    game_stl::Tidy(&self->Name);
}
REIMPL_REPLACE(0x140325f60, leaf::Destroy_Story_Members_MZ);

}
