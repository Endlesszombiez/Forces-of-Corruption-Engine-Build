#include <algorithm>
#include <array>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/behaviors/simple_f/select_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/leaf/leaf_abt/leaf_api_abt.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"

namespace {
// Original slot 15 consumes RDX, unlike the still-unknown base declaration.
void Cleanup_Select_Object(void* self, void* object) {
    leaf::Release_Selection_Models_PT(self, object);
    leaf::Release_Selection_References_PT(self, object);
}
REIMPL_REPLACE(0x1403c2690, Cleanup_Select_Object);
void Install_Select_Primary(SelectBehaviorClass* self) {
    // C++ has installed the derived table before entering the constructor.
    // Preserve its native methods and secondary deleting tables; replace the
    // one callback whose recovered signature differs from the base placeholder.
    static const std::array<void*,26> table = [self] {
        std::array<void*,26> result{};
        std::copy_n(*reinterpret_cast<void***>(self), result.size(), result.data());
        result[15] = reinterpret_cast<void*>(Cleanup_Select_Object);
        return result;
    }();
    *reinterpret_cast<void***>(self) = const_cast<void**>(table.data());
}
}

SelectBehaviorClass::SelectBehaviorClass() {
    // Order as in the factory: vtables, then the zeroed fields, then the two
    // floats. 1.0f / 0.075f is computed at run time in the original; the
    // compile-time value is the same IEEE single.
    Install_Select_Primary(this);
    Field44 = 0;
    Field48 = 0;
    Field4c = 0;
    Flag40 = false;
    Field50 = 0.075f;  // Exact recovered store: 0x3d99999a.
    Field54 = 1.0f / 0.075f;
}

SelectBehaviorClass::~SelectBehaviorClass() {
    // Empty in the original; the deleting form frees 0x58 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x1403c1960, SelectBehaviorClass);

void* SelectBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1403c1d60, SelectBehaviorClass, Get_Behavior_Interface);

// 0x1403c2310. The float chain below keeps the original's operation order
// (single precision, one rounding per operation); the global at 0x140b0a344
// (in .data, zero in the file) is read at run time as a float factor.
std::uint32_t SelectBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    BehaviorClass::Update(object, frame);
    // object+0xb0 is a record whose byte at +0x60 marks that the first step has
    // run; it is set before the helper 0x1403c2440 (not recovered) is called.
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xb0);
    if (record[0x60] == 0) {
        record[0x60] = 1;
        leaf::Assign_Object_Ship_Name_ACW(reinterpret_cast<std::uintptr_t>(this), object);
    }
    // object+0x3a7 is a byte flag. Flag40 is read once before 0x1403c19c0; the
    // second test re-reads object+0x3a7 as the original does.
    auto* object_bytes = reinterpret_cast<std::uint8_t*>(object);
    if (!Flag40 && object_bytes[0x3a7] == 0) {
        leaf::Create_Object_Ground_Displays_ABT(this, object);
    }
    if (object_bytes[0x3a7] != 0 && Flag40) {
        leaf::Release_Selection_References_PT(this, object);
        Flag40 = false;
    }
    leaf::Update_Object_Ground_Displays_ABN(this, object);

    const float scaled = Field54 * 2.0f;
    const float factor = *engine::simulation::Synchronizer_Field<float,0x24>();
    float x2 = scaled * factor;
    float x3 = x2 * 0.48f;
    float x1 = x2 * 0.235f;
    const float x0 = x2 + 1.0f;
    x3 = x3 * x2;
    x1 = x1 * x2;
    x3 = x3 + x0;
    x1 = x1 * x2;
    const float delta = Field44 - Field48;
    x3 = x3 + x1;
    const float field4c = Field4c;
    const float inverse = 1.0f / x3;
    float t = delta * scaled;
    t = t + Field4c;
    t = t * factor;
    const float t0 = t;
    t = t + delta;
    const float u = t0 * scaled;
    t = t * inverse;
    const float v = field4c - u;
    t = t + Field48;
    Field44 = t;
    Field4c = v * inverse;
    return kUpdateResult;
}
REIMPL_METHOD(0x1403c2310, SelectBehaviorClass, Update);

void SelectBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // The original tail-jumps to 0x140390de0 when the object is not null.
    if (object == nullptr) return;
    gameobject::Create_Select_Data(object);
}
REIMPL_METHOD(0x1403c1c50, SelectBehaviorClass, Initialize_Object);

const char* SelectBehaviorClass::Get_Name() {
    return "SelectBehaviorClass";
}
REIMPL_METHOD(0x1403c1d50, SelectBehaviorClass, Get_Name);

namespace behaviors {
BehaviorClass* Create_Select_Behavior() {
    return new SelectBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1403c1c60, behaviors::Create_Select_Behavior);
