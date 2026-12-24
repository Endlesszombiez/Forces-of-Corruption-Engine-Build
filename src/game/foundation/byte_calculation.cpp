#include "byte_calculation.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "core/hook.hpp"
namespace leaf {
using engine::calculation::ByteCalculation;
std::uint32_t And_Byte_Values_SG(void*, const std::uint8_t* left, const std::uint8_t* right) { return *left & *right; }
REIMPL_REPLACE(0x14027f1e0, leaf::And_Byte_Values_SG);
std::uint32_t Calculate_Clamped_Byte_MT(void* self, void* operation) {
    auto* value = static_cast<ByteCalculation*>(self);
    auto* head = value->Head;
    auto* node = head->Next;
    std::uint8_t result = 0;
    while (node != head) {
        if (node == head->Next) result = node->Value;
        else {
            // CalculationOp<bool> slot 0: BitwiseAnd 14027f1e0, BitwiseOr 1404b6b00.
            // Both take (this, const byte*, const byte*) and return a byte in al.
            using OpFn = std::uint8_t (*)(void*, const std::uint8_t*, const std::uint8_t*);
            result = (*reinterpret_cast<OpFn* const*>(operation))[0](operation, &result, &node->Value);
            head = value->Head;
        }
        node = node->Next;
    }
    if (value->HasMinimum == 1 && result < value->Minimum) result = value->Minimum;
    if (value->HasMaximum == 1 && result >= value->Maximum) result = value->Maximum;
    return result;
}
REIMPL_REPLACE(0x1402800d0, leaf::Calculate_Clamped_Byte_MT);
}
namespace {
std::uint8_t And(void* self,const std::uint8_t* left,const std::uint8_t* right){
    return static_cast<std::uint8_t>(leaf::And_Byte_Values_SG(self,left,right));
}
const engine::calculation::ByteOperation EligibilityTable[1]={And};
}
namespace engine::calculation {
std::uint32_t And_Values(void* calculation){
    const auto* table=EligibilityTable;
    return leaf::Calculate_Clamped_Byte_MT(calculation,&table);
}
std::uint32_t Player_Eligibility(void* player){
    return And_Values(static_cast<std::uint8_t*>(player)+0x198);
}
std::uint8_t Coordinator_Eligibility(void* coordinator){
    return static_cast<std::uint8_t>(And_Values(static_cast<std::uint8_t*>(coordinator)+0x218));
}
std::uint8_t Planet_Control_Value(void* pack){
    return static_cast<std::uint8_t>(And_Values(static_cast<std::uint8_t*>(pack)+0x250));
}
}
REIMPL_REPLACE(0x140527520,engine::calculation::Player_Eligibility);
