#include "game/render/fill_rect.hpp"
// Original names unknown except for RTTI class names. See REPORT.txt for
// receiver and signature evidence for the indirect calls.
#include "core/hook.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/statics/tiny_templates.hpp"

#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace {

// alD3dEffect, RTTI 0x14081d670. D3DXCreateEffect in 0x1401ae720
// writes the ID3DXEffect interface at +0x68; +0x70 is the technique handle.
struct Effect_LW {
    std::uint8_t Unknown_00[0x68];
    void* Effect;
    void* Technique;
};
static_assert(offsetof(Effect_LW, Effect) == 0x68);
static_assert(offsetof(Effect_LW, Technique) == 0x70);

// FillRectClass (RTTI 0x140859990), position fields as read by 0x140268310.

}  // namespace

namespace leaf {



std::uint64_t Query_Performance_Counter_LW() {
    LARGE_INTEGER counter;
    using Query_Counter = BOOL (WINAPI*)(LARGE_INTEGER*);
    (*reimpl::at<Query_Counter>(reimpl::Import::KERNEL32_QueryPerformanceCounter))(&counter);
    return static_cast<std::uint64_t>(counter.QuadPart);
}
REIMPL_REPLACE(0x140216490, leaf::Query_Performance_Counter_LW);

// Native Miles file callbacks: game/audio/miles_files.cpp.

float DrawTextClass_Half_Height_LW(void* self) {
    // DrawTextClass slot 17, float Get_Height(); implementation 0x14025b690.
    // Receivers in 0x1401e6c90/0x1401f0270 are constructed by 0x14025b070.
    using Get_Height = float (*)(void*);
    auto function = (*reinterpret_cast<Get_Height* const*>(self))[17];
    return function(self) * 0.5f;  // .rdata 0x1408007c0 = 0.5f.
}
REIMPL_REPLACE(0x14025b670, leaf::DrawTextClass_Half_Height_LW);

std::int32_t Remove_Memory_Font_LW(void* /*unused*/, void* resource) {
    return resource ? RemoveFontMemResourceEx(resource) : 0;
}
REIMPL_REPLACE(0x140261260, leaf::Remove_Memory_Font_LW);

void* SceneClass_Get_Root_LW(void* self) {
    // SceneClass slot 15 returns alScene*: SimpleSceneClass 0x1401cec50,
    // RtsSceneClass 0x1402734b0; SceneClass itself has purecall in this slot.
    using Get_Scene = void* (*)(void*);
    auto function = (*reinterpret_cast<Get_Scene* const*>(self))[15];
    void* scene = function(self);
    // Recovered 0x140199c20 reads alScene's root at +0x208.
    return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x208>(scene));
}
REIMPL_REPLACE(0x140267a50, leaf::SceneClass_Get_Root_LW);

void* FillRectClass_Translate_LW(void* self, float x, float y) {
    return reinterpret_cast<void*>(engine::graphics::Translate_Fill_Rect(self,x,y));
}
REIMPL_REPLACE(0x140268310, leaf::FillRectClass_Translate_LW);

}  // namespace leaf
