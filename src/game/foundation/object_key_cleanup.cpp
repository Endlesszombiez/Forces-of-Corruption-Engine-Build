#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstddef>
namespace {
struct ObjectKeyRecord {std::int32_t ObjectId;std::uint32_t Pad04;void* Type;std::uint64_t Key;std::int32_t Extra;};
static_assert(offsetof(ObjectKeyRecord,Type)==8 && offsetof(ObjectKeyRecord,Key)==0x10 && offsetof(ObjectKeyRecord,Extra)==0x18);
// 1404ad530. Empty record: ObjectId 0x3fffff (no object), other fields zero.
void Clear_Object_Key_Record_Impl(ObjectKeyRecord* record) {
    record->ObjectId = 0x3fffff;
    record->Type = nullptr;
    record->Key = 0;
    record->Extra = 0;
}

}
void leaf::Clear_Object_Key_Record(void* self){Clear_Object_Key_Record_Impl(static_cast<ObjectKeyRecord*>(self));}
REIMPL_REPLACE(0x1404ad530,leaf::Clear_Object_Key_Record);
