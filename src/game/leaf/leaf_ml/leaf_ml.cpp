#include "game/video/playback.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/modes/manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/effect_bindings.hpp"
// leaf_ml: indirect-call recovery. Original method names are unknown where descriptive.
#include "core/hook.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/tiny_templates.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// TextureRectClass constructor 14025ff10 installs its RefCountClass at +40.
struct TextureRectRef { std::uint8_t Padding[0x40]; void* RefVTable; };
static_assert(offsetof(TextureRectRef, RefVTable) == 0x40);
struct TextureRecord { std::uintptr_t Key; TextureRectRef* Texture; };
static_assert(offsetof(TextureRecord, Texture) == 8);
static_assert(sizeof(TextureRecord) == 0x10);
// alD3dTexture2D/Cube: base constructor 140185d30; derived writes in assigned functions.
struct TextureObject {
    void* VTable; std::uint8_t Padding08[8]; void* MembershipVTable;
    std::uint8_t Padding18[0x60]; IUnknown* Texture;
    std::uint8_t Flag;
};
static_assert(offsetof(TextureObject, VTable) == 0);
static_assert(offsetof(TextureObject, MembershipVTable) == 0x10);
static_assert(offsetof(TextureObject, Texture) == 0x78);
static_assert(offsetof(TextureObject, Flag) == 0x80);
// alRenderable (140153be0 and RTTI 140819428) and scene intrusive list at +170.
struct Renderable { void* VTable; std::uint8_t Padding08[8]; std::uint8_t Membership[0x10]; };
static_assert(offsetof(Renderable, Membership) == 0x10);
struct Scene { std::uint8_t Padding[0x170]; std::uint8_t Renderables[0x40]; };
static_assert(offsetof(Scene, Renderables) == 0x170);
struct RenderOwner { std::uint8_t Padding[0x1360]; std::uint8_t Members[0x40]; };
static_assert(offsetof(RenderOwner, Members) == 0x1360);
// alD3dEffect: 1401ae720 passes +68 as D3DXCreateEffect's output pointer.
struct Effect { std::uint8_t Padding[0x68]; void* D3DXEffect; };
static_assert(offsetof(Effect, D3DXEffect) == 0x68);
struct EffectParam { void* VTable; const char* Handle; };
static_assert(offsetof(EffectParam, Handle) == 8);
struct Color { float Red, Green, Blue, Alpha; };
static_assert(sizeof(Color) == 0x10);
// GUIGadgetEditboxClass constructor 1401e4040 constructs DrawTextClass at +178;
// +240 is an embedded TextureRectClass, constructed directly by 14026ed80.
struct Editbox {
    std::uint8_t Padding00[0x118]; std::uint8_t Editing;
    std::uint8_t Padding119[3]; std::uint32_t Selection;
    std::uint8_t Padding120[0x120]; void* RectVTable;
};
static_assert(offsetof(Editbox, Editing) == 0x118);
static_assert(offsetof(Editbox, Selection) == 0x11c);
static_assert(offsetof(Editbox, RectVTable) == 0x240);
// PacketClass ctor 14023bc40: reference-count subobject at +60.
struct Packet { std::uint8_t Padding[0x60]; void* RefVTable; };
static_assert(offsetof(Packet, RefVTable) == 0x60);
struct PacketNode { PacketNode* Next; PacketNode* Previous; Packet* Value; };
static_assert(offsetof(PacketNode, Next) == 0);
static_assert(offsetof(PacketNode, Previous) == 8);
static_assert(offsetof(PacketNode, Value) == 0x10);
static_assert(sizeof(PacketNode) == 0x18);
struct PacketList { PacketNode* Head; std::uint64_t Size; };
static_assert(offsetof(PacketList, Head) == 0);
static_assert(offsetof(PacketList, Size) == 8);
// DrawTextClass copy constructor 14025afb0 constructs a TextureRectClass at +c0.
struct DrawTextLayout { std::uint8_t Padding[0xc0]; void* Rectangle; };
static_assert(offsetof(DrawTextLayout, Rectangle) == 0xc0);
// Animation channels resolved by 140264cd0 through the model's animation registry.
// alRawAnim / alQuantizedAnim share slot 5 = 14019f3b0 (int32 frame count).
struct AnimatedObject {
    std::uint8_t Padding00[0xb0]; void* AnimationRegistry; void* Animation;
    std::uint8_t PaddingC0[0x10]; float Frame;
    std::uint8_t PaddingD4[0x74]; float Time;
};
static_assert(offsetof(AnimatedObject, AnimationRegistry) == 0xb0);
static_assert(offsetof(AnimatedObject, Animation) == 0xb8);
static_assert(offsetof(AnimatedObject, Frame) == 0xd0);
static_assert(offsetof(AnimatedObject, Time) == 0x148);
struct GameObject {
    std::uint8_t Padding00[0x100]; struct AbilityState* Ability;
    std::uint8_t Padding108[0x190]; void* Type;
    AnimatedObject* Renderable;
    std::uint8_t Padding2A8[0xff]; std::uint8_t LandingHidden;
};
static_assert(offsetof(GameObject, Ability) == 0x100);
static_assert(offsetof(GameObject, Type) == 0x298);
static_assert(offsetof(GameObject, Renderable) == 0x2a0);
static_assert(offsetof(GameObject, LandingHidden) == 0x3a7);
struct AbilityState { std::uint8_t Padding[0x130]; std::int32_t Enabled; };
static_assert(offsetof(AbilityState, Enabled) == 0x130);
// Owner in 1402fcbb0: component color data and component choice.
struct ComponentColorOwner { std::uint8_t Padding00[0x10f4]; float ColorData[3]; std::uint8_t Padding1100[0x101c]; std::int32_t Choice; };
static_assert(offsetof(ComponentColorOwner, ColorData) == 0x10f4);
static_assert(offsetof(ComponentColorOwner, Choice) == 0x211c);
// Global camera command state: 14044b500 assigns GameModeClass to +30.
struct CameraCommands { std::uint8_t Enabled; std::uint8_t Padding01[0x2f]; game::GameModeClass* Mode; };
static_assert(offsetof(CameraCommands, Enabled) == 0);
static_assert(offsetof(CameraCommands, Mode) == 0x30);
struct BinkMovie { std::uint8_t Padding[0x11c]; std::int32_t Paused; };
static_assert(offsetof(BinkMovie, Paused) == 0x11c);
// Perception evaluator hash nodes, inserted by 1404db800; values constructed by
// 14064f370 / 14064fcb0 / 140651140 / 140651fd0 derive PerceptualEvaluatorClass.
struct EvaluatorNode { EvaluatorNode* Next; EvaluatorNode* Previous; std::uint64_t Key; void* Evaluator; };
static_assert(offsetof(EvaluatorNode, Next) == 0);
static_assert(offsetof(EvaluatorNode, Evaluator) == 0x18);
struct CountSource { std::uint8_t Padding[0x30]; std::uint32_t Count; };
static_assert(offsetof(CountSource, Count) == 0x30);
struct ObjectEvaluator { std::uint8_t Padding00[0x10]; CountSource* Source; std::uint8_t Padding18[0x10]; void* Object; };
static_assert(offsetof(ObjectEvaluator, Source) == 0x10);
static_assert(offsetof(ObjectEvaluator, Object) == 0x28);
struct Locomotor { std::uint8_t Padding[0x28]; GameObject* Owner; };
static_assert(offsetof(Locomotor, Owner) == 0x28);
using WordMethod = std::uintptr_t (*)(void*);
using RefMethod = std::uint32_t (*)(void*);
}

namespace leaf {
void* Construct_Array_ML(void* first, std::uint64_t stride, std::uint64_t count, void* (*construct)(void*)) {
    // The sole caller 1401fb6e0 supplies 14001e760: WString ctor, only RCX read.
    void* result = nullptr;
    auto position = reinterpret_cast<std::uintptr_t>(first);
    while (count != 0) { result = construct(reinterpret_cast<void*>(position)); position += stride; --count; }
    return result;
}
REIMPL_REPLACE(0x14001f860, leaf::Construct_Array_ML);

std::uintptr_t Release_Texture_Records_ML(void*, void* first, void* last) {
    auto* record = static_cast<TextureRecord*>(first);
    const auto* end = static_cast<TextureRecord*>(last);
    std::uintptr_t result = 0;
    while (record != end) {
        if (record->Texture) {
            void* ref = &record->Texture->RefVTable;
            // TextureRectClass secondary RefCountClass slot 1, 1401f92c0.
            result = Slot<RefMethod>(ref, 1)(ref);
        }
        ++record;
    }
    return result;
}
REIMPL_REPLACE(0x1401049e0, leaf::Release_Texture_Records_ML);

std::uint32_t Attach_Scene_Renderable_ML(void* self, void* target) {
    auto* object = static_cast<Renderable*>(target);
    Set_Renderable_Scene(target, self);
    Attach_Intrusive_Membership_BP(static_cast<Scene*>(self)->Renderables, object ? object->Membership : nullptr, 1);
    // alRenderable primary RefCountClass slot 0, 1401f92b0; no RDX parameter.
    return Slot<RefMethod>(target, 0)(target);
}
REIMPL_REPLACE(0x140137270, leaf::Attach_Scene_Renderable_ML);





std::int32_t alD3dSphLightFillParam_Apply_ML(void* self, void* effect) {
    return engine::graphics::Apply_Engine_Parameter(engine::graphics::Engine_Parameter_Kind::Spherical_Fill,*reinterpret_cast<void**>(static_cast<std::byte*>(self)+8),effect);
}
// Registered by render/effect_bindings.cpp.

std::uintptr_t GUIGadgetEditboxClass_Reset_Selection_ML(void* self) {
    auto* object = static_cast<Editbox*>(self);
    object->Selection = 15;
    object->Editing = 0;
    Color color;
    engine::graphics::Color_White<Color* (*)(Color*)>(&color);
    color.Alpha = 0.0f;
    void* rect = &object->RectVTable;
    // TextureRectClass / DrawPrimitiveClass slot 5, 14026f7d0: color pointer.
    const auto result = Slot<std::uintptr_t (*)(void*, const Color*)>(rect, 5)(rect, &color);
    // 1401f9440 is the empty Color destructor; it leaves RAX untouched.
    tiny::Do_Nothing();
    return result;
}
REIMPL_REPLACE(0x1401e5100, leaf::GUIGadgetEditboxClass_Reset_Selection_ML);


std::uintptr_t DrawTextClass_Set_Position_ML(void* self, float x, float y) {
    engine::graphics::Set_Draw_Text_Position(self,x,y);return reinterpret_cast<std::uintptr_t>(self);
}
REIMPL_REPLACE(0x14025bab0, leaf::DrawTextClass_Set_Position_ML);

std::int32_t Set_Animation_Frame_Integer_ML(void* self, std::int32_t frame, float time) {
    auto* object = static_cast<AnimatedObject*>(self);
    // alAnim slot 5: alRawAnim and alQuantizedAnim both use 14019f3b0.
    const auto count = Slot<std::int32_t (*)(void*)>(object->Animation, 5)(object->Animation);
    object->Frame = count >= 2 ? static_cast<float>(frame) : 0.0f;
    object->Time = time;
    return count;
}
REIMPL_REPLACE(0x140265490, leaf::Set_Animation_Frame_Integer_ML);

std::int32_t Set_Animation_Frame_Float_ML(void* self, float frame, float time) {
    auto* object = static_cast<AnimatedObject*>(self);
    // alAnim slot 5, 14019f3b0 in both concrete animation classes.
    const auto count = Slot<std::int32_t (*)(void*)>(object->Animation, 5)(object->Animation);
    object->Frame = count >= 2 ? frame : 0.0f;
    object->Time = time;
    return count;
}
REIMPL_REPLACE(0x1402654f0, leaf::Set_Animation_Frame_Float_ML);

std::uintptr_t Set_Component_Flash_ML(void*, std::int32_t index, std::uint8_t enabled, std::uint8_t repeat, std::uint8_t restart) {
    void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
    if (!component) return 0;
    // BaseComponentClass slot 34: Icon 1403513f0, Button 1403512d0,
    // TextButton 1403514c0 all read (this,byte,byte,byte); others are no-ops.
    using Flash = std::uintptr_t (*)(void*, std::uint8_t, std::uint8_t, std::uint8_t);
    return Slot<Flash>(component, 34)(component, enabled, repeat, restart);
}
REIMPL_REPLACE(0x1402e4210, leaf::Set_Component_Flash_ML);

std::uintptr_t Show_Component_536_ML() {
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (Byte_30_Of_Ptr_1F0_Or_Zero(mode) != 0) {
        void* child = reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x1f0>(*engine::modes::Manager_Field<void*,0x38>()));
        reimpl::original<void (*)(void*)>(0x1403c0f60)(child);
    }
    void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x218));
    if (!component) return 0;
    // BaseComponentClass slot 15, 14034cda0; Shell override 14034cdb0.
    return Slot<std::uintptr_t (*)(void*, std::uint8_t)>(component, 15)(component, 1);
}
REIMPL_REPLACE(0x1402e7e80, leaf::Show_Component_536_ML);

std::uintptr_t Update_Component_Color_ML(void* self) {
    auto* object = static_cast<ComponentColorOwner*>(self);
    const auto choice = object->Choice;
    if (choice == 0) return 0;
    void* component = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(choice == 1 ? 0 : 0xe1));
    float scale[3] = {1.0f, 1.0f, 1.0f};
    // BaseComponentClass slot 25: ShellComponentClass 140353730 reads two float arrays;
    // all other component implementations are 14001fa90 (empty).
    return Slot<std::uintptr_t (*)(void*, const float*, const float*)>(component, 25)(component, object->ColorData, scale);
}
REIMPL_REPLACE(0x1402fcbb0, leaf::Update_Component_Color_ML);

std::uint32_t Object_Animation_Frame_Count_ML(void* self, std::int32_t group) {
    auto* renderable = static_cast<GameObject*>(self)->Renderable;
    if (!renderable || !renderable->AnimationRegistry) return 0;
    void* animation = Slot_Pointer_At_Or_Null(renderable->AnimationRegistry, group, 0);
    if (!animation) return 0;
    // alAnim slot 5, alRawAnim / alQuantizedAnim 14019f3b0, result in EAX.
    return Slot<std::uint32_t (*)(void*)>(animation, 5)(animation);
}
REIMPL_REPLACE(0x14038f9e0, leaf::Object_Animation_Frame_Count_ML);

void Zoom_Tactical_Camera_ML(void* self, float fraction, std::uint8_t immediate) {
    auto* commands = static_cast<CameraCommands*>(self);
    auto* mode = commands->Mode;
    if (!mode || commands->Enabled == 0) return;
    // GameModeClass slot 61: land/space 1403b8190 returns +330; galactic 14017d070 null.
    void* camera = Slot<void* (*)(void*)>(mode, 61)(mode);
    if (!camera) return;
    // 1402d0600 reads XMM1 (float), not the residual RDX from the virtual call.
    leaf::Set_Clamped_Fraction_Lerp_AA(camera, fraction, immediate);
}
REIMPL_REPLACE(0x14044d120, leaf::Zoom_Tactical_Camera_ML);

std::uintptr_t Set_Movie_Paused_ML(void*, std::uint8_t paused) {
    if (!*engine::video::Field<BinkMovie*,0x140b30690>()) return 0;
    // 14028af60 returns boolean AL with the other RAX bits residual. Preserve
    // those bits on this function's early returns (CODEX_INDIRECT rule 5).
    auto result = static_cast<std::uintptr_t>(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()));
    if (static_cast<std::uint8_t>(result) != 0) return result;
    auto* movie = *engine::video::Field<BinkMovie*,0x140b30690>();
    const auto was_paused = static_cast<std::uint8_t>(movie->Paused != 0);
    result = (result & ~std::uintptr_t{0xff}) | was_paused;
    if (was_paused == paused) return result;
    // Import slot 1407fd9f0: BinkPause(HBINK,int32) -> int32 in EAX.
    using Pause = std::int32_t (*)(BinkMovie*, std::int32_t);
    return static_cast<std::uint32_t>((*reimpl::at<Pause>(reimpl::Import::bink2w64_BinkPause))(movie, paused));
}
REIMPL_REPLACE(0x14044de50, leaf::Set_Movie_Paused_ML);

std::uintptr_t Destroy_Perception_Evaluators_ML() {
    engine::ai::Clear_Perception_Evaluators();return 0;
}
REIMPL_REPLACE(0x1404dc5f0, leaf::Destroy_Perception_Evaluators_ML);

std::uintptr_t Release_Perception_Script_Objects_ML() {
    auto* head = reinterpret_cast<EvaluatorNode*>(engine::ai::Global_Perception_Evaluators().Head);
    auto result = reinterpret_cast<std::uintptr_t>(head);
    for (auto* node = head->Next; node != head; node = node->Next) {
        if (node->Evaluator) {
            // PerceptualEvaluatorClass slot 6: 14017d070 null in all subclasses
            // except ScriptPerceptualEvaluatorClass 140652390 (pointer at +88).
            void* script = Slot<void* (*)(void*)>(node->Evaluator, 6)(node->Evaluator);
            result = reinterpret_cast<std::uintptr_t>(script);
            if (script) {leaf::Release_Slot_Objects(script);result=0;}
        }
        head = reinterpret_cast<EvaluatorNode*>(engine::ai::Global_Perception_Evaluators().Head);
    }
    return result;
}
REIMPL_REPLACE(0x1404dc640, leaf::Release_Perception_Script_Objects_ML);

std::uint32_t Count_Object_Groups_ML(void* self) {
    auto* evaluator = static_cast<ObjectEvaluator*>(self);
    // GameObjectClass slot 2, 140395ac0: Get_Interface(int32 id).
    void* result = Slot<void* (*)(void*, std::int32_t)>(evaluator->Object, 2)(evaluator->Object, 6);
    const std::uint32_t count = evaluator->Source ? evaluator->Source->Count : 0;
    return static_cast<std::uint32_t>(reimpl::original<std::int32_t (*)(void*, void*, std::uint64_t)>(0x140401ac0)(result, evaluator->Object, 0)) + count;
}
REIMPL_REPLACE(0x14053be90, leaf::Count_Object_Groups_ML);

std::uintptr_t Notify_Transport_Landing_ML(void* self, void* target) {
    auto* object = static_cast<GameObject*>(target);
    if (object->Renderable && object->LandingHidden == 0) Set_Flag_Pair(object->Renderable, 0);
    // BehaviorClass slot 11: TransportLandingBehaviorClass 140643a30 reads object
    // in RDX, base 14001fa90 is empty. Preserve residual RAX by rule 5.
    return Slot<std::uintptr_t (*)(void*, void*)>(self, 11)(self, target);
}
REIMPL_REPLACE(0x14053dd70, leaf::Notify_Transport_Landing_ML);

float JetPackLocomotorBehaviorClass_Get_Mode_Speed_ML(void* self) {
    void* type = static_cast<Locomotor*>(self)->Owner->Type;
    if (!type) return 0.0f;
    // JetPackLocomotorBehaviorClass slot 71, 140640f90: (this)->int32.
    const auto mode = Slot<std::int32_t (*)(void*)>(self, 71)(self);
    if (mode == 1) return Scaled_Field_38C_By_Mode(type);
    return reimpl::original<float (*)(void*)>(0x140370fd0)(type);
}
REIMPL_REPLACE(0x140640bb0, leaf::JetPackLocomotorBehaviorClass_Get_Mode_Speed_ML);

bool PersonalFlameThrowerAbilityClass_Is_Enabled_ML(void*, void* target) {
    if (!target) return false;
    // GameModeClass slot 28; land 14018ceb0, space 14018cec0, galactic 14017d070.
    if (game::Active_Game_Mode()->Get_Sub_Mode_Type() != game::SubGameModeType::Land) return false;
    const auto* state = static_cast<GameObject*>(target)->Ability;
    return state && state->Enabled != 0;
}
REIMPL_REPLACE(0x140705d70, leaf::PersonalFlameThrowerAbilityClass_Is_Enabled_ML);
} // namespace leaf
