#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "leaf_api_bf.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <vector>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"

namespace leaf {
namespace {
// Original source names are unknown. These views name only observed fields.
struct PlayerIDView { std::uint8_t Unused[0x54]; std::int32_t ID; };
static_assert(offsetof(PlayerIDView, ID) == 0x54);
struct PlayerLookupView {
    std::vector<void*> Players;
    void* Unused;
    PlayerIDView** IDLookup;
};
static_assert(sizeof(std::vector<void*>) == 0x18);
static_assert(offsetof(PlayerLookupView, IDLookup) == 0x20);
struct ObjectLinkView { std::uint8_t Unused; };
struct LinkedObjectView { std::uint8_t Prefix[0x18]; ObjectLinkView Link; };
static_assert(offsetof(LinkedObjectView, Link) == 0x18);
void* Object_From_Link(ObjectLinkView* link) {
    // Intrusive link points into its containing game object.
    return link ? reinterpret_cast<std::byte*>(link) - offsetof(LinkedObjectView, Link) : nullptr;
}
struct ObjectNodeView {
    ObjectNodeView* Previous;
    ObjectNodeView* Next;
    void* Unused;
    ObjectLinkView* ObjectLink;
};
static_assert(offsetof(ObjectNodeView, Next) == 8);
static_assert(offsetof(ObjectNodeView, ObjectLink) == 0x18);
static_assert(sizeof(ObjectNodeView) == 0x20);
struct ModeObjectListView {
    std::uint8_t Prefix[0x40];
    ObjectNodeView Sentinel;
};
static_assert(offsetof(ModeObjectListView, Sentinel) == 0x40);
struct ModeCollectView {
    std::uint8_t Prefix[0x3f0];
    DynamicVectorClass<void*> Results;
    std::uint8_t Middle[0x560 - 0x3f0 - sizeof(DynamicVectorClass<void*>)];
    std::uint8_t SecondaryObjects;
};
static_assert(offsetof(ModeCollectView, Results) == 0x3f0);
static_assert(offsetof(ModeCollectView, SecondaryObjects) == 0x560);
struct CachedObjectListView {
    std::uint8_t Prefix[0x10];
    ObjectNodeView* First;
    std::uint8_t Middle[0x20];
    std::uint32_t CachedIndex;
    std::uint32_t Unused;
    ObjectNodeView* CachedNode;
};
static_assert(offsetof(CachedObjectListView, First) == 0x10);
static_assert(offsetof(CachedObjectListView, CachedIndex) == 0x38);
static_assert(offsetof(CachedObjectListView, CachedNode) == 0x40);
struct CameraControlView {
    std::uint8_t Prefix[0x34e];
    std::uint8_t Enabled;
    std::uint8_t SecondaryEnabled;
};
static_assert(offsetof(CameraControlView, Enabled) == 0x34e);
static_assert(offsetof(CameraControlView, SecondaryEnabled) == 0x34f);
struct Position3 { float X, Y, Z; };
static_assert(sizeof(Position3) == 12);
struct ShakeObjectView { std::uint8_t Prefix[0x78]; Position3 Position; };
static_assert(offsetof(ShakeObjectView, Position) == 0x78);
struct CameraDefaultsView {
    float Pitch;
    std::uint8_t Middle[0x18];
    float Yaw;
};
static_assert(offsetof(CameraDefaultsView, Yaw) == 0x1c);
struct SixWords { std::uint32_t A, B, C, D, E, F; };
static_assert(sizeof(SixWords) == 0x18);
struct DampedValueView { float Current, Target, Velocity, Unused, Frequency; };
static_assert(offsetof(DampedValueView, Current) == 0);
static_assert(offsetof(DampedValueView, Target) == 4);
static_assert(offsetof(DampedValueView, Velocity) == 8);
static_assert(offsetof(DampedValueView, Frequency) == 0x10);
static_assert(sizeof(DampedValueView) == 0x14);
struct CameraStateView {
    std::uint8_t Prefix[0x10];
    float Pitch, Yaw;
    Position3 Position;
    std::uint8_t Middle0[0xc];
    DampedValueView Distance;
    DampedValueView Fov;
    DampedValueView Height;
    float SavedPitch, SavedYaw, SavedDistance, SavedFov;
    Position3 SavedPosition;
    std::uint8_t Middle1[0x70];
    DampedValueView Blend;
    std::uint8_t Middle2[2];
    std::uint8_t HasDefaults;
    std::uint8_t HasBounds;
    SixWords Bounds0, Bounds1;
    std::uint8_t Middle3[8];
    CameraDefaultsView* Defaults;
};
static_assert(offsetof(CameraStateView, Pitch) == 0x10);
static_assert(offsetof(CameraStateView, Yaw) == 0x14);
static_assert(offsetof(CameraStateView, Position) == 0x18);
static_assert(offsetof(CameraStateView, Distance) == 0x30);
static_assert(offsetof(CameraStateView, Fov) == 0x44);
static_assert(offsetof(CameraStateView, Height) == 0x58);
static_assert(offsetof(CameraStateView, SavedPitch) == 0x6c);
static_assert(offsetof(CameraStateView, SavedYaw) == 0x70);
static_assert(offsetof(CameraStateView, SavedDistance) == 0x74);
static_assert(offsetof(CameraStateView, SavedFov) == 0x78);
static_assert(offsetof(CameraStateView, SavedPosition) == 0x7c);
static_assert(offsetof(CameraStateView, Blend) == 0xf8);
static_assert(offsetof(CameraStateView, HasDefaults) == 0x10e);
static_assert(offsetof(CameraStateView, HasBounds) == 0x10f);
static_assert(offsetof(CameraStateView, Bounds0) == 0x110);
static_assert(offsetof(CameraStateView, Bounds1) == 0x128);
static_assert(offsetof(CameraStateView, Defaults) == 0x148);
struct PlaybackSequenceView {
    void* Sequence;
    std::uint32_t StartTime, State, LastTime, Flags;
    std::int32_t Index;
    std::uint32_t Unused0;
    void* PreviousSequence;
    std::int32_t PreviousIndex;
    std::uint32_t Unused1;
};
static_assert(sizeof(PlaybackSequenceView) == 0x30);
static_assert(offsetof(PlaybackSequenceView, Index) == 0x18);
static_assert(offsetof(PlaybackSequenceView, PreviousSequence) == 0x20);
static_assert(offsetof(PlaybackSequenceView, PreviousIndex) == 0x28);
struct PlaybackManagerView {
    std::uint8_t Prefix[0xc];
    std::int32_t CurrentIndex;
    std::uint8_t Middle[0x58];
    std::vector<PlaybackSequenceView*> Sequences;
};
static_assert(offsetof(PlaybackManagerView, CurrentIndex) == 0xc);
static_assert(offsetof(PlaybackManagerView, Sequences) == 0x68);
struct NotificationView {
    std::uint8_t Prefix[8];
    std::uint32_t State;
    std::uint8_t Middle[0x64];
    std::int32_t ID;
    std::uint32_t Unused;
    void* Target;
    void* TargetObject;
};
static_assert(offsetof(NotificationView, State) == 8);
static_assert(offsetof(NotificationView, ID) == 0x70);
static_assert(offsetof(NotificationView, Target) == 0x78);
static_assert(offsetof(NotificationView, TargetObject) == 0x80);
struct NotificationManagerView {
    std::uint8_t Prefix[0x70];
    NotificationView** Notifications;
    std::int32_t Count;
};
static_assert(offsetof(NotificationManagerView, Notifications) == 0x70);
static_assert(offsetof(NotificationManagerView, Count) == 0x78);
struct InterfaceTimerView {
    std::uint8_t Prefix[0x2065];
    std::uint8_t Enabled;
    std::uint8_t Unused[2];
    std::uint32_t StartedAt;
};
static_assert(offsetof(InterfaceTimerView, Enabled) == 0x2065);
static_assert(offsetof(InterfaceTimerView, StartedAt) == 0x2068);
}

void* Find_Player_By_ID(void* object, std::int32_t id) {
    auto* self = static_cast<PlayerLookupView*>(object);
    const auto count = static_cast<std::int32_t>(self->Players.size());
    if (id >= 0 && count > 0) {
        for (std::int32_t i = 0; i < count; ++i) {
            auto* player = self->IDLookup[i];
            if (player && player->ID == id) return player;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140294d80, Find_Player_By_ID);

void* Collect_Secondary_Objects_By_Type(void* object, void* type) {
    auto* self = static_cast<ModeCollectView*>(object);
    static_cast<void*>(leaf::Collect_Objects_Of_Type_BQ(object, type, &self->SecondaryObjects));
    return &self->Results;
}
REIMPL_REPLACE(0x1402a88f0, Collect_Secondary_Objects_By_Type);

void Notify_Mode_Objects(void* object, void* event) {
    auto* self = static_cast<ModeObjectListView*>(object);
    auto* node = self->Sentinel.Next;
    while (node != &self->Sentinel) {
        leaf::Notify_Behaviors_NA(Object_From_Link(node->ObjectLink), event);
        node = node->Next;
    }
}
REIMPL_REPLACE(0x1402b09b0, Notify_Mode_Objects);

void* Get_Cached_Linked_Object(void* object, std::int32_t index) {
    auto* self = static_cast<CachedObjectListView*>(object);
    const auto requested = static_cast<std::uint32_t>(index);
    if (requested == self->CachedIndex + 1u) {
        self->CachedIndex = requested;
        self->CachedNode = self->CachedNode->Next;
    } else if (requested != self->CachedIndex) {
        self->CachedNode = self->First;
        self->CachedIndex = 0;
        for (std::int32_t i = 0; i < index; ++i) {
            self->CachedNode = self->CachedNode->Next;
            self->CachedIndex = static_cast<std::uint32_t>(i) + 1u;
        }
    }
    return Object_From_Link(self->CachedNode->ObjectLink);
}
REIMPL_REPLACE(0x1402cb6f0, Get_Cached_Linked_Object);

void Set_Camera_Control_Mode(void* object, std::int32_t mode) {
    auto* self = static_cast<CameraControlView*>(object);
    self->Enabled = mode != 0;
    self->SecondaryEnabled = mode == 2;
}
REIMPL_REPLACE(0x1402cbb50, Set_Camera_Control_Mode);

void Apply_Object_Camera_Shake(void* object, void* source, void* type, std::uintptr_t mode) {
    if (source && type) {
        const Position3 position = static_cast<ShakeObjectView*>(source)->Position;
        // R9 is an entry argument, passed through unchanged by the original.
        leaf::Apply_Camera_Noise_OR(object, reinterpret_cast<const float*>(&position), type, mode);
    }
}
REIMPL_REPLACE(0x1402cdbb0, Apply_Object_Camera_Shake);

bool Camera_Orientation_Differs(void* object, std::int32_t mode) {
    auto* self = static_cast<CameraStateView*>(object);
    const auto* defaults = self->HasDefaults ? self->Defaults : engine::camera::Tactical_Settings_As<CameraDefaultsView>(engine::camera::Tactical_Kind::Unlocked);
    // != preserves unordered (NaN) results from ucomiss/jp.
    return mode == 0 && (defaults->Yaw != self->Yaw || defaults->Pitch != self->Pitch);
}
REIMPL_REPLACE(0x1402ce420, Camera_Orientation_Differs);

std::uint32_t Get_Camera_Bounds(void* object, void* out0, void* out1) {
    auto* self = static_cast<CameraStateView*>(object);
    auto* first = static_cast<SixWords*>(out0);
    auto* second = static_cast<SixWords*>(out1);
    // Individual assignments retain the original order if buffers overlap.
    first->A = self->Bounds0.A; first->B = self->Bounds0.B;
    first->C = self->Bounds0.C; first->D = self->Bounds0.D;
    first->E = self->Bounds0.E; first->F = self->Bounds0.F;
    second->A = self->Bounds1.A; second->B = self->Bounds1.B;
    second->C = self->Bounds1.C; second->D = self->Bounds1.D;
    second->E = self->Bounds1.E; second->F = self->Bounds1.F;
    return self->HasBounds;
}
REIMPL_REPLACE(0x1402cea10, Get_Camera_Bounds);

std::uintptr_t Restore_Camera_State(void* object, bool position) {
    auto* self = static_cast<CameraStateView*>(object);
    self->Pitch = self->SavedPitch; self->Yaw = self->SavedYaw;
    if (position) {
        self->Position = self->SavedPosition;
        self->Height.Current = self->Position.Z;
        self->Height.Target = self->Position.Z;
        self->Height.Velocity = 0.0f;
    }
    self->Distance.Current = self->SavedDistance;
    self->Distance.Target = self->SavedDistance;
    self->Fov.Current = self->SavedFov;
    self->Fov.Target = self->SavedFov;
    self->Distance.Velocity = 0.0f;
    self->Fov.Velocity = 0.0f;
    self->Blend.Current = 1.0f;
    self->Blend.Target = 1.0f;
    self->Blend.Velocity = 0.0f; // The original qword at +0xfc clears +0x100 too.
    leaf::TacticalCameraControllerClass_Update_Transform_NX(object); // residual rax only
    return 0;
}
REIMPL_REPLACE(0x1402cf800, Restore_Camera_State);

void Set_Camera_Bounds(void* object, const void* in0, const void* in1) {
    auto* self = static_cast<CameraStateView*>(object);
    const auto* first = static_cast<const SixWords*>(in0);
    const auto* second = static_cast<const SixWords*>(in1);
    self->Bounds0.A = first->A; self->Bounds0.B = first->B;
    self->Bounds0.C = first->C; self->Bounds0.D = first->D;
    self->Bounds0.E = first->E; self->Bounds0.F = first->F;
    self->Bounds1.A = second->A; self->Bounds1.B = second->B;
    self->Bounds1.C = second->C; self->Bounds1.D = second->D;
    self->Bounds1.E = second->E; self->Bounds1.F = second->F;
    self->HasBounds = 1;
}
REIMPL_REPLACE(0x1402d0350, Set_Camera_Bounds);

void Save_Camera_State(void* object) {
    auto* self = static_cast<CameraStateView*>(object);
    self->SavedPitch = self->Pitch; self->SavedYaw = self->Yaw;
    self->SavedDistance = self->Distance.Target;
    self->SavedFov = self->Fov.Target;
    self->SavedPosition = self->Position;
}
REIMPL_REPLACE(0x1402d0770, Save_Camera_State);

void Advance_Damped_Value(void* object, float dt) {
    auto* self = static_cast<DampedValueView*>(object);
    // .rdata: 1408007d4=2, 1407ffaf8=1, 140819c54=.48, 140819c50=.235.
    const float frequency = self->Frequency * 2.0f;
    const float x = frequency * dt;
    float quadratic = x * 0.48f;
    float cubic = x * 0.235f;
    const float linear = x + 1.0f;
    quadratic *= x;
    cubic *= x;
    quadratic += linear;
    cubic *= x;
    quadratic += cubic;
    const float delta = self->Current - self->Target;
    const float damping = 1.0f / quadratic;
    float step = delta * frequency;
    step += self->Velocity;
    step *= dt;
    const float oldVelocity = self->Velocity;
    const float velocityStep = step * frequency;
    self->Current = (step + delta) * damping + self->Target;
    self->Velocity = (oldVelocity - velocityStep) * damping;
}
REIMPL_REPLACE(0x1402d0d40, Advance_Damped_Value);

void* Get_First_Playback_Sequence(void* object) {
    auto* self = static_cast<PlaybackManagerView*>(object);
    return self->Sequences.empty() ? nullptr : self->Sequences.front()->Sequence;
}
REIMPL_REPLACE(0x1402d1f90, Get_First_Playback_Sequence);

void Clear_Playback_Sequences(void* object) {
    audio::Clear_Music_Playback(*static_cast<audio::Music_Manager*>(object), false);
}
REIMPL_REPLACE(0x1402d2850, Clear_Playback_Sequences);

std::int32_t Count_Pending_Notifications(void* object) {
    const auto* self = static_cast<NotificationManagerView*>(object);
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < self->Count; ++i) {
        if (self->Notifications[i]->State <= 1u) ++count;
    }
    return count;
}
REIMPL_REPLACE(0x1402d4160, Count_Pending_Notifications);

bool Set_Notification_Target(void* object, std::int32_t id, void* target, void* source) {
    auto* self = static_cast<NotificationManagerView*>(object);
    if (id == -1 || !target) return false;
    for (std::int32_t i = 0; i < self->Count; ++i) {
        auto* entry = self->Notifications[i];
        if (entry && entry->ID == id) {
            entry->Target = target; entry->TargetObject = source;
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1402d4200, Set_Notification_Target);

void Toggle_Interface_Timer(void* object) {
    auto* self = static_cast<InterfaceTimerView*>(object);
    if (self->Enabled) {
        self->StartedAt = 0;
        self->Enabled = 0;
    } else if (self->StartedAt == 0) {
        self->Enabled = 1;
        self->StartedAt = *engine::config::Game_Constants_Field<std::uint32_t,0x1240>();
    }
}
REIMPL_REPLACE(0x1402e7e40, Toggle_Interface_Timer);
}
