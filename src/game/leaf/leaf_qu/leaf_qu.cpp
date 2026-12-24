#include "game/lua/script/fog_reveal.hpp"
#include "game/ui/progressbar.hpp"
#include "game/ui/radio.hpp"
#include "game/render/particle_owner_dispatch.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/render_task.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Local layouts follow the named member accesses in the assigned disassembly.
// GUIGadgetProgressbarClass, RTTI 0x140850ad0.
struct Progressbar {
    void* Vtable;
    std::uint8_t Pad_8[0x90];
    std::uint32_t Count;
    std::uint8_t Pad_9c[0x4];
    std::uint8_t LeftTexture[0x90];
    std::uint8_t RightTexture[0x90];
    std::uint8_t Rectangles[0x18];
};
static_assert(offsetof(Progressbar, Vtable) == 0x0);
static_assert(offsetof(Progressbar, Count) == 0x98);
static_assert(offsetof(Progressbar, LeftTexture) == 0xa0);
static_assert(offsetof(Progressbar, RightTexture) == 0x130);
static_assert(offsetof(Progressbar, Rectangles) == 0x1c0);
// alParticleGroup, RTTI 0x140819b60.
struct ParticleGroup {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    void* SecondaryVtable;
    std::uint8_t Pad_18[0x8];
    void* TertiaryVtable;
    std::uint8_t Pad_28[0xa8];
    std::uint8_t References[0x18];
    std::int32_t Index;
};
static_assert(offsetof(ParticleGroup, Vtable) == 0x0);
static_assert(offsetof(ParticleGroup, SecondaryVtable) == 0x10);
static_assert(offsetof(ParticleGroup, TertiaryVtable) == 0x20);
static_assert(offsetof(ParticleGroup, References) == 0xd0);
static_assert(offsetof(ParticleGroup, Index) == 0xe8);
// FoggedPerceptualUnitEvaluatorClass<PlanetForcePerceptualEvaluatorClass>, RTTI 0x1408c1608.
struct FoggedForce {
    void* Vtable;
    std::uint8_t Pad_8[0x10];
    void* SecondaryVtable;
    std::uint8_t Pad_20[0x90];
    std::uint8_t Listener[0x10];
};
static_assert(offsetof(FoggedForce, Vtable) == 0x0);
static_assert(offsetof(FoggedForce, SecondaryVtable) == 0x18);
static_assert(offsetof(FoggedForce, Listener) == 0xb0);
// GUIGadgetRadiobuttonClass, RTTI 0x1408509f8.
struct RadioButton {
    void* Vtable;
    std::uint8_t Pad_8[0x90];
    std::uint8_t Selected;
    std::uint8_t Pad_99[0x3];
    std::uint32_t State;
    std::uint8_t Pressed;
    std::uint8_t Pad_a1[0x7];
    std::uint8_t Texture[0x90];
    std::uint8_t Text[0x108];
};
static_assert(offsetof(RadioButton, Vtable) == 0x0);
static_assert(offsetof(RadioButton, Selected) == 0x98);
static_assert(offsetof(RadioButton, State) == 0x9c);
static_assert(offsetof(RadioButton, Pressed) == 0xa0);
static_assert(offsetof(RadioButton, Texture) == 0xa8);
static_assert(offsetof(RadioButton, Text) == 0x138);
// LuaFOWCellsClass, RTTI 0x1408babf0.
struct LuaCells {
    void* Vtable;
    std::uint8_t Pad_8[0x20];
    game_stl::Vector<std::uint32_t> Cells;
};
static_assert(offsetof(LuaCells, Vtable) == 0x0);
static_assert(offsetof(LuaCells, Cells) == 0x28);
// Render task argument address at +0x98; original owner name unknown.
struct RenderOwner {
    std::uint8_t Pad_0[0x98];
    std::uint8_t RenderArgument;
};
static_assert(offsetof(RenderOwner, RenderArgument) == 0x98);
// Signal listener and target, evidenced by 0x1406e1690.
struct SignalOwner {
    std::uint8_t Pad_0[0x88];
    std::uint8_t Listener[0x10];
    void* Target;
};
static_assert(offsetof(SignalOwner, Listener) == 0x88);
static_assert(offsetof(SignalOwner, Target) == 0x98);
// Perception context dispatch mode, original name unknown.
struct PerceptionContext {
    std::uint8_t Pad_0[0x34];
    std::int32_t Mode;
};
static_assert(offsetof(PerceptionContext, Mode) == 0x34);
// Story event saved dword at +0x360.
struct StoryValue {
    std::uint8_t Pad_0[0x360];
    std::uint32_t Value;
};
static_assert(offsetof(StoryValue, Value) == 0x360);
// Evaluator serialized dwords at +0x88 and +0x8c.
struct EvaluatorValues {
    std::uint8_t Pad_0[0x88];
    std::uint32_t First;
    std::uint32_t Second;
};
static_assert(offsetof(EvaluatorValues, First) == 0x88);
static_assert(offsetof(EvaluatorValues, Second) == 0x8c);
// Pointer range submitted to player tables by 0x140537660.
struct OwnerRange {
    std::uint8_t Pad_0[0x50];
    game_stl::Vector<void*> Range;
};
static_assert(offsetof(OwnerRange, Range) == 0x50);
// Player index read after registry lookup.
struct PlayerIndex {
    std::uint8_t Pad_0[0x4c];
    std::int32_t Index;
};
static_assert(offsetof(PlayerIndex, Index) == 0x4c);
// Relation filter fields used by 0x1406eef00.
struct RelationObject {
    std::uint8_t Pad_0[0x58];
    std::uint32_t OwnerId;
    std::uint8_t Pad_5c[0x244];
    void* Component;
    std::uint8_t Pad_2a8[0x10c];
    std::uint8_t HeroFlag;
};
static_assert(offsetof(RelationObject, OwnerId) == 0x58);
static_assert(offsetof(RelationObject, Component) == 0x2a0);
static_assert(offsetof(RelationObject, HeroFlag) == 0x3b4);
// CRT codec conversion vector at +0x10.
struct Codec {
    std::uint8_t Pad_0[0x10];
    std::uint8_t Conversion[0x10];
};
static_assert(offsetof(Codec, Conversion) == 0x10);
// Text measurement object, original class name unknown.
struct TextMetrics {
    std::uint8_t Pad_0[0x50];
    leaf_f::CachedPairOwner* Font;
    std::uint8_t Pad_58[0xc];
    std::int32_t Height;
    void* MeasureContext;
    std::uint8_t Pad_70[0x90];
    game_stl::WString Text;
};
static_assert(offsetof(TextMetrics, Font) == 0x50);
static_assert(offsetof(TextMetrics, Height) == 0x64);
static_assert(offsetof(TextMetrics, MeasureContext) == 0x68);
static_assert(offsetof(TextMetrics, Text) == 0x100);

} // namespace

namespace leaf {
void* GUIGadgetProgressbarClass_Delete_QU(void* object, std::uint32_t flags){return engine::ui::Delete_Progressbar(object,flags);}
REIMPL_REPLACE(0x1401f22e0, leaf::GUIGadgetProgressbarClass_Delete_QU);

void* alParticleGroup_Delete_QU(void* object, std::uint32_t flags) {
    auto* self=static_cast<ParticleGroup*>(object);
    engine::graphics::Install_Particle_Group_Tables(self);
    
    
    alParticleGroup_Clear_PA(self,1);
    self->Index=-1;
    Tidy_Reference_Vector_MC(self->References);
    Destroy_Al_Renderable_LK(self);
    if (flags&1) game_stl::Game_Delete(self,0x340);
    return object;
}
REIMPL_REPLACE(0x140175d80, leaf::alParticleGroup_Delete_QU);

void* Fogged_Planet_Force_Delete_QU(void* object, std::uint32_t flags) {
    auto* self=static_cast<FoggedForce*>(object);
    reimpl::use_original_vtable(self,0x1408c1608);
    reimpl::use_original_vtable(&self->SecondaryVtable,0x1408c1670);
    reimpl::use_original_vtable(self->Listener,0x140857a30);
    reinterpret_cast<MultiLinkedListMember*>(self->Listener)->MultiLinkedListMember::Unlink_All();
    reimpl::use_original_vtable(self,0x1408c1588);
    reimpl::use_original_vtable(&self->SecondaryVtable,0x1408c15f0);
    Destroy_VisiblePlanetForceEvaluator_QG(self);
    if (flags&1) game_stl::Game_Delete(self,0xe0);
    return object;
}
REIMPL_REPLACE(0x1406d85e0, leaf::Fogged_Planet_Force_Delete_QU);

bool Create_Simple_Render_Task_QU(void* object, void* state) {
    auto* self=static_cast<RenderOwner*>(object);
    Update_Renderable_Bounds_OW(self,nullptr);
    void* task=game_stl::Game_New(0x68);
    if (task) {
        engine::graphics::Construct_Simple_Render_Task(task,state,self,nullptr,&self->RenderArgument);
    }
    return Add_Indexed_Membership_BV(state,task,8);
}
REIMPL_REPLACE(0x1403801d0, leaf::Create_Simple_Render_Task_QU);

std::uintptr_t Set_Signal_Target_QU(void* object, void* target) {
    auto* self=static_cast<SignalOwner*>(object);
    void* old=self->Target;
    if (old==target) return 0; // Untouched incoming RAX on this early exit (rule 5).
    std::uintptr_t result=0;
    if (old) result=Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),old,self->Listener,0);
    self->Target=target;
    if (target) result=Attach_Signal_If_Present_QP(statics::Signal_Generator(),target,self->Listener,0);
    return result;
}
REIMPL_REPLACE(0x1406e1690, leaf::Set_Signal_Target_QU);

void* GUIGadgetRadiobuttonClass_Delete_QU(void* object, std::uint32_t flags) {return engine::ui::Delete_Radio(object,flags);}
REIMPL_REPLACE(0x1401f13e0, leaf::GUIGadgetRadiobuttonClass_Delete_QU);

void* LuaFOWCellsClass_Delete_QU(void* object, std::uint32_t flags) {return engine::lua::Delete_Fog_Cells(object,flags);}
REIMPL_REPLACE(0x1406a5320, leaf::LuaFOWCellsClass_Delete_QU);

void* Create_Perception_System_QU(void* object) {
    const auto mode=static_cast<PerceptionContext*>(object)->Mode;
    if (mode<0 || mode>2) return nullptr;
    void* allocation=game_stl::Game_New(mode==0?0xf0:mode==1?0x138:0xf8);
    if (!allocation) return nullptr;
    if (mode==0) {try{return Construct_Galactic_Perception_QQ(allocation,object);}catch(...){game_stl::Game_Delete(allocation,0xf0);throw;}}
    if (mode==1) return Construct_Land_Perception_System_CW(allocation,object);
    try{return Construct_Space_Perception_System_CW(allocation,object);}catch(...){game_stl::Game_Delete(allocation,0xf8);throw;}
}
REIMPL_REPLACE(0x1405f52e0, leaf::Create_Perception_System_QU);

std::uint8_t Save_Story_Value_QU(void* object, void* writer) {
    auto* self=static_cast<StoryValue*>(object);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t ok=static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0x19))&1;
    ok &= StoryEventClass_Save(object,writer);
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0x1a));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Micro_Chunk(0x15));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Write(&self->Value,4,nullptr));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140462f20, leaf::Save_Story_Value_QU);

std::uint8_t Save_Evaluator_Values_QU(void* object, void* writer, std::uint8_t mode) {
    auto* self=static_cast<EvaluatorValues*>(object);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    // r8b passes untouched into the direct base save at 0x1406e4775.
    std::uint8_t ok=static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(object,writer,mode));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Chunk(0x10000));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Micro_Chunk(0));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Write(&self->First,4,nullptr));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Begin_Micro_Chunk(1));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::Write(&self->Second,4,nullptr));
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(out->ChunkWriterClass::End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1406e4760, leaf::Save_Evaluator_Values_QU);

std::uint32_t Codec_Unshift_QU(void* object, std::uint64_t* state, char* first, char* last, char** next) {
    *next=first;
    const std::uint64_t saved=*state;
    // Original home slot +0x50 is the 8-byte output buffer, next saved slot +0x58.
    char temporary[8];
    auto* self=static_cast<Codec*>(object);
    const auto count=reimpl::original<std::int32_t(*)(char*,std::uint16_t,std::uint64_t*,const void*)>(0x140740c50)(temporary,0,state,self->Conversion);
    if (count<=0) return 2;
    const auto bytes=static_cast<std::int64_t>(count-1);
    if (static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(*next))<bytes) {
        *state=saved; return 1;
    }
    if (bytes>0) {
        std::memmove(*next,temporary,static_cast<std::size_t>(bytes));
        *next+=bytes;
    }
    return 0;
}
REIMPL_REPLACE(0x140582a50, leaf::Codec_Unshift_QU);

std::uintptr_t Apply_Range_To_Players_QU(void* object, void* owner) {
    auto* self=static_cast<OwnerRange*>(object);
    if (self->Range.First==self->Range.Last) return reinterpret_cast<std::uintptr_t>(self->Range.Last);
    const auto count=[] { return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
    for (std::int32_t i=0;i<count();++i) {
        auto* player=static_cast<PlayerIndex*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if (player && Child_Id_Lookup_Then_Flag_Clear(owner,player,0)==1)
            GameMode_Decay_Player_Table_NA(*engine::modes::Manager_Field<void*,0x38>(),player->Index,&self->Range);
    }
    // Final loop test leaves the signed, shifted pointer span in RAX.
    return static_cast<std::uintptr_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
}
REIMPL_REPLACE(0x140537660, leaf::Apply_Range_To_Players_QU);

bool Can_Relate_Component_QU(void* object, void* first, void* second) {
    auto* a=static_cast<RelationObject*>(first);
    auto* b=static_cast<RelationObject*>(second);
    if (!a || !b) return false;
    if (!Relate_Related_Owner_Pair_Entry(b,a->OwnerId,0)) return false;
    if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(object),b)) return false;
    if ((a->HeroFlag==1 || b->HeroFlag==1) && !GameObject_Shares_Hero_Clash_OT(a,b)) return false;
    return b->Component!=nullptr;
}
REIMPL_REPLACE(0x1406eef00, leaf::Can_Relate_Component_QU);

float* Get_Text_Metric_Ratios_QU(void* object, std::uint32_t* zero_width, float* width_ratio, std::uint32_t* zero_height, float* height_ratio) {return engine::graphics::Teletype_Text_UV(object,zero_width,width_ratio,zero_height,height_ratio);}
REIMPL_REPLACE(0x140278710, leaf::Get_Text_Metric_Ratios_QU);

} // namespace leaf
