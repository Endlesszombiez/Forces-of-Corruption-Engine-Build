#include "game/modes/manager.hpp"
#include "game/behaviors/simple_b/imposing_presence_behavior.hpp"
#include "game/foundation/root_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"

ImposingPresenceBehaviorClass::ImposingPresenceBehaviorClass() = default;

ImposingPresenceBehaviorClass::~ImposingPresenceBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1406249e0, ImposingPresenceBehaviorClass);

void* ImposingPresenceBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x140624aa0, ImposingPresenceBehaviorClass, Get_Behavior_Interface);

namespace {
// Byte-offset access to game objects and their sub-objects, whose types are
// not recovered yet.
template <class T>
T& presence_field(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}
}  // namespace

// 0x140624ab0. Base update, then every object found in the area query around
// the owner is handed the owner when it passes the checks: its flags at +0x3a0
// lack 0x42, 0x140370630 accepts its level (+0x298) against the owner's, its
// byte at +0x339 is not 0xff, and its Get_Interface(7) is non-null. The area is
// the owner's position (+0x78, +0x7c, +0x80) with the level's value at +0x1628
// as the extent on all three axes. Returns kUpdateResult (0x650000).
std::uint32_t ImposingPresenceBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void* query = reinterpret_cast<void*>(tiny::Get_Qword_Field<0xd8>(presence_field<void*>(manager, 0x18)));
    float area[6];
    area[0] = presence_field<float>(object, 0x78);
    area[1] = presence_field<float>(object, 0x7c);
    area[2] = presence_field<float>(object, 0x80);
    const float extent = presence_field<float>(presence_field<void*>(object, 0x298), 0x1628);
    area[3] = extent;
    area[4] = extent;
    area[5] = extent;
    leaf::Query_Spatial_Bounds_VW(query, area);
    // The results are a linked list: the element at node+8 points 0x28 past
    // the game object, and the next node is at node+0x18.
    for (void* node = presence_field<void*>(query, 0x8); node != nullptr;
         node = presence_field<void*>(node, 0x18)) {
        void* element = presence_field<void*>(node, 0x8);
        auto* other = static_cast<GameObjectClass*>(
            element != nullptr ? static_cast<void*>(static_cast<std::uint8_t*>(element) - 0x28)
                               : nullptr);
        if (other == nullptr || (presence_field<std::uint8_t>(other, 0x3a0) & 0x42) != 0) continue;
        if (static_cast<char>(leaf::Record_Lists_Contain_Key_CH(presence_field<void*>(other, 0x298),
                               presence_field<void*>(object, 0x298))) == 0) {
            continue;
        }
        if (presence_field<std::uint8_t>(other, 0x339) == 0xff) continue;
        void* interface_part = reinterpret_cast<IRootClass*>(other)->Get_Interface(7);
        if (interface_part != nullptr) {
            leaf::Record_Recent_Target_RP(interface_part, object);
        }
    }
    return kUpdateResult;
}
REIMPL_METHOD(0x140624ab0, ImposingPresenceBehaviorClass, Update);

const char* ImposingPresenceBehaviorClass::Get_Name() {
    return "ImposingPresenceBehaviorClass";
}
REIMPL_METHOD(0x140624a90, ImposingPresenceBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Imposing_Presence_Behavior() {
    return new ImposingPresenceBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x140624a40, behaviors::Create_Imposing_Presence_Behavior);
