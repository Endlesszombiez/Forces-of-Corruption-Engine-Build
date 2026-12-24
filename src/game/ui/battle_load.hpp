#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::ui {
// Owned battle-loading payload. Activity/Started remain in Dialog_Activity().
// Defaults match the image's initialized data and loader-zeroed BSS.
struct Battle_Load_State {
    std::int32_t Dialog=-1, Kind=-1;
    std::uint32_t Value=0xffffffff;
    float Progress_Max=1.0f;
    game_stl::String Map{{},0,15}, Original_Map{{},0,15};
    std::uint8_t Ready=0, Has_Map=0, Script_Override=0;
    void* Preview=nullptr;
    std::uint32_t Last_Tick=0;
    float Progress=0, Displayed_Progress=0;
    std::uint32_t Mode=0;
    std::uint64_t Context=0;
    // Nine contiguous floats each. Original block clears overlap elements4/8;
    // keep those aliases within these arrays rather than separate storage.
    float Smoothed[9]{}, Targets[9]{};
    std::int32_t Player_Count=0;
    std::uint32_t State=0;
    std::int32_t Players[9]{};
    float Progress_Base=0;
    void* Player_List=nullptr; // Borrowed from the player registry.
    void* Notification=nullptr;
    const char* Progress_Control=nullptr; // Borrowed control name.
    void* Render_Target=nullptr;
    void* Object=nullptr; // Retained through virtual slots0/1.
    void* Depth_Buffer=nullptr;
};
inline Battle_Load_State& Battle_Load(){static Battle_Load_State state;return state;}
// Existing leaf records use typed views of the same payload (including raw
// float-bit block clears). Keep all views attached to this single owner.
template<class T,class U> T* Battle_Load_Field(U& field){return reinterpret_cast<T*>(&field);}
inline void Assign_Battle_Load_Object(void* object){
    auto& current=Battle_Load().Object;
    if(current==object)return;
    using Method=void(*)(void*);
    if(current)(*static_cast<Method**>(current))[1](current);
    current=object;
    if(object)(*static_cast<Method**>(object))[0](object);
}
inline void Release_Battle_Load_Reference(void* object){
    if(object){using Method=void(*)(void*);(*static_cast<Method**>(object))[1](object);}
}
inline void Destroy_Battle_Load_Map(){game_stl::Tidy(&Battle_Load().Map);}
inline void Destroy_Battle_Load_Original_Map(){game_stl::Tidy(&Battle_Load().Original_Map);}
// Original at-exit releases do not clear the slot. Normal dialog close uses
// Assign_Battle_Load_Object(nullptr), which does clear it.
inline void Finalize_Battle_Load_Object(){Release_Battle_Load_Reference(Battle_Load().Object);}
inline void Finalize_Battle_Load_Target(){Release_Battle_Load_Reference(Battle_Load().Render_Target);}
inline void Finalize_Battle_Load_Depth(){Release_Battle_Load_Reference(Battle_Load().Depth_Buffer);}
}
