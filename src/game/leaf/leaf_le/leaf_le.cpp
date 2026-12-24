#include "game/events/special_ability_event.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ability/energy_weapon_runtime.hpp"
#include "game/ability/lightning_runtime.hpp"
#include "game/ability/eat_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ui/progressbar.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
// Virtual-method group le. Class names are confirmed by RTTI; method names
// describe the disassembly (the original method names are unknown).
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/event.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <xmmintrin.h>

namespace {

// DrainLifeAbilityClass, 0x14071abe0 / 0x14071b4b0: two base vptrs,
// target mode at +0x180, then three string members.
struct DrainLife {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x170];
    float TargetMode;
    std::uint8_t Pad184[4];
    game_stl::String FirstName;
    game_stl::String SecondName;
    game_stl::String ThirdName;
};
static_assert(offsetof(DrainLife, Vtable) == 0);
static_assert(offsetof(DrainLife, SecondaryVtable) == 8);
static_assert(offsetof(DrainLife, TargetMode) == 0x180);
static_assert(offsetof(DrainLife, FirstName) == 0x188);
static_assert(offsetof(DrainLife, SecondName) == 0x1a8);
static_assert(offsetof(DrainLife, ThirdName) == 0x1c8);

// GameObjectClass fields read by the target checks, and its player id.
struct AbilityObject {
    std::uint8_t Pad00[0x58];
    std::int32_t PlayerId;
    std::uint8_t Pad5c[0x298 - 0x5c];
    void* Type;
    void* TargetState;
    std::uint8_t Pad2a8[0x33a - 0x2a8];
    std::uint8_t TargetFlag;
};
static_assert(offsetof(AbilityObject, PlayerId) == 0x58);
static_assert(offsetof(AbilityObject, Type) == 0x298);
static_assert(offsetof(AbilityObject, TargetState) == 0x2a0);
static_assert(offsetof(AbilityObject, TargetFlag) == 0x33a);

// DrawLineSegmentClass, slot 21: width, two endpoints, perpendicular vector.
struct LineSegment {
    std::uint8_t Pad00[0x50];
    float Width;
    float StartX, StartY, EndX, EndY;
    float NormalX, NormalY;
};
static_assert(offsetof(LineSegment, Width) == 0x50);
static_assert(offsetof(LineSegment, StartX) == 0x54);
static_assert(offsetof(LineSegment, StartY) == 0x58);
static_assert(offsetof(LineSegment, EndX) == 0x5c);
static_assert(offsetof(LineSegment, EndY) == 0x60);
static_assert(offsetof(LineSegment, NormalX) == 0x64);
static_assert(offsetof(LineSegment, NormalY) == 0x68);

// DrawPrimitiveClass, deleting destructor: member base at +8, owner at +0x38.
struct DrawPrimitive {
    void* Vtable;
    std::uint8_t MemberBase[0x30];
    void* Owner;
};
static_assert(offsetof(DrawPrimitive, Vtable) == 0);
static_assert(offsetof(DrawPrimitive, MemberBase) == 8);
static_assert(offsetof(DrawPrimitive, Owner) == 0x38);

// DrawTextClass slot 19: font and the pixel extent used for texture ratios.
struct DrawTextLayout {
    std::uint8_t Pad00[0x50];
    leaf_f::CachedPairOwner* Font;
    std::uint8_t Pad58[8];
    std::int32_t Width, Height;
};
static_assert(offsetof(DrawTextLayout, Font) == 0x50);
static_assert(offsetof(DrawTextLayout, Width) == 0x60);
static_assert(offsetof(DrawTextLayout, Height) == 0x64);

// EatAttackAbilityClass: scalar reset at +0x178..194, two string vectors,
// target state and a string. The unaligned qword reset at +0x18c is retained.
#pragma pack(push, 4)
struct EatAttack {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x168];
    std::uint64_t State178, State180;
    std::uint32_t State188;
    std::uint64_t TargetIds;
    std::uint32_t State194;
    game_stl::Vector<game_stl::String> FirstNames, SecondNames;
    void* Target;
    std::int32_t TargetId;
    std::uint8_t Pad1d4[4];
    game_stl::String Name;
    std::uint32_t State1f8;
};
#pragma pack(pop)
static_assert(offsetof(EatAttack, Vtable) == 0);
static_assert(offsetof(EatAttack, SecondaryVtable) == 8);
static_assert(offsetof(EatAttack, State178) == 0x178);
static_assert(offsetof(EatAttack, State180) == 0x180);
static_assert(offsetof(EatAttack, State188) == 0x188);
static_assert(offsetof(EatAttack, TargetIds) == 0x18c);
static_assert(offsetof(EatAttack, State194) == 0x194);
static_assert(offsetof(EatAttack, FirstNames) == 0x198);
static_assert(offsetof(EatAttack, SecondNames) == 0x1b0);
static_assert(offsetof(EatAttack, Target) == 0x1c8);
static_assert(offsetof(EatAttack, TargetId) == 0x1d0);
static_assert(offsetof(EatAttack, Name) == 0x1d8);
static_assert(offsetof(EatAttack, State1f8) == 0x1f8);

// EnergyWeaponAttackAbilityClass: trivial color member at +0x184, name +0x1a0.
struct EnergyWeapon {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x174];
    std::uint8_t Color[0x10];
    std::uint8_t Pad194[0xc];
    game_stl::String Name;
};
static_assert(offsetof(EnergyWeapon, Vtable) == 0);
static_assert(offsetof(EnergyWeapon, SecondaryVtable) == 8);
static_assert(offsetof(EnergyWeapon, Color) == 0x184);
static_assert(offsetof(EnergyWeapon, Name) == 0x1a0);

// EnhanceDefenseAbilityClass slot 31; player registry entries expose id +0x4c.
struct EnhanceDefense {
    std::uint8_t Pad00[0x180];
    std::uint8_t AllPlayers;
};
static_assert(offsetof(EnhanceDefense, AllPlayers) == 0x180);
struct Player {
    std::uint8_t Pad00[0x4c];
    std::int32_t Id;
};
static_assert(offsetof(Player, Id) == 0x4c);
struct PlayerRange { void** First; void** Last; };
static_assert(offsetof(PlayerRange, First) == 0);
static_assert(offsetof(PlayerRange, Last) == 8);
std::int32_t Player_Count() {
    auto* range = ::players::Primary_Field<PlayerRange>();
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(range->Last) -
                                      reinterpret_cast<std::intptr_t>(range->First)) >> 3);
}

// ExploreAreaBlockStatus's signal receiver base is at +0x30. Its collection
// (+0x10 relative to the receiver) has an inline sentinel at +8 and count +0x30.
struct ExploreNode {
    ExploreNode* Previous;
    ExploreNode* Next;
    void* Unknown10;
    void* Reference;
};
static_assert(offsetof(ExploreNode, Next) == 8);
static_assert(offsetof(ExploreNode, Reference) == 0x18);
struct ExploreList {
    std::uint8_t Pad00[8];
    ExploreNode Sentinel;
    std::uint8_t Pad28[8];
    std::uint32_t Count;
};
static_assert(offsetof(ExploreList, Sentinel) == 8);
static_assert(offsetof(ExploreList, Count) == 0x30);
struct ExploreReceiver {
    void* Vtable;
    std::uint8_t Pad08[8];
    ExploreList* Objects;
    void* Value;
    std::uint8_t Finished;
    std::uint8_t Flag21;
    std::uint8_t Pad22[2];
    std::uint32_t Value24;
};
static_assert(offsetof(ExploreReceiver, Vtable) == 0);
static_assert(offsetof(ExploreReceiver, Objects) == 0x10);
static_assert(offsetof(ExploreReceiver, Value) == 0x18);
static_assert(offsetof(ExploreReceiver, Finished) == 0x20);
static_assert(offsetof(ExploreReceiver, Flag21) == 0x21);
static_assert(offsetof(ExploreReceiver, Value24) == 0x24);
struct ExploreStatus {
    std::uint8_t Base[0x30];
    ExploreReceiver Receiver;
};
static_assert(offsetof(ExploreStatus, Receiver) == 0x30);
// Two interfaces of the signal source: membership +0x18, signal base +0x38.
struct ExploreSource {
    std::uint8_t Pad00[0x18];
    std::uint8_t Membership[0x20];
    std::uint8_t SignalBase[8];
};
static_assert(offsetof(ExploreSource, Membership) == 0x18);
static_assert(offsetof(ExploreSource, SignalBase) == 0x38);

// ForceHealingAbilityClass and ForceLightningAbilityClass reset these fields
// before destroying their strings (and the healing class's trivial color).
struct ForceHealing {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x168];
    std::uint64_t State178, State180;
    std::uint8_t Flag188;
    std::uint8_t Pad189[7];
    game_stl::String Name;
    std::uint8_t Color[0x10];
};
static_assert(offsetof(ForceHealing, Vtable) == 0);
static_assert(offsetof(ForceHealing, SecondaryVtable) == 8);
static_assert(offsetof(ForceHealing, State178) == 0x178);
static_assert(offsetof(ForceHealing, State180) == 0x180);
static_assert(offsetof(ForceHealing, Flag188) == 0x188);
static_assert(offsetof(ForceHealing, Name) == 0x190);
static_assert(offsetof(ForceHealing, Color) == 0x1b0);
struct ForceLightning {
    void* Vtable;
    void* SecondaryVtable;
    std::uint8_t Pad10[0x168];
    std::uint64_t State178, State180;
    std::uint32_t State188;
    std::uint8_t Pad18c[4];
    game_stl::String FirstName, SecondName, ThirdName;
};
static_assert(offsetof(ForceLightning, Vtable) == 0);
static_assert(offsetof(ForceLightning, SecondaryVtable) == 8);
static_assert(offsetof(ForceLightning, State178) == 0x178);
static_assert(offsetof(ForceLightning, State180) == 0x180);
static_assert(offsetof(ForceLightning, State188) == 0x188);
static_assert(offsetof(ForceLightning, FirstName) == 0x190);
static_assert(offsetof(ForceLightning, SecondName) == 0x1b0);
static_assert(offsetof(ForceLightning, ThirdName) == 0x1d0);

// FreeStoreInstantiationMarshallerClass slot 1. These layouts describe the
// exact context pointer chain +0x20 -> +0x90 -> +0x28 -> +0x50 -> +0x38.
struct FreeStoreSentinel { std::uint8_t Pad00[8]; void* Value; };
static_assert(offsetof(FreeStoreSentinel, Value) == 8);
struct FreeStoreOwner { std::uint8_t Pad00[0x40]; FreeStoreSentinel* Sentinel; };
static_assert(offsetof(FreeStoreOwner, Sentinel) == 0x40);
struct FreeStoreLink38 { std::uint8_t Pad00[0x38]; FreeStoreOwner* Next; };
static_assert(offsetof(FreeStoreLink38, Next) == 0x38);
struct FreeStoreLink50 { std::uint8_t Pad00[0x50]; FreeStoreLink38* Next; };
static_assert(offsetof(FreeStoreLink50, Next) == 0x50);
struct FreeStoreLink28 { std::uint8_t Pad00[0x28]; FreeStoreLink50* Next; };
static_assert(offsetof(FreeStoreLink28, Next) == 0x28);
struct FreeStoreLink90 { std::uint8_t Pad00[0x90]; FreeStoreLink28* Next; };
static_assert(offsetof(FreeStoreLink90, Next) == 0x90);
struct FreeStoreFlags {
    std::uint8_t Pad00[0xa8];
    std::uint8_t Excluded;
    std::uint8_t PadA9[0x27];
    std::uint8_t Enabled;
};
static_assert(offsetof(FreeStoreFlags, Excluded) == 0xa8);
static_assert(offsetof(FreeStoreFlags, Enabled) == 0xd0);
struct FreeStoreType { std::uint8_t Pad00[0x13]; std::uint8_t Eligible; };
static_assert(offsetof(FreeStoreType, Eligible) == 0x13);
struct FreeStoreContext {
    std::uint8_t Pad00[0x20];
    FreeStoreLink90* Owner;
    std::uint8_t Pad28[0x28];
    FreeStoreFlags* Flags;
    std::uint8_t Pad58[0x78];
    FreeStoreType** Types;
    std::uint8_t PadD8[0xc0];
    std::int32_t Mode;
};
static_assert(offsetof(FreeStoreContext, Owner) == 0x20);
static_assert(offsetof(FreeStoreContext, Flags) == 0x50);
static_assert(offsetof(FreeStoreContext, Types) == 0xd0);
static_assert(offsetof(FreeStoreContext, Mode) == 0x198);
struct FreeStoreChoice {
    std::uint32_t Unknown00;
    std::int32_t Index;
    std::uint8_t Pad08[0xb0];
};
static_assert(offsetof(FreeStoreChoice, Index) == 4);
static_assert(sizeof(FreeStoreChoice) == 0xb8);
struct FreeStoreObject { std::uint8_t Pad00[0x3a2]; std::uint8_t Flags; };
static_assert(offsetof(FreeStoreObject, Flags) == 0x3a2);
struct FreeStoreEntry { std::uint8_t Pad00[0x10]; FreeStoreObject* Object; };
static_assert(offsetof(FreeStoreEntry, Object) == 0x10);
struct FreeStoreRange { FreeStoreEntry** First; FreeStoreEntry** Last; };
static_assert(offsetof(FreeStoreRange, First) == 0);
static_assert(offsetof(FreeStoreRange, Last) == 8);
std::int32_t FreeStore_Count() {
    auto* range = engine::ai::Selection_Cache_Buffer<FreeStoreRange>(engine::ai::Selection_Buffer::Candidates);
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(range->Last) -
                                      reinterpret_cast<std::intptr_t>(range->First)) >> 3);
}

// GUIGadgetClass deleting destructor, including the two live-buffer clears
// that precede deallocation of its narrow and wide names.
struct GUIGadget {
    void* Vtable;
    std::int32_t Id;
    std::uint8_t Pad0c[4];
    game_stl::String Name;
    std::int32_t OtherId;
    std::uint8_t Pad34[0x24];
    game_stl::WString Text;
    std::uint16_t Flags78;
    std::uint8_t Pad7a[6];
    std::uint64_t State80, State88;
    std::uint16_t Flags90;
    std::uint8_t Flag92;
};
static_assert(offsetof(GUIGadget, Vtable) == 0);
static_assert(offsetof(GUIGadget, Id) == 8);
static_assert(offsetof(GUIGadget, Name) == 0x10);
static_assert(offsetof(GUIGadget, OtherId) == 0x30);
static_assert(offsetof(GUIGadget, Text) == 0x58);
static_assert(offsetof(GUIGadget, Flags78) == 0x78);
static_assert(offsetof(GUIGadget, State80) == 0x80);
static_assert(offsetof(GUIGadget, State88) == 0x88);
static_assert(offsetof(GUIGadget, Flags90) == 0x90);
static_assert(offsetof(GUIGadget, Flag92) == 0x92);

// The GUI primitives in these vectors have stride 0x90. The four uint32
// values are texture-pixel coordinates forwarded to 0x1402606b0.
struct GUIPrimitive { std::uint8_t Storage[0x90]; };
static_assert(sizeof(GUIPrimitive) == 0x90);
struct PixelRect { std::uint32_t Left, Top, Width, Height; };
static_assert(offsetof(PixelRect, Left) == 0);
static_assert(offsetof(PixelRect, Top) == 4);
static_assert(offsetof(PixelRect, Width) == 8);
static_assert(offsetof(PixelRect, Height) == 0xc);
struct Progressbar {
    std::uint8_t Pad00[0x98];
    float Progress;
    std::uint8_t Pad9c[4];
    GUIPrimitive First, Second;
    game_stl::Vector<GUIPrimitive> Segments;
    PixelRect EmptyRect, FilledRect;
    std::uint8_t Visible;
};
static_assert(offsetof(Progressbar, Progress) == 0x98);
static_assert(offsetof(Progressbar, First) == 0xa0);
static_assert(offsetof(Progressbar, Second) == 0x130);
static_assert(offsetof(Progressbar, Segments) == 0x1c0);
static_assert(offsetof(Progressbar, EmptyRect) == 0x1d8);
static_assert(offsetof(Progressbar, FilledRect) == 0x1e8);
static_assert(offsetof(Progressbar, Visible) == 0x1f8);
struct GUIEvent {
    std::uint32_t Kind;
    std::uint8_t Pad04[0x14];
    float Progress;
};
static_assert(offsetof(GUIEvent, Kind) == 0);
static_assert(offsetof(GUIEvent, Progress) == 0x18);
struct VScrollbar {
    std::uint8_t Pad00[0x78];
    std::uint8_t Active;
    std::uint8_t Pad79[0x23];
    std::uint8_t HasPrimitives;
    std::uint8_t Pad9d[0x13];
    game_stl::Vector<GUIPrimitive> Segments;
    GUIPrimitive Track, FirstButton, SecondButton;
    std::uint8_t Pad278[0x80];
    PixelRect FirstRect, SecondRect, SegmentRect, TrackRect;
};
static_assert(offsetof(VScrollbar, Active) == 0x78);
static_assert(offsetof(VScrollbar, HasPrimitives) == 0x9c);
static_assert(offsetof(VScrollbar, Segments) == 0xb0);
static_assert(offsetof(VScrollbar, Track) == 0xc8);
static_assert(offsetof(VScrollbar, FirstButton) == 0x158);
static_assert(offsetof(VScrollbar, SecondButton) == 0x1e8);
static_assert(offsetof(VScrollbar, FirstRect) == 0x2f8);
static_assert(offsetof(VScrollbar, SecondRect) == 0x308);
static_assert(offsetof(VScrollbar, SegmentRect) == 0x318);
static_assert(offsetof(VScrollbar, TrackRect) == 0x328);

std::uint64_t Segment_Count(const game_stl::Vector<GUIPrimitive>& vector, std::uint64_t* sign = nullptr) {
    const auto bytes = reinterpret_cast<std::intptr_t>(vector.Last) - reinterpret_cast<std::intptr_t>(vector.First);
    if (sign != nullptr) *sign = bytes < 0 ? 1 : 0;
    return static_cast<std::uint64_t>(bytes / 0x90);
}
void Set_Rect(GUIPrimitive* primitive, const PixelRect& rect) {
    leaf::Set_Texture_Pixel_Rect_BQ(primitive, rect.Left, rect.Top, rect.Width, rect.Height);
}

} // namespace

namespace leaf {

void* DrainLifeAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    auto* ability = static_cast<DrainLife*>(self);
    engine::abilities::Install_Drain_Table(self);
    game_stl::Tidy(&ability->ThirdName);
    game_stl::Tidy(&ability->SecondName);
    game_stl::Tidy(&ability->FirstName);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1f8);
    return self;
}
REIMPL_REPLACE(0x14071abe0, leaf::DrainLifeAbilityClass_Deleting_Destroy);

bool DrainLifeAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (source == nullptr) return false;
    auto* ability = static_cast<DrainLife*>(self);
    // COMISS/JBE treats an unordered TargetMode as the nonpositive branch.
    if (!(ability->TargetMode > 0.0f)) return target == nullptr || target == source;
    if (target == nullptr) return false;
    auto* object = static_cast<AbilityObject*>(target);
    const auto player = static_cast<std::uint32_t>(static_cast<AbilityObject*>(source)->PlayerId);
    if (!Relate_Related_Owner_Pair_Entry(target, player, 0)) return false;
    if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self), target)) return false;
    return object->TargetState != nullptr && object->TargetFlag == 0xff;
}
REIMPL_REPLACE(0x14071b4b0, leaf::DrainLifeAbilityClass_Can_Target);

float DrawLineSegmentClass_Get_Corners(void* self, float* corners) {
    auto* line = static_cast<LineSegment*>(self);
    float y = line->NormalY;
    float x = line->NormalX;
    const float scale = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(*reimpl::at<float>(0x140a16cdc)),
                                                 _mm_set_ss(*reimpl::at<float>(0x140a16cd8))));
    const float yy = y * y;
    const float xx = x * x;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(xx + yy)));
    if (length > 0.0f) {
        const float inverse = 1.0f / length; // 0x1407ffaf8
        y *= inverse;
        x *= inverse;
        line->NormalY = y;
    }
    const float half_width = (line->Width * 0.5f) / scale; // 0x1408007c0
    x *= half_width;
    y = half_width * line->NormalY;
    line->NormalX = x;
    line->NormalY = y;
    const float start_y = y + line->StartY;
    const float start_x = x + line->StartX;
    corners[1] = start_y;
    corners[0] = start_x;
    const float end_x = line->NormalX + line->EndX;
    const float end_y = line->NormalY + line->EndY;
    corners[2] = end_x;
    corners[3] = end_y;
    const float other_end_x = line->EndX - line->NormalX;
    const float other_end_y = line->EndY - line->NormalY;
    corners[4] = other_end_x;
    corners[5] = other_end_y;
    const float other_start_x = line->StartX - line->NormalX;
    const float other_start_y = line->StartY - line->NormalY;
    corners[6] = other_start_x;
    corners[7] = other_start_y;
    return other_start_y; // XMM0 retains this final subtraction at RET.
}
REIMPL_REPLACE(0x140277e40, leaf::DrawLineSegmentClass_Get_Corners);

void* DrawPrimitiveClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    return engine::graphics::Delete_Draw_Primitive(self,flags);
}
REIMPL_REPLACE(0x14026ee80, leaf::DrawPrimitiveClass_Deleting_Destroy);

float* DrawTextClass_Get_Texture_Rect(void* self, std::uint32_t* left, float* width,
                                     std::uint32_t* top, float* height) {
    return engine::graphics::Draw_Text_UV(self,left,width,top,height);
}
REIMPL_REPLACE(0x14025b9a0, leaf::DrawTextClass_Get_Texture_Rect);

void* EatAttackAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    auto* ability = static_cast<EatAttack*>(self);
    ability->TargetIds = UINT64_MAX;
    ability->State178 = 0;
    ability->State180 = 0;
    engine::abilities::Install_Eat_Table(self);
    ability->State188 = 0;
    ability->State194 = 0;
    // 0x140025840 reorders arguments into Destroy_Range_Strings<0x20>.
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(ability->FirstNames.First),
                                         reinterpret_cast<std::uint8_t*>(ability->FirstNames.Last));
    ability->FirstNames.Last = ability->FirstNames.First;
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(ability->SecondNames.First),
                                         reinterpret_cast<std::uint8_t*>(ability->SecondNames.Last));
    ability->SecondNames.Last = ability->SecondNames.First;
    ability->Target = nullptr;
    ability->TargetId = -1;
    ability->State1f8 = 0;
    game_stl::Tidy(&ability->Name);
    Tidy_Vector_Of_Strings_IY(&ability->SecondNames);
    Tidy_Vector_Of_Strings_IY(&ability->FirstNames);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x200);
    return self;
}
REIMPL_REPLACE(0x1406f7b10, leaf::EatAttackAbilityClass_Deleting_Destroy);

void* EnergyWeaponAttackAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    auto* ability = static_cast<EnergyWeapon*>(self);
    engine::abilities::Install_Energy_Weapon_Table(self);
    game_stl::Tidy(&ability->Name);
    tiny::Do_Nothing(); // 0x1401f9440, Color destructor.
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1c0);
    return self;
}
REIMPL_REPLACE(0x1406f9a10, leaf::EnergyWeaponAttackAbilityClass_Deleting_Destroy);

std::uint32_t EnhanceDefenseAbilityClass_Remove_Modifiers(void* self, void* object, void* target) {
    if (object == nullptr || static_cast<AbilityObject*>(object)->Type == nullptr || target != nullptr) return 0;
    std::int32_t player_id = static_cast<AbilityObject*>(object)->PlayerId;
    auto* player = static_cast<Player*>(collision::Find_Flagged_Owner(collision::Owner_Manager()));
    if (player->Id == player_id) {
        player_id = Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());
        if (player_id == -1) return 0;
    }
    std::uint8_t result = 0;
    if (static_cast<EnhanceDefense*>(self)->AllPlayers == 1) {
        for (std::int32_t i = 0; i < Player_Count(); ++i) {
            auto* other = static_cast<Player*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), i));
            if (other != nullptr && Flag_Table_Is_Clear(other, player_id)) {
                result |= static_cast<std::uint8_t>(Remove_Find_Weakness_Modifiers_CX(self, object, other->Id));
            }
        }
    } else {
        result = static_cast<std::uint8_t>(Remove_Find_Weakness_Modifiers_CX(self, object, player_id));
    }
    // Successful paths use MOVZX EAX; early exits define AL only.
    return result;
}
REIMPL_REPLACE(0x1406fae20, leaf::EnhanceDefenseAbilityClass_Remove_Modifiers);

void* SpecialAbilityEventFactoryClass_Create(void* /*self*/) {
    return new SpecialAbilityEventClass;
}
REIMPL_REPLACE(0x1404b4170, leaf::SpecialAbilityEventFactoryClass_Create);

void ExploreAreaBlockStatus_Receive_Signal(void* self, void* source, std::uint32_t signal) {
    auto* receiver = static_cast<ExploreReceiver*>(self);
    if (signal == 10) {
        receiver->Finished = 1;
        return;
    }
    if (signal != 11 && signal != 16 && signal != 26) return;
    // The incoming this points at the receiver base, not the complete object.
    void* listener = reinterpret_cast<std::uintptr_t>(self) == offsetof(ExploreStatus, Receiver) ? nullptr : self;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), source, listener, 10);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), source, listener, 11);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), source, listener, 16);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), source, listener, 26);
    if (receiver->Objects != nullptr) {
        void* membership = nullptr;
        if (source != nullptr) {
            auto* object = reinterpret_cast<ExploreSource*>(reinterpret_cast<std::uintptr_t>(source) -
                                                            offsetof(ExploreSource, SignalBase));
            if (object != nullptr) membership = object->Membership;
        }
        Detach_Intrusive_Membership_BP(receiver->Objects, membership);
    }
}
REIMPL_REPLACE(0x1406b0920, leaf::ExploreAreaBlockStatus_Receive_Signal);

std::uint8_t ExploreAreaBlockStatus_Save(void* self, void* context, void* writer) {
    auto* status = static_cast<ExploreStatus*>(self);
    auto* output = static_cast<ChunkWriterClass*>(writer);
    std::uint8_t success = static_cast<std::uint8_t>(output->Begin_Chunk(0));
    success &= Write_Chunk_With_Callback(self, context, writer);
    success &= static_cast<std::uint8_t>(output->End_Chunk());
    success &= static_cast<std::uint8_t>(output->Begin_Chunk(1));
    void* receiver = self == nullptr ? nullptr : &status->Receiver;
    success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(2));
    success &= static_cast<std::uint8_t>(output->Write(&receiver, 8, nullptr));
    success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(receiver));
    success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(3));
    success &= static_cast<std::uint8_t>(output->Write(&status->Receiver.Value, 8, nullptr));
    success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(4));
    success &= static_cast<std::uint8_t>(output->Write(&status->Receiver.Finished, 1, nullptr));
    success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(5));
    success &= static_cast<std::uint8_t>(output->Write(&status->Receiver.Flag21, 1, nullptr));
    success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(6));
    success &= static_cast<std::uint8_t>(output->Write(&status->Receiver.Value24, 4, nullptr));
    success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
    success &= static_cast<std::uint8_t>(output->End_Chunk());
    success &= static_cast<std::uint8_t>(output->Begin_Chunk(7));
    ExploreList* list = status->Receiver.Objects;
    std::uint8_t list_success = 1;
    if (list != nullptr) {
        const std::uint32_t count = list->Count;
        ExploreNode* node = list->Sentinel.Next;
        list_success = static_cast<std::uint8_t>(output->Begin_Micro_Chunk(6)) & 1;
        list_success &= static_cast<std::uint8_t>(output->Write(&count, 4, nullptr));
        list_success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
        while (node != &list->Sentinel) {
            void* object = node->Reference == nullptr ? nullptr : reinterpret_cast<void*>(
                reinterpret_cast<std::uintptr_t>(node->Reference) - offsetof(ExploreSource, Membership));
            tiny::Do_Nothing(); // 0x1401fed10(0, 0, object), folded no-op.
            list_success &= static_cast<std::uint8_t>(output->Begin_Micro_Chunk(5));
            list_success &= static_cast<std::uint8_t>(output->Write(&object, 8, nullptr));
            list_success &= static_cast<std::uint8_t>(output->End_Micro_Chunk());
            node = node->Next;
        }
    }
    const std::uint8_t ended = static_cast<std::uint8_t>(output->End_Chunk());
    return ended & list_success & success;
}
REIMPL_REPLACE(0x1406b0a10, leaf::ExploreAreaBlockStatus_Save);

void* ForceHealingAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    auto* ability = static_cast<ForceHealing*>(self);
    engine::abilities::Install_Healing_Table(self);
    ability->State178 = 0;
    ability->State180 = 0;
    ability->Flag188 = 0;
    tiny::Do_Nothing(); // 0x1401f9440, Color destructor.
    game_stl::Tidy(&ability->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1c0);
    return self;
}
REIMPL_REPLACE(0x1406fb850, leaf::ForceHealingAbilityClass_Deleting_Destroy);

void* ForceLightningAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags) {
    auto* ability = static_cast<ForceLightning*>(self);
    ability->State178 = 0;
    engine::abilities::Install_Lightning_Table(self);
    ability->State180 = 0;
    ability->State188 = 0;
    ability->FirstName.Size = 0;
    (ability->FirstName.Capacity >= 16 ? ability->FirstName.Pointer : ability->FirstName.Buffer)[0] = 0;
    game_stl::Tidy(&ability->ThirdName);
    game_stl::Tidy(&ability->SecondName);
    game_stl::Tidy(&ability->FirstName);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1f8);
    return self;
}
REIMPL_REPLACE(0x1406fcbc0, leaf::ForceLightningAbilityClass_Deleting_Destroy);

float FreeStoreInstantiationMarshallerClass_Score(void* /*self*/, std::int32_t index, void* context) {
    auto* state = static_cast<FreeStoreContext*>(context);
    FreeStoreType* type = state->Types[index];
    if (type->Eligible == 0 && (state->Flags->Enabled == 0 || state->Flags->Excluded != 0)) return 0.0f;
    auto* choices = *engine::ai::Selection_Cache_Buffer<FreeStoreChoice*>(engine::ai::Selection_Buffer::GoalRecords);
    if (choices[index].Index != -1) return 1.0f; // 0x1407ffaf8
    FreeStoreOwner* owner = state->Owner->Next->Next->Next->Next;
    if (leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type), 0x2a, -1)) return 0.0f;
    float best = -1.0f; // 0x14080080c
    std::int32_t selected = -1;
    for (std::int32_t i = 0; i < FreeStore_Count(); ++i) {
        auto** entries = *engine::ai::Selection_Cache_Buffer<FreeStoreEntry**>(engine::ai::Selection_Buffer::Candidates);
        FreeStoreEntry* entry = entries[i];
        if (entry == owner->Sentinel->Value) continue;
        float score = -1.0f;
        if (Resolve_Object_Type_BX(entry->Object) == type) {
            const float denominator = *engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::CandidateScoreMaximum);
            score = 0.0f;
            if (denominator != 0.0f) {
                const float value = (*engine::ai::Selection_Cache_Buffer<float*>(engine::ai::Selection_Buffer::Scores))[i];
                score = 1.0f - value / denominator;
            }
            if (state->Mode == 0) score += 2.0f; // 0x1408007d4
            // The global begin pointer is reloaded after the resolver call.
            entries = *engine::ai::Selection_Cache_Buffer<FreeStoreEntry**>(engine::ai::Selection_Buffer::Candidates);
            if (entries[i]->Object->Flags & 2) score += 2.0f;
        }
        // COMISS/JAE falls through for unordered operands as well.
        if (!(best >= score)) {
            selected = i;
            best = score;
        }
    }
    if (!(static_cast<double>(best) >= 0.0)) return 0.0f;
    choices = *engine::ai::Selection_Cache_Buffer<FreeStoreChoice*>(engine::ai::Selection_Buffer::GoalRecords);
    choices[index].Index = selected;
    return best;
}
REIMPL_REPLACE(0x140728560, leaf::FreeStoreInstantiationMarshallerClass_Score);



std::uint64_t GUIGadgetProgressbarClass_Handle_Event(void* self, void* event) {
    auto* bar = static_cast<Progressbar*>(self);
    auto* message = static_cast<GUIEvent*>(event);
    std::uint32_t kind = message->Kind;
    if (kind == 0x18) {
        const __m128 nonnegative = _mm_max_ss(_mm_set_ss(message->Progress), _mm_setzero_ps());
        bar->Progress = _mm_cvtss_f32(_mm_min_ss(nonnegative, _mm_set_ss(1.0f)));
        kind = message->Kind;
    }
    if (kind != 0xe && kind != 0x18) return kind;
    const float count = static_cast<float>(Segment_Count(bar->Segments));
    const float rounded = count * bar->Progress + 0.5f; // 0x1408007c0
    const std::int32_t filled = _mm_cvtt_ss2si(_mm_set_ss(rounded));
    if (filled > 0) {
        for (std::int32_t i = 0; i < filled; ++i) Set_Rect(bar->Segments.First + i, bar->FilledRect);
    }
    std::uint32_t i = static_cast<std::uint32_t>(filled);
    std::uint64_t count_sign = 0;
    std::uint64_t segment_count = Segment_Count(bar->Segments, &count_sign);
    while (static_cast<std::uint64_t>(i) < segment_count) {
        Set_Rect(bar->Segments.First + i, bar->EmptyRect);
        ++i;
        segment_count = Segment_Count(bar->Segments, &count_sign);
    }
    // The division's sign correction is the last value written to RAX.
    return count_sign;
}
REIMPL_REPLACE(0x1401f2ba0, leaf::GUIGadgetProgressbarClass_Handle_Event);

void GUIGadgetProgressbarClass_Set_Visible(void* self, std::uint8_t visible){engine::ui::Set_Progressbar_Visible(self,visible);}
REIMPL_REPLACE(0x1401f2f30, leaf::GUIGadgetProgressbarClass_Set_Visible);

void GUIGadgetVScrollbarClass_Set_Inactive_Colors(void* self) {
    auto* bar = static_cast<VScrollbar*>(self);
    if (bar->HasPrimitives != 0) {
        Set_Rect(&bar->FirstButton, bar->FirstRect);
        Set_Rect(&bar->SecondButton, bar->SecondRect);
        if (Segment_Count(bar->Segments) != 0) {
            std::uint32_t i = 0;
            do {
                Set_Rect(bar->Segments.First + i, bar->SegmentRect);
                ++i;
            } while (static_cast<std::uint64_t>(i) < Segment_Count(bar->Segments));
        }
        Set_Rect(&bar->Track, bar->TrackRect);
    }
    bar->Active = 0;
}
REIMPL_REPLACE(0x1401ec8e0, leaf::GUIGadgetVScrollbarClass_Set_Inactive_Colors);

std::uint32_t GalaxyWideUpgradeAbilityClass_Apply_Changes(void* self, void* source, void* target,
                                                       void* remove_player, void* apply_player) {
    if (source == nullptr || target == nullptr || source != target) return 0;
    std::uint8_t changed = 0;
    if (remove_player != nullptr) {
        changed = static_cast<std::uint8_t>(Remove_Player_Type_Effect_CP(self, target, remove_player));
        Remove_Named_Object_Effect(self, target, target, 1);
    }
    if (apply_player != nullptr) {
        changed |= static_cast<std::uint8_t>(Apply_Player_Type_Effect_CP(self, target, apply_player));
        Apply_Named_Object_Effect(self, target, target, 1, 1);
    }
    return changed;
}
REIMPL_REPLACE(0x1406ff850, leaf::GalaxyWideUpgradeAbilityClass_Apply_Changes);

} // namespace leaf
