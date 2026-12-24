#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include <charconv>
#include <cstddef>
#include <cstring>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
namespace {
struct NumericTokenOwnerCU {std::uint8_t Unknown[0x1e8];std::string Tokens;};
static_assert(offsetof(NumericTokenOwnerCU,Tokens)==0x1e8);
}
namespace leaf {
void Append_Numeric_Token_CU(void* object,std::int32_t value) {
    if(static_cast<std::uint8_t>(leaf::Contains_Integer_Text_TW(object,value)))return;
    char buffer[16];std::memset(buffer,0,12);
    const auto converted=std::to_chars(buffer,buffer+sizeof buffer,value,10);
    *converted.ptr=0;
    auto& tokens=static_cast<NumericTokenOwnerCU*>(object)->Tokens;
    if(tokens.empty())tokens.assign(buffer);
    else {tokens.push_back(',');tokens.append(buffer);}
}
REIMPL_REPLACE(0x140203ee0,Append_Numeric_Token_CU);
}
