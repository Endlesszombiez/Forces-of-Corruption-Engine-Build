#pragma once
#include <cstdint>
namespace foundation {
// Recovered78591c:forward UTF16 copy,then zero padding;returns destination.
inline wchar_t* Copy_Wide_Characters_Padded(wchar_t* destination,const wchar_t* source,std::uint64_t count) noexcept {
    auto* output=destination;
    while(count){
        const auto value=*source++;*output++=value;--count;
        if(!value){while(count){*output++=0;--count;}break;}
    }
    return destination;
}
}
