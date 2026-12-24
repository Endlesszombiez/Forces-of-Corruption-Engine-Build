// Leaf group dz: a threshold test on a choice record and a reset routine for a
// named sub-object. Original names are unknown; the names describe what each
// routine does.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"

namespace leaf_dz {
namespace {

// Object with a std::string name at +0 and a sub-object at +0x20, followed by
// fields at +0x3c (uint16), +0x3e (byte), +0x40 and +0x44 (floats).
struct NamedSubObject {
    statics::GameString Name;  // game-owned std::string
    std::uint8_t SubObject20[0x1c];
    std::uint16_t Field3c;
    std::uint8_t Field3e;
    std::uint8_t Unknown3f;
    float Field40;
    float Field44;
};
static_assert(offsetof(NamedSubObject, SubObject20) == 0x20);
static_assert(offsetof(NamedSubObject, Field3c) == 0x3c);
static_assert(offsetof(NamedSubObject, Field3e) == 0x3e);
static_assert(offsetof(NamedSubObject, Field40) == 0x40);
static_assert(offsetof(NamedSubObject, Field44) == 0x44);

}  // namespace

// 0x140523780. Choice record `record` holds a float threshold at +4. A null
// object fails. A threshold of 0 or below passes (the comparison is written as
// 0 >= threshold, so a NaN threshold falls through to the second test, as in
// the original's comiss/jb order). Otherwise passes when the object's float at
// +0x70 is at least the threshold.
struct ChoiceRecord {
    std::uint8_t Unknown00[4];
    float Threshold;
};
static_assert(offsetof(ChoiceRecord, Threshold) == 4);
struct ChoiceObject {
    std::uint8_t Unknown00[0x70];
    float Value;
};
static_assert(offsetof(ChoiceObject, Value) == 0x70);

bool Choice_Threshold_Test(const ChoiceRecord* record, const ChoiceObject* object) {
    if (object == nullptr) return false;
    const float threshold = record->Threshold;
    if (0.0f >= threshold) return true;
    return object->Value >= threshold;
}

// 0x140521bc0. Clears the name at +0 (reset to the empty small-string state,
// freeing any heap buffer), sets the two floats at +0x40/+0x44 to -1.0f and
// clears the word at +0x3c and the byte at +0x3e. The sub-object at +0x20 is
// passed to 0x140066600 (not recovered) before the name is cleared.
void Reset_Name_And_Sub_Object_Fields(NamedSubObject* self) {
    self->Field3c = 0;
    self->Field40 = -1.0f;
    self->Field44 = -1.0f;
    self->Field3e = 0;
    leaf::Tidy_Vector_Of_Strings_IY(static_cast<void*>(self->SubObject20));
    statics::Tidy_Game_String(&self->Name);  // frees through the game allocator
}

}  // namespace leaf_dz

REIMPL_REPLACE(0x140523780, leaf_dz::Choice_Threshold_Test);
REIMPL_REPLACE(0x140521bc0, leaf_dz::Reset_Name_And_Sub_Object_Fields);
namespace leaf { void Reset_Name_And_Sub_Object_Fields_KY_Entry(void* self) { leaf_dz::Reset_Name_And_Sub_Object_Fields(static_cast<leaf_dz::NamedSubObject*>(self)); } }  // 0x140521bc0
