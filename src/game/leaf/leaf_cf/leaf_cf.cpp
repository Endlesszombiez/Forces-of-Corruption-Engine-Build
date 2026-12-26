#include "game/statics/msvc_stl.hpp"
#include "game/render/primitive_mode_name.hpp"
#include "leaf_api_cf.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include "game/leaf/leaf_api.hpp"

namespace {
// Original names of these partial object views and free functions are unknown.
struct ObjectCF;
struct ContainmentCF {
    std::uint8_t Unknown00[0x10];
    ObjectCF** Objects;
    std::int32_t Count;
};
struct AttachmentCF {
    std::uint8_t Unknown00[8];
    DynamicVectorClass<ObjectCF*> Objects;
};
struct ObjectCF {
    std::uint8_t Unknown00[0x78];
    float Position[3];
    std::uint8_t Unknown84[0xc0 - 0x84];
    ContainmentCF* Contents;
    AttachmentCF* Attachments;
    std::uint8_t UnknownD0[0x110 - 0xd0];
    ContainmentCF* NearestCandidates;
    std::uint8_t Unknown118[0x298 - 0x118];
    const void* Type;
    std::uint8_t Unknown2A0[0x336 - 0x2a0];
    std::int8_t ContainmentBehavior;
    std::int8_t AttachmentBehavior;
};
struct BehaviorCF { std::uint8_t Unknown00[0x28]; ObjectCF* Owner; };
static_assert(offsetof(ContainmentCF, Objects) == 0x10);
static_assert(offsetof(ContainmentCF, Count) == 0x18);
static_assert(offsetof(AttachmentCF, Objects) == 8);
static_assert(offsetof(ObjectCF, Position) == 0x78);
static_assert(offsetof(ObjectCF, Contents) == 0xc0);
static_assert(offsetof(ObjectCF, Attachments) == 0xc8);
static_assert(offsetof(ObjectCF, NearestCandidates) == 0x110);
static_assert(offsetof(ObjectCF, Type) == 0x298);
static_assert(offsetof(ObjectCF, ContainmentBehavior) == 0x336);
static_assert(offsetof(ObjectCF, AttachmentBehavior) == 0x337);
static_assert(offsetof(BehaviorCF, Owner) == 0x28);
void Append_Object_CF(DynamicVectorClass<ObjectCF*>& output, ObjectCF* item) {
    const int capacity = output.VectorMax;
    if (output.ActiveCount >= capacity) {
        const auto grown = static_cast<std::uint32_t>(capacity) +
            static_cast<std::uint32_t>((std::max)(capacity / 10, 10));
        leaf::Resize_Pointer_Vector_BV(&output, grown, 0, 1);
    }
    output.Vector[output.ActiveCount] = item;
    ++output.ActiveCount;
}
struct EventEntryCF {
    std::int32_t Event;
    std::uint32_t Unknown04;
    std::string Name;
    std::string Value;
};
struct EventFilterCF {
    std::uint8_t Unknown00[0x10];
    DynamicVectorClass<EventEntryCF*> Allow;
    DynamicVectorClass<EventEntryCF*> Block;
    std::uint8_t Blocking;
};
static_assert(sizeof(std::string) == 0x20);
static_assert(offsetof(EventEntryCF, Name) == 8);
static_assert(offsetof(EventEntryCF, Value) == 0x28);
static_assert(offsetof(EventFilterCF, Allow) == 0x10);
static_assert(offsetof(EventFilterCF, Block) == 0x28);
static_assert(offsetof(EventFilterCF, Blocking) == 0x40);
}

namespace leaf {
void* Find_Direct_Contained_Type_CF(const void* object, const void* type) noexcept {
    if (!object || !type) return nullptr;
    const auto* contents = static_cast<const ObjectCF*>(object)->Contents;
    if (!contents || !contents->Objects) return nullptr;
    for (int i = 0; i < contents->Count; ++i) {
        auto* member = contents->Objects[i];
        if (member && member->Type == type) return member;
    }
    return nullptr;
}

void Append_Contained_Objects_CF(void* object, void* output, std::uint8_t include_attachments) {
    auto* self = static_cast<ObjectCF*>(object);
    auto& destination = *static_cast<DynamicVectorClass<ObjectCF*>*>(output);
    auto* contents = self->Contents;
    if (!contents) return;
    // A distinct empty scratch vector needs exactly one slot per direct child.
    if (!include_attachments && !destination.ActiveCount && contents->Count>10 &&
        contents->Count>destination.VectorMax && contents->Objects!=destination.Vector)
        Resize_Pointer_Vector_BV(&destination,static_cast<unsigned>(contents->Count),0,1);
    for (int index = 0; index < contents->Count; ++index) {
        auto* item = contents->Objects[index];
        Append_Object_CF(destination, item);
        if (include_attachments) {
            if (item->ContainmentBehavior != -1) {
                auto* nested = item->Contents;
                for (int child = 0; child < nested->Count; ++child) {
                    auto** entries = nested->Objects;
                    // Read the source after growth, just as in the original.
                    const int capacity = destination.VectorMax;
                    if (destination.ActiveCount >= capacity) {
                        Resize_Pointer_Vector_BV(&destination,
                            static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>((std::max)(capacity / 10, 10)), 0, 1);
                    }
                    destination.Vector[destination.ActiveCount] = entries[child];
                    ++destination.ActiveCount;
                }
            }
            if (item->AttachmentBehavior != -1) {
                // The original deliberately dereferences null if this tag and pointer disagree.
                auto* attached = item->Attachments ? &item->Attachments->Objects : nullptr;
                for (int child = 0; child < attached->ActiveCount; ++child) {
                    auto** entries = attached->Vector;
                    const int capacity = destination.VectorMax;
                    if (destination.ActiveCount >= capacity) {
                        Resize_Pointer_Vector_BV(&destination,
                            static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>((std::max)(capacity / 10, 10)), 0, 1);
                    }
                    destination.Vector[destination.ActiveCount] = entries[child];
                    ++destination.ActiveCount;
                }
            }
        }
        contents = self->Contents;
    }
}
REIMPL_REPLACE(0x1403965f0, Append_Contained_Objects_CF);

void* Nearest_Contained_Object_CF(void* behavior, const float* position) {
    const auto* list = static_cast<BehaviorCF*>(behavior)->Owner->NearestCandidates;
    if (!list) return nullptr;
    ObjectCF* result = nullptr;
    float nearest = 1.0e18f; // Original .rdata 0x140800804.
    for (int index = 0; index < list->Count; ++index) {
        auto* object = list->Objects[index];
        if (!object) continue;
        const float x = object->Position[0] - position[0];
        const float y = object->Position[1] - position[1];
        const float z = object->Position[2] - position[2];
        const float distance = (x * x + y * y) + z * z;
        if (distance < nearest) { result = object; nearest = distance; }
    }
    return result;
}
REIMPL_REPLACE(0x140404fc0, Nearest_Contained_Object_CF);

std::uint32_t Consume_Render_Mode_CF(void* name) {
    const auto& text = *static_cast<const game_stl::String*>(name);
    const auto result = engine::graphics::Primitive_Mode_From_Name({text.c_str(),static_cast<std::size_t>(text.Size)});
    // The ABI supplies an owned by-value string through a pointer. Its tidy
    // helper also resets the representation, including for unknown names.
    leaf::Tidy_String_Member_Entry(name);
    return result;
}
REIMPL_REPLACE(0x140427740, Consume_Render_Mode_CF);

bool Story_Event_Allowed_CF(void* filter, std::int32_t event, const void* name, const void* value) {
    const auto* self = static_cast<const EventFilterCF*>(filter);
    const auto& key = *static_cast<const std::string*>(name);
    const auto& text = *static_cast<const std::string*>(value);
    if (!self->Blocking && event == 1 &&
        (key == "b_option_g" || key == "b_option_t" || key == "b_story_arc_g" || key == "b_story_arc_t")) return true;
    const auto& entries = self->Blocking ? self->Block : self->Allow;
    for (int index = 0; index < entries.ActiveCount; ++index) {
        const auto* entry = entries.Vector[index];
        if (entry->Event != event) continue;
        if (entry->Name.empty()) return !self->Blocking;
        const bool same_name = entry->Name == key;
        // Both string comparisons occur even when the first one differs.
        if (entry->Value == text && same_name) return !self->Blocking;
    }
    return self->Blocking != 0;
}
REIMPL_REPLACE(0x140446220, Story_Event_Allowed_CF);
}
