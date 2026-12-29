#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::modifiers {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Ordered-map nodes, vector of 48-byte modifiers at +0x28.
template<class T> struct Modifier { T Value; std::uint8_t Unknown[0x2c]; };
template<class T> struct Node { Node* Left; Node* Parent; Node* Right; std::uint8_t Color,Nil,Unknown[6]; std::uint64_t Key; Modifier<T>* First; Modifier<T>* Last; Modifier<T>* End; };
template<class T> struct Reduction { Node<T>* Head; std::uint64_t Count; T Lower,Upper; std::uint8_t HasLower,HasUpper; };
FIELD(Modifier<float>,Value,0); FIELD(Modifier<std::int32_t>,Value,0);
FIELD(Node<float>,Left,0); FIELD(Node<float>,Parent,8); FIELD(Node<float>,Right,0x10); FIELD(Node<float>,Nil,0x19);
FIELD(Node<float>,First,0x28); FIELD(Node<float>,Last,0x30); static_assert(sizeof(Modifier<float>)==0x30);
FIELD(Reduction<float>,Head,0); FIELD(Reduction<float>,Lower,0x10); FIELD(Reduction<float>,Upper,0x14);
FIELD(Reduction<float>,HasLower,0x18); FIELD(Reduction<float>,HasUpper,0x19);
FIELD(Node<std::int32_t>,Left,0); FIELD(Node<std::int32_t>,Parent,8); FIELD(Node<std::int32_t>,Right,0x10); FIELD(Node<std::int32_t>,Nil,0x19);
FIELD(Node<std::int32_t>,First,0x28); FIELD(Node<std::int32_t>,Last,0x30); static_assert(sizeof(Modifier<std::int32_t>)==0x30);
FIELD(Reduction<std::int32_t>,Head,0); FIELD(Reduction<std::int32_t>,Lower,0x10); FIELD(Reduction<std::int32_t>,Upper,0x14);
FIELD(Reduction<std::int32_t>,HasLower,0x18); FIELD(Reduction<std::int32_t>,HasUpper,0x19);
static_assert(sizeof(Node<float>)==0x40 && sizeof(Reduction<float>)==0x20);
#undef FIELD
using FloatCombine=float(*)(void*,const float*,const float*);
using FloatCompare=std::uint8_t(*)(void*,const float*,const float*);
float Sum_Extremes(void* reduction);
float Sum_Maxima(void* reduction);
struct Settings {Reduction<float> Trees[11];};
// Apply the same initial bounds to full settings and single-stat reads.
void Set_Default_Bounds(Reduction<float>& tree, std::size_t index) noexcept;
static_assert(sizeof(Settings)==0x160);
void Erase_Modifier_Tree(void* tree,void* allocator,void* node);
void Destroy_Modifier_Values(void* values);
void Destroy_Modifier_Tree(void* tree);
// Process-lifetime default holder; shutdown is idempotent and never initializes it.
const void* Default_Modifier_State();
void Destroy_Default_Modifier_State() noexcept;
// Temporary reduction owns partial merge results as well as completed trees.
class Float_Reduction_Owner {
public:
 Reduction<float> Value{};
 Float_Reduction_Owner();
 ~Float_Reduction_Owner();
 Float_Reduction_Owner(const Float_Reduction_Owner&)=delete;
 Float_Reduction_Owner& operator=(const Float_Reduction_Owner&)=delete;
};
class SettingsOwner {
public:
    Settings Value;
    SettingsOwner();
    ~SettingsOwner();
    SettingsOwner(const SettingsOwner&)=delete;
    SettingsOwner& operator=(const SettingsOwner&)=delete;
};
}
