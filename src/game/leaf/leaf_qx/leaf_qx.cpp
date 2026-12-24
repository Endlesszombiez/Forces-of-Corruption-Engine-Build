#include "game/behaviors/indigenous_registry.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_context.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdlib>
#include <cstdint>

namespace {
// Original names unknown: layouts are limited to fields used below.
struct Interface { void** Vtable; };
static_assert(offsetof(Interface, Vtable) == 0);
struct RefOwner { std::uint8_t Padding[0x40]; Interface Reference; };
static_assert(offsetof(RefOwner, Reference) == 0x40);
struct Holder { void* Vtable; RefOwner* Object; void* Context; std::uint8_t Flag; };
static_assert(offsetof(Holder, Vtable) == 0);
static_assert(offsetof(Holder, Object) == 8);
static_assert(offsetof(Holder, Context) == 0x10);
static_assert(offsetof(Holder, Flag) == 0x18);
struct Owner28 { std::uint8_t Padding[0x28]; void* Owner; };
static_assert(offsetof(Owner28, Owner) == 0x28);
struct RenderTargetBase { std::uint8_t Padding[0x20]; Interface Subobject; };
static_assert(offsetof(RenderTargetBase, Subobject) == 0x20);
struct FreeStore { std::uint8_t Padding[0x28]; Interface Listener; };
static_assert(offsetof(FreeStore, Listener) == 0x28);
struct SignalObject { std::uint8_t Padding[0x38]; Interface Generator; };
static_assert(offsetof(SignalObject, Generator) == 0x38);
struct PlanetUI { std::uint8_t Padding[0x21ac]; std::uint8_t Alternate; };
static_assert(offsetof(PlanetUI, Alternate) == 0x21ac);
struct FloatSetting { std::uint8_t Padding[0x368]; float Value; };
static_assert(offsetof(FloatSetting, Value) == 0x368);
struct CorruptionAbility { std::uint8_t Padding[0x178]; std::int32_t Count; float Delay; float Range; };
static_assert(offsetof(CorruptionAbility, Count) == 0x178);
static_assert(offsetof(CorruptionAbility, Delay) == 0x17c);
static_assert(offsetof(CorruptionAbility, Range) == 0x180);
struct ArrayElement { void** Vtable; std::uint8_t Padding[0x88]; };
static_assert(offsetof(ArrayElement, Vtable) == 0);
static_assert(sizeof(ArrayElement) == 0x90);
struct Node { Node* Next; Node* Previous; Interface* Payload; };
static_assert(offsetof(Node, Next) == 0);
static_assert(offsetof(Node, Payload) == 0x10);
struct ListOwner { std::uint8_t Padding[0xc8]; Node* Head; std::uint64_t Size; };
static_assert(offsetof(ListOwner, Head) == 0xc8);
static_assert(offsetof(ListOwner, Size) == 0xd0);
// PerceptualEvaluatorDiagnosticsNodeClass (RTTI 0x1408b3fe8).
struct DiagnosticsNode { void* Vtable; game_stl::String Text; void* Evaluator; };
static_assert(offsetof(DiagnosticsNode, Vtable) == 0);
static_assert(offsetof(DiagnosticsNode, Text) == 8);
static_assert(offsetof(DiagnosticsNode, Evaluator) == 0x28);
static_assert(sizeof(DiagnosticsNode) == 0x30);
struct EvaluatorBase { std::uint8_t Padding[0x18]; Interface Subobject; };
static_assert(offsetof(EvaluatorBase, Subobject) == 0x18);
struct SteamContext { void* Client; Interface* User; };
static_assert(offsetof(SteamContext, User) == 8);
struct SteamResultHome { std::uint64_t Result; std::uint8_t HomeRemainder[0x10]; };
static_assert(sizeof(SteamResultHome) == 0x18);
}

namespace leaf {
std::uintptr_t Invoke_Enabled_Callback_QX(std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth) {
    using Fn = std::uintptr_t (*)(std::uint8_t, std::uintptr_t, std::uintptr_t, std::uintptr_t);
    auto fn = *engine::ui::Command_Bar_At<Fn,0x140b2a7b8>();
    // signature from call site 0x140346e8e: CL=1; RDX/R8/R9 untouched entry parameters.
    return fn ? fn(1, second, third, fourth) : 0;
}
REIMPL_REPLACE(0x140346e80, Invoke_Enabled_Callback_QX);
extern "C" void* Owned_Named_Method_140346e80() noexcept {return reinterpret_cast<void*>(&Invoke_Enabled_Callback_QX);}

bool Parent_Has_Flag2_QX(void* self) {
    auto* node = static_cast<leaf_c::FlagNode*>(self);
    if (!(node->Flags & 2) && node->Parent) return leaf_c::Has_Flag2_In_Chain(node->Parent);
    // Rule 5: the early exits leave incoming AL undefined; return zero.
    return false;
}
REIMPL_REPLACE(0x14034f140, Parent_Has_Flag2_QX);
extern "C" void* Owned_Component_Method_14034f140() noexcept { return reinterpret_cast<void*>(&Parent_Has_Flag2_QX); }



void* Delete_Priority_Record_QX(void*, void* record) {
    return record ? Delete_Resource_Record_NT(record, 1) : nullptr;
}
REIMPL_REPLACE(0x140483e80, Delete_Priority_Record_QX);

void Queue_Global_Rotation_QX(void*, float* position, float duration, float x, float y, float z, std::uint8_t polar, void* identity, std::uint8_t flag, std::uint8_t identityFlag) {
    Forward_Rotation_QP(engine::camera::Motion_Field<void,0x0>(), position, duration, x, y, z, polar, identity, flag, identityFlag);
}
REIMPL_REPLACE(0x14044d0e0, Queue_Global_Rotation_QX);

bool Beacon_Child_Lookup_QX(void* self, void* object) {
    auto* owner = static_cast<Owner28*>(self);
    return object && owner->Owner ? Child_Id_Lookup_Then_Flag_Clear(owner->Owner, object, 0) : false;
}
REIMPL_REPLACE(0x1406474d0, Beacon_Child_Lookup_QX);

std::uint64_t Steam_User_Identifier_QX() {
    auto init = &engine::steam::Context_Call<SteamContext* (*)(void*)>;
    auto* context = init(nullptr);
    // Original output is entry home storage +0x10 through +0x28 (24 bytes).
    SteamResultHome result;
    auto* user = context->User;
    // signature from call site 0x14006dd7d: RCX=user, RDX=output; full RAX is dereferenced.
    using Fn = std::uint64_t* (*)(void*, void*);
    auto fn = reinterpret_cast<Fn>(user->Vtable[2]);
    return *fn(user, &result);
}
REIMPL_REPLACE(0x14006dd60, Steam_User_Identifier_QX);

void* Pick_Result_Object_QX(void*, void* result, std::uintptr_t third, std::uintptr_t fourth) {
    if (!result) return nullptr;
    auto* object = static_cast<Interface*>(result);
    // signature from call site 0x1402aca4f: RCX=RDX=result, R8/R9 entry parameters; pointer RAX.
    using Fn = void* (*)(void*, void*, std::uintptr_t, std::uintptr_t);
    return reinterpret_cast<Fn>(object->Vtable[10])(object, result, third, fourth);
}
REIMPL_REPLACE(0x1402aca40, Pick_Result_Object_QX);

float* Forward_Path_Facing_QX(void* self, float* result, void* path, std::uint32_t index, const void* position, std::uintptr_t unused6, std::uintptr_t unused7, std::uint8_t steering) {
    (void)unused6; (void)unused7;
    Path_Facing_Orientation_CG(self, result, path, index, position, steering);
    return result;
}
REIMPL_REPLACE(0x1405ad380, Forward_Path_Facing_QX);

std::uintptr_t Release_Reference_Holder_QX(void* self, std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth) {
    auto* holder = static_cast<Holder*>(self);
    holder->Vtable = nullptr;
    std::uintptr_t result = 0;
    if (holder->Object) {
        auto* ref = &holder->Object->Reference;
        // signature from call site 0x14002de71: RCX=subobject; RDX/R8/R9 entry parameters; residual RAX forwarded under rule 5.
        using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
        result = reinterpret_cast<Fn>(ref->Vtable[1])(ref, second, third, fourth);
        holder->Object = nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x14002de50, Release_Reference_Holder_QX);

std::uintptr_t Activate_Planet_Widget_QX(void* self) {
    auto* object = reinterpret_cast<Interface*>(leaf_c::Global_Table72_Value(static_cast<PlanetUI*>(self)->Alternate ? 70 : 69));
    if (!object) return 0;
    // signature from call site 0x1403ccfe8: RCX=widget, DL=1, R8=loaded vtable; tail RAX.
    using Fn = std::uintptr_t (*)(void*, std::uint8_t, void**);
    return reinterpret_cast<Fn>(object->Vtable[65])(object, 1, object->Vtable);
}
REIMPL_REPLACE(0x1403ccfc0, Activate_Planet_Widget_QX);

void Parse_Float_Setting_QX(void* self, std::int32_t mode, const void* const* input) {
    if (mode != 0) return;
    auto* text = static_cast<const game_stl::String*>(*input);
    const double parsed = std::atof(text->c_str());
    static_cast<FloatSetting*>(self)->Value = static_cast<float>(parsed);
}
REIMPL_REPLACE(0x140465340, Parse_Float_Setting_QX);

std::uintptr_t Cancel_Deferred_Entry_QX() {
    if (!engine::ui::Deferred_Dialog().Active) return 0;
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Deferred_Dialog().Id, 1);
    using Fn = std::uintptr_t (*)(std::uint32_t);
    auto callback = reinterpret_cast<Fn>(engine::ui::Deferred_Dialog().Callback);
    engine::ui::Deferred_Dialog().Id = -1;
    engine::ui::Deferred_Dialog().Active = 0;
    // signature from call site 0x14009aac9: ECX=stored argument; other registers volatile after prior call.
    return callback ? callback(engine::ui::Deferred_Dialog().Result) : 0;
}
REIMPL_REPLACE(0x14009aa80, Cancel_Deferred_Entry_QX);

std::uintptr_t Validate_Remove_Corruption_QX(void* self) {
    const auto result = Validate_Special_Ability_NT(self);
    auto* ability = static_cast<CorruptionAbility*>(self);
    if (ability->Count < 0) ability->Count = 0;
    if (ability->Delay < 0.0f) ability->Delay = 1.0f;
    // COMISS/JB treats unordered as taken, hence NaN remains unchanged.
    if (ability->Range <= 0.0f) ability->Range = 10.0f;
    return result;
}
REIMPL_REPLACE(0x1405b17f0, Validate_Remove_Corruption_QX);

std::uintptr_t Destroy_Element_Range_QX(void*, void* first, void* last) {
    auto* item = static_cast<ArrayElement*>(first);
    auto* end = static_cast<ArrayElement*>(last);
    std::uintptr_t result = 0;
    while (item != end) {
        // signature from call site 0x1401d1f7d: RCX=element, EDX=0; residual RAX forwarded (destructor slot 0).
        result = reinterpret_cast<std::uintptr_t (*)(void*, std::uint32_t)>(item->Vtable[0])(item, 0);
        ++item;
    }
    return result;
}
REIMPL_REPLACE(0x1401d1f60, Destroy_Element_Range_QX);

void* Construct_Reference_Holder_QX(void* self, void* vtable, void* const* source, std::uintptr_t fourth) {
    auto* holder = static_cast<Holder*>(self);
    holder->Vtable = vtable;
    holder->Object = static_cast<RefOwner*>(*source);
    if (holder->Object) {
        auto* ref = &holder->Object->Reference;
        // signature from call site 0x14002de30: RCX=subobject, RDX=vtable, R8=source, R9=entry parameter; result ignored.
        using Fn = void (*)(void*, void*, void* const*, std::uintptr_t);
        reinterpret_cast<Fn>(ref->Vtable[0])(ref, vtable, source, fourth);
    }
    holder->Context = nullptr;
    holder->Flag = 0;
    return self;
}
REIMPL_REPLACE(0x14002de10, Construct_Reference_Holder_QX);

void Set_Active_Camera_Position_QX(void*, const float* position, std::uintptr_t third, std::uintptr_t fourth) {
    auto* mode = *engine::modes::Manager_Field<Interface*,0x38>();
    // signature from call site 0x14044bad7: GameModeClass slot 61; RCX=mode, RDX=position, R8/R9 entry parameters.
    using Fn = void* (*)(void*, const float*, std::uintptr_t, std::uintptr_t);
    void* camera = reinterpret_cast<Fn>(mode->Vtable[61])(mode, position, third, fourth);
    if (camera) {
        Copy_Pair_To_18_Then_Refresh(camera, position);
        TacticalCameraControllerClass_Update_Transform_NX(camera);
    }
    // Rule 7: callers 0x1404a15ef and 0x1405433d0 ignore RAX/XMM0; no data-pointer xrefs.
}
REIMPL_REPLACE(0x14044bac0, Set_Active_Camera_Position_QX);

std::uintptr_t Connect_Free_Store_QX(void* self, void* object) {
    auto* store = static_cast<FreeStore*>(self);
    auto* target = static_cast<SignalObject*>(object);
    void* listener = store ? &store->Listener : nullptr;
    void* generator = target ? &target->Generator : nullptr;
    return Attach_Signal_If_Present_QP(statics::Signal_Generator(), generator, listener, 0x16);
}
REIMPL_REPLACE(0x140690770, Connect_Free_Store_QX);

void* Create_Evaluator_Diagnostics_QX(void* self) {
    auto* node = static_cast<DiagnosticsNode*>(game_stl::Game_New(0x30));
    if (node) {
        engine::ai::Install_Evaluator_Diagnostics_Node_Table(node);
        // Original clears the first qword, not the whole inline buffer.
        node->Text.Pointer = nullptr;
        node->Evaluator = reinterpret_cast<EvaluatorBase*>(static_cast<std::uint8_t*>(self) - offsetof(EvaluatorBase, Subobject));
        node->Text.Size = 0;
        node->Text.Capacity = 15;
    }
    return node;
}
REIMPL_REPLACE(0x14064d5c0, Create_Evaluator_Diagnostics_QX);

std::uintptr_t Notify_List_Payloads_QX(void* self, std::uintptr_t second, std::uintptr_t third, std::uintptr_t fourth) {
    auto* owner = static_cast<ListOwner*>(self);
    if (!owner->Size) return 0;
    std::uintptr_t result = reinterpret_cast<std::uintptr_t>(owner->Head);
    bool first = true;
    for (auto* node = owner->Head->Next; node != owner->Head; node = node->Next) {
        auto* payload = node->Payload;
        // signature from call site 0x1401e1d07: RCX=payload, first iteration forwards entry RDX/R8/R9.
        // Subsequent iterations have no defined volatile arguments, so only RCX is relied on.
        if (first) {
            using Fn = std::uintptr_t (*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t);
            result = reinterpret_cast<Fn>(payload->Vtable[23])(payload, second, third, fourth);
            first = false;
        } else {
            using Fn = std::uintptr_t (*)(void*);
            result = reinterpret_cast<Fn>(payload->Vtable[23])(payload);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1401e1cd0, Notify_List_Payloads_QX);

std::uintptr_t Remove_Global_Pointer_QX(void*, void* pointer) {
    auto* items = reinterpret_cast<void**>(behaviors::Indigenous_Spawners().Objects.Vector);
    if (!items) return 0;
    const auto count = behaviors::Indigenous_Spawners().Objects.ActiveCount;
    for (std::int32_t index = 0; index < count; ++index) {
        if (items[index] == pointer) return Erase_Pointer_Vector_BP(&behaviors::Indigenous_Spawners().Objects, index);
    }
    // Preserve the scan pointer left in RAX on paths that do not delete.
    return reinterpret_cast<std::uintptr_t>(items + (count > 0 ? count : 0));
}
REIMPL_REPLACE(0x140531b10, Remove_Global_Pointer_QX);
}
