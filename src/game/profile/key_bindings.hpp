#pragma once
#include "game/foundation/owned_trivial_vector.hpp"
#include <cstdint>

struct KeySetting {
    std::uint32_t Keycode;
    std::uint32_t Modifier;
};
static_assert(sizeof(KeySetting) == 8);
namespace profile_keys {
inline constexpr int kBindingCount = 153;
using Storage = DynamicVectorClass<KeySetting>;
void Initialize_Defaults(Storage* settings);
void Set_Derived_Row(Storage* settings, std::uint32_t index, std::int32_t key);
void Set_Unique(Storage* settings, std::int32_t index, std::int32_t key, std::int32_t modifier);
void Set_Unique_Pair(Storage* settings, std::int32_t index, const KeySetting* pair);
void Copy_Assign(Storage* destination, const Storage* source);
// Return the first matching pair except skip; negative skips match no row.
std::int32_t Find_Conflict(const Storage* settings, std::int32_t skip, const KeySetting* pair) noexcept;
// Compare left's active prefix. Right must have backing storage for that many
// rows; its active count is intentionally ignored, as in the recovered method.
bool Prefix_Equal(const Storage* left, const Storage* right) noexcept;
void Save(Storage* settings, void** key);
void Load(Storage* settings, void** key);
}  // namespace profile_keys

// The recovered 0x18-byte vector layout with actual native lifetime/vtable.
class Key_Settings : public foundation::OwnedTrivialVector<KeySetting> {
public:
    Key_Settings() { profile_keys::Initialize_Defaults(Storage()); }
};
static_assert(sizeof(Key_Settings) == 0x18);
