#include "game/ability/combat_bonus_runtime.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/render/atlas_index.hpp"
// Virtual methods in leaf_ld. Method names are descriptive; original names unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <emmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);

namespace {
// BudgetWrapper (RTTI 0x1408be658): serialized reference at +0x28.
struct Budget {
    std::uint8_t Pad00[0x28];
    std::uint64_t Reference;
};
static_assert(offsetof(Budget, Reference) == 0x28);

struct Argb { std::uint8_t A, R, G, B; };
static_assert(offsetof(Argb, A) == 0);
static_assert(offsetof(Argb, R) == 1);
static_assert(offsetof(Argb, G) == 2);
static_assert(offsetof(Argb, B) == 3);
// Quad color is at +0x38, matching 0x140354cc0; each member occupies 0x50 bytes.
struct Quad {
    std::uint8_t Pad00[0x38];
    Argb Color;
    std::uint8_t Pad3c[0x14];
};
static_assert(offsetof(Quad, Color) == 0x38);
static_assert(sizeof(Quad) == 0x50);
// Style referenced by ButtonComponentClass at +0x80.
struct ButtonStyle {
    std::uint8_t Pad00[0x398];
    float TextureScale;
    std::uint8_t Pad39c[8];
    float HighlightTime;
    std::uint8_t Pad3a8[0x3b];
    std::uint8_t Flags;
};
static_assert(offsetof(ButtonStyle, TextureScale) == 0x398);
static_assert(offsetof(ButtonStyle, HighlightTime) == 0x3a4);
static_assert(offsetof(ButtonStyle, Flags) == 0x3e3);
// ButtonComponentClass (RTTI 0x140863b60), fields evidenced by assigned methods.
struct Button {
    std::uint8_t Pad00[0x70];
    float Color[4];
    ButtonStyle* Style;
    leaf_c::FlagNode* Parent;
    std::uint8_t Pad90[0x30];
    std::uint8_t Flags;
    std::uint8_t Padc1[0xbf];
    Argb BaseColor;
    std::uint8_t Pad184[0xb8];
    float HighlightTime;
    std::uint8_t Pad240[0x30];
    std::uint8_t HighlightFlags;
    std::uint8_t Pad271[0x13];
    std::uint8_t TextureFlags;
    std::uint8_t MoreTextureFlags;
    std::uint8_t Pad286[2];
    float HighlightColor[3];
    std::uint8_t Pad294[4];
    char* NormalName;
    char* HighlightName;
    char* DisabledName;
    char* OverlayName;
    char* PressedName;
    char* SelectedName;
    char* AlternateName;
    Quad Normal;
    Quad Highlight;
    Quad Disabled;
    std::uint8_t Pad3c0[0xf0];
    Quad Overlay;
    Quad Pressed;
    Quad Selected;
    Quad Alternate;
    std::int32_t State;
};
static_assert(offsetof(Button, Color) == 0x70);
static_assert(offsetof(Button, Style) == 0x80);
static_assert(offsetof(Button, Parent) == 0x88);
static_assert(offsetof(Button, Flags) == 0xc0);
static_assert(offsetof(Button, BaseColor) == 0x180);
static_assert(offsetof(Button, HighlightTime) == 0x23c);
static_assert(offsetof(Button, HighlightFlags) == 0x270);
static_assert(offsetof(Button, TextureFlags) == 0x284);
static_assert(offsetof(Button, MoreTextureFlags) == 0x285);
static_assert(offsetof(Button, HighlightColor) == 0x288);
static_assert(offsetof(Button, NormalName) == 0x298);
static_assert(offsetof(Button, HighlightName) == 0x2a0);
static_assert(offsetof(Button, DisabledName) == 0x2a8);
static_assert(offsetof(Button, OverlayName) == 0x2b0);
static_assert(offsetof(Button, PressedName) == 0x2b8);
static_assert(offsetof(Button, SelectedName) == 0x2c0);
static_assert(offsetof(Button, AlternateName) == 0x2c8);
static_assert(offsetof(Button, Normal) == 0x2d0);
static_assert(offsetof(Button, Highlight) == 0x320);
static_assert(offsetof(Button, Disabled) == 0x370);
static_assert(offsetof(Button, Overlay) == 0x4b0);
static_assert(offsetof(Button, Pressed) == 0x500);
static_assert(offsetof(Button, Selected) == 0x550);
static_assert(offsetof(Button, Alternate) == 0x5a0);
static_assert(offsetof(Button, State) == 0x5f0);

std::uint8_t Color_Byte(float value) {
    // 255.0f at 0x1408054e8; CVTTSS2SI also preserves the indefinite result for NaNs.
    return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value * 255.0f)));
}
void Set_RGB(Argb& out, const float* color) {
    out.R = Color_Byte(color[0]);
    out.G = Color_Byte(color[1]);
    out.B = Color_Byte(color[2]);
}
void Set_RGBA(Argb& out, const float* color) {
    Set_RGB(out, color);
    out.A = Color_Byte(color[3]);
}
float Texture_Scale(Button* self) {
    return self->Style ? self->Style->TextureScale : 1.0f; // 0x1407ffaf8
}
// Both null returns false; identical non-null names return true without any calls.
bool Texture_Unchanged(const char* current, const char* name) {
    return current && name && std::strcmp(current, name) == 0;
}
bool Find_Texture(const char* name) {
    std::uint32_t x, y, width, height;
    return leaf::Find_Name_Values_KQ(atlas::Command_Bar_As<void>(), name, &x, &y, &width, &height);
}

// CollisionClass (RTTI 0x1408a6088), pointer vector at +0x40.
struct Collision {
    std::uint8_t Pad00[0x40];
    void** First;
    void** Last;
};
static_assert(offsetof(Collision, First) == 0x40);
static_assert(offsetof(Collision, Last) == 0x48);

// CombatBonusAbilityClass (RTTI 0x1408c5c68 / secondary 0x1408c5d78).
struct CombatAbility {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x168];
    std::uint64_t Bonus178;
    std::uint64_t Bonus180;
    std::uint64_t Bonus188;
    std::uint64_t Bonus190;
    std::uint64_t Bonus198;
    game_stl::String Name;
    void* RequiredFaction;
};
static_assert(offsetof(CombatAbility, Vtable) == 0);
static_assert(offsetof(CombatAbility, SecondaryVtable) == 8);
static_assert(offsetof(CombatAbility, Bonus178) == 0x178);
static_assert(offsetof(CombatAbility, Bonus180) == 0x180);
static_assert(offsetof(CombatAbility, Bonus188) == 0x188);
static_assert(offsetof(CombatAbility, Bonus190) == 0x190);
static_assert(offsetof(CombatAbility, Bonus198) == 0x198);
static_assert(offsetof(CombatAbility, Name) == 0x1a0);
static_assert(offsetof(CombatAbility, RequiredFaction) == 0x1c0);
struct CorruptPlanetAbility {
    std::uint8_t Pad00[0x178];
    std::uint32_t RequiresCorruption;
};
static_assert(offsetof(CorruptPlanetAbility, RequiresCorruption) == 0x178);
// Planet data accessed through the target GameObjectClass's +0xb8 member.
struct PlanetData {
    std::uint8_t Pad00[0x2c8];
    std::uint8_t Restricted;
    std::uint8_t Pad2c9[0x19];
    std::uint8_t BlockedA;
    std::uint8_t BlockedB;
    std::uint8_t Pad2e4[0x10];
    std::int32_t Corruption;
};
static_assert(offsetof(PlanetData, Restricted) == 0x2c8);
static_assert(offsetof(PlanetData, BlockedA) == 0x2e2);
static_assert(offsetof(PlanetData, BlockedB) == 0x2e3);
static_assert(offsetof(PlanetData, Corruption) == 0x2f4);
// Type definition shared by the ability target checks; fields read by disassembly.
struct ObjectType {
    std::uint8_t Pad00[0xba];
    std::uint8_t Corruptible;
    std::uint8_t Padbb[0x1a95];
    void* ExcludedTypeA;
    std::uint8_t Pad1b58[8];
    void* ExcludedTypeB;
    std::uint8_t Pad1b68[0x8fc];
    std::int32_t CorruptionSlotA;
    std::uint8_t Pad2468[0x1a0];
    std::int32_t CorruptionSlotB;
    std::uint8_t Pad260c[0x19c];
    std::int32_t CorruptionSlotC;
};
static_assert(offsetof(ObjectType, Corruptible) == 0xba);
static_assert(offsetof(ObjectType, ExcludedTypeA) == 0x1b50);
static_assert(offsetof(ObjectType, ExcludedTypeB) == 0x1b60);
static_assert(offsetof(ObjectType, CorruptionSlotA) == 0x2464);
static_assert(offsetof(ObjectType, CorruptionSlotB) == 0x2608);
static_assert(offsetof(ObjectType, CorruptionSlotC) == 0x27a8);
struct AbilityObject {
    std::uint8_t Pad00[0x58];
    std::int32_t OwnerId;
    std::uint8_t Pad5c[0x5c];
    PlanetData* Planet;
    std::uint8_t Padc0[0x30];
    void* Combatant;
    std::uint8_t Padf8[0x1a0];
    ObjectType* Type;
    std::uint8_t Pad2a0[0x95];
    std::uint8_t State;
};
static_assert(offsetof(AbilityObject, OwnerId) == 0x58);
static_assert(offsetof(AbilityObject, Planet) == 0xb8);
static_assert(offsetof(AbilityObject, Combatant) == 0xf0);
static_assert(offsetof(AbilityObject, Type) == 0x298);
static_assert(offsetof(AbilityObject, State) == 0x335);
struct Player {
    std::uint8_t Pad00[0x68];
    void* Faction;
};
static_assert(offsetof(Player, Faction) == 0x68);

// Faction database and conversion registry both use {next,prev,string,value} nodes.
struct NamedNode {
    NamedNode* Next;
    NamedNode* Prev;
    game_stl::String Name;
    void* Value;
};
static_assert(offsetof(NamedNode, Next) == 0);
static_assert(offsetof(NamedNode, Prev) == 8);
static_assert(offsetof(NamedNode, Name) == 0x10);
static_assert(offsetof(NamedNode, Value) == 0x30);
static_assert(sizeof(NamedNode) == 0x38);
// DatabaseObjectManagerClass<FactionClass> (RTTI 0x14085e780).
struct FactionDatabase {
    std::uint8_t Pad00[0x10];
    NamedNode* Head;
};
static_assert(offsetof(FactionDatabase, Head) == 0x10);
struct Bucket { NamedNode* First; NamedNode* Last; };
static_assert(offsetof(Bucket, First) == 0);
static_assert(offsetof(Bucket, Last) == 8);
static_assert(sizeof(Bucket) == 0x10);
// Global conversion registry at 0x140b09350, MSVC unordered-map list and buckets.
struct ConversionRegistry {
    std::uint8_t Pad00[8];
    NamedNode* Head;
    std::uint64_t Size;
    Bucket* Buckets;
    std::uint8_t Pad20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(ConversionRegistry, Head) == 8);
static_assert(offsetof(ConversionRegistry, Size) == 0x10);
static_assert(offsetof(ConversionRegistry, Buckets) == 0x18);
static_assert(offsetof(ConversionRegistry, Mask) == 0x30);
}

namespace leaf {
std::uint32_t BudgetWrapper_Load(void* self, void*, void* reader) {
    auto* object = static_cast<Budget*>(self);
    auto* stream = static_cast<ChunkReaderClass*>(reader);
    bool success = stream->Open_Chunk();
    while (stream->Open_Micro_Chunk()) {
        if (stream->Cur_Micro_Chunk_Id() == 1) {
            success = stream->Read(&object->Reference, 8, nullptr) & success;
            if (object->Reference != 0) {
                foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&object->Reference),
                                                    object->Reference, 0, 0);
            }
        } else success = false;
        stream->Close_Micro_Chunk();
    }
    stream->Close_Chunk();
    return success;
}
REIMPL_REPLACE(0x1406bd550, leaf::BudgetWrapper_Load);

std::uint32_t ButtonComponentClass_Set_Normal_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->NormalName) return 0;
    if (Texture_Unchanged(b->NormalName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->NormalName, name);
    const bool found = Find_Texture(name);
    b->TextureFlags = found ? b->TextureFlags | 1 : b->TextureFlags & 0xfe;
    Set_Quad_Texture_KY(&b->Normal, name, nullptr, Texture_Scale(b));
    return found;
}
REIMPL_REPLACE(0x140351050, leaf::ButtonComponentClass_Set_Normal_Texture);

void ButtonComponentClass_Set_Highlight(void* self, std::uint8_t enabled, std::uint8_t mode, std::uint8_t force) {
    auto* b = static_cast<Button*>(self);
    const auto flags = b->HighlightFlags;
    if (!(flags & 1) && !(b->TextureFlags & 1)) return;
    if (enabled == 0) {
        b->HighlightTime = 0;
        b->HighlightFlags = flags & 0xfb;
        if (b->Style && (b->Style->Flags & 0x10)) {
            Set_RGB(b->BaseColor, b->Color);
            Set_RGB(b->Normal.Color, b->HighlightColor);
        }
    } else if (!(flags & 4) || force) {
        b->HighlightFlags = static_cast<std::uint8_t>((flags & 0xf7) | (mode << 3) | 4);
        b->HighlightTime = b->Style ? b->Style->HighlightTime : 0.0f;
    }
}
REIMPL_REPLACE(0x1403512d0, leaf::ButtonComponentClass_Set_Highlight);

void ButtonComponentClass_Set_Color(void* self, const float* color) {
    if (!color) return;
    auto* b = static_cast<Button*>(self);
    std::memmove(b->Color, color, sizeof b->Color);
    Set_RGBA(b->BaseColor, color);
    Set_RGBA(b->Normal.Color, color);
    Set_RGBA(b->Overlay.Color, color);
    Set_RGBA(b->Pressed.Color, color);
    Set_RGBA(b->Selected.Color, color);
    Set_RGBA(b->Alternate.Color, color);
}
REIMPL_REPLACE(0x140351750, leaf::ButtonComponentClass_Set_Color);

void ButtonComponentClass_Set_Pressed(void* self, std::uint8_t pressed) {
    auto* b = static_cast<Button*>(self);
    auto flags = b->Flags;
    std::uint8_t active = b->State == 4 ? 0 : pressed;
    if (flags & 2) {
        b->Flags = flags & 0xf7;
    } else {
        if (b->Parent && leaf_c::Has_Flag2_In_Chain(b->Parent)) active = 0;
        b->Flags = static_cast<std::uint8_t>((flags & 0xf7) | (active << 3));
        if (active) { b->State = 5; return; }
    }
    if (b->State == 5) b->State = 1;
}
REIMPL_REPLACE(0x1403527d0, leaf::ButtonComponentClass_Set_Pressed);

std::uint32_t ButtonComponentClass_Set_Overlay_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->OverlayName) return 0;
    if (Texture_Unchanged(b->OverlayName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->OverlayName, name);
    const auto found = static_cast<std::uint8_t>(Find_Texture(name));
    b->TextureFlags &= 0xbf;
    b->TextureFlags |= static_cast<std::uint8_t>(found << 6);
    Set_Quad_Texture_KY(&b->Overlay, name, nullptr, Texture_Scale(b));
    return (b->TextureFlags >> 6) & 1;
}
REIMPL_REPLACE(0x1403534c0, leaf::ButtonComponentClass_Set_Overlay_Texture);

std::uint32_t ButtonComponentClass_Set_Highlight_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->HighlightName) return 0;
    if (Texture_Unchanged(b->HighlightName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->HighlightName, name);
    const bool found = Find_Texture(name);
    if (found) b->TextureFlags |= 2;
    else {
        b->TextureFlags &= 0xfd;
        if (b->HighlightName) {
            reimpl::call<void>(0x140769c94, b->HighlightName);
            b->HighlightName = nullptr;
        }
    }
    Set_Quad_Texture_KY(&b->Highlight, name, nullptr, Texture_Scale(b));
    return found;
}
REIMPL_REPLACE(0x1403535d0, leaf::ButtonComponentClass_Set_Highlight_Texture);

std::uint32_t ButtonComponentClass_Set_Alternate_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->AlternateName) return 0;
    if (Texture_Unchanged(b->AlternateName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->AlternateName, name);
    const auto found = static_cast<std::uint8_t>(Find_Texture(name));
    b->MoreTextureFlags &= 0xfd;
    b->MoreTextureFlags |= static_cast<std::uint8_t>(found << 1);
    Set_Quad_Texture_KY(&b->Alternate, name, nullptr, Texture_Scale(b));
    return (b->MoreTextureFlags >> 1) & 1;
}
REIMPL_REPLACE(0x1403538d0, leaf::ButtonComponentClass_Set_Alternate_Texture);

std::uint32_t ButtonComponentClass_Set_Selected_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->SelectedName) return 0;
    if (Texture_Unchanged(b->SelectedName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->SelectedName, name);
    const auto found = static_cast<std::uint8_t>(Find_Texture(name));
    b->MoreTextureFlags &= 0xfe;
    b->MoreTextureFlags |= found;
    Set_Quad_Texture_KY(&b->Selected, name, nullptr, Texture_Scale(b));
    return b->MoreTextureFlags & 1;
}
REIMPL_REPLACE(0x1403539d0, leaf::ButtonComponentClass_Set_Selected_Texture);

std::uint32_t ButtonComponentClass_Set_Disabled_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->DisabledName) return 0;
    if (Texture_Unchanged(b->DisabledName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->DisabledName, name);
    const bool found = Find_Texture(name);
    b->TextureFlags = found ? b->TextureFlags | 4 : b->TextureFlags & 0xfb;
    Set_Quad_Texture_KY(&b->Disabled, name, nullptr, Texture_Scale(b));
    return found;
}
REIMPL_REPLACE(0x140354670, leaf::ButtonComponentClass_Set_Disabled_Texture);

std::uint32_t ButtonComponentClass_Set_Pressed_Texture(void* self, const char* name) {
    auto* b = static_cast<Button*>(self);
    if (!name && !b->PressedName) return 0;
    if (Texture_Unchanged(b->PressedName, name)) return 1;
    Assign_Owned_Cstr_Reusing_BZ(&b->PressedName, name);
    const auto found = static_cast<std::uint8_t>(Find_Texture(name));
    b->TextureFlags &= 0x7f;
    b->TextureFlags |= static_cast<std::uint8_t>(found << 7);
    Set_Quad_Texture_KY(&b->Pressed, name, nullptr, Texture_Scale(b));
    return b->TextureFlags >> 7;
}
REIMPL_REPLACE(0x140354b80, leaf::ButtonComponentClass_Set_Pressed_Texture);

std::uintptr_t CollisionClass_Remove_Object(void* self, void* signal) {
    // The supplied signal subobject is at +0x38 in the stored object.
    const auto address = signal ? reinterpret_cast<std::uintptr_t>(signal) - 0x38 : 0;
    if (!address) return 0;
    auto* c = static_cast<Collision*>(self);
    void** last = c->Last;
    for (void** entry = c->First; entry != last; ++entry) {
        if (reinterpret_cast<std::uintptr_t>(*entry) != address) continue;
        std::memmove(entry, entry + 1, reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(entry + 1));
        --c->Last;
        return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), signal, self, 0);
    }
    return 0;
}
REIMPL_REPLACE(0x1405c7d10, leaf::CollisionClass_Remove_Object);

void* CombatBonusAbilityClass_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* a = static_cast<CombatAbility*>(self);
    a->Bonus178 = 0;
    engine::abilities::Install_Combat_Bonus_Table(self);
    a->Bonus180 = 0;
    a->Bonus188 = 0;
    a->Bonus190 = 0;
    a->Bonus198 = 0;
    a->Name.Size = 0;
    if (a->Name.Capacity >= 16) a->Name.Pointer[0] = 0;
    else a->Name.Buffer[0] = 0;
    a->RequiredFaction = nullptr;
    game_stl::Tidy(&a->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1c8);
    return self;
}
REIMPL_REPLACE(0x1406f41d0, leaf::CombatBonusAbilityClass_Deleting_Destructor);

bool CombatBonusAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (!source || !target) return false;
    auto* a = static_cast<CombatAbility*>(self);
    auto* s = static_cast<AbilityObject*>(source);
    auto* t = static_cast<AbilityObject*>(target);
    if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self), target)) return false;
    if (!a->RequiredFaction) {
        if (!Relate_Flag_Owner_Pair_Entry(target, static_cast<std::uint32_t>(s->OwnerId), 0)) return false;
    } else {
        auto* player = static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), t->OwnerId));
        if ((player ? player->Faction : nullptr) != a->RequiredFaction) return false;
    }
    if (t->Type == s->Type->ExcludedTypeB || t->Type == s->Type->ExcludedTypeA) return false;
    if (!t->Combatant) gameobject::Create_Tactical_Combatant_Data(static_cast<GameObjectClass*>(target));
    return true;
}
REIMPL_REPLACE(0x1406f4bf0, leaf::CombatBonusAbilityClass_Can_Target);

bool CorruptPlanetAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (!source || !target) return false;
    auto* a = static_cast<CorruptPlanetAbility*>(self);
    auto* t = static_cast<AbilityObject*>(target);
    if (t->State == 0xff || !t->Planet) return false;
    auto* p = t->Planet;
    if (p->BlockedA || p->BlockedB) return false;
    if (static_cast<std::uint32_t>(p->Corruption != -1) != a->RequiresCorruption) return false;
    if (p->Restricted == 1) return false;
    return t->Type->Corruptible != 0;
}
REIMPL_REPLACE(0x1406f6410, leaf::CorruptPlanetAbilityClass_Can_Target);

bool CorruptionAbilityClass_Can_Target(void*, void* source, void* target) {
    if (!source || !target) return false;
    auto* t = static_cast<AbilityObject*>(target);
    void* manager = ::players::Primary_Field<void>();
    void* owner = collision::Find_Owner_By_Index(manager, t->OwnerId);
    if (Child_Id_Lookup_Then_Flag_Clear(source, owner, 0)) return false;
    if (t->State == 0xff) return false;
    owner = collision::Find_Owner_By_Index(manager, t->OwnerId);
    if (owner == collision::Find_Flagged_Owner(manager)) return false;
    auto* p = t->Planet;
    if (!p) return false;
    auto* type = t->Type;
    if (!type || p->BlockedA || p->BlockedB || p->Corruption != -1 || p->Restricted == 1 || !type->Corruptible) return false;
    return type->CorruptionSlotA != -1 || type->CorruptionSlotB != -1 || type->CorruptionSlotC != -1;
}
REIMPL_REPLACE(0x14052be20, leaf::CorruptionAbilityClass_Can_Target);

void* DatabaseObjectManagerClass_FactionClass_Get_Name(void* self, void* output, void* faction) {
    auto* db = static_cast<FactionDatabase*>(self);
    for (NamedNode* n = db->Head->Next; n != db->Head; n = n->Next) {
        if (n->Value == faction) {
            Copy_String_Construct(output, &n->Name);
            return output;
        }
    }
    auto* name = static_cast<game_stl::String*>(output);
    name->Pointer = nullptr;
    name->Capacity = 15;
    name->Size = 11;
    std::memmove(name->Buffer, "-BAD VALUE-", 11);
    name->Buffer[11] = 0;
    return output;
}
REIMPL_REPLACE(0x140332b50, leaf::DatabaseObjectManagerClass_FactionClass_Get_Name);

void* DatabaseUIntConversionClass_Deleting_Destructor(void* self, std::uint32_t flags) {foundation::Install_Conversion_Base_Table(self);foundation::Erase_Conversion_Owner(reinterpret_cast<std::uint64_t>(self));if(flags&1)foundation::Deallocate_Sized(self,8);return self;}
REIMPL_REPLACE(0x14023b470, leaf::DatabaseUIntConversionClass_Deleting_Destructor);

void DifficultyAdjustmentManagerClass_Destroy_Record(void*, void* record) {
    if (!record) return;
    game_stl::Tidy(static_cast<game_stl::String*>(record));
    game_stl::Game_Delete(record, 0x58);
}
REIMPL_REPLACE(0x140484dc0, leaf::DifficultyAdjustmentManagerClass_Destroy_Record);
}
