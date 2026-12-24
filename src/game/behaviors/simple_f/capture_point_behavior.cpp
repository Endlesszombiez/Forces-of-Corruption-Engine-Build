#include <algorithm>
#include <array>
#include <new>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/behaviors/simple_f/capture_point_behavior.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"

namespace {
void Install_Capture_Point_Primary(CapturePointBehaviorClass* self){
    static const std::array<void*,26> table=[self]{
        std::array<void*,26> slots{};
        std::copy_n(*reinterpret_cast<void***>(self),slots.size(),slots.data());
        slots[11]=reinterpret_cast<void*>(&leaf::Apply_Owner_Model_Color_YL);
        return slots;
    }();
    *reinterpret_cast<void***>(self)=const_cast<void**>(table.data());
}
}
CapturePointBehaviorClass::CapturePointBehaviorClass() {
    Install_Capture_Point_Primary(this);
}

CapturePointBehaviorClass::~CapturePointBehaviorClass() {
    // Empty in the original; the deleting form frees 0x40 bytes.
}
REIMPL_DELETING_DESTRUCTOR(0x140500930, CapturePointBehaviorClass);

std::uint32_t CapturePointBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Existing recovered update owns capture progress, animation and ownership changes.
    return static_cast<std::uint32_t>(leaf::Update_Capture_ZU(this, object, frame));
}

void CapturePointBehaviorClass::Initialize_Object(GameObjectClass* object) {
    // Tail-jumps to 0x140390420 only for a non-null object whose +0x1e0 qword is zero.
    if (object == nullptr) return;
    auto* bytes = reinterpret_cast<std::uint8_t*>(object);
    if (*reinterpret_cast<std::uint64_t*>(bytes + 0x1e0) != 0) return;
    gameobject::Create_Capture_Point_Data(object);
}
REIMPL_METHOD(0x140500990, CapturePointBehaviorClass, Initialize_Object);

void* CapturePointBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1405016e0, CapturePointBehaviorClass, Get_Behavior_Interface);

const char* CapturePointBehaviorClass::Get_Name() {
    return "CapturePointBehaviorClass";
}
REIMPL_METHOD(0x1405012f0, CapturePointBehaviorClass, Get_Name);

void CapturePointBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    // Base attach first (0x1404c2f90), then a tail call to 0x140501710 with
    // `this` only (the helper reads owner +0x2a0 and matches "MeshAdditive"
    // names), through the existing native shader-cloning implementation.
    BehaviorClass::Attach_To_Object(object);
    leaf::Clone_Additive_Mesh_Shaders_PG(this);
}
REIMPL_METHOD(0x1405016f0, CapturePointBehaviorClass, Attach_To_Object);

void CapturePointBehaviorClass::operator delete(void* p) noexcept {foundation::Deallocate(p);}

namespace behaviors {
BehaviorClass* Create_CapturePoint_Behavior() {
    void* memory=foundation::Allocate(sizeof(CapturePointBehaviorClass));
    try{return ::new(memory)CapturePointBehaviorClass;}catch(...){foundation::Deallocate(memory);throw;}
}
}  // namespace behaviors
REIMPL_REPLACE(0x1405009b0, behaviors::Create_CapturePoint_Behavior);
