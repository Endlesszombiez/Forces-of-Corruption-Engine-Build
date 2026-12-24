#include "game/camera/motion_runtime.hpp"
#include "game/ui/tooltip.hpp"
#include "game/foundation/property_registry.hpp"
#include <cstdlib>
#include "game/modes/manager.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_abk/leaf_api_abk.hpp"

namespace {
// Original names of these partial views are unknown.
struct ObjectView {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id;
    std::uint32_t Unknown54;
    std::int32_t OwnerIndex;
    float Health;
    std::uint8_t Unknown60[0x24];
    float Position[3];
    float PreviousPosition[3];
    std::uint8_t Unknown9c[0xf0 - 0x9c];
    void* TargetData;
    std::uint8_t Unknownf8[8];
    void* Effects;
    std::uint8_t Unknown108[8];
    void* ParentList;
    std::uint8_t Unknown118[0x298 - 0x118];
    void* Type;
    std::uint8_t Unknown2a0[0x10];
    ObjectView* Parent;
    std::uint8_t Unknown2b8[0x348 - 0x2b8];
    std::uint8_t ParentMarker;
    std::uint8_t Unknown349[0x3a0 - 0x349];
    std::uint8_t Flags;
    std::uint8_t DirtyFlags;
    std::uint8_t Unknown3a2[0x3b9 - 0x3a2];
    std::uint8_t SuppressMovementSound;
};
static_assert(offsetof(ObjectView, Id) == 0x50);
static_assert(offsetof(ObjectView, OwnerIndex) == 0x58);
static_assert(offsetof(ObjectView, Health) == 0x5c);
static_assert(offsetof(ObjectView, Position) == 0x84);
static_assert(offsetof(ObjectView, PreviousPosition) == 0x90);
static_assert(offsetof(ObjectView, TargetData) == 0xf0);
static_assert(offsetof(ObjectView, Effects) == 0x100);
static_assert(offsetof(ObjectView, ParentList) == 0x110);
static_assert(offsetof(ObjectView, Type) == 0x298);
static_assert(offsetof(ObjectView, Parent) == 0x2b0);
static_assert(offsetof(ObjectView, ParentMarker) == 0x348);
static_assert(offsetof(ObjectView, Flags) == 0x3a0);
static_assert(offsetof(ObjectView, DirtyFlags) == 0x3a1);
static_assert(offsetof(ObjectView, SuppressMovementSound) == 0x3b9);
struct IdEvent {
    std::uint8_t Unknown00[0x48];
    std::int32_t Ids[127];
    std::int32_t Count;
};
static_assert(offsetof(IdEvent, Ids) == 0x48);
static_assert(offsetof(IdEvent, Count) == 0x244);
struct ScriptView {
    std::uint8_t Unknown00[0x38];
    std::int32_t Id;
};
struct TargetView {
    std::uint8_t Unknown00[0x148];
    void* Target;
    std::int32_t ScriptId;
};
static_assert(offsetof(ScriptView, Id) == 0x38);
static_assert(offsetof(TargetView, Target) == 0x148);
static_assert(offsetof(TargetView, ScriptId) == 0x150);
struct Key84 {
    std::uint8_t Unknown00[0x24];
    std::int32_t Time;
    std::uint8_t Unknown28[0x54 - 0x28];
};
static_assert(sizeof(Key84) == 0x54);
static_assert(offsetof(Key84, Time) == 0x24);
struct TrackView {
    DynamicVectorClass<Key84> Positions;
    DynamicVectorClass<Key84> Rotations;
    std::uint8_t Unknown30[0x90 - 0x30];
    float Rotation[3];
    float Position[3];
    float PreviousRotation[3];
    float PreviousPosition[3];
};
static_assert(offsetof(TrackView, Rotations) == 0x18);
static_assert(offsetof(TrackView, Rotation) == 0x90);
static_assert(offsetof(TrackView, Position) == 0x9c);
static_assert(offsetof(TrackView, PreviousRotation) == 0xa8);
static_assert(offsetof(TrackView, PreviousPosition) == 0xb4);
struct ReferenceIds {
    std::uint8_t Unknown00[0x48];
    std::uint32_t Id48, Id4c, Id50, Value54, Value58, Value5c;
    std::int32_t Kind;
};
static_assert(offsetof(ReferenceIds, Id48) == 0x48);
static_assert(offsetof(ReferenceIds, Id4c) == 0x4c);
static_assert(offsetof(ReferenceIds, Id50) == 0x50);
static_assert(offsetof(ReferenceIds, Value54) == 0x54);
static_assert(offsetof(ReferenceIds, Value58) == 0x58);
static_assert(offsetof(ReferenceIds, Value5c) == 0x5c);
static_assert(offsetof(ReferenceIds, Kind) == 0x60);
struct RegistryOwner { std::uint8_t Unknown00[0x18]; void* Registry; };
static_assert(offsetof(RegistryOwner, Registry) == 0x18);
struct PathEntry { float Position[3]; std::uint8_t Unknown0c[0x28]; };
static_assert(sizeof(PathEntry) == 0x34);
struct PathEntries { PathEntry* Begin; PathEntry* End; PathEntry* Capacity; };
struct PathView { std::uint8_t Unknown00[0x18]; PathEntries Entries; };
static_assert(offsetof(PathView, Entries) == 0x18);
static_assert(offsetof(PathEntries, End) == 8);
struct SoundType {
    std::uint8_t Unknown00[0xf8];
    std::string Name;
    std::uint8_t Unknown118[0x1420 - 0x118];
    std::string* EngineLoop;
    std::uint8_t Unknown1428[0x1520 - 0x1428];
    std::string* AmbientMoving;
};
static_assert(offsetof(SoundType, Name) == 0xf8);
static_assert(offsetof(SoundType, EngineLoop) == 0x1420);
static_assert(offsetof(SoundType, AmbientMoving) == 0x1520);
struct EffectSound { std::uint8_t Unknown00[0x2a]; std::uint8_t Global; };
static_assert(offsetof(EffectSound, Global) == 0x2a);
struct EffectView {
    std::uint8_t Unknown00[0x18];
    std::string Name;
    std::uint8_t Unknown38[0x128 - 0x38];
    void* Visual;
    std::uint64_t VisualOptions[2];
    std::uint8_t Unknown140[0x18];
    EffectSound* Sound;
    std::uint8_t Unknown160[9];
    std::uint8_t SuppressRemoval, SuppressApplication;
};
static_assert(offsetof(EffectView, Name) == 0x18);
static_assert(offsetof(EffectView, Visual) == 0x128);
static_assert(offsetof(EffectView, VisualOptions) == 0x130);
static_assert(offsetof(EffectView, Sound) == 0x158);
static_assert(offsetof(EffectView, SuppressRemoval) == 0x169);
static_assert(offsetof(EffectView, SuppressApplication) == 0x16a);
struct OwnerName { std::uint8_t Unknown00[0x28]; std::wstring Name; };
static_assert(offsetof(OwnerName, Name) == 0x28);

bool CheckWithOverride(void* script, void* object, void* target, void* context, bool exclusion) {
    if (!object) return exclusion;
    if (!target) return !exclusion;
    auto* data = static_cast<TargetView*>(static_cast<ObjectView*>(object)->TargetData);
    void* old_target = nullptr;
    std::int32_t old_id = 0;
    bool changed_target = false, changed_id = false;
    if (data) {
        old_target = data->Target;
        if (old_target != target) {
            changed_target = true;
            data->Target = target;
        }
        old_id = data->ScriptId;
        const auto id = static_cast<ScriptView*>(script)->Id;
        if (old_id != id) {
            data->ScriptId = id;
            changed_id = true;
        }
    }
    const bool result = exclusion
        ? static_cast<bool>(leaf::Query_Targeting_At_Object_OS(object, target, context))
        : static_cast<bool>(leaf::Object_Targeting_Query_OT(object, target, reinterpret_cast<std::uintptr_t>(context)));
    // Only changed values are restored, so writes by the callee survive when
    // the incoming value already matched the requested override.
    if (data) {
        if (changed_target) data->Target = old_target;
        if (changed_id) data->ScriptId = old_id;
    }
    return result;
}
std::uint32_t FindInsertionIndex(const DynamicVectorClass<Key84>& keys, const Key84* key) {
    std::uint32_t index = 0;
    std::int64_t traversed = 0;
    auto* current = keys.Vector;
    while (current->Time <= key->Time) {
        ++index;
        ++current;
        if (++traversed == keys.ActiveCount) break;
    }
    return index;
}
}
namespace leaf {
void Set_Object_Position_Pair(void* object, const float* position) {
    auto* self = static_cast<ObjectView*>(object);
    if ((self->Flags & 0x10) != 0) return;
    if (self->Position[0] != position[0] || self->Position[1] != position[1] || self->Position[2] != position[2]) {
        self->Position[0] = position[0];
        self->Position[1] = position[1];
        self->Position[2] = position[2];
        self->DirtyFlags |= 1;
    }
    if (self->PreviousPosition[0] != position[0] || self->PreviousPosition[1] != position[1] || self->PreviousPosition[2] != position[2]) {
        self->PreviousPosition[0] = position[0];
        self->PreviousPosition[1] = position[1];
        const float last = position[2];
        self->DirtyFlags |= 1;
        self->PreviousPosition[2] = last;
    }
}
REIMPL_REPLACE(0x1403a8710, Set_Object_Position_Pair);
void Collect_Unique_Object_Ids(void* event, const void* objects) {
    auto* self = static_cast<IdEvent*>(event);
    auto* list = static_cast<const DynamicVectorClass<ObjectView*>*>(objects);
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < list->ActiveCount; ++i) {
        auto* object = list->Vector[i];
        if (object->Parent && object->Parent->ParentMarker != 0xff) object = object->Parent;
        const auto id = object->Id;
        std::int32_t j = 0;
        while (j < count && self->Ids[j] != id) ++j;
        if (j == count) self->Ids[count++] = id;
        if (count == 127) break;
    }
    self->Count = count;
}
REIMPL_REPLACE(0x1403acdd0, Collect_Unique_Object_Ids);
bool Check_Target_With_Script_Override(void* script, void* object, void* target, void* context) {
    return CheckWithOverride(script, object, target, context, false);
}
REIMPL_REPLACE(0x14048d820, Check_Target_With_Script_Override);
bool Check_Target_Exclusion_With_Script_Override(void* script, void* object, void* target, void* context) {
    return CheckWithOverride(script, object, target, context, true);
}
REIMPL_REPLACE(0x14048e100, Check_Target_Exclusion_With_Script_Override);
std::uint32_t Insert_Position_Key(void* track, const void* key) {
    auto* self = static_cast<TrackView*>(track);
    auto* source = static_cast<const Key84*>(key);
    if (self->Positions.ActiveCount == 0) {
        leaf::Append_State_Key_QL(&self->Positions, source);
        self->Position[0] = self->Position[1] = self->Position[2] = 0.0f;
        if (self->Positions.ActiveCount > 0 && self->Positions.Vector) {
            static_cast<bool>(leaf::Resolve_Object_Location_SK(track, self->Positions.Vector, self->Position, std::uint8_t{1}));
        }
        std::memcpy(self->PreviousPosition, self->Position, sizeof self->Position);
        return 0;
    }
    const auto index = FindInsertionIndex(self->Positions, source);
    if (static_cast<std::int32_t>(index) < self->Positions.ActiveCount) leaf::Insert_State_Key_QL(&self->Positions, source, index);
    else leaf::Append_State_Key_QL(&self->Positions, source);
    leaf::Recompute_Position_Tangents_CG(track);
    return index;
}
REIMPL_REPLACE(0x140499c60, Insert_Position_Key);
std::uint32_t Insert_Rotation_Key(void* track, const void* key) {
    auto* self = static_cast<TrackView*>(track);
    auto* source = static_cast<const Key84*>(key);
    if (self->Rotations.ActiveCount == 0) {
        leaf::Append_State_Key_QL(&self->Rotations, source);
        self->Rotation[0] = self->Rotation[1] = self->Rotation[2] = 0.0f;
        if (self->Rotations.ActiveCount > 0 && self->Rotations.Vector) {
            static_cast<bool>(leaf::Resolve_Object_Location_SK(track, self->Rotations.Vector, self->Rotation, std::uint8_t{0}));
        }
        std::memcpy(self->PreviousRotation, self->Rotation, sizeof self->Rotation);
        if (*engine::camera::Motion_Field<std::int32_t,0x37c>() != 4) {
            float value[3];
            std::memcpy(value, self->Rotation, sizeof value);
            leaf::Reset_Rotation_Segments_KS(track, value);
        }
        return 0;
    }
    const auto index = FindInsertionIndex(self->Rotations, source);
    if (static_cast<std::int32_t>(index) < self->Rotations.ActiveCount) leaf::Insert_State_Key_QL(&self->Rotations, source, index);
    else leaf::Append_State_Key_QL(&self->Rotations, source);
    leaf::Recompute_Rotation_Tangents_CG(track);
    return index;
}
REIMPL_REPLACE(0x140499dd0, Insert_Rotation_Key);
void Set_Object_Reference_Ids(void* object, std::uint32_t id50, std::uint32_t id48, std::uint32_t id4c, std::int32_t kind, std::uint32_t value5c, std::uint32_t value54, std::uint32_t value58) {
    auto* self = static_cast<ReferenceIds*>(object);
    self->Value5c = value5c;
    self->Id50 = id50;
    self->Value54 = value54;
    self->Value58 = value58;
    self->Id48 = id48;
    self->Id4c = id4c;
    self->Kind = kind;
    if (kind != 8) {
        auto* owner = static_cast<RegistryOwner*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
        collision::Find_Object_By_Id(owner->Registry, id4c);
        owner = static_cast<RegistryOwner*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
        collision::Find_Object_By_Id(owner->Registry, self->Id50);
        const auto id = self->Id48;
        if (id != 0x3fffff) {
            owner = static_cast<RegistryOwner*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
            collision::Find_Object_By_Id(owner->Registry, id);
        }
    }
}
REIMPL_REPLACE(0x1405afb60, Set_Object_Reference_Ids);
bool Get_Path_Segment_Delta(void* path, std::uint32_t index, float* out) {
    auto* self = static_cast<PathView*>(path);
    const auto next = index + 1u;
    const auto count = (reinterpret_cast<std::intptr_t>(self->Entries.End) - reinterpret_cast<std::intptr_t>(self->Entries.Begin)) / 0x34;
    if (next >= static_cast<std::uint32_t>(count)) return false;
    auto* first = static_cast<PathEntry*>(Get_Entry_Clamped(&self->Entries, index));
    auto* second = static_cast<PathEntry*>(Get_Entry_Clamped(&self->Entries, next));
    const float z = second->Position[2] - first->Position[2];
    const float y = second->Position[1] - first->Position[1];
    const float x = second->Position[0] - first->Position[0];
    out[2] = z;
    out[1] = y;
    out[0] = x;
    return true;
}
REIMPL_REPLACE(0x1405c5850, Get_Path_Segment_Delta);
void Update_Cinematic_Movement_Sounds(void* object, std::uint8_t start) {
    auto* self = static_cast<ObjectView*>(object);
    if ((self->Flags & 2) != 0 || self->SuppressMovementSound == 1) return;
    auto* type = static_cast<SoundType*>(self->Type);
    if (self->ParentMarker != 0xff && self->ParentList) {
        auto* parent = static_cast<ObjectView*>(Get_First_Node_Link(self->ParentList));
        if (parent) {
            type = static_cast<SoundType*>(parent->Type);
            if (!type) return;
        }
    }
    auto* loop = type->EngineLoop;
    if (loop) {
        if (start == 1) {
            Debug_Printf("%s: Starting cinematic engine loop %s\n", type->Name.c_str(), loop->c_str());
            static_cast<std::int32_t>(leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), loop, object, 0.0f, std::uint8_t{0}));
        } else {
            leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(), loop, object, 0.0f);
        }
    }
    auto* ambient = type->AmbientMoving;
    if (ambient) {
        Debug_Printf("%s: Starting ambient moving %s\n", type->Name.c_str(), ambient->c_str());
        static_cast<std::int32_t>(leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), type->AmbientMoving, object, 0.0f, std::uint8_t{0}));
    }
}
REIMPL_REPLACE(0x1403a7bb0, Update_Cinematic_Movement_Sounds);
float Set_Object_Health_Clamped(void* object, float health) {
    auto* self = static_cast<ObjectView*>(object);
    const float old = self->Health;
    self->Health = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_set_ss(health)));
    const float limit = static_cast<float>(leaf::Get_Modified_Speed_RJ(self->Type, object));
    const float nonnegative = _mm_cvtss_f32(_mm_max_ss(_mm_setzero_ps(), _mm_set_ss(self->Health)));
    const float value = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(limit), _mm_set_ss(nonnegative)));
    self->Health = value;
    if (old != value && self->Id == *engine::ui::Tooltip_Field<std::int32_t>()) self->Flags |= 1;
    if (value < 0.0f) {
        auto* owner = static_cast<OwnerName*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), self->OwnerIndex));
        const wchar_t* name = owner ? owner->Name.c_str() : L"None";
        Debug_Printf("!!! %s(ID: %d, Owner: %S) Health == %f after call to Set_Health(%f) !!!\n", static_cast<SoundType*>(self->Type)->Name.c_str(), self->Id, name, static_cast<double>(self->Health), static_cast<double>(health));
        return self->Health;
    }
    return value;
}
REIMPL_REPLACE(0x1403a89d0, Set_Object_Health_Clamped);
}

namespace leaf {
bool Apply_Named_Object_Effect(void* effect, void* source, void* target, std::uint8_t quiet, std::uint8_t skip_visuals) {
    if (!source || !target) return false;
    auto* self = static_cast<EffectView*>(effect);
    auto* from = static_cast<ObjectView*>(source);
    auto* to = static_cast<ObjectView*>(target);
    if (!quiet) Debug_Printf("%s has APPLIED his/her %s effect to %s.\n", static_cast<SoundType*>(from->Type)->Name.c_str(), self->Name.c_str(), static_cast<SoundType*>(to->Type)->Name.c_str());
    if (!skip_visuals) {
        leaf::Apply_Light_Configuration_CA(effect, target);
        leaf::Attach_Effect_At_Matching_Bone_AAJ(effect, target, self->Visual, self->VisualOptions);
        auto* sound = self->Sound;
        if (sound) {
            if (sound->Global == 1) static_cast<std::int32_t>(leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, 0.0f, std::uint8_t{0}, std::int32_t{0}));
            else static_cast<std::int32_t>(leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, target, 0.0f, std::uint8_t{0}));
        }
    }
    if (self->SuppressApplication == 1 || !from->Effects) return false;
    return static_cast<bool>(leaf::Add_Effect_Object_QQ(from->Effects, &self->Name, target));
}
REIMPL_REPLACE(0x14048cca0, Apply_Named_Object_Effect);
bool Remove_Named_Object_Effect(void* effect, void* source, void* target, std::uint8_t quiet) {
    if (!source || !target) return false;
    auto* self = static_cast<EffectView*>(effect);
    auto* from = static_cast<ObjectView*>(source);
    auto* to = static_cast<ObjectView*>(target);
    if (!quiet) Debug_Printf("%s has REMOVED his/her %s effect from %s.\n", static_cast<SoundType*>(from->Type)->Name.c_str(), self->Name.c_str(), static_cast<SoundType*>(to->Type)->Name.c_str());
    if (self->SuppressRemoval == 1 || !from->Effects) return false;
    return static_cast<bool>(leaf::Remove_Effect_Object_QQ(from->Effects, &self->Name, target));
}
REIMPL_REPLACE(0x14048e920, Remove_Named_Object_Effect);
}

namespace game {
// Recovered in game/crc32.cpp.
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}
namespace {
struct PropertyLookup { std::uint32_t Crc; std::uint32_t Index; };
static_assert(sizeof(PropertyLookup) == 8);
static_assert(offsetof(PropertyLookup, Index) == 4);
struct PropertyDescriptor { std::uint8_t Unrecovered[0x20]; };
static_assert(sizeof(PropertyDescriptor) == 0x20);
}
namespace leaf {
bool Parse_Named_Property(void* owner, const void* name, void* value, void* parser, const void* descriptors, const void* lookup, std::uint32_t count, void* target, std::uint8_t flag) {
    (void)owner;
    auto& key = *static_cast<const std::string*>(name);
    if (key.empty()) return false;
    if (static_cast<const std::string*>(value)->empty()) return true;
    char upper[256];
    // The original copies through the terminator without bounding the buffer.
    auto* from = key.c_str();
    auto* to = upper;
    do { *to = *from; ++to; } while (*from++ != '\0');
    foundation::Uppercase(upper);
    PropertyLookup search{game::crc32_bytes(upper, static_cast<std::uint32_t>(std::strlen(upper)), 0), 0};
    auto* found=static_cast<const PropertyLookup*>(std::bsearch(&search,lookup,static_cast<std::size_t>(count),8,foundation::Compare_Property_Hashes));
    if (!found) return false;
    auto* descriptor = static_cast<const PropertyDescriptor*>(descriptors) + found->Index;
    auto resolved=foundation::Resolve_Property_Descriptor(reinterpret_cast<const foundation::Property_Descriptor*>(descriptor));
    return static_cast<bool>(leaf::Convert_Database_Member_ABK(parser, &resolved, value, target, flag));
}
REIMPL_REPLACE(0x1405180d0, Parse_Named_Property);
}
