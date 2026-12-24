#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/players/owner_permission_state.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_fh/leaf_api_fh.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/layout.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/model_access.hpp"
// Indirect-call recovery group nf. Descriptive method names are original-name unknown.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
// Native deallocation raw RAX,not a C++ success code or original CRT value.
extern "C" std::uintptr_t Deallocate_Sized_Raw_Abi(void*,std::uint64_t) noexcept;
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "game/application/development_session.hpp"

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
// alHModel, custom descriptor 14012ef90; 14012d2c0 reads the matrix store.
struct MatrixModel {
    std::uint8_t Padding_0[0xe8];
    void* Matrices;
};
static_assert(offsetof(MatrixModel, Matrices) == 0xe8);
// Matrix container, 140145fa0 and 14012d2c0.
struct MatrixStore {
    std::uint8_t Padding_0[0x8];
    std::int32_t Count;
    std::uint8_t Padding_c[0x1c];
    std::uint32_t (*Data)[12];
};
static_assert(offsetof(MatrixStore, Count) == 0x8);
static_assert(offsetof(MatrixStore, Data) == 0x28);
// TextureRectClass vtable 14084ec88 installed by 140260490.
struct TextureRect {
    void* VTable;
    std::uint8_t Padding_8[0x88];
};
static_assert(offsetof(TextureRect, VTable) == 0x0);
static_assert(sizeof(TextureRect) == 0x90);
// GUIGadgetClass and subclasses; 1401e31f0 enumerates these gadgets, 1401e74b0 updates text.
struct Gadget {
    void* VTable;
    std::uint8_t Padding_8[0x2c];
    std::int32_t PixelX;
    std::int32_t PixelY;
    std::int32_t PixelWidth;
    std::int32_t PixelHeight;
    float X;
    float Y;
    float Width;
    float Height;
    std::uint8_t Padding_54[0x9c];
    game_stl::WString Text;
    std::uint8_t Padding_110[0x10];
    std::int32_t TextMode;
};
static_assert(offsetof(Gadget, VTable) == 0x0);
static_assert(offsetof(Gadget, PixelX) == 0x34);
static_assert(offsetof(Gadget, PixelY) == 0x38);
static_assert(offsetof(Gadget, PixelWidth) == 0x3c);
static_assert(offsetof(Gadget, PixelHeight) == 0x40);
static_assert(offsetof(Gadget, X) == 0x44);
static_assert(offsetof(Gadget, Y) == 0x48);
static_assert(offsetof(Gadget, Width) == 0x4c);
static_assert(offsetof(Gadget, Height) == 0x50);
static_assert(offsetof(Gadget, Text) == 0xf0);
static_assert(offsetof(Gadget, TextMode) == 0x120);
// PlayerClass, credit routines 14027f370 / 140291f70.
struct Player {
    std::uint8_t Padding_0[0x4c];
    std::int32_t Id;
    std::uint8_t Padding_50[0x18];
    void* IncomeSource;
    float Credits;
    float CreditLimit;
    std::uint8_t Padding_78[0x2e8];
    void* Adjustment;
};
static_assert(offsetof(Player, Id) == 0x4c);
static_assert(offsetof(Player, IncomeSource) == 0x68);
static_assert(offsetof(Player, Credits) == 0x70);
static_assert(offsetof(Player, CreditLimit) == 0x74);
static_assert(offsetof(Player, Adjustment) == 0x360);
// Income override record, 140291f70.
struct Income {
    std::int32_t Value;
    std::uint8_t Padding_4[0x1c];
    std::uint8_t Flags;
};
static_assert(offsetof(Income, Value) == 0x0);
static_assert(offsetof(Income, Flags) == 0x20);
// Adjustment record returned by 1404b0500.
struct CreditScale {
    std::uint8_t Padding_0[0x20];
    float Multiplier;
};
static_assert(offsetof(CreditScale, Multiplier) == 0x20);
// GameModeClass; land terrain at +338, story dispatcher +a0.
struct ModeFields {
    std::uint8_t Padding_0[0xa0];
    std::uint8_t Story[0x10];
    std::uint8_t Padding_b0[0x288];
    void* Terrain;
};
static_assert(offsetof(ModeFields, Story) == 0xa0);
static_assert(offsetof(ModeFields, Terrain) == 0x338);
// Height interpolation options tested at 1402d06ed.
struct HeightOptions {
    std::uint8_t Padding_0[0xd0];
    std::uint8_t Enabled;
};
static_assert(offsetof(HeightOptions, Enabled) == 0xd0);
// Position interpolation state, 1402d0670.
struct HeightState {
    std::uint8_t Padding_0[0x18];
    float X;
    float Y;
    float Height;
    std::uint8_t Padding_24[0x34];
    float StartHeight;
    float TargetHeight;
    std::uint32_t Progress;
    std::uint8_t Padding_64[0xaa];
    std::uint8_t OwnOptions;
    std::uint8_t Padding_10f[0x39];
    HeightOptions* Options;
};
static_assert(offsetof(HeightState, X) == 0x18);
static_assert(offsetof(HeightState, Y) == 0x1c);
static_assert(offsetof(HeightState, Height) == 0x20);
static_assert(offsetof(HeightState, StartHeight) == 0x58);
static_assert(offsetof(HeightState, TargetHeight) == 0x5c);
static_assert(offsetof(HeightState, Progress) == 0x60);
static_assert(offsetof(HeightState, OwnOptions) == 0x10e);
static_assert(offsetof(HeightState, Options) == 0x148);
// GameObjectTypeClass category bits tested by 140375270.
struct CategoryObject {
    std::uint8_t Padding_0[0x1648];
    std::uint64_t Categories;
};
static_assert(offsetof(CategoryObject, Categories) == 0x1648);
// GameObjectClass, constructor 140388720, primary RTTI 1408661b8. Query slot 2 -> 140395ac0.
struct Object {
    void* VTable;
    std::uint8_t Padding_8[0x50];
    std::int32_t OwnerId;
    std::uint8_t Padding_5c[0x4c];
    void* Fallback;
    std::uint8_t Padding_b0[0x8];
    void* Planet;
    void* Fleet;
    std::uint8_t Padding_c8[0x28];
    void* Render;
    std::uint8_t Padding_f8[0x1b8];
    Object* Parent;
    std::uint8_t Padding_2b8[0x7d];
    std::int8_t PlanetInterface;
    std::int8_t SquadInterface;
    std::uint8_t Padding_337[0x4];
    std::int8_t RenderInterface;
    std::uint8_t Padding_33c[0xc];
    std::int8_t TransportInterface;
    std::uint8_t Padding_349[0x87];
    std::uint8_t Slots[0x4d0];
};
static_assert(offsetof(Object, VTable) == 0x0);
static_assert(offsetof(Object, OwnerId) == 0x58);
static_assert(offsetof(Object, Fallback) == 0xa8);
static_assert(offsetof(Object, Planet) == 0xb8);
static_assert(offsetof(Object, Fleet) == 0xc0);
static_assert(offsetof(Object, Render) == 0xf0);
static_assert(offsetof(Object, Parent) == 0x2b0);
static_assert(offsetof(Object, PlanetInterface) == 0x335);
static_assert(offsetof(Object, SquadInterface) == 0x336);
static_assert(offsetof(Object, RenderInterface) == 0x33b);
static_assert(offsetof(Object, TransportInterface) == 0x348);
static_assert(offsetof(Object, Slots) == 0x3d0);
// BehaviorClass owner link, PlanetaryBehaviorClass 140868468 for the visibility routines.
struct Behavior {
    void* VTable;
    std::uint8_t Padding_8[0x20];
    Object* Owner;
};
static_assert(offsetof(Behavior, VTable) == 0x0);
static_assert(offsetof(Behavior, Owner) == 0x28);
// PlanetaryDataPackClass fields read by 1403f9270 and 1403fdbc0.
struct PlanetState {
    std::uint8_t Padding_0[0xc8];
    Object** Objects;
    std::int32_t Count;
    std::uint8_t Padding_d4[0x68];
    std::int32_t OwnerId;
    std::uint8_t Padding_140[0x8];
    std::int32_t OwnerCount;
    std::uint8_t Padding_14c[0x6c];
    game_stl::List** VisibilityLists;
};
static_assert(offsetof(PlanetState, Objects) == 0xc8);
static_assert(offsetof(PlanetState, Count) == 0xd0);
static_assert(offsetof(PlanetState, OwnerId) == 0x13c);
static_assert(offsetof(PlanetState, OwnerCount) == 0x148);
static_assert(offsetof(PlanetState, VisibilityLists) == 0x1b8);
// PlayerClass visibility list index, 1403fdbdd.
struct PlayerVisibility {
    std::uint8_t Padding_0[0x48];
    std::int32_t Index;
};
static_assert(offsetof(PlayerVisibility, Index) == 0x48);
// Visibility std::list node, 0x40-byte allocation / key +20.
struct VisibilityNode {
    VisibilityNode* Next;
    VisibilityNode* Previous;
    std::uint8_t Padding_10[0x10];
    std::uint8_t Key[0x20];
};
static_assert(offsetof(VisibilityNode, Next) == 0x0);
static_assert(offsetof(VisibilityNode, Previous) == 0x8);
static_assert(offsetof(VisibilityNode, Key) == 0x20);
static_assert(sizeof(VisibilityNode) == 0x40);
// Goal candidate pointer table, 14068efb0.
struct OwnerTable {
    std::uint8_t Padding_0[0x138];
    void** First;
    void** Last;
};
static_assert(offsetof(OwnerTable, First) == 0x138);
static_assert(offsetof(OwnerTable, Last) == 0x140);
// GameObjectClass render wrapper +8, 1406233c0.
struct RenderLink {
    std::uint8_t Padding_0[0x8];
    void* Model;
};
static_assert(offsetof(RenderLink, Model) == 0x8);
// Renderable value subobject +78 and flag bit 1, 140623340.
struct RenderModel {
    std::uint8_t Padding_0[0x78];
    std::uint8_t Value[0x10];
    std::uint8_t Padding_88[0x318];
    std::uint8_t Flags;
};
static_assert(offsetof(RenderModel, Value) == 0x78);
static_assert(offsetof(RenderModel, Flags) == 0x3a0);
// Fallback value at +8, 1406233ed.
struct FallbackValue {
    std::uint8_t Padding_0[0x8];
    std::uint8_t Value[0x10];
};
static_assert(offsetof(FallbackValue, Value) == 0x8);
// GameObjectClass renderable used by 1407061b0.
struct EmitterOwner {
    std::uint8_t Padding_0[0x2a0];
    void* Renderable;
};
static_assert(offsetof(EmitterOwner, Renderable) == 0x2a0);
// Emitter command name, 1407061df.
struct EmitterRequest {
    std::uint8_t Padding_0[0x198];
    game_stl::String Name;
};
static_assert(offsetof(EmitterRequest, Name) == 0x198);
// alEmitter descriptor 14013cac0; enabled field cleared by 14070624c.
struct Emitter {
    std::uint8_t Padding_0[0x320];
    std::uint32_t Enabled;
};
static_assert(offsetof(Emitter, Enabled) == 0x320);
// CameraShakeEffectClass, created by 1407d93a0; slot 5 -> 14017d070.
struct Effect {
    std::uint8_t Padding_0[0x10];
    std::uint8_t Parameters[0x18];
};
static_assert(offsetof(Effect, Parameters) == 0x10);
// Camera effect float parameter returned by 1407d64f0.
struct EffectParameter {
    std::uint8_t Padding_0[0x20];
    float Value;
};
static_assert(offsetof(EffectParameter, Value) == 0x20);

// Screen camera transition state; 14035cb10 passes GameModeClass to
// 14044b500, which stores the mode at +30. Evidence resolves the receiver.
struct CameraTransition {
    std::uint8_t Enabled;
    std::uint8_t Padding01[0x2f];
    void* Mode;
    std::uint8_t Padding38[0x38];
    float Delta;
    float StartAngle;
    float Duration;
    std::uint32_t Elapsed;
    std::uint8_t Active;
};
static_assert(offsetof(CameraTransition, Enabled) == 0);
static_assert(offsetof(CameraTransition, Mode) == 0x30);
static_assert(offsetof(CameraTransition, Delta) == 0x70);
static_assert(offsetof(CameraTransition, StartAngle) == 0x74);
static_assert(offsetof(CameraTransition, Duration) == 0x78);
static_assert(offsetof(CameraTransition, Elapsed) == 0x7c);
static_assert(offsetof(CameraTransition, Active) == 0x80);
struct CameraAngle { std::uint8_t Padding00[0x14]; float Angle; };
static_assert(offsetof(CameraAngle, Angle) == 0x14);

// PlanInstantiationMarshallerClass record, 140729200 and 14072a960.
// Definition comes from the +28 vector populated by 14066eec0;
// TaskForceDefinitionClass constructor 14066f5d0 installs vtable 1408b4ad0.
struct PlanRecord {
    void* Definition;
    std::uint64_t Value;
    void* First;
    void* Last;
    void* End;
    std::uint32_t Count;
    std::uint8_t Padding2c[4];
    std::uint64_t State;
    std::uint8_t Enabled;
    std::uint8_t Complete;
    std::uint8_t Padding3a[6];
    std::uint64_t Context;
    std::uint32_t Index;
    std::uint32_t Flags;
};
static_assert(offsetof(PlanRecord, Definition) == 0x0);
static_assert(offsetof(PlanRecord, Value) == 0x8);
static_assert(offsetof(PlanRecord, First) == 0x10);
static_assert(offsetof(PlanRecord, Last) == 0x18);
static_assert(offsetof(PlanRecord, End) == 0x20);
static_assert(offsetof(PlanRecord, Count) == 0x28);
static_assert(offsetof(PlanRecord, State) == 0x30);
static_assert(offsetof(PlanRecord, Enabled) == 0x38);
static_assert(offsetof(PlanRecord, Complete) == 0x39);
static_assert(offsetof(PlanRecord, Context) == 0x40);
static_assert(offsetof(PlanRecord, Index) == 0x48);
static_assert(offsetof(PlanRecord, Flags) == 0x4c);
static_assert(sizeof(PlanRecord) == 0x50);

void* Query(Object* object, std::int32_t id) {
    // GameObjectClass slot 2, 140395ac0: (this, int32) -> interface pointer.
    return Slot<void* (*)(void*, std::int32_t)>(object, 2)(object, id);
}
void* LookupPlayer(std::int32_t id) {
    return collision::Find_Owner_By_Index(::players::Primary_Field<void>(), id);
}
} // namespace

namespace leaf {


void* TextureRect_Reset_Storage_NF(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<TextureRect>*>(self);
    if (vector->First) {
        auto* last = vector->Last;
        for (auto* item = vector->First; item != last; ++item) {
            // TextureRectClass slot 0 -> 1401cb4a0, scalar deleting destructor.
            Slot<void* (*)(void*, std::uint32_t)>(item, 0)(item, 0);
        }
        game_stl::Deallocate_Bytes(vector->First, static_cast<std::uint64_t>(vector->End - vector->First) * 0x90);
    }
    vector->First = static_cast<TextureRect*>(buffer);
    vector->Last = vector->First + count;
    vector->End = vector->First + capacity;
    return vector->End; // final lea leaves the capacity end in rax.
}
REIMPL_REPLACE(0x1401d1e70, leaf::TextureRect_Reset_Storage_NF);

float Player_Add_Credits_NF(void* self, float delta, std::uint8_t notify) {
    auto* player = static_cast<Player*>(self);
    if (delta > 0.0f && player->Adjustment) delta *= static_cast<CreditScale*>(Get_Adjustment_KZ(player->Adjustment))->Multiplier;
    float total = delta + player->Credits;
    player->Credits = total;
    if (0.0f > total) { delta -= total; player->Credits = 0.0f; }
    // GameModeClass slot 31: Galactic 14017dc70 / Land,Space 14013b7d0 -> al.
    if (player->CreditLimit >= 0.0f) {
        auto* mode = game::Active_Game_Mode();
        bool cap = mode && Slot<std::uint8_t (*)(void*)>(mode, 31)(mode) == 1;
        if (cap || !*engine::modes::Manager_Field<std::uint8_t,0x1e5>()) {
            if (player->Credits > player->CreditLimit) {
                float excess = player->Credits - player->CreditLimit;
                player->Credits = player->CreditLimit;
                delta -= excess;
            }
        }
    }
    static const bool ledger = engine::development::Background() &&
        !engine::development::Environment("EAW_FORK_INTIMIDATION").empty();
    static const bool paid_flight = ledger && !engine::development::Environment("EAW_FORK_PAID_FLIGHT").empty();
    if (paid_flight && player->Id==0 && delta!=0.0f) {
        const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) -
                            reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        const auto* current = *engine::modes::Manager_Field<const std::uint8_t*,0x38>();
        const auto frame = current ? *reinterpret_cast<const unsigned*>(current+0x10) : 0;
        std::fprintf(stderr,"Fork recipient ledger: frame=%u delta=%.9g balance=%.9g caller=%llx\n",
                     frame,delta,player->Credits,static_cast<unsigned long long>(caller));
    }
    if (ledger && player->Id==6 && delta!=0.0f) {
        const auto caller = reinterpret_cast<std::uintptr_t>(_ReturnAddress()) -
                            reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        std::fprintf(stderr,"Fork intimidation ledger: delta=%.2f balance=%.2f caller=%llx\n",
                     delta,player->Credits,static_cast<unsigned long long>(caller));
    }
    Lookup_Through_Inner_Value(engine::modes::Manager_Field<void,0x0>(), 2, player->Id);
    auto* mode = *engine::modes::Manager_Field<ModeFields*,0x38>();
    leaf_fh::Send_Credit_Story_Message(mode->Story, reinterpret_cast<std::uintptr_t>(self), static_cast<std::uint32_t>(_mm_cvtt_ss2si(_mm_set_ss(player->Credits))));
    if (notify && player->Adjustment) Set_Float_On_Matching_Child(player->Adjustment, delta);
    return player->Credits;
}
REIMPL_REPLACE(0x14027f370, leaf::Player_Add_Credits_NF);

std::uintptr_t Refresh_Income_Values_NF(void* self, std::uintptr_t, void* name, const void* options) {
    if (!name) return 0;
    auto* mode = game::Active_Game_Mode();
    // GameModeClass slot 28, land 14018ceb0 / space 14018cec0 / galactic 14017d070.
    auto kind = mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if (kind != 0) return static_cast<std::uint32_t>(kind);
    auto* vector = static_cast<game_stl::Vector<Player*>*>(self);
    auto* income = static_cast<const Income*>(options);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(vector->Last - vector->First); ++i) {
        auto* begin = vector->First;
        if (begin[i]->IncomeSource) {
            float value;
            if (income->Flags & 0x20) value = static_cast<float>(income->Value);
            else {
                auto result = static_cast<std::uint32_t>(leaf::Income_Name_Value_AX(name, begin[i]->IncomeSource));
                value = static_cast<float>(static_cast<std::int64_t>(result));
            }
            vector->First[i]->Credits = value;
        }
    }
    return static_cast<std::uintptr_t>(vector->Last - vector->First);
}
REIMPL_REPLACE(0x140291f70, leaf::Refresh_Income_Values_NF);

void Refresh_Terrain_Height_NF(void* self, std::uint8_t snap) {
    auto* state = static_cast<HeightState*>(self);
    auto* mode = game::Active_Game_Mode();
    void* terrain = nullptr;
    // GameModeClass slot 28; only LandModeClass (14018ceb0) selects +338.
    if (mode && mode->Get_Sub_Mode_Type() == game::SubGameModeType::Land) terrain = reinterpret_cast<ModeFields*>(mode)->Terrain;
    auto* options = state->OwnOptions ? state->Options : engine::camera::Tactical_Settings_As<HeightOptions>(engine::camera::Tactical_Kind::Unlocked);
    float height;
    if (terrain && options && options->Enabled) {
        height = Terrain_Bilinear_Height_CE(terrain, state->X, state->Y);
        float minimum = tiny::Get_Float_Field<0x200>(terrain);
        if (!(height > minimum)) height = tiny::Get_Float_Field<0x200>(terrain);
        state->TargetHeight = height;
    } else {
        state->StartHeight = state->TargetHeight = 0.0f;
        state->Progress = 0;
        height = 0.0f;
    }
    state->Height = height;
    if (snap) { state->StartHeight = state->TargetHeight; state->Progress = 0; }
}
REIMPL_REPLACE(0x1402d0670, leaf::Refresh_Terrain_Height_NF);

Super_Category_Cache_NF& Super_Category_State_NF() noexcept {
    static Super_Category_Cache_NF state;
    return state;
}
bool Has_Super_Category_NF(void* self) {
    auto& cache = Super_Category_State_NF();
    auto* flags = &cache.Flags;
    auto* mask = &cache.Mask;
    if (!*flags && !*mask) {
        *flags = game::Active_Game_Mode() != nullptr;
        game_stl::String name{};
        name.Capacity = 15;
        name.Size = 5;
        std::memcpy(name.Buffer, "Super", 5);
        name.Buffer[5] = 0;
        // EnumConversionClass<GameObjectCategoryType> slot 4 -> 14046e900.
        bool found = game::Game_Object_Category_Types()->String_To_Enum(&name, mask);
        game_stl::Tidy(&name);
        if (!found) return false;
    }
    return *mask && (static_cast<CategoryObject*>(self)->Categories & *mask) != 0;
}
REIMPL_REPLACE(0x140375270, leaf::Has_Super_Category_NF);

bool Object_Owner_Permitted_NF(void* self, std::int32_t index) {
    auto* object = static_cast<Object*>(self);
    if (!players::Owner_Permission_Restrictions()) return true;
    if (leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return true;
    Object* selected = object;
    if (object->TransportInterface != -1) {
        void* result = collision::Interface_Member_At(Query(object, 0x16), 0);
        if (result) selected = static_cast<Object*>(result);
    }
    // GameObjectClass contains 77 sixteen-byte slots beginning at +3d0.
    struct SlotRecord { void* ObjectValue; std::uint64_t Flags; };
    static_assert(sizeof(SlotRecord) == 16);
    struct State { std::uint8_t Padding[0x88]; std::int32_t Id; std::uint8_t Padding8c[0x194]; std::uint8_t Active; };
    static_assert(offsetof(State, Id) == 0x88);
    static_assert(offsetof(State, Active) == 0x220);
    auto* state = static_cast<State*>(reinterpret_cast<SlotRecord*>(selected->Slots)[index].ObjectValue);
    if (!state || !state->Active) return true;
    void* faction = leaf::Find_Ptr_Matching_Value(static_cast<void*>(&engine::resources::Black_Market_Items()), state->Id);
    if (!faction) return true;
    void* owner = LookupPlayer(object->OwnerId);
    return !owner || reimpl::original<bool (*)(void*, void*)>(0x140282070)(owner, faction);
}
REIMPL_REPLACE(0x14039bbd0, leaf::Object_Owner_Permitted_NF);

void* Planetary_Find_Owner_NF(void* self) {
    auto* behavior = static_cast<Behavior*>(self);
    if (!behavior || !behavior->Owner || !behavior->Owner->Planet) return nullptr;
    auto* state = static_cast<PlanetState*>(behavior->Owner->Planet);
    if (state->OwnerCount > 0) return LookupPlayer(state->OwnerId);
    if (!state->Objects) return nullptr;
    Object* fallback = nullptr;
    const auto count = static_cast<std::int64_t>(state->Count);
    for (std::int64_t i = 0; i < count; ++i) {
        Object* object = state->Objects[i];
        if (!object) continue;
        void* query = Query(object, 4);
        if (!query || !object->Fleet || tiny::Get_Dword_Through_Second<0xc0, 0x48>(query, object) > 2) continue;
        if (!Get_Object_Gate(object)) return LookupPlayer(object->OwnerId);
        if (!fallback) fallback = object;
    }
    return fallback ? LookupPlayer(fallback->OwnerId) : nullptr;
}
REIMPL_REPLACE(0x1403f9270, leaf::Planetary_Find_Owner_NF);

std::uintptr_t Planetary_Remove_Visibility_NF(void* self, void* player, std::int32_t value) {
    auto* behavior = static_cast<Behavior*>(self);
    auto* state = static_cast<PlanetState*>(behavior->Owner->Planet);
    if (!state) return 0;
    auto** selected = state->VisibilityLists + static_cast<PlayerVisibility*>(player)->Index;
    alignas(8) std::uint8_t key[0x20]; // rsp+20 through rsp+40, complete original local.
    void* comparison = Key_Init_From_Source(key, behavior->Owner, static_cast<std::uint64_t>(static_cast<std::int64_t>(value)), 0);
    game_stl::List* list = *selected;
    auto* node = reinterpret_cast<VisibilityNode*>(list->Head->Next);
    while (node != reinterpret_cast<VisibilityNode*>(list->Head)) {
        bool matches = leaf_h::Record_Key_Equal(reinterpret_cast<const leaf_h::RecordKey*>(node->Key), static_cast<const leaf_h::RecordKey*>(comparison));
        auto* next = node->Next;
        if (matches) {
            node->Previous->Next = next;
            node->Next->Previous = node->Previous;
            --list->Size;
            Clear_Object_Key_Record(node->Key);
            game_stl::Game_Delete(node, 0x40);
        }
        node = next;
    }
    Clear_Object_Key_Record(key);
    // PlanetaryBehaviorClass slot 21 -> 1403fd930, this/player only.
    // Rule 5 preserves residual rax from its last call on all paths.
    return Slot<std::uintptr_t (*)(void*, void*)>(self, 21)(self, player);
}
REIMPL_REPLACE(0x1403fdbc0, leaf::Planetary_Remove_Visibility_NF);

bool Point_Inside_Mode_Bounds_NF(const float* point, float margin) {
    void* mode = game::Active_Game_Mode();
    if (!mode) return false;
    float bounds[8]; // original rsp+20..40, first six floats written.
    // GameModeClass slot 65: 14035e390 / land 1403b8150 / space 1404d77e0.
    // All return the 24-byte bounds output pointer and take (this, output).
    Slot<float* (*)(void*, float*)>(mode, 65)(mode, bounds);
    float x = bounds[0] - bounds[3];
    float width = (bounds[0] + bounds[3]) - (bounds[0] - bounds[3]);
    float y = bounds[1] - bounds[4];
    float height = (bounds[1] + bounds[4]) - (bounds[1] - bounds[4]);
    float twice = margin * 2.0f;
    if (width > twice && height > twice) { x += margin; y += margin; width -= twice; height -= twice; }
    return point[0] >= x && x + width > point[0] && point[1] >= y && height + y > point[1];
}
REIMPL_REPLACE(0x14059e5b0, leaf::Point_Inside_Mode_Bounds_NF);

void* Combatant_Reset_Storage_NF(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<void*>*>(self);
    if (vector->First) {
        auto* last = vector->Last;
        for (auto* item = vector->First; item != last; ++item) {
            // BaseCombatantClass / SquadronCombatantClass IRootClass slot 1:
            // 140340890 -> RefCountClass::Release 1401f92c0, uint32(this).
            if (*item) Slot<std::uint32_t (*)(void*)>(*item, 1)(*item);
            *item = nullptr;
        }
        game_stl::Deallocate_Bytes(vector->First, static_cast<std::uint64_t>(vector->End - vector->First) * 8);
    }
    vector->First = static_cast<void**>(buffer);
    vector->Last = vector->First + count;
    vector->End = vector->First + capacity;
    return vector->End;
}
REIMPL_REPLACE(0x14060dd90, leaf::Combatant_Reset_Storage_NF);

void* Get_Render_Value_NF(void* self) {
    Object* owner = static_cast<Behavior*>(self)->Owner;
    Object* parent = owner->Parent;
    if (parent && parent->TransportInterface != -1) {
        void* query = Query(parent, 0x16);
        if (query) {
            void* render = reimpl::original<void* (*)(void*)>(0x140405210)(query);
            if (render) return static_cast<RenderModel*>(render)->Value;
            return reimpl::original<void* (*)(void*)>(0x140404c00)(query);
        }
    }
    owner = static_cast<Behavior*>(self)->Owner;
    if (owner->RenderInterface != -1 && owner->Render) {
        auto* model = static_cast<RenderModel*>(static_cast<RenderLink*>(owner->Render)->Model);
        if (model && !(model->Flags & 2)) return model->Value;
    }
    return owner->Fallback ? static_cast<FallbackValue*>(owner->Fallback)->Value : reimpl::at<void>(0x140b39920);
}
REIMPL_REPLACE(0x140623340, leaf::Get_Render_Value_NF);

bool Candidate_Already_Handled_NF(void* self, void* candidate) {
    auto* object = static_cast<Object*>(candidate);
    Object* parent = object->Parent;
    if (!parent) return true;
    if (parent->PlanetInterface == -1) {
        if (parent->SquadInterface == -1) return true;
        object = parent;
        if (!parent->Parent) return true;
    }
    void* query = Query(object, 4);
    if (query && tiny::Get_Qword_Through_Second<0xc0, 0x50>(query, object)) return true;
    auto* table = static_cast<OwnerTable*>(self);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(table->Last - table->First); ++i) {
        if (Get_Movement_Target_Value_CY(table->First[i]) == object) return true;
    }
    return false;
}
REIMPL_REPLACE(0x14068efb0, leaf::Candidate_Already_Handled_NF);

void Disable_Named_Emitter_NF(void* self, void* object, std::uintptr_t keep) {
    void* renderable = static_cast<EmitterOwner*>(object)->Renderable;
    if (!renderable) return;
    void* model = game::Get_Hierarchy_Model(renderable);
    auto* request = static_cast<EmitterRequest*>(self);
    std::int32_t index = static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model, request->Name.c_str()));
    if (index <= 0) return;
    auto* entry = static_cast<game::RenderTypeObject*>(Pair16_Value_At(model, index));
    if (!entry) return;
    // alHModel entry alObject slot 4 -> custom RenderTypeDescriptor, alEmitter
    // override 14013cac0. Parent link +8 matches model_hierarchy.hpp.
    auto* type = entry->VTable->Get_Type(entry);
    for (; type; type = type->Parent) {
        if (type != engine::graphics::Emitter_Type<game::RenderTypeDescriptor>()) continue;
        auto* emitter = static_cast<Emitter*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0xd0>(entry)));
        if (!emitter || keep) return;
        emitter->Enabled = 0;
        auto mapped = engine::graphics::Hierarchy_Key_As<std::int32_t>(model, index);
        Set_Bit1_Of_Byte_At(model, mapped, 0);
        return;
    }
}
REIMPL_REPLACE(0x1407061b0, leaf::Disable_Named_Emitter_NF);

std::uintptr_t Set_Camera_Shake_Parameters_NF(void*, void* object, float frequency, float xAmplitude, float yAmplitude, float easeIn, float easeOut) {
    if (!object) return 0;
    // CameraShakeEffectClass slot 5 -> folded int32 zero 14017d070;
    // CameraAnimeSpiralEffectClass is the other factory variant (kind 1).
    const auto kind = Slot<std::int32_t (*)(void*)>(object, 5)(object);
    if (kind != 0) return static_cast<std::uint32_t>(kind);
    auto* effect = static_cast<Effect*>(object);
    const std::uintptr_t names[] = {0x14085c330, 0x14085c350, 0x14085c360, 0x14085c380, 0x14085c388};
    const float values[] = {frequency, xAmplitude, yAmplitude, easeIn, easeOut};
    EffectParameter* last = nullptr;
    for (int i = 0; i < 5; ++i) {
        auto index = leaf::Find_Parameter_ACH(effect->Parameters, engine::camera::Camera_Parameter_Literal(names[i]));
        auto* parameter = static_cast<EffectParameter*>(engine::camera::Parameter_At(effect->Parameters,index));
        parameter->Value = values[i];
        last = parameter;
    }
    return reinterpret_cast<std::uintptr_t>(last);
}
REIMPL_REPLACE(0x1404ab060, leaf::Set_Camera_Shake_Parameters_NF);



std::uintptr_t GUIGadget_Set_Text_Mode_NF(void* self, std::int32_t mode) {
    auto* gadget = static_cast<Gadget*>(self);
    gadget->TextMode = mode;
    game_stl::WString copy{};
    const auto size = gadget->Text.Size;
    const auto* source = gadget->Text.c_str();
    if (size < 8) {
        copy.Capacity = 7;
        std::memcpy(copy.Buffer, source, 16);
    } else {
        auto capacity = size | std::uint64_t{7};
        if (capacity > 0x7ffffffffffffffeULL) capacity = 0x7ffffffffffffffeULL;
        copy.Pointer = static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&copy, capacity + 1));
        std::memmove(copy.Pointer, source, size * 2 + 2);
        copy.Capacity = capacity;
    }
    copy.Size = size;
    // GUIGadgetClass slot 20: editbox 1401e7640, text 1401ee3f0,
    // pushbutton 1401f0270, checkbox 1401f1120, radio 1401f2090,
    // IME editbox 1401f7130, locale 1401f8430: (this, wide string*).
    auto result = Slot<std::uintptr_t (*)(void*, game_stl::WString*)>(self, 20)(self, &copy);
    if (copy.Capacity >= 8) {
        void* block = copy.Pointer;
        auto bytes = copy.Capacity * 2 + 2;
        if (bytes >= 0x1000) {
            block = reinterpret_cast<void**>(copy.Pointer)[-1];
            bytes += 0x27;
            if (reinterpret_cast<std::uintptr_t>(copy.Pointer) - reinterpret_cast<std::uintptr_t>(block) - 8 > 0x1f) game_stl::Invalid_Parameter();
        }
        // Tail-jump helper exposes native deallocator RAX without normalization.
        // Its bits are unspecified;no equivalence to the original CRT is claimed.
        return Deallocate_Sized_Raw_Abi(block, bytes);
    }
    return result;
}
REIMPL_REPLACE(0x1401e74b0, leaf::GUIGadget_Set_Text_Mode_NF);

std::uintptr_t Rotate_Camera_To_NF(void* self, float angle, float duration, std::uint8_t shortest) {
    auto* state = static_cast<CameraTransition*>(self);
    if (!state->Mode || !state->Enabled) return 0;
    float normalized = -360.0f; // .rdata 140852500
    if (!(-360.0f > angle)) {
        normalized = angle < 360.0f ? angle : 360.0f;
        // MINSS returns its second operand (angle) on unordered comparison.
        if (angle != angle) normalized = angle;
        if (0.0f > normalized) normalized += 360.0f;
    } else normalized += 360.0f;
    // GameModeClass slot 61: land/space 1403b8190 -> camera at +330;
    // galactic 14017d070 -> null. Both read only this, return a pointer.
    auto* camera = Slot<CameraAngle* (*)(void*)>(state->Mode, 61)(state->Mode);
    const float start = camera->Angle;
    float delta = normalized - start;
    state->StartAngle = start;
    state->Delta = delta;
    const double absolute = foundation::Absolute(static_cast<double>(delta));
    const float distance = static_cast<float>(absolute);
    if (shortest ? distance > 180.0f : 180.0f > distance) {
        delta = state->Delta;
        state->Delta = 0.0f > delta ? delta + 360.0f : delta - 360.0f;
    }
    state->Duration = duration;
    state->Elapsed = 0;
    state->Active = 1;
    return reinterpret_cast<std::uintptr_t>(camera);
}
REIMPL_REPLACE(0x14044c020, leaf::Rotate_Camera_To_NF);
void* Move_Plan_Records_NF(void*, void* first, void* last, void* destination) {
    auto* source = static_cast<PlanRecord*>(first);
    auto* finish = static_cast<PlanRecord*>(last);
    auto* output = static_cast<PlanRecord*>(destination);
    for (; source != finish; ++source, ++output) {
        output->Definition = source->Definition;
        // TaskForceDefinitionClass slot 0 -> 1401f92b0, uint32 AddRef(this).
        if (source->Definition) Slot<std::uint32_t (*)(void*)>(source->Definition, 0)(source->Definition);
        output->Value = source->Value;
        auto* oldLast = source->Last;
        auto* oldFirst = source->First;
        auto* oldEnd = source->End;
        source->End = nullptr;
        source->Last = nullptr;
        source->First = nullptr;
        output->Last = oldLast;
        output->First = oldFirst;
        output->End = oldEnd;
        output->Count = source->Count;
        output->State = source->State;
        output->Enabled = source->Enabled;
        output->Complete = source->Complete;
        output->Context = source->Context;
        output->Index = source->Index;
        output->Flags = source->Flags;
    }
    return output;
}
REIMPL_REPLACE(0x14072a960, leaf::Move_Plan_Records_NF);
} // namespace leaf
