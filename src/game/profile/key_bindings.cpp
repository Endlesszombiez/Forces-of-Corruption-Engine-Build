#include "game/profile/key_bindings.hpp"
#include "game/profile/registry_profile.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <bit>
#include <cstdio>
#include <cstring>

namespace profile_keys {
namespace {
constexpr KeySetting kUnbound{0xffffffffu, 0};
void Clear_Derived(Storage* settings, int index) {
    for (int base : {123, 133, 143}) settings->Vector[base + index] = kUnbound;
}
}
void Set_Derived_Row(Storage* settings, std::uint32_t index, std::int32_t key) {
    if (index >= 10) return;
    const auto code = static_cast<std::uint32_t>(key);
    const bool valid = code != 0xffffffffu;
    settings->Vector[123+index] = {code, valid ? 2u : 0u};
    settings->Vector[133+index] = {code, valid ? 1u : 0u};
    settings->Vector[143+index] = {code, valid ? 3u : 0u};
    if (valid) for (int i=10; i<123; ++i)
        if (settings->Vector[i].Keycode == code) settings->Vector[i] = kUnbound;
}
void Set_Unique(Storage* settings, std::int32_t index, std::int32_t key, std::int32_t modifier) {
    auto* target = &settings->Vector[index];
    const auto code = static_cast<std::uint32_t>(key), mod = static_cast<std::uint32_t>(modifier);
    *target = {code, mod};
    const int count = settings->ActiveCount;
    for (int i=0; i<count; ++i) {
        if (i == index) Set_Derived_Row(settings, static_cast<std::uint32_t>(index),
                                       std::bit_cast<std::int32_t>(target->Keycode));
        else if (settings->Vector[i].Keycode == code && settings->Vector[i].Modifier == mod) {
            settings->Vector[i] = kUnbound;
            if (i < 10) Clear_Derived(settings, i);
        }
    }
}
void Set_Unique_Pair(Storage* settings, std::int32_t index, const KeySetting* pair) {
    auto* target = &settings->Vector[index];
    target->Keycode = pair->Keycode; target->Modifier = pair->Modifier;
    const int count = settings->ActiveCount;
    for (int i=0; i<count; ++i) {
        if (i == index) Set_Derived_Row(settings, static_cast<std::uint32_t>(index),
                                       std::bit_cast<std::int32_t>(target->Keycode));
        // Reread pair: callers can alias a binding cleared earlier in this loop.
        else if (settings->Vector[i].Keycode == pair->Keycode && settings->Vector[i].Modifier == pair->Modifier) {
            settings->Vector[i] = kUnbound;
            if (i < 10) Clear_Derived(settings, i);
        }
    }
}
void Initialize_Defaults(Storage* settings) {
    // Allocate before replacing live storage; failure leaves prior bindings intact.
    Storage fresh{}; fresh.IsAllocated = settings->IsAllocated;
    foundation::resize_trivial_vector(&fresh, kBindingCount, true, false);
    std::fill_n(fresh.Vector, kBindingCount, kUnbound);
    for (int key=0x31; key<0x3a; ++key) {
        Set_Unique(&fresh, key-0x31, key, 0);
        Set_Unique(&fresh, key+0x4a, key, 2);
        Set_Unique(&fresh, key+0x54, key, 1);
        Set_Unique(&fresh, key+0x5e, key, 3);
    }
    static constexpr std::int32_t bindings[][3] = {
        {0x9,0x30,0},
        {0x84,0x30,2},
        {0x8e,0x30,1},
        {0x98,0x30,3},
        {0xa,0x41,2},
        {0xb,0x51,2},
        {0xc,0x46,0},
        {0xd,0x44,0},
        {0xe,0x47,0},
        {0xf,0x41,0},
        {0x10,0x53,0},
        {0x11,0x4d,0},
        {0x12,0x57,0},
        {0x13,0x45,0},
        {0x14,0x52,0},
        {0x15,0x42,0},
        {0x16,0x57,2},
        {0x17,0x54,0},
        {0x18,0x44,2},
        {0x19,0x5a,2},
        {0x1a,0x4a,2},
        {0x1b,0x4b,0},
        {0x1c,0x4b,2},
        {0x1d,0x47,2},
        {0x1e,0x46,2},
        {0x1f,0x4f,2},
        {0x20,0x42,2},
        {0x21,0x58,2},
        {0x22,0x48,2},
        {0x23,0x4d,2},
        {0x24,0x4e,2},
        {0x25,0x43,2},
        {0x26,0x45,2},
        {0x27,0x52,2},
        {0x28,0x55,2},
        {0x29,0x4c,2},
        {0x2a,0x53,2},
        {0x2b,0x49,2},
        {0x2c,0x54,2},
        {0x2d,0x50,2},
        {0x2e,0x4f,1},
        {0x30,0x47,1},
        {0x31,0x42,1},
        {0x32,0x48,1},
        {0x33,0x45,1},
        {0x34,0x4c,1},
        {0x35,0x4d,1},
        {0x36,0x57,1},
        {0x2f,0x54,1},
        {0x37,0x49,1},
        {0x38,0x44,1},
        {0x39,0x4a,1},
        {0x3a,0x43,1},
        {0x3b,0x4e,1},
        {0x3c,0x5a,1},
        {0x3d,0x41,1},
        {0x3e,0x4b,1},
        {0x3f,0x50,1},
        {0x40,0x53,1},
        {0x41,0x46,1},
        {0x42,0x51,1},
        {0x43,0x6d,0},
        {0x44,0xd,0},
        {0x45,0x26,0},
        {0x46,0x28,0},
        {0x47,0x25,0},
        {0x48,0x27,0},
        {0x49,0x23,0},
        {0x4a,0x21,0},
        {0x4b,0x24,0},
        {0x4c,0x2d,0},
        {0x4d,0x91,0},
        {0x4e,0x20,0},
        {0x4f,0x43,0},
        {0x50,0x7b,0},
        {0x51,0x75,0},
        {0x52,0x74,0},
        {0x53,0x9,0},
        {0x54,0x61,0},
        {0x55,0x62,0},
        {0x56,0x63,0},
        {0x57,0x59,1},
        {0x58,0x49,0},
        {0x59,0x50,0},
        {0x5a,0x4b,3},
        {0x5b,0x57,3},
        {0x5c,0x48,3},
        {0x5d,0x50,3},
        {0x5e,0x4c,3},
        {0x5f,0x4f,3},
        {0x60,0x5a,3},
        {0x61,0x56,3},
        {0x62,0x59,3},
        {0x63,0x58,3},
        {0x64,0x4d,3},
        {0x65,0xdb,3},
        {0x66,0xdd,3},
        {0x67,0xbf,3},
        {0x68,0xbc,3},
        {0x69,0xbe,3},
        {0x6a,0x4a,3},
        {0x6b,0xba,3},
        {0x6c,0x54,3},
        {0x6d,0x43,3},
        {0x6e,0x55,3},
        {0x6f,0x53,3},
        {0x70,0x45,3},
        {0x71,0xbd,3},
        {0x72,0x49,3},
        {0x73,0x44,3},
        {0x74,0x52,3},
        {0x75,0x47,3},
        {0x76,0x46,3},
        {0x77,0x4e,3},
        {0x78,0x42,3},
        {0x79,0x41,3},
        {0x7a,0x51,3},
    };
    for (const auto& binding : bindings) Set_Unique(&fresh,binding[0],binding[1],binding[2]);
    foundation::resize_trivial_vector(settings,0,false,false);
    settings->Vector=fresh.Vector; settings->ActiveCount=fresh.ActiveCount; settings->VectorMax=fresh.VectorMax;
}
void Copy_Assign(Storage* destination, const Storage* source) {
    // Original self-assignment resets defaults before reading from itself.
    Initialize_Defaults(destination);
    if (destination != source) std::memcpy(destination->Vector,source->Vector,kBindingCount*sizeof(KeySetting));
}
std::int32_t Find_Conflict(const Storage* settings, std::int32_t skip, const KeySetting* pair) noexcept {
    const int count=settings->ActiveCount;
    for (int i=0; i<count; ++i) {
        if (i!=skip && pair->Keycode==settings->Vector[i].Keycode &&
                      pair->Modifier==settings->Vector[i].Modifier) return i;
    }
    return -1;
}
bool Prefix_Equal(const Storage* left, const Storage* right) noexcept {
    const int count=left->ActiveCount;
    for (int i=0; i<count; ++i) {
        if (left->Vector[i].Keycode!=right->Vector[i].Keycode ||
            left->Vector[i].Modifier!=right->Vector[i].Modifier) return false;
    }
    return true;
}
void Save(Storage* settings, void** key) {
    const int count=settings->ActiveCount;
    profile_registry::Write_Dword(key,"KeySettingsCount",static_cast<std::uint32_t>(count));
    char name[256];
    for (int i=0; i<count; ++i) {
        const auto* entry=&settings->Vector[i];
        std::snprintf(name,sizeof(name),"KeySettingKeycode%d",i);
        profile_registry::Write_Dword(key,name,entry->Keycode);
        std::snprintf(name,sizeof(name),"KeySettingModifier%d",i);
        profile_registry::Write_Dword(key,name,entry->Modifier);
    }
}
void Load(Storage* settings, void** key) {
    Initialize_Defaults(settings);
    const int count=std::min(kBindingCount,std::bit_cast<std::int32_t>(profile_registry::Read_Dword(key,"KeySettingsCount",kBindingCount)));
    char name[256];
    for (int i=0; i<count; ++i) {
        auto* entry=&settings->Vector[i];
        std::snprintf(name,sizeof(name),"KeySettingKeycode%d",i);
        entry->Keycode=profile_registry::Read_Dword(key,name,0xffffffffu);
        std::snprintf(name,sizeof(name),"KeySettingModifier%d",i);
        entry->Modifier=profile_registry::Read_Dword(key,name,0);
    }
}
}  // namespace profile_keys

namespace leaf {
void* Initialize_Default_Key_Bindings_NX(void* self) {
    auto* settings=static_cast<profile_keys::Storage*>(self);
    profile_keys::Initialize_Defaults(settings); return settings->Vector;
}
void Set_Unique_Slot_Values_KP(void* self,std::int32_t index,std::int32_t key,std::int32_t modifier) {
    profile_keys::Set_Unique(static_cast<profile_keys::Storage*>(self),index,key,modifier);
}
void Set_Unique_Slot_Pair_KP(void* self,std::int32_t index,const void* pair) {
    profile_keys::Set_Unique_Pair(static_cast<profile_keys::Storage*>(self),index,static_cast<const KeySetting*>(pair));
}
void Set_Slot_Row_KP_Entry(void* self,std::uint32_t index,std::int32_t key) {
    profile_keys::Set_Derived_Row(static_cast<profile_keys::Storage*>(self),index,key);
}
void* Copy_Assign_Vector8(void* self,void* source) {
    profile_keys::Copy_Assign(static_cast<profile_keys::Storage*>(self),static_cast<profile_keys::Storage*>(source)); return self;
}
void Save_Key_Settings_CK(void* self,void* key) { profile_keys::Save(static_cast<profile_keys::Storage*>(self),static_cast<void**>(key)); }
void Load_Key_Settings_CK(void* self,void* key) { profile_keys::Load(static_cast<profile_keys::Storage*>(self),static_cast<void**>(key)); }
}
REIMPL_CONSTRUCTOR(0x140211900,Key_Settings);
REIMPL_DESTRUCTOR(0x140204040,Key_Settings);
REIMPL_DELETING_DESTRUCTOR(0x140204320,Key_Settings);
REIMPL_REPLACE(0x140211940,leaf::Initialize_Default_Key_Bindings_NX);
REIMPL_REPLACE(0x140212520,leaf::Set_Unique_Slot_Values_KP);
REIMPL_REPLACE(0x140212420,leaf::Set_Unique_Slot_Pair_KP);
REIMPL_REPLACE(0x140212f60,leaf::Set_Slot_Row_KP_Entry);
REIMPL_REPLACE(0x140212740,leaf::Copy_Assign_Vector8);
REIMPL_REPLACE(0x140212d80,leaf::Save_Key_Settings_CK);
REIMPL_REPLACE(0x140212e60,leaf::Load_Key_Settings_CK);

REIMPL_REPLACE(0x1402126d0,profile_keys::Find_Conflict);
REIMPL_REPLACE(0x1402127a0,profile_keys::Prefix_Equal);
