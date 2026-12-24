#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
namespace {
struct EffectAnchorsCM {
    std::uint8_t Pad0[0xa8];
    float Primary[3];
    float Alternate[3];
};
static_assert(offsetof(EffectAnchorsCM, Primary)==0xa8);
static_assert(offsetof(EffectAnchorsCM, Alternate)==0xb4);
struct TheaterEntriesCM {
    std::uint8_t Pad0[0x270];
    std::string* Entries;
    std::int32_t Count;
};
static_assert(sizeof(std::string)==0x20);
static_assert(offsetof(TheaterEntriesCM, Entries)==0x270);
static_assert(offsetof(TheaterEntriesCM, Count)==0x278);
struct TheaterTypeCM {
    std::uint8_t Pad0[0xf8];
    std::string Name;
};
static_assert(offsetof(TheaterTypeCM, Name)==0xf8);
struct TheaterObjectCM {
    std::uint8_t Pad0[0x298];
    TheaterTypeCM* Type;
};
static_assert(offsetof(TheaterObjectCM, Type)==0x298);
}
namespace leaf {
// Original name unknown. The anchor helper may update the effect between calls.
float* Interpolate_Effect_Anchors_CM(void* object, const void* first, const void* second, float fraction, float* result, std::uint8_t alternate) {
    auto* self=static_cast<EffectAnchorsCM*>(object);
    float anchor[3];
    const bool first_ok=static_cast<bool>(leaf::Resolve_Object_Location_SK(object,first,anchor,alternate));
    const float* fallback=alternate ? self->Alternate : self->Primary;
    const float x=first_ok ? anchor[0] : fallback[0];
    const float y=first_ok ? anchor[1] : fallback[1];
    const float z=first_ok ? anchor[2] : fallback[2];
    const bool second_ok=static_cast<bool>(leaf::Resolve_Object_Location_SK(object,second,anchor,alternate));
    fallback=alternate ? self->Alternate : self->Primary;
    const float end_x=second_ok ? anchor[0] : fallback[0];
    const float end_y=second_ok ? anchor[1] : fallback[1];
    const float end_z=second_ok ? anchor[2] : fallback[2];
    result[2]=(end_z-z)*fraction+z;
    result[1]=(end_y-y)*fraction+y;
    result[0]=(end_x-x)*fraction+x;
    return result;
}
REIMPL_REPLACE(0x14049a4b0, Interpolate_Effect_Anchors_CM);
// Original name unknown. Alternating strings are object name and theater.
bool Has_Object_Theater_Entry_CM(void* object, void* target, std::uint8_t land) {
    auto* self=static_cast<TheaterEntriesCM*>(object);
    auto* game_object=static_cast<TheaterObjectCM*>(target);
    if (!game_object) return false;
    for (std::int32_t index=0; index<self->Count; index+=2) {
        if (foundation::Compare_Case_Insensitive(game_object->Type->Name.c_str(),self->Entries[index].c_str())==0 &&
            foundation::Compare_Case_Insensitive(self->Entries[index+1].c_str(),land ? "land" : "space")==0) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1404471b0, Has_Object_Theater_Entry_CM);
}
