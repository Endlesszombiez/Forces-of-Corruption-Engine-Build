#pragma once
#include "game/foundation/string_case.hpp"
#include <cstdint>
#include <cstring>
namespace audio {
// Audition consumers mutate caller storage, including English names. MP3 takes
// precedence over WAV even when WAV occurs earlier. A replacement truncates tail.
// Recovered tables:0x140a13fc0/0x140a13f60; valid language indices are0..10.
inline void Localize_Audition_Name(char* text,std::int32_t language) {
    foundation::Uppercase(text);
    if(language==0)return;
    static const char* const mp3[]={"_ENG.MP3","_GER.MP3","_FRE.MP3","_SPA.MP3","_ITA.MP3","_JAP.MP3","_KOR.MP3","_CHI.MP3","_RUS.MP3","_POL.MP3","_THA.MP3"};
    static const char* const waves[]={"_ENG.WAV","_GER.WAV","_FRE.WAV","_SPA.WAV","_ITA.WAV","_JAP.WAV","_KOR.WAV","_CHI.WAV","_RUS.WAV","_POL.WAV","_THA.WAV"};
    auto* table=mp3;
    auto* suffix=foundation::Find_Substring(text,table[0]);
    if(!suffix){table=waves;suffix=foundation::Find_Substring(text,table[0]);}
    if(suffix)std::strcpy(suffix,table[language]);
}
}
