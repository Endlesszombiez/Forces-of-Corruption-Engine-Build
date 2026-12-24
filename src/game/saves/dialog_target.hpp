#pragma once
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <string>
#include <string_view>
#include <utility>

namespace engine::saves {
struct Dialog_Target {
    std::int32_t Slot;
    std::wstring Name;
};
inline bool Same_Save_Name(std::wstring_view a,std::wstring_view b) {
    return a.size()==b.size() && (a.empty() ||
        CompareStringOrdinal(a.data(),static_cast<int>(a.size()),b.data(),static_cast<int>(b.size()),TRUE)==CSTR_EQUAL);
}
inline bool Reserved_Manual_Name(std::wstring_view name) {
    return Same_Save_Name(name,L"[AutoSave]") || Same_Save_Name(name,L"[QuickSave]");
}
// The list is sorted for display. Its row IDs are the original metadata offsets.
// Compare against on-disk basenames, not the historical titles inside the saves.
template<class Lookup>
Dialog_Target Resolve_Dialog_Target(std::wstring_view edited,std::int32_t count,Lookup basename) {
    for(std::int32_t slot=0;slot<count;++slot) {
        auto name=basename(slot);
        if(Same_Save_Name(name,edited)) return {slot,std::move(name)};
    }
    return {count,std::wstring(edited)};
}
std::wstring Listed_Save_Basename(std::int32_t slot);
// True only for a fresh name. Existing slots open the ordinary Yes/No dialog.
bool Prepare_Manual_Save(const game_stl::WString& name);
}
