#include "game/modes/formation_order.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/gui_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/render/atlas_index.hpp"
// Recovered leaf_ri routines. Original names unknown except RTTI-named classes.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include <cstddef>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"

namespace {
template<class Fn> Fn Slot(void* object, std::size_t index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}
// Field layouts below are established by the assigned instructions; no inferred inheritance.
struct PairRecord {
    void* First;
    void* Middle;
    void* Last;
};
static_assert(offsetof(PairRecord, First) == 0x0);
static_assert(offsetof(PairRecord, Middle) == 0x8);
static_assert(offsetof(PairRecord, Last) == 0x10);
static_assert(sizeof(PairRecord) == 0x18);
struct LuaRecord {
    std::uint8_t Pad_0[0x8];
    void* Value;
    game_stl::String Name;
    std::uint8_t Pad_30[0x8];
    void* Reference;
};
static_assert(offsetof(LuaRecord, Value) == 0x8);
static_assert(offsetof(LuaRecord, Name) == 0x10);
static_assert(offsetof(LuaRecord, Reference) == 0x38);
static_assert(sizeof(LuaRecord) == 0x40);
struct Control {
    std::uint8_t Pad_0[0x80];
    void* Style;
    std::uint8_t Pad_88[0x24];
    float Scale;
    std::uint8_t Pad_b0[0x4];
    std::uint32_t Value;
    std::uint8_t Pad_b8[0x8];
    std::uint8_t Flags;
    std::uint8_t Pad_c1[0x87];
    std::uint8_t DefaultStyle[0xa0];
    std::uint8_t Quad[0x2c];
    std::uint32_t Timeout;
};
static_assert(offsetof(Control, Style) == 0x80);
static_assert(offsetof(Control, Scale) == 0xac);
static_assert(offsetof(Control, Value) == 0xb4);
static_assert(offsetof(Control, Flags) == 0xc0);
static_assert(offsetof(Control, DefaultStyle) == 0x148);
static_assert(offsetof(Control, Quad) == 0x1e8);
static_assert(offsetof(Control, Timeout) == 0x214);
struct Style {
    std::uint8_t Pad_0[0x100];
    game_stl::String Texture;
};
static_assert(offsetof(Style, Texture) == 0x100);
struct Event {
    std::uint8_t Pad_0[0xa8];
    std::uint32_t Id;
};
static_assert(offsetof(Event, Id) == 0xa8);
struct MaskOwnerA {
    std::uint8_t Pad_0[0x2ae0];
    std::uint32_t Mask;
};
static_assert(offsetof(MaskOwnerA, Mask) == 0x2ae0);
struct MaskOwnerB {
    std::uint8_t Pad_0[0x21c4];
    std::uint32_t Mask;
};
static_assert(offsetof(MaskOwnerB, Mask) == 0x21c4);
struct Manager {
    void* Vtable;
    std::uint8_t Flag;
    std::uint8_t Pad_9[0x3];
    float Load;
    game_stl::ListNode* Head;
    std::uint64_t Count;
    game_stl::Vector<void*> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
    std::uint64_t TextStorage[2];
    std::uint64_t TextSize;
    std::uint64_t TextCapacity;
    game_stl::Vector<void*> Values;
};
static_assert(offsetof(Manager, Vtable) == 0x0);
static_assert(offsetof(Manager, Flag) == 0x8);
static_assert(offsetof(Manager, Load) == 0xc);
static_assert(offsetof(Manager, Head) == 0x10);
static_assert(offsetof(Manager, Count) == 0x18);
static_assert(offsetof(Manager, Buckets) == 0x20);
static_assert(offsetof(Manager, Mask) == 0x38);
static_assert(offsetof(Manager, BucketCount) == 0x40);
static_assert(offsetof(Manager, TextStorage) == 0x48);
static_assert(offsetof(Manager, TextSize) == 0x58);
static_assert(offsetof(Manager, TextCapacity) == 0x60);
static_assert(offsetof(Manager, Values) == 0x68);
static_assert(sizeof(Manager) == 0x80);
struct Model {
    std::uint8_t Pad_0[0x48];
    void* Result;
    std::uint8_t Pad_50[0x3c];
    std::uint8_t Transformed;
    std::uint8_t Pad_8d[0x3];
    float Bounds[6];
};
static_assert(offsetof(Model, Result) == 0x48);
static_assert(offsetof(Model, Transformed) == 0x8c);
static_assert(offsetof(Model, Bounds) == 0x90);
struct ModelOwner {
    std::uint8_t Pad_0[0x2a0];
    Model* RenderModel;
};
static_assert(offsetof(ModelOwner, RenderModel) == 0x2a0);
struct Query {
    void* Output;
    void* Result;
    std::uint8_t Pad_10[0x8];
    std::uint8_t Segment[0x20];
};
static_assert(offsetof(Query, Output) == 0x0);
static_assert(offsetof(Query, Result) == 0x8);
static_assert(offsetof(Query, Segment) == 0x18);
struct Target {
    std::uint8_t Pad_0[0x48];
    void** KeyOwner;
    std::uint8_t Pad_50[0x8];
    void* Provider;
};
static_assert(offsetof(Target, KeyOwner) == 0x48);
static_assert(offsetof(Target, Provider) == 0x58);
struct KeyOwner {
    std::uint8_t Pad_0[0x2c];
    std::uint32_t Key;
};
static_assert(offsetof(KeyOwner, Key) == 0x2c);
struct RefRecord {
    std::uint8_t Pad_0[0x8];
    void* Reference;
    std::uint8_t Tail[0x8];
};
static_assert(offsetof(RefRecord, Reference) == 0x8);
static_assert(sizeof(RefRecord) == 0x18);
struct Player {
    std::uint8_t Pad_0[0x50];
    float Adjustment;
    std::uint8_t Pad_54[0x244];
    void* Type;
    std::uint8_t Pad_2a0[0xc0];
    void* AdjustmentOwner;
    std::uint8_t Pad_368[0x110];
    std::int32_t Id;
};
static_assert(offsetof(Player, Adjustment) == 0x50);
static_assert(offsetof(Player, Type) == 0x298);
static_assert(offsetof(Player, AdjustmentOwner) == 0x360);
static_assert(offsetof(Player, Id) == 0x478);
struct Object {
    std::uint8_t Pad_0[0x18];
    std::uint8_t Membership[0x10];
    std::uint8_t Key[0x10];
    std::uint8_t Pad_38[0x18];
    std::int32_t Id;
    std::uint8_t Pad_54[0x4];
    std::int32_t PlayerId;
    std::uint8_t Pad_5c[0x1c];
    float Position[3];
    std::uint8_t Pad_84[0x8c];
    void* Parent;
    std::uint8_t Pad_118[0x160];
    void** Behaviors;
    std::uint8_t Pad_280[0x8];
    std::int8_t BehaviorCount;
    std::uint8_t Pad_289[0xf];
    void* Type;
    void* Model;
    std::uint8_t Pad_2a8[0x8];
    Object* Container;
    std::uint8_t Pad_2b8[0x90];
    std::int8_t OwnerIndex;
    std::uint8_t Pad_349[0x38];
    std::int8_t FactionA;
    std::int8_t FactionB;
    std::uint8_t Pad_383[0x5];
    std::int8_t FactionC;
    std::uint8_t Pad_389[0x1e];
    std::uint8_t Contained;
};
static_assert(offsetof(Object, Membership) == 0x18);
static_assert(offsetof(Object, Key) == 0x28);
static_assert(offsetof(Object, Id) == 0x50);
static_assert(offsetof(Object, PlayerId) == 0x58);
static_assert(offsetof(Object, Position) == 0x78);
static_assert(offsetof(Object, Parent) == 0x110);
static_assert(offsetof(Object, Behaviors) == 0x278);
static_assert(offsetof(Object, BehaviorCount) == 0x288);
static_assert(offsetof(Object, Type) == 0x298);
static_assert(offsetof(Object, Model) == 0x2a0);
static_assert(offsetof(Object, Container) == 0x2b0);
static_assert(offsetof(Object, OwnerIndex) == 0x348);
static_assert(offsetof(Object, FactionA) == 0x381);
static_assert(offsetof(Object, FactionB) == 0x382);
static_assert(offsetof(Object, FactionC) == 0x388);
static_assert(offsetof(Object, Contained) == 0x3a7);
struct Collection56 {
    void* Vtable;
    std::uint8_t Tail[0x30];
};
static_assert(offsetof(Collection56, Vtable) == 0x0);
static_assert(sizeof(Collection56) == 0x38);
struct Collection72 {
    std::uint8_t Tail[0x48];
};
static_assert(sizeof(Collection72) == 0x48);
struct SceneOwner {
    std::uint8_t Pad_0[0x38];
    std::uint8_t Membership[0x40];
    std::uint8_t Pad_78[0x8];
    std::uint8_t IdMap[0x40];
    std::uint8_t Pad_c0[0x8];
    Collection72* PlayerLists;
    Collection56* PlayerKeys;
    void* AllKeys;
};
static_assert(offsetof(SceneOwner, Membership) == 0x38);
static_assert(offsetof(SceneOwner, IdMap) == 0x80);
static_assert(offsetof(SceneOwner, PlayerLists) == 0xc8);
static_assert(offsetof(SceneOwner, PlayerKeys) == 0xd0);
static_assert(offsetof(SceneOwner, AllKeys) == 0xd8);
struct EvaluatorOwner {
    std::uint8_t Pad_0[0x68];
    void* Evaluator;
};
static_assert(offsetof(EvaluatorOwner, Evaluator) == 0x68);
struct ContextTarget {
    std::uint8_t Pad_0[0x28];
    void* Owner;
    std::uint8_t Pad_30[0x8];
    std::uint64_t Allocator;
};
static_assert(offsetof(ContextTarget, Owner) == 0x28);
static_assert(offsetof(ContextTarget, Allocator) == 0x38);
struct ContextLink {
    std::uint8_t Pad_0[0x28];
    Player* Owner;
};
static_assert(offsetof(ContextLink, Owner) == 0x28);
struct Context {
    std::uint8_t Pad_0[0x50];
    Player* PlayerObject;
};
static_assert(offsetof(Context, PlayerObject) == 0x50);
static_assert(sizeof(Context) == 0x58);
struct ValueOwner {
    std::uint8_t Pad_0[0x10];
    Object* ObjectValue;
    std::uint8_t Pad_18[0x8];
    void* Mode;
};
static_assert(offsetof(ValueOwner, ObjectValue) == 0x10);
static_assert(offsetof(ValueOwner, Mode) == 0x20);
struct Settings {
    std::uint8_t Prefix[0x40];
    std::uint8_t Modifiers[0x120];
};
static_assert(offsetof(Settings, Prefix) == 0x0);
static_assert(offsetof(Settings, Modifiers) == 0x40);
static_assert(sizeof(Settings) == 0x160);
struct RefOwner {
    std::uint8_t Pad_0[0x28];
    std::uint8_t Listener28[8];
    std::uint8_t Listener30[8];
    std::uint8_t Pad_38[0x20];
    void* Secondary;
    void* Primary;
};
static_assert(offsetof(RefOwner, Listener28) == 0x28);
static_assert(offsetof(RefOwner, Listener30) == 0x30);
static_assert(offsetof(RefOwner, Secondary) == 0x58);
static_assert(offsetof(RefOwner, Primary) == 0x60);
struct SignalObject {
    std::uint8_t Pad_0[0x38];
    std::uint8_t Generator[8];
    std::uint8_t Pad_40[0x20];
    void* Linked;
    std::uint8_t Pad_68[0x10];
    float Position[3];
    std::uint8_t Pad_84[0x31c];
    std::uint8_t Flags;
};
static_assert(offsetof(SignalObject, Generator) == 0x38);
static_assert(offsetof(SignalObject, Linked) == 0x60);
static_assert(offsetof(SignalObject, Position) == 0x78);
static_assert(offsetof(SignalObject, Flags) == 0x3a0);
struct HashInput {
    std::uint8_t Pad_0[0x4c];
    std::uint32_t Id;
};
static_assert(offsetof(HashInput, Id) == 0x4c);
struct NameInput {
    std::uint8_t Pad_0[0x20];
    game_stl::String Name;
};
static_assert(offsetof(NameInput, Name) == 0x20);
struct Population {
    std::uint8_t Pad_0[0x2120];
    std::int32_t Count;
};
static_assert(offsetof(Population, Count) == 0x2120);
struct CallbackOwner {
    std::uint8_t Pad_0[0x2038];
    std::uint8_t TypeMode;
    std::uint8_t Pad_2039[0x27];
    std::uint8_t Alternate;
    std::uint8_t Pad_2061[0x14a];
    std::uint8_t Enabled;
    std::uint8_t Pad_21ac[0x64c];
    void* NormalCallback;
    void* AlternateCallback;
    void* OtherCallback;
    std::uint8_t Pad_2810[0x10];
    void* TypeCallback;
    void* ControlCallback;
};
static_assert(offsetof(CallbackOwner, TypeMode) == 0x2038);
static_assert(offsetof(CallbackOwner, Alternate) == 0x2060);
static_assert(offsetof(CallbackOwner, Enabled) == 0x21ab);
static_assert(offsetof(CallbackOwner, NormalCallback) == 0x27f8);
static_assert(offsetof(CallbackOwner, AlternateCallback) == 0x2800);
static_assert(offsetof(CallbackOwner, OtherCallback) == 0x2808);
static_assert(offsetof(CallbackOwner, TypeCallback) == 0x2820);
static_assert(offsetof(CallbackOwner, ControlCallback) == 0x2828);
struct ResetRange {
    float MinimumA;
    float MinimumB;
    std::uint32_t Count;
    float MinimumC;
    std::uint32_t State;
};
static_assert(offsetof(ResetRange, MinimumA) == 0x0);
static_assert(offsetof(ResetRange, MinimumB) == 0x4);
static_assert(offsetof(ResetRange, Count) == 0x8);
static_assert(offsetof(ResetRange, MinimumC) == 0xc);
static_assert(offsetof(ResetRange, State) == 0x10);
static_assert(sizeof(ResetRange) == 0x14);
struct ResetOwner {
    std::uint8_t Pad_0[0x10];
    std::uint8_t Music[0x58];
    std::uint8_t State[0x428];
    std::uint8_t Map[0xab0];
    std::uint8_t List[0x60];
    ResetRange Ranges[4];
};
static_assert(offsetof(ResetOwner, Music) == 0x10);
static_assert(offsetof(ResetOwner, State) == 0x68);
static_assert(offsetof(ResetOwner, Map) == 0x490);
static_assert(offsetof(ResetOwner, List) == 0xf40);
static_assert(offsetof(ResetOwner, Ranges) == 0xfa0);
struct RasterRecord {
    game_stl::WString Text;
    std::uint8_t Pad_20[0xc];
    std::uint8_t FirstMember[0x10];
    std::uint8_t LastMember[0x1c];
};
static_assert(offsetof(RasterRecord, Text) == 0x0);
static_assert(offsetof(RasterRecord, FirstMember) == 0x2c);
static_assert(offsetof(RasterRecord, LastMember) == 0x3c);
static_assert(sizeof(RasterRecord) == 0x58);
struct Raster {
    std::uint8_t Pad_0[0x8];
    game_stl::String Name;
    game_stl::String Path;
    game_stl::String Label;
    std::uint8_t Pad_68[0x18];
    game_stl::List ListA;
    game_stl::List ListB;
    game_stl::List ListC;
    void* Reference;
    std::uint8_t MapB8[0x40];
    game_stl::String Strings[88];
    RasterRecord Records[18];
    std::uint8_t Map1228[0x40];
    std::uint8_t Map1268[0x40];
    std::uint8_t Map12a8[0x60];
    game_stl::String Text1308;
    game_stl::String Text1328;
    game_stl::WString Wide1348;
};
static_assert(offsetof(Raster, Name) == 0x8);
static_assert(offsetof(Raster, Path) == 0x28);
static_assert(offsetof(Raster, Label) == 0x48);
static_assert(offsetof(Raster, ListA) == 0x80);
static_assert(offsetof(Raster, ListB) == 0x90);
static_assert(offsetof(Raster, ListC) == 0xa0);
static_assert(offsetof(Raster, Reference) == 0xb0);
static_assert(offsetof(Raster, MapB8) == 0xb8);
static_assert(offsetof(Raster, Strings) == 0xf8);
static_assert(offsetof(Raster, Records) == 0xbf8);
static_assert(offsetof(Raster, Map1228) == 0x1228);
static_assert(offsetof(Raster, Map1268) == 0x1268);
static_assert(offsetof(Raster, Map12a8) == 0x12a8);
static_assert(offsetof(Raster, Text1308) == 0x1308);
static_assert(offsetof(Raster, Text1328) == 0x1328);
static_assert(offsetof(Raster, Wide1348) == 0x1348);
} // namespace
namespace leaf {

void Destroy_Raster_RI(void* self) {
    engine::ui::Destroy_GUI_Manager(self);
}
REIMPL_REPLACE(0x1401c0720, leaf::Destroy_Raster_RI);

std::uintptr_t Clear_Pair_References_RI(void* self) {
    auto* v=static_cast<game_stl::Vector<PairRecord>*>(self);
    auto* end=v->Last;
    auto* first=v->First;
    if(first==end) { v->Last=first; return 0; }
    for(auto* p=first;p!=end;++p) {
        // signature from call sites 0x14014ed7c/0x14014ed8a: rcx only, slot 1, ignored result.
        if(p->Last) Slot<void (*)(void*)>(p->Last,1)(p->Last);
        if(p->First) Slot<void (*)(void*)>(p->First,1)(p->First);
    }
    v->Last=v->First;
    return reinterpret_cast<std::uintptr_t>(v->First);
}
REIMPL_REPLACE(0x14014ed50, leaf::Clear_Pair_References_RI);


std::uintptr_t Destroy_Lua_Record_RI(void* self) {
    auto* r=static_cast<LuaRecord*>(self);
    // signature from call site 0x140242a25: rcx only; slot 1.
    if(r->Reference) Slot<void (*)(void*)>(r->Reference,1)(r->Reference);
    game_stl::Tidy(&r->Name);
    // signature from call site 0x140242a84: rcx=value, rdx=capacity/deallocation residue
    // is not an argument after a call; slot 1 tail result passes through (rule 5).
    if(r->Value) return Slot<std::uintptr_t (*)(void*)>(r->Value,1)(r->Value);
    return 0;
}
REIMPL_REPLACE(0x140242a10, leaf::Destroy_Lua_Record_RI);

std::uintptr_t Set_Control_Style_RI(void* self, std::uintptr_t, std::uint8_t enabled, float scale, std::uint32_t value) {
    auto* c=static_cast<Control*>(self);
    c->Flags=static_cast<std::uint8_t>((c->Flags & 0xef) | static_cast<std::uint8_t>(enabled<<4));
    if(!enabled) { c->Value=value; c->Scale=scale; }
    const char* texture=nullptr;
    if(c->Style && static_cast<Style*>(c->Style)->Texture.Size) texture=static_cast<Style*>(c->Style)->Texture.c_str();
    std::uintptr_t result;
    if(texture) result=Set_Quad_Texture_KY(c->Quad,texture,nullptr,1.0f);
    else result=reinterpret_cast<std::uintptr_t>(Copy_Component_Style_OQ(c->Quad,c->DefaultStyle));
    c->Timeout=100; return result;
}
REIMPL_REPLACE(0x14034bb80, leaf::Set_Control_Style_RI);

std::uint32_t Update_Event_Mask_A_RI(void* self, void* event) {
    auto* owner=static_cast<MaskOwnerA*>(self);
    std::uint32_t delta=static_cast<Event*>(event)->Id-0x2c5, mask;
    if(delta==0) mask=1;
    else if(--delta==0) mask=2;
    else if(--delta==0) mask=4;
    else if(delta==1) mask=8;
    else return 0; // incoming rax on the no-call path is unspecified (rule 5).
    // signature from call site 0x1403ccf7e: rcx=event, rdx=event,
    // r8d=the decremented discriminator; eax consumed; unknown class, slot 59.
    auto result=Slot<std::uint32_t (*)(void*,void*,std::uint32_t)>(event,59)(event,event,delta);
    if(result==3) owner->Mask|=mask; else owner->Mask&=~mask;
    return result;
}
REIMPL_REPLACE(0x1403ccf30, leaf::Update_Event_Mask_A_RI);
std::uint32_t Update_Event_Mask_B_RI(void* self, void* event) {
    auto* owner=static_cast<MaskOwnerB*>(self);
    std::uint32_t delta=static_cast<Event*>(event)->Id-0x3f, mask=0;
    if(delta==0) mask=1;
    else if(--delta==0) mask=2;
    else if(--delta==0) mask=4;
    else if(delta==1) mask=8;
    // signature from call site 0x1403cd16d: rcx/rdx=event, r8d=discriminator;
    // slot 59, eax consumed.
    auto result=Slot<std::uint32_t (*)(void*,void*,std::uint32_t)>(event,59)(event,event,delta);
    if(result==3) owner->Mask|=mask; else owner->Mask&=~mask;
    return result;
}
REIMPL_REPLACE(0x1403cd120, leaf::Update_Event_Mask_B_RI);

void* Construct_Targeting_Priority_Manager_RI(void* self,const void* name) { return engine::ai::Construct_Targeting_Priority_Registry(self,reinterpret_cast<std::uint64_t>(name)); }
REIMPL_REPLACE(0x140483ae0, leaf::Construct_Targeting_Priority_Manager_RI);

std::uint32_t Intersect_Model_RI(void* self,void* query) {
    auto* owner=static_cast<ModelOwner*>(self); auto* q=static_cast<Query*>(query);
    auto* model=owner->RenderModel;
    if(!model) return 0;
    if(!model->Transformed) return Model_Test_Renderable_LX(model,query)==1;
    // signature from call site 0x14038f938: rcx=model, untouched rdx=query;
    // slot 7, full rax passed as transform pointer.
    auto* transform=Slot<void* (*)(void*,void*)>(model,7)(model,query);
    const bool hit=Intersect_Transformed_Box_QI(q->Segment,model->Bounds,transform,q->Output);
    if(hit) q->Result=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner->RenderModel));
    return hit;
}
REIMPL_REPLACE(0x14038f900, leaf::Intersect_Model_RI);

void Destroy_Reference_Vector_RI(void* self) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self);
    if(!v->First) return;
    auto* end=v->Last;
    for(auto* p=v->First;p!=end;++p) {
        // signature from call site 0x14049104b: rcx=element; slot 1, ignored result.
        if(*p) Slot<void (*)(void*)>(*p,1)(*p);
        *p=nullptr;
    }
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x140491010, leaf::Destroy_Reference_Vector_RI);

bool Compare_Projected_Positions_RI(void* first,void* second) {
    if(!first || !second) return false;
    // Each original stack local occupies 0x10 bytes, including its unused fourth float.
    float a[4]={}, b[4]={};
    Nearest_Eligible_To_Centroid_PZ(first,a); Nearest_Eligible_To_Centroid_PZ(second,b);
    const auto project=[](const float* v) {
        return engine::modes::Formation_Order::Current->Project(v);
    };
    return project(b)>project(a);
}
REIMPL_REPLACE(0x14043b210, leaf::Compare_Projected_Positions_RI);

bool Contains_Or_Rejects_Target_RI(void* self,void* target) {
    auto* t=static_cast<Target*>(target); void* local=target;
    // signature from call site 0x1406b8730: rcx=target, untouched rdx=target; slot 0.
    if(target) Slot<void (*)(void*,void*)>(target,0)(target,target);
    struct Owner { std::uint8_t Pad[0x38]; std::uint8_t Targets[0x40]; };
    static_assert(offsetof(Owner,Targets)==0x38);
    bool found=Contains_Target_Predicate_KT(static_cast<Owner*>(self)->Targets,&local);
    // signature from call site 0x1406b8750: rcx=local, rdx=its vtable; slot 1.
    if(local) Slot<void (*)(void*,void*)>(local,1)(local,*static_cast<void**>(local));
    if(found) return true;
    if(!t->Provider) return false;
    // signature from call site 0x1406b8764: rcx=provider; slot 7 returns pointer.
    void* provider=Slot<void* (*)(void*)>(t->Provider,7)(t->Provider);
    if(!provider) return false;
    auto* key=static_cast<KeyOwner*>(*t->KeyOwner);
    // signature from call site 0x1406b878c: rcx=provider, edx=key, r8d=-1,
    // r9d=0 and stack qword=0; slot 6, full rax tested.
    return Slot<std::uintptr_t (*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint64_t)>(provider,6)(provider,key->Key,0xffffffffu,0,0)==0;
}
REIMPL_REPLACE(0x1406b8710, leaf::Contains_Or_Rejects_Target_RI);

std::uintptr_t Destroy_Record_References_RI(void* self) {
    auto* v=static_cast<game_stl::Vector<RefRecord>*>(self);
    if(!v->First) return 0;
    auto* end=v->Last;
    for(auto* p=v->First;p!=end;++p) {
        // signature from call site 0x1405862c3: rcx=record reference, slot 1.
        if(p->Reference) Slot<void (*)(void*)>(p->Reference,1)(p->Reference);
    }
    game_stl::Free_Storage(v); return 0;
}
REIMPL_REPLACE(0x140586290, leaf::Destroy_Record_References_RI);

std::uint32_t Evaluate_Context_Positive_RI(void* self,void* target) {
    auto* t=static_cast<ContextTarget*>(target);
    Context context; // original [rsp+0x20..0x78), constructor writes all 0x58 bytes.
    Construct_Hash_Map_U32_JL(&context,t->Allocator);
    auto* player=static_cast<ContextLink*>(t->Owner)->Owner;
    Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),player->Id);
    if(Owner_Index_Lookup_Field30(target)) {
        auto* other=static_cast<Player*>(Owner_Index_Lookup_Field30(target));
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),other->Id);
    }
    if(auto* current=static_cast<Player*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),current->Id);
    context.PlayerObject=static_cast<ContextLink*>(t->Owner)->Owner;
    double value=0;
    // IAT PerceptionFunctionClass::Evaluate, rcx=evaluator, rdx=context, r8=double out.
    using Evaluate=void (*)(void*,void*,double*);
    engine::ai::Evaluate_Perception(static_cast<EvaluatorOwner*>(self)->Evaluator,&context,&value);
    const bool positive=value>0.0;
    foundation::Destroy_Trivial_Hash_Map32(&context);
    return positive;
}
REIMPL_REPLACE(0x140670be0, leaf::Evaluate_Context_Positive_RI);

float Get_Modified_Mode_Value_RI(void* self) {
    auto* owner=static_cast<ValueOwner*>(self);
    float value=Get_Mode_Scaled_Value_OT(owner->Mode);
    if(owner->ObjectValue) {
        using Lookup=Player* (*)(void*,std::int32_t);
        const auto lookup=[&]() { return ::players::Native_Index_Lookup<Lookup>()(::players::Primary_Field<void>(),owner->ObjectValue->PlayerId); };
        if(lookup() && lookup()->AdjustmentOwner) {
            auto* adjustment=static_cast<Player*>(Get_Adjustment_KZ(lookup()->AdjustmentOwner));
            value=value*adjustment->Adjustment;
        }
        Settings settings; // original [rsp+0x20..0x180), eleven 0x20-byte tree records.
        Construct_Eleven_Tree_Settings_LA(&settings);
        if(static_cast<std::uint8_t>(Merge_Object_Parameters_MC(owner->ObjectValue,&settings))) {
            void* compare=engine::modifiers::Float_Greater_Table(); // GreaterThan<float>
            void* combine=engine::modifiers::Float_Plus_Table(); // Plus<float>
            value=(Reduce_Float_Modifiers_OV(settings.Modifiers,&combine,&compare)+1.0f)*value;
        }
        Destroy_Eleven_Trees_QQ(&settings);
    }
    return value;
}
REIMPL_REPLACE(0x140385ae0, leaf::Get_Modified_Mode_Value_RI);

void Detach_Object_Collections_RI(void* self,void* object) {
    auto* owner=static_cast<SceneOwner*>(self); auto* o=static_cast<Object*>(object);
    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
    // signature from call site 0x1402b6904: rcx=scene, rdx=model, r8=scene vtable; slot 6.
    if(scene) Slot<void (*)(void*,void*,void*)>(scene,6)(scene,o->Model,*static_cast<void**>(scene));
    if(Detach_Intrusive_Membership_BP(&owner->PlayerLists[o->PlayerId],o->Membership)) {
        // signature from call site 0x1402b692f: rcx=object, slot 1; result ignored.
        Slot<void (*)(void*)>(object,1)(object);
    }
    auto* collection=&owner->PlayerKeys[o->PlayerId];
    // signature from call sites 0x1402b6948/0x1402b6959: rcx=collection,
    // rdx=object key address, slot 2, ignored result.
    Slot<void (*)(void*,void*)>(collection,2)(collection,o->Key);
    Slot<void (*)(void*,void*)>(owner->AllKeys,2)(owner->AllKeys,o->Key);
    std::int32_t key=o->Id;
    reimpl::original<std::uint32_t (*)(void*,const std::int32_t*)>(0x1402c07e0)(owner->IdMap,&key);
    if(Detach_Intrusive_Membership_BP(owner->Membership,o->Membership))
        // signature from call site 0x1402b698c: rcx=object, slot 1.
        Slot<void (*)(void*)>(object,1)(object);
}
REIMPL_REPLACE(0x1402b68d0, leaf::Detach_Object_Collections_RI);

void Sort_Three_Inspection_Records_RI(void* a,void* b,void* c,bool (*compare)(void*,void*)) {
    // Original stack buffer [rsp+0x20..0x1d0), at least 0x1a8 bytes used by helpers.
    alignas(16) std::uint8_t temporary[0x1b0];
    // signature from call sites 0x14010cff9/0x14010d034/0x14010d06f:
    // rcx/rdx=records; first call also retains r8=c and r9=callback, unused by comparator ABI.
    if(reinterpret_cast<bool (*)(void*,void*,void*,void*)>(compare)(b,a,c,reinterpret_cast<void*>(compare))) {
        Move_Inspection_Record_OK(temporary,b); Move_Inspect_Record_OW(b,a);
        Move_Inspect_Record_OW(a,temporary); Destroy_Inspection_Record_OK(temporary);
    }
    if(compare(c,b)) {
        Move_Inspection_Record_OK(temporary,c); Move_Inspect_Record_OW(c,b);
        Move_Inspect_Record_OW(b,temporary); Destroy_Inspection_Record_OK(temporary);
        if(compare(b,a)) Swap_Inspection_Records_QD(b,a);
    }
}
REIMPL_REPLACE(0x14010cfd0, leaf::Sort_Three_Inspection_Records_RI);

std::uintptr_t Set_Reference_And_Attach_RI(void* self,void* value,void* reference) {
    auto* owner=static_cast<RefOwner*>(self);
    Set_Ref_Field_28(self,value);
    if(owner->Secondary!=reference) {
        // signature from call site 0x1405120c4: rcx=old reference, slot 1.
        if(owner->Secondary) Slot<void (*)(void*)>(owner->Secondary,1)(owner->Secondary);
        owner->Secondary=reference;
        // signature from call site 0x1405120d6: rcx=new reference, slot 0.
        if(reference) Slot<void (*)(void*)>(reference,0)(reference);
    }
    const auto generator=[&]() -> void* {
        auto* linked=static_cast<SignalObject*>(::engine::lua::Wrapped_Object_Value<void*>(reference));
        return linked ? linked->Generator : nullptr;
    };
    void* listener=self ? owner->Listener30 : nullptr;
    void* g=generator(); Attach_Signal_If_Present_QP(statics::Signal_Generator(),g,listener,7);
    g=generator(); return Attach_Signal_If_Present_QP(statics::Signal_Generator(),g,listener,0x10);
}
REIMPL_REPLACE(0x140512090, leaf::Set_Reference_And_Attach_RI);

void Notify_Behaviors_And_Players_RI(void* self) {
    auto* o=static_cast<Object*>(self);
    for(int i=static_cast<int>(o->BehaviorCount)-1;i>=0;--i) {
        void* behavior=o->Behaviors[static_cast<std::int8_t>(i)];
        // signature from call site 0x140394545: rcx=behavior, rdx=object; slot 13.
        Slot<void (*)(void*,void*)>(behavior,13)(behavior,self);
    }
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x140394557: rcx=mode, slot 30, al tested.
    if(!Slot<bool (*)(void*)>(mode,30)(mode) || static_cast<Population*>(o->Type)->Count<=0) return;
    using Lookup=void* (*)(void*,std::int32_t);
    void* player=::players::Native_Index_Lookup<Lookup>()(::players::Primary_Field<void>(),o->PlayerId);
    if(!player) return;
    const auto count=[]() { return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); };
    for(std::int32_t i=0;i<count();++i) {
        void* other=::players::Native_Index_Lookup<Lookup>()(::players::Primary_Field<void>(),i);
        if(other && Flag_Table_Is_Clear_For_Entry(player,other)) Update_Player_Population_QD(other);
    }
}
REIMPL_REPLACE(0x140394510, leaf::Notify_Behaviors_And_Players_RI);

std::uint32_t Update_Context_Hash_RI(void* first,void* second,void* third) {
    const auto seed=*engine::modes::Manager_Field<std::uint32_t,0xe0>();
    std::uint32_t a=0,b=0,c=0;
    if(first) a=static_cast<HashInput*>(first)->Id*0x83u+0x123456fbu;
    if(second) { const auto& name=static_cast<NameInput*>(second)->Name;
        b=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0); }
    if(third) {
        struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} text;
        auto& name=text.Value;
        // signature from call site 0x1405f120c: rcx=third, rdx=string out,
        // r8=receiver vtable, slot 10; result ignored.
        Slot<void (*)(void*,void*,void*)>(third,10)(third,&name,*static_cast<void**>(third));
        c=crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0);

    }
    auto result=c+b+a+seed; foundation::Perception_Random_State()=result; return result;
}
REIMPL_REPLACE(0x1405f11a0, leaf::Update_Context_Hash_RI);

std::uintptr_t Set_Paired_Component_Text_RI(void*,void* text) {
    std::uintptr_t result=0;
    const auto convert=[](float value) { return _mm_cvtt_ss2si(_mm_set_ss(value*255.0f)); };
    for(std::int32_t id : {0x234,0x2af}) {
        void* component=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
        if(!component) { result=0; continue; }
        // signature from call sites 0x1403deafb/0x1403deb80: rcx=component,
        // rdx=text, r8b=1, r9d=0; slot 41, ignored result.
        Slot<void (*)(void*,void*,std::uint8_t,std::uint32_t)>(component,41)(component,text,1,0);
        const auto alpha=static_cast<std::uint8_t>(convert(*engine::config::Game_Constants_Field<float,0x540>()));
        const auto blue=convert(*engine::config::Game_Constants_Field<float,0x53c>());
        const auto green=static_cast<std::uint32_t>(static_cast<std::uint8_t>(convert(*engine::config::Game_Constants_Field<float,0x538>())));
        const auto red=convert(*engine::config::Game_Constants_Field<float,0x534>());
        // signature from call sites 0x1403deb58/0x1403debdd: rcx,edx,r8d,r9d,
        // stack byte alpha and stack byte 1; slot 37, last call result passed through (rule 5).
        result=Slot<std::uintptr_t (*)(void*,std::int32_t,std::uint32_t,std::int32_t,std::uint8_t,std::uint8_t)>(component,37)(component,red,green,blue,alpha,1);
    }
    return result; // rule 5: last virtual call rax, or zero from a null factory lookup.
}
REIMPL_REPLACE(0x1403deac0, leaf::Set_Paired_Component_Text_RI);

std::uintptr_t Set_Target_Reference_RI(void* self,void* reference) {
    auto* owner=static_cast<RefOwner*>(self); void* primary=owner->Primary;
    if(primary!=reference) {
        // signature from call site 0x14057ac39: rcx=old, untouched rdx=new, slot 1.
        if(primary) Slot<void (*)(void*,void*)>(primary,1)(primary,reference);
        owner->Primary=reference;
        if(!reference) goto clear;
        // signature from call site 0x14057ac4f: rcx=new, slot 0.
        Slot<void (*)(void*)>(reference,0)(reference);
        primary=owner->Primary;
    }
    if(primary && !(static_cast<SignalObject*>(primary)->Flags & 2)) {
        auto* object=static_cast<SignalObject*>(primary);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Generator,self?owner->Listener28:nullptr,0x10);
        auto* point=static_cast<SignalObject*>(owner->Primary)->Position;
        void* secondary=Create_Record820_From_Triple_Entry(point);
        if(owner->Secondary==secondary) return reinterpret_cast<std::uintptr_t>(secondary);
        // signature from call site 0x14057acab: rcx=old secondary, rdx=its vtable; slot 1.
        if(owner->Secondary) Slot<void (*)(void*,void*)>(owner->Secondary,1)(owner->Secondary,*static_cast<void**>(owner->Secondary));
        owner->Secondary=secondary;
        // signature from call site 0x14057accc: rcx=secondary, slot 0 tail;
        // rule 5 preserves full rax, unknown concrete receiver.
        if(secondary) return Slot<std::uintptr_t (*)(void*)>(secondary,0)(secondary);
        return 0;
    }
clear:
    engine::lua::Remove_Game_Object_Wrapper_Token(self);
    // signature from call site 0x14057ace3: rcx=primary, slot 1; ignored result.
    if(owner->Primary) { Slot<void (*)(void*)>(owner->Primary,1)(owner->Primary); owner->Primary=nullptr; }
    return 0;
}
REIMPL_REPLACE(0x14057ac10, leaf::Set_Target_Reference_RI);

void Dispatch_Selected_Object_RI(void* self,void* selection,std::uint8_t active) {
    auto* owner=static_cast<CallbackOwner*>(self);
    auto* root=static_cast<Object*>(reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(selection),0)));
    auto* object=static_cast<Object*>(reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(selection),1)));
    // Callback signatures from call sites 0x1402f65cb/65e4/660e/668f/678c:
    // rcx=object/type, dl=1; no return consumed. 6742/675e instead set edx=0.
    const auto invoke=[](void* callback,void* argument,std::uint8_t flag) {
        reinterpret_cast<void (*)(void*,std::uint8_t)>(callback)(argument,flag);
    };
    const auto unrelated=[&](void* argument) {
        if((!active && owner->Enabled) || (active && !owner->Enabled)) return;
        if(owner->OtherCallback) invoke(owner->OtherCallback,argument,1);
    };
    const auto relation=[&]() {
        return Relate_Flag_Owner_Pair_Entry(root,static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>())),0)!=0;
    };
    if(!object) {
        if(!root) return;
        // signature from call site 0x1402f66a3: rcx=root, edx=0x16, slot 2;
        // full rax is consumed as an interface object.
        void* interface_object=Slot<void* (*)(void*,std::uint32_t)>(root,2)(root,0x16);
        if(!interface_object) return;
        void* argument=collision::Interface_Member_At(interface_object,0);
        if(!relation()) { unrelated(argument); return; }
        if(!active) return;
        if(owner->TypeMode) {
            argument=root->Type;
            if(root->OwnerIndex!=-1 && root->Parent && Get_First_Node_Link(root->Parent))
                argument=static_cast<Object*>(Get_First_Node_Link(root->Parent))->Type;
            const bool control=reimpl::original<bool (*)()>(0x14020e2b0)();
            void* callback=control?owner->ControlCallback:owner->TypeCallback;
            // signature from 0x1402f6742/675e: rcx=type, edx=0, ignored result.
            if(callback) reinterpret_cast<void (*)(void*,std::uint32_t)>(callback)(argument,0);
            return;
        }
        void* callback=owner->Alternate?owner->AlternateCallback:owner->NormalCallback;
        if(callback) invoke(callback,argument,1);
        return;
    }
    bool original_object=true;
    if(object->Contained) {
        Object* parent=object->Container;
        Object* outer=parent->Container; // original dereferences parent before its null test.
        if(!outer) outer=parent;
        if(outer && (outer->FactionA!=-1 || outer->FactionB!=-1 || outer->FactionC!=-1)) {
            object=outer; original_object=false;
        }
    }
    if(!relation()) { unrelated(object); return; }
    if(!active) return;
    if(owner->TypeMode && original_object) {
        if(reimpl::original<bool (*)()>(0x14020e2b0)()) {
            if(owner->ControlCallback) invoke(owner->ControlCallback,object->Type,1);
            return;
        }
        if(owner->TypeCallback) invoke(owner->TypeCallback,object->Type,1);
    } else {
        if(owner->Alternate) {
            if(owner->AlternateCallback) invoke(owner->AlternateCallback,object,1);
            return;
        }
        if(!owner->NormalCallback) return;
        invoke(owner->NormalCallback,object,1);
        if(!owner->TypeMode) return;
    }
    float position[4];
    position[0]=object->Position[0]; position[1]=object->Position[1]; position[2]=object->Position[2];
    Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position);
}
REIMPL_REPLACE(0x1402f64e0, leaf::Dispatch_Selected_Object_RI);
} // namespace leaf
