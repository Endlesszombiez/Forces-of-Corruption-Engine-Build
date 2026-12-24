#include "game/statics/tiny_templates.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/custom_image.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/scene_object_lists.hpp"
// Indirect-call retry group oi. Layouts and slots are from the original image.
#include "core/hook.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/io/file_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
using Word = std::uintptr_t;
using Unary = Word (*)(void*);
using Delete = void* (*)(void*, std::uint32_t);
// Selection overlay owner, original name unknown. 140039540 constructs
// DrawRectClass and FillRectClass in these two fields.
struct SelectionOverlay {
    void* Outline;
    void* Fill;
    std::uint8_t Unknown10[0xdd];
    std::uint8_t Dragging;
};
static_assert(offsetof(SelectionOverlay, Outline) == 0);
static_assert(offsetof(SelectionOverlay, Fill) == 8);
static_assert(offsetof(SelectionOverlay, Dragging) == 0xed);
// alD3dTexture2D / alD3dTextureCube: D3DXCreate*Texture* writes +0x78
// (14018d9f0 / 140199320). The setter retains the new COM reference.
struct TextureOwner {
    std::uint8_t Unknown00[0x78];
    IUnknown* Texture;
};
static_assert(offsetof(TextureOwner, Texture) == 0x78);
// alSimpleSceneIterator, constructed at 1401b3600; 1401b4910 reads Node.
struct SceneNode { SceneNode* Next; };
static_assert(offsetof(SceneNode, Next) == 0);
struct SimpleSceneIterator {
    void* VTable;
    void* Scene;
    void* List;
    SceneNode* Node;
};
static_assert(offsetof(SimpleSceneIterator, Scene) == 8);
static_assert(offsetof(SimpleSceneIterator, Node) == 0x18);
// Embedded TextureRectClass (0x90) and DrawTextClass, as confirmed by
// 140260500 / 14025b390 and their constructors/vtables.
struct TextureRect { std::uint8_t Storage[0x90]; };
struct DrawText { void* VTable; };
struct CustomImage {
    std::uint8_t Unknown00[0x78];
    std::uint8_t Active;
    std::uint8_t Unknown79[0x1f];
    TextureRect Image;
    std::uint8_t Unknown128[0xb8];
    DrawText Text;
};
static_assert(offsetof(CustomImage, Active) == 0x78);
static_assert(offsetof(CustomImage, Image) == 0x98);
static_assert(offsetof(CustomImage, Text) == 0x1e0);
struct Checkbox {
    std::uint8_t Unknown00[0x78];
    std::uint8_t Active;
    std::uint8_t Unknown79[0x27];
    TextureRect Image;
    DrawText Text;
};
static_assert(offsetof(Checkbox, Active) == 0x78);
static_assert(offsetof(Checkbox, Image) == 0xa0);
static_assert(offsetof(Checkbox, Text) == 0x130);
struct Radiobutton {
    std::uint8_t Unknown00[0xa8];
    TextureRect Image;
    DrawText Text;
};
static_assert(offsetof(Radiobutton, Image) == 0xa8);
static_assert(offsetof(Radiobutton, Text) == 0x138);
// WinsockAsyncSocketImpl destructor 140227160, RTTI 140854938.
struct AsyncSocket {
    void* VTable;
    std::uint8_t Unknown08[8];
    std::uintptr_t Socket;
};
static_assert(offsetof(AsyncSocket, Socket) == 0x10);
// GameObjectClass fields read by the locomotor forwards, 140395ac0
// resolves interface 1. The type-data flag is read at +0xd1.
struct ObjectType {
    std::uint8_t Unknown00[0xd1];
    std::uint8_t LocomotionEnabled;
};
static_assert(offsetof(ObjectType, LocomotionEnabled) == 0xd1);
struct LocomotorOwner {
    std::uint8_t Unknown00[0x298];
    ObjectType* Type;
    std::uint8_t Unknown2a0[0x93];
    std::uint8_t LocomotorIndex;
};
static_assert(offsetof(LocomotorOwner, Type) == 0x298);
static_assert(offsetof(LocomotorOwner, LocomotorIndex) == 0x333);
// AIDiagnosticsClass, ctor 1405f64f0; Node is an AIDiagnosticsNodeClass.
struct Diagnostics {
    void* VTable;
    void* Owner;
    void* Node;
};
static_assert(offsetof(Diagnostics, Node) == 0x10);
// Steam context initialized by 14006afa0: SteamFriends015 at +0x10.
// TextButtonComponentClass; 140347da0 assigns Registry from the 72-byte
// component table at 140a174e0. 14034cad0 edits Text at +0x608.
struct ComponentRecord {
    std::uint8_t Unknown00[0x30];
    Unary TextChanged;
};
static_assert(offsetof(ComponentRecord, TextChanged) == 0x30);
struct TextButton {
    std::uint8_t Unknown00[0x98];
    ComponentRecord* Registry;
    std::uint8_t Unknowna0[0x568];
    game_stl::WString Text;
};
static_assert(offsetof(TextButton, Registry) == 0x98);
static_assert(offsetof(TextButton, Text) == 0x608);
struct SteamContext { void* Client; void* User; void* Friends; };
static_assert(offsetof(SteamContext, Friends) == 0x10);

std::uint32_t Assign_Texture(TextureOwner* self, IUnknown* texture) {
    std::uint32_t result = 0;
    // IUnknown slots 2 Release and 1 AddRef (IDirect3DTexture9 / CubeTexture9).
    if (self->Texture) result = self->Texture->Release();
    self->Texture = texture;
    if (texture) result = texture->AddRef();
    return result;
}
Word Reset_Colors(void* image, void* text) {
    using SetColor = Word (*)(void*, const void*);
    // TextureRectClass slot 5 = 14026f7d0; DrawTextClass slot 5 =
    // 14025bbd0. Both take the 16-byte color by pointer; RAX is residual.
    Slot<SetColor>(image, 5)(image, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade));
    return Slot<SetColor>(text, 5)(text, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade));
}
Word Set_Depth(void* image, void* text, float value) {
    using SetDepth = Word (*)(void*, float);
    // TextureRectClass slot 8 = 1401d14a0, DrawTextClass slot 8 =
    // 14025bc50: xmm1 float, no xmm0 return. Preserve residual RAX.
    Slot<SetDepth>(image, 8)(image, value);
    return Slot<SetDepth>(text, 8)(text, value);
}
void* Get_Locomotor(void* object) {
    // IRootClass slot 2, GameObjectClass implementation 140395ac0.
    using Query = void* (*)(void*, std::int32_t);
    return Slot<Query>(object, 2)(object, 1);
}
Word Diagnostics_Call(void* object, std::size_t slot) {
    auto* self = static_cast<Diagnostics*>(object);
    void* node = self->Node;
    if (!node) {
        // AIDiagnosticsClass slot 1 creates a node. E.g. AIPlayerClass
        // 1404aff10, AIBudgetClass 140612900, AIPlanBehavior 1405f6e20.
        node = reinterpret_cast<void*>(Slot<Unary>(self, 1)(self));
        self->Node = node;
    }
    // AIDiagnosticsNodeClass slots 2/3 take only this; checked all concrete
    // TSV targets. Examples 1404763a0 / 140475f30, 1404afbd0 / 1404afa90.
    // They return residual RAX (not xmm0), passed through per indirect rule 5.
    return Slot<Unary>(node, slot)(node);
}
} // namespace

namespace leaf {
Word Clear_Selection_Drag_OI(void* object) {
    Word result = 0;
    auto* mode = game::Active_Game_Mode();
    if (mode) {
        // GameModeClass slot 30: 14017dc70 (tactical), 14013b7d0 (galactic).
        result = Slot<Unary>(mode, 30)(mode);
        if (static_cast<std::uint8_t>(result) == 1) {
            mode = game::Active_Game_Mode();
            // Slot 61: 1403b8190 -> tactical field +0x330;
            // galactic 14017d070 -> null; no additional arguments.
            void* controller = reinterpret_cast<void*>(Slot<Unary>(mode, 61)(mode));
            // Recovered tiny::Store_Byte_Field<0x10c,0>, private/template entry.
            tiny::Store_Byte_Field<0x10c,0>(controller);
            result = reinterpret_cast<Word>(controller);
        }
    }
    static_cast<SelectionOverlay*>(object)->Dragging = 0;
    return result;
}
REIMPL_REPLACE(0x140039330, leaf::Clear_Selection_Drag_OI);

void* Destroy_Selection_Overlay_OI(void* object) {
    auto* self = static_cast<SelectionOverlay*>(object);
    void* result = nullptr;
    // DrawRectClass / FillRectClass slot 0 scalar deleting destructors,
    // 14026c710 / 1402682c0, constructed by 140039540.
    if (self->Outline) {
        result = Slot<Delete>(self->Outline, 0)(self->Outline, 1);
        self->Outline = nullptr;
    }
    if (self->Fill) {
        result = Slot<Delete>(self->Fill, 0)(self->Fill, 1);
        self->Fill = nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x140039930, leaf::Destroy_Selection_Overlay_OI);

Word Steam_Activate_Overlay_OI(void*, const void* value) {
    using Init = SteamContext* (*)(void*);
    auto* context = engine::steam::Context_Call<Init>();
    auto* text = static_cast<const game_stl::String*>(value);
    // ISteamFriends015 slot 28 ActivateGameOverlay(const char*).
    // steam_api64 export 3b4041a0 forwards slot 0xe0; void/residual RAX.
    using Activate = Word (*)(void*, const char*);
    return Slot<Activate>(context->Friends, 28)(context->Friends, text->c_str());
}
REIMPL_REPLACE(0x140071f40, leaf::Steam_Activate_Overlay_OI);

std::uint32_t alD3dTexture2D_Set_Texture_OI(void* self, void* texture) {
    return Assign_Texture(static_cast<TextureOwner*>(self), static_cast<IDirect3DTexture9*>(texture));
}
REIMPL_REPLACE(0x14018df20, leaf::alD3dTexture2D_Set_Texture_OI);
std::uint32_t alD3dTextureCube_Set_Texture_OI(void* self, void* texture) {
    return Assign_Texture(static_cast<TextureOwner*>(self), static_cast<IDirect3DCubeTexture9*>(texture));
}
REIMPL_REPLACE(0x1401993b0, leaf::alD3dTextureCube_Set_Texture_OI);

Word alSimpleSceneIterator_Remove_Current_OI(void* object) {return static_cast<engine::graphics::Scene_Object_Iterator*>(object)->Remove_Current();}

Word Send_Key_Press_OI(std::uint8_t key) {
    // keybd_event import: BYTE, BYTE, DWORD, ULONG_PTR; void/residual RAX.
    using KeyEvent = Word (*)(std::uint8_t, std::uint8_t, std::uint32_t, Word);
    auto fn = *reimpl::at<KeyEvent>(reimpl::Import::USER32_keybd_event);
    fn(key, 0, 0, 0);
    return (*reimpl::at<KeyEvent>(reimpl::Import::USER32_keybd_event))(key, 0, 2, 0);
}
REIMPL_REPLACE(0x1401d4130, leaf::Send_Key_Press_OI);

Word GUIGadgetCustomImageClass_Reset_Colors_OI(void* object) {
    engine::ui::Shade_Custom_Image(object); return 0;
}
REIMPL_REPLACE(0x1401ea940, leaf::GUIGadgetCustomImageClass_Reset_Colors_OI);
Word GUIGadgetCheckboxClass_Reset_Colors_OI(void* object) {
    auto* self = static_cast<Checkbox*>(object);
    Word result = Reset_Colors(&self->Image, &self->Text);
    self->Active = 0;
    return result;
}
REIMPL_REPLACE(0x1401f0b40, leaf::GUIGadgetCheckboxClass_Reset_Colors_OI);
Word GUIGadgetCheckboxClass_Set_Depth_OI(void* object, float value) {
    auto* self = static_cast<Checkbox*>(object);
    return Set_Depth(&self->Image, &self->Text, value);
}
REIMPL_REPLACE(0x1401f1040, leaf::GUIGadgetCheckboxClass_Set_Depth_OI);
Word GUIGadgetRadiobuttonClass_Set_Depth_OI(void* object, float value) {
    auto* self = static_cast<Radiobutton*>(object);
    return Set_Depth(&self->Image, &self->Text, value);
}
REIMPL_REPLACE(0x1401f1f70, leaf::GUIGadgetRadiobuttonClass_Set_Depth_OI);

// Native Miles file callbacks: game/audio/miles_files.cpp.





Word SceneClass_Advance_OI(void* object, float elapsed) {
    // SceneClass slot 15: SimpleScene 1401cec50, RtsScene 1402734b0.
    // Constructors 140266940 / 140272100 store alSimpleScene in that field.
    void* scene = reinterpret_cast<void*>(Slot<Unary>(object, 15)(object));
    if (!scene) return 0;
    // alScene / alSimpleScene slot 7 = 140199ea0, float xmm1,
    // residual RAX; xmm0 is scratch arithmetic, not a return value.
    using Advance = Word (*)(void*, float);
    return Slot<Advance>(scene, 7)(scene, elapsed);
}
REIMPL_REPLACE(0x140267d80, leaf::SceneClass_Advance_OI);

Word TextButtonComponentClass_Notify_Text_Changed_OI(void* object) {
    auto* self = static_cast<TextButton*>(object);
    // TextButtonComponentClass slot 41 = 140351d50, this, wstring*,
    // byte r8b and byte r9b. No stack arguments or xmm0 result.
    using SetText = Word (*)(void*, const game_stl::WString*, std::uint8_t, std::uint8_t);
    Slot<SetText>(self, 41)(self, &self->Text, 1, 0);
    // All non-null +0x30 callbacks in the 0x3c5 registry records are
    // 140346d80 (indices 0x211..0x216): this only, residual RAX. That
    // implementation overwrites edx before its first call; no pass-through.
    ComponentRecord* record = self->Registry;
    if (record->TextChanged) return record->TextChanged(self);
    return reinterpret_cast<Word>(record);
}
REIMPL_REPLACE(0x14034da30, leaf::TextButtonComponentClass_Notify_Text_Changed_OI);

bool GameObjectClass_Is_Locomotor_State24_OI(void* object) {
    auto* self = static_cast<LocomotorOwner*>(object);
    if (!self->Type || !self->Type->LocomotionEnabled || self->LocomotorIndex == 0xff) return false;
    void* locomotor = Get_Locomotor(object);
    // LocomotorBehaviorClass slot 38: false 14013b7d0,
    // SimpleLandLocomotorBehaviorClass 14061df60 tests state 0x18.
    using Predicate = bool (*)(void*);
    return locomotor && Slot<Predicate>(locomotor, 38)(locomotor);
}
REIMPL_REPLACE(0x14039a400, leaf::GameObjectClass_Is_Locomotor_State24_OI);
bool GameObjectClass_Has_Active_Orders_OI(void* object) {
    if (static_cast<LocomotorOwner*>(object)->LocomotorIndex == 0xff) return false;
    auto* locomotor = static_cast<game::LocomotorInterface*>(Get_Locomotor(object));
    // Locomotor slot 56 shared-header signature; 14042cbd0, 14062c980,
    // 14063c290, 140640ff0, 140645ba0, or false stub 14013b7d0.
    return locomotor && locomotor->VTable->Unknown_Slot_56(locomotor, 0);
}
REIMPL_REPLACE(0x14039ade0, leaf::GameObjectClass_Has_Active_Orders_OI);
bool GameObjectClass_Is_Locomotor_State26_OI(void* object) {
    auto* self = static_cast<LocomotorOwner*>(object);
    if (!self->Type || !self->Type->LocomotionEnabled || self->LocomotorIndex == 0xff) return false;
    void* locomotor = Get_Locomotor(object);
    // LocomotorBehaviorClass slot 37: 14013b7d0 or 14061dfd0 (state 0x1a).
    using Predicate = bool (*)(void*);
    return locomotor && Slot<Predicate>(locomotor, 37)(locomotor);
}
REIMPL_REPLACE(0x14039b2a0, leaf::GameObjectClass_Is_Locomotor_State26_OI);

Word Disable_Menu_Components_OI() {
    // The 72-byte global component registry (140347b50) holds
    // BaseComponentClass subclasses. Slot 15 = 14034cda0 / 14034cdb0,
    // bool second argument, residual RAX (no xmm0 result).
    using Disable = Word (*)(void*, bool);
    void* first = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x233));
    Slot<Disable>(first, 15)(first, true);
    void* second = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x2ae));
    return second ? Slot<Disable>(second, 15)(second, true) : 0;
}
REIMPL_REPLACE(0x1403d26e0, leaf::Disable_Menu_Components_OI);

Word Clear_Targeting_OI(void*, void* object) {
    if (!object) return 0;
    using Query = void* (*)(void*, std::int32_t);
    // IRootClass slot 2; interface 9 is TargetingBehaviorClass (slot 3
    // 14062ed50 confirms id 9). TeamTargetingBehaviorClass derives from it.
    void* targeting = Slot<Query>(object, 2)(object, 9);
    if (!targeting) return 0;
    // Both classes' slot 27 = 140565f90, bool dl; residual RAX.
    using Clear = Word (*)(void*, bool);
    return Slot<Clear>(targeting, 27)(targeting, true);
}
REIMPL_REPLACE(0x14048cee0, leaf::Clear_Targeting_OI);
Word AIDiagnosticsClass_Refresh_Children_OI(void* self) { return Diagnostics_Call(self, 3); }
REIMPL_REPLACE(0x1405f6620, leaf::AIDiagnosticsClass_Refresh_Children_OI);
Word AIDiagnosticsClass_Refresh_Text_OI(void* self) { return Diagnostics_Call(self, 2); }
REIMPL_REPLACE(0x1405f67c0, leaf::AIDiagnosticsClass_Refresh_Text_OI);

Word BasePowerAbilityClass_Reset_OI(void* self, void* object) {
    // BasePowerAbilityClass slots 31 (1406eff70: this,object) and
    // 30 (1406efaf0: this,object,context). No subclasses in classes.md.
    // Slot 30 returns AL; rule 5 preserves the whole RAX on the tail call.
    using Disable = Word (*)(void*, void*, void*);
    using Enable = Word (*)(void*, void*, void*);
    Slot<Disable>(self, 31)(self, object, nullptr);
    return Slot<Enable>(self, 30)(self, object, nullptr);
}
REIMPL_REPLACE(0x1406eff30, leaf::BasePowerAbilityClass_Reset_OI);
} // namespace leaf
