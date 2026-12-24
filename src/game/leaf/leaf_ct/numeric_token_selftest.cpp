#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
namespace game {
void Run_Numeric_Token_Selftest(FILE* out) {
    struct Owner {std::uint8_t Prefix[0x1e8];std::string Tokens;};
    static_assert(offsetof(Owner,Tokens)==0x1e8);
    unsigned fixture=0;
    for(const char* initial:{"","0","1","-1","12,34","1,1,1",",","abc","123456789012345","1234567890123456","0000000000000000000000000000000000000000000000000000000000000001"})
    for(std::int32_t value:{0,1,-1,12,34,12345,2147483647,(-2147483647-1)}) {
        Owner object{};object.Tokens=initial;
        reimpl::call<void>(0x140203ee0,&object,value);
        reimpl::call<void>(0x140203ee0,&object,value);
        std::fprintf(out,"numeric_token %u %llu %llu",fixture++,static_cast<unsigned long long>(object.Tokens.size()),static_cast<unsigned long long>(object.Tokens.capacity()));
        for(unsigned char byte:object.Tokens)std::fprintf(out," %02x",byte);std::fputc('\n',out);
    }
}
}
