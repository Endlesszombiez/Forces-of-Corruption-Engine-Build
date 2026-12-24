#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct MultiplierTable {
    std::uint8_t Unknown00[0x16a8]; std::int32_t RowCount; std::uint32_t Unknown16ac;
    std::int32_t* RowKeys; std::uint8_t Unknown16b8[0x10]; std::int32_t ColumnCount;
    std::uint32_t Unknown16cc; std::int32_t* ColumnKeys; std::uint8_t Unknown16d8[0x10]; float Values[128][128];
};
static_assert(offsetof(MultiplierTable,RowCount)==0x16a8);
static_assert(offsetof(MultiplierTable,RowKeys)==0x16b0);
static_assert(offsetof(MultiplierTable,ColumnCount)==0x16c8);
static_assert(offsetof(MultiplierTable,ColumnKeys)==0x16d0);
static_assert(offsetof(MultiplierTable,Values)==0x16e8);
}
namespace leaf {
// Original name unknown. Missing/negative entries default to one; NaNs pass.
float Find_Type_Pair_Multiplier_CV(void* self,std::int32_t row_key,std::int32_t column_key) {
    auto* table=static_cast<MultiplierTable*>(self);
    std::int32_t row=-1,column=-1;
    for(std::int32_t i=0;i<table->RowCount;++i) if(table->RowKeys[i]==row_key) { row=i; break; }
    const auto columns=table->ColumnCount;
    for(std::int32_t i=0;i<columns;++i) if(table->ColumnKeys[i]==column_key) { column=i; break; }
    if(row<0 || row>=table->RowCount || column<0 || column>=columns) return 1.0f;
    const float result=table->Values[row][column];
    return result<0.0f?1.0f:result;
}
REIMPL_REPLACE(0x1402c7d80,Find_Type_Pair_Multiplier_CV);
}
