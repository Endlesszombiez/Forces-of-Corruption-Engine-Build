#include "core/hook.hpp"
#include "game/foundation/root_class.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// GameObjectClass interface 18 is the table owner consumed by 1404f58e0/1404f5900.
struct PlayerIndex { std::uint8_t Unknown00[0x48]; std::int32_t Index; };
static_assert(offsetof(PlayerIndex, Index) == 0x48);
struct PlayerRecord {
    std::uint8_t Unknown00[0x1c]; std::int32_t Scalar;
    std::int32_t Pair[2]; std::int32_t Triple[3];
    std::uint8_t Unknown34[4]; std::int32_t Other;
    std::uint8_t Unknown3c[4]; std::int32_t* Scalars;
    std::uint8_t Unknown48[0x10]; std::int32_t (*Pairs)[2];
    std::uint8_t Unknown60[0x10]; std::int32_t (*Triples)[3];
    std::uint8_t Unknown78[0x28]; std::int32_t* Others;
};
static_assert(offsetof(PlayerRecord, Scalar) == 0x1c);
static_assert(offsetof(PlayerRecord, Pair) == 0x20);
static_assert(offsetof(PlayerRecord, Triple) == 0x28);
static_assert(offsetof(PlayerRecord, Other) == 0x38);
static_assert(offsetof(PlayerRecord, Scalars) == 0x40);
static_assert(offsetof(PlayerRecord, Pairs) == 0x58);
static_assert(offsetof(PlayerRecord, Triples) == 0x70);
static_assert(offsetof(PlayerRecord, Others) == 0xa0);
}
namespace leaf {
std::uint32_t Copy_Player_Record_Defaults_MT(void*, void* object, void* player) {
    if (!object) return 0;
    const auto index = static_cast<PlayerIndex*>(player)->Index;
    // GameObjectClass/IRootClass slot 2 Get_Interface; implementation 140395ac0.
    void* table = static_cast<IRootClass*>(object)->Get_Interface(18);
    if (!table) return 0;
    auto count = engine::behaviors::Table_Count_18_Or_Zero(table);
    for (std::int32_t i = 0; i < count;) {
        auto* record = static_cast<PlayerRecord*>(engine::behaviors::Pointer_Table_Entry_Or_Null(table, i));
        ++i;
        record->Scalars[index] = record->Scalar;
        auto* pairs = record->Pairs;
        pairs[index][0] = record->Pair[0]; pairs[index][1] = record->Pair[1];
        auto* triples = record->Triples;
        triples[index][0] = record->Triple[0];
        const auto second = record->Triple[1];
        auto* others = record->Others;
        triples[index][1] = second;
        triples[index][2] = record->Triple[2]; others[index] = record->Other;
        count = engine::behaviors::Table_Count_18_Or_Zero(table);
    }
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x140657ce0, leaf::Copy_Player_Record_Defaults_MT);
// AI visibility bytes retain raw values rather than normalizing to bool.
// Invalid capacities and failed allocations follow the native vector policy.
void Resize_Bool_Vector_PO(void* self,std::int32_t count,std::uint8_t setCount,std::uint8_t copyOld) {
    foundation::resize_trivial_vector(static_cast<DynamicVectorClass<std::uint8_t>*>(self),
        static_cast<std::uint32_t>(count),setCount!=0,copyOld!=0);
}
REIMPL_REPLACE(0x1404f5cb0,leaf::Resize_Bool_Vector_PO);
}
