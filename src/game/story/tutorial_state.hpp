#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
namespace engine::tutorial {
using Show_Callback=void(*)(const char*,std::uint8_t);
using Leaving_Callback=void(*)(std::uint8_t);
struct Record {void* Value;game_stl::String Name,Description;};
static_assert(sizeof(Record)==0x48 && offsetof(Record,Name)==8 && offsetof(Record,Description)==0x28);
struct Tutorial_State {
    Show_Callback Show;
    Leaving_Callback Leaving;
    DynamicVectorClass<Record*> Events;
    DynamicVectorClass<Record*> PendingEvents;
    std::uint16_t EnabledFlags;
    std::uint8_t EventFlag;
    std::uint8_t Unknown043[0x2d];
    std::uint16_t StateFlags;
    std::uint8_t StateFlag;
    std::uint8_t Unknown073[0x1];
    float Weight;
    void* Font;
    void* Pending_Map;
    std::uint64_t InvalidId;
    DynamicVectorClass<std::uint32_t> Ships;
    DynamicVectorClass<std::uint32_t> PendingShips;
    DynamicVectorClass<void*> Factions;
    std::uint64_t NameState;
    game_stl::String Name;
    game_stl::String Description;
    std::uint8_t TriggerFlag;
    std::uint8_t Unknown121[0x7];
    game_stl::String Trigger;
    std::uint8_t Unknown148[0x8];
    game_stl::String Target;
    std::uint8_t TargetFlag;
    std::uint8_t Unknown171[0x7];
    game_stl::String Message;
    std::uint8_t Unknown198[0x8];
    game_stl::String Hint;
    std::uint8_t Unknown1c0[0x10];
    std::uint8_t MessageFlag;
    std::uint8_t Unknown1d1[0xf];
    std::uint8_t Active;
    std::uint8_t Unknown1e1[0x13];
    std::uint16_t ActionFlags;
    std::uint8_t Unknown1f6[0x2];
    game_stl::String Action;
    std::uint8_t Unknown218[0x8];
    std::uint64_t Link0;
    std::uint64_t Link1;
    std::uint64_t Link2;
    std::uint64_t Link3;
    std::uint8_t Unknown240[0x28];
    DynamicVectorClass<game_stl::String> Names;
    DynamicVectorClass<void*> Objects;
    std::uint32_t ObjectFlags;
    std::uint16_t ObjectFlags2;
    std::uint8_t ObjectFlag;
    std::uint8_t Unknown29f[0x1];
    DynamicVectorClass<void*> ObjectList0;
    DynamicVectorClass<void*> ObjectList1;
    DynamicVectorClass<void*> ObjectList2;
    DynamicVectorClass<void*> ObjectList3;
    DynamicVectorClass<void*> ObjectList4;
};
static_assert(sizeof(Tutorial_State)==0x318 && offsetof(Tutorial_State,Leaving)==8);
static_assert(offsetof(Tutorial_State,Events)==0x10 && offsetof(Tutorial_State,PendingEvents)==0x28);
static_assert(offsetof(Tutorial_State,Font)==0x78 && offsetof(Tutorial_State,Pending_Map)==0x80);
static_assert(offsetof(Tutorial_State,InvalidId)==0x88 && offsetof(Tutorial_State,Factions)==0xc0);
static_assert(offsetof(Tutorial_State,Name)==0xe0 && offsetof(Tutorial_State,Names)==0x268);
static_assert(offsetof(Tutorial_State,Objects)==0x280 && offsetof(Tutorial_State,ObjectList4)==0x300);
void* Construct(void*);
void Destroy(void*) noexcept;
void Reset(void*) noexcept;
// 448e30: clear object-list counts and release only the primary object buffer.
void Reset_Object_Buffer(void*);
bool Initialize(void*,Show_Callback,Leaving_Callback,void* font);
void Show(void*,const char*,std::uint8_t);
Tutorial_State& State();
void Initialize_Owned();
void Shutdown_Owned() noexcept;
// Full resource shutdown releases the retained font before the font manager.
// Ordinary tutorial reset preserves it and pending campaign/callback state.
void Release_Font_Binding() noexcept;
void* Field_Storage(std::size_t offset);
template<class T> T* Field(std::size_t offset){return static_cast<T*>(Field_Storage(offset));}
}
