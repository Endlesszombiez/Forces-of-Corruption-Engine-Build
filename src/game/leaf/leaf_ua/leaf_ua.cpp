#include "game/modes/collision_grid.hpp"
#include "game/render/collision_children.hpp"
#include "game/anim/animation_math.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_dc/leaf_api_dc.hpp"
#include "game/players/index_lookup.hpp"
#include <charconv>
#include "game/foundation/identity_affine.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/application/development_session.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/ui/component_categories.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/component_tables.hpp"
#include "game/ui/ime_locale_indicator.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/ui/listbox.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/render/renderable.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/custom_image.hpp"
#include "game/audio/sfx_active.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/texture_rect.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_features.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/gui/component_registry.hpp"
#include "game/xml/document.hpp"
#include "game/net/nat_mapping.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/net/bit_stream.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
namespace {
using String = game_stl::String;
using WString = game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Triple { std::uint32_t X,Y,Z; };
static_assert(sizeof(Triple)==12);
struct Flag12 { std::uint64_t Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
static_assert(sizeof(Flag12)==16); // Actual packed record below.
#pragma pack(push, 4)
struct PackedFlag12 { std::uint64_t Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
#pragma pack(pop)
static_assert(sizeof(PackedFlag12)==12);
FIELD(PackedFlag12,Value,0); FIELD(PackedFlag12,Flag,8);
struct TripleOwner { std::uint8_t Pad[0x10]; Vector<Triple> Values; };
FIELD(TripleOwner,Values,0x10);
struct GeometryOwner { std::uint8_t Pad[0x98]; void* Geometry; };
FIELD(GeometryOwner,Geometry,0x98);
struct ShadowOwner { std::uint8_t Pad[0x20]; void* Source; std::uint32_t Geometry; std::uint8_t Gap[0xb4]; std::int32_t Index; };
FIELD(ShadowOwner,Source,0x20); FIELD(ShadowOwner,Geometry,0x28); FIELD(ShadowOwner,Index,0xe0);
struct GeometryRecord { std::uint8_t Pad[8]; std::uint32_t Value; };
FIELD(GeometryRecord,Value,8);
struct PlayerNumber { std::uint8_t Pad[0x4c]; std::int32_t Number; };
FIELD(PlayerNumber,Number,0x4c);
struct Reference { void** VTable; };
FIELD(Reference,VTable,0);
// Smart-pointer protocol slots 0/1; signatures from call sites below. These
// slots add/release references, rather than scalar deleting destructors.
void Ref(Reference* p, std::size_t slot) { reinterpret_cast<void(*)(void*)>(p->VTable[slot])(p); }
struct RefObject { std::uint8_t Pad[0x30]; Reference References; };
FIELD(RefObject,References,0x30);
struct RefOwner { std::uint8_t Pad[0x40]; Vector<RefObject*> Values; };
FIELD(RefOwner,Values,0x40);
struct LuaVectorOwner { std::uint8_t Pad[0x10]; Vector<Reference*> Values; };
FIELD(LuaVectorOwner,Values,0x10);
struct ParallelOwner { std::uint8_t Pad[0xa0]; Vector<Triple> Triples; Vector<PackedFlag12> Flags; Vector<std::uint32_t> Dwords; };
FIELD(ParallelOwner,Triples,0xa0); FIELD(ParallelOwner,Flags,0xb8); FIELD(ParallelOwner,Dwords,0xd0);
struct TextSource { std::uint8_t Pad[0x98]; WString* Text; };
FIELD(TextSource,Text,0x98);
struct MapNode { std::uint8_t Pad[0x18]; TextSource* Source; };
FIELD(MapNode,Source,0x18);
struct TextMapOwner { std::uint8_t Pad[0xa8]; void** Begin; void** End; std::uint8_t Gap[0xf0]; void* Map; void* Sentinel; };
FIELD(TextMapOwner,Begin,0xa8); FIELD(TextMapOwner,End,0xb0); FIELD(TextMapOwner,Map,0x1a8); FIELD(TextMapOwner,Sentinel,0x1b0);
struct StringPair { String First,Second; };
static_assert(sizeof(StringPair)==0x40);
struct TextureRect { std::uint8_t Storage[0x90]; };
struct Scrollbar { void* VTable; std::uint8_t Pad[0x90]; std::uint32_t State; std::uint8_t Enabled; std::uint8_t Gap[3]; std::uint64_t Value; std::uint8_t Flag; std::uint8_t Gap2[7]; std::uint8_t Rectangles[0x18]; TextureRect A,B,C; };
FIELD(Scrollbar,State,0x98); FIELD(Scrollbar,Enabled,0x9c); FIELD(Scrollbar,Value,0xa0); FIELD(Scrollbar,Flag,0xa8); FIELD(Scrollbar,Rectangles,0xb0); FIELD(Scrollbar,A,0xc8); FIELD(Scrollbar,B,0x158); FIELD(Scrollbar,C,0x1e8);
struct GadgetAssignment { std::uint8_t Base[0x48]; std::uint32_t Kind; std::uint8_t Gap[4]; String Name; std::uint8_t Flag; std::uint8_t Gap2[7]; Reference* Resource; std::uint32_t Bounds[4]; };
FIELD(GadgetAssignment,Kind,0x48); FIELD(GadgetAssignment,Name,0x50); FIELD(GadgetAssignment,Flag,0x70); FIELD(GadgetAssignment,Resource,0x78); FIELD(GadgetAssignment,Bounds,0x80);
struct PacketHandlerOwner { std::uint8_t Pad[0x18]; void* Handler; char* Name; std::uint8_t Owns; std::uint8_t Gap[0xf]; std::uint16_t Port; };
FIELD(PacketHandlerOwner,Handler,0x18); FIELD(PacketHandlerOwner,Name,0x20); FIELD(PacketHandlerOwner,Owns,0x28); FIELD(PacketHandlerOwner,Port,0x38);
struct CoordinatorSystem { std::uint8_t Pad[8]; Vector<void*> Items; std::uint32_t Mode,Next; };
FIELD(CoordinatorSystem,Items,8); FIELD(CoordinatorSystem,Mode,0x20); FIELD(CoordinatorSystem,Next,0x24);
}
namespace leaf {
// Command-table callback (e.g. 0x140a18e90); the original moves its sole
// argument into rdx and supplies the drag-selection singleton in rcx.
void Update_Global_Drag_Selection_UA(void* component) { Update_Drag_Selection_TU(engine::ui::Command_Bar_At<void,0x140b27f60>(),component); }
REIMPL_REPLACE(0x140346970,leaf::Update_Global_Drag_Selection_UA);
extern "C" void* Owned_Named_Method_140346970() noexcept {return reinterpret_cast<void*>(&leaf::Update_Global_Drag_Selection_UA);}
void Append_Dword_UA(void* self,const std::uint32_t* value) {
    auto* v=static_cast<Vector<std::uint32_t>*>(self);
    if(v->Last!=v->End) { *v->Last=*value; ++v->Last; }
    else Insert_Dword_Reallocate_TA(v,v->Last,value);
}
REIMPL_REPLACE(0x14008cb30,leaf::Append_Dword_UA);
void Apply_Lighting_And_Render_Options_UA(void* self,std::uint32_t mode) { Apply_Animated_Lighting_SW(self); Apply_Render_Options_TQ(self,mode); }
REIMPL_REPLACE(0x1402754f0,leaf::Apply_Lighting_And_Render_Options_UA);
void Append_Triple_UA(void* self,const void* value) {
    auto& v=static_cast<TripleOwner*>(self)->Values;
    auto* t=static_cast<const Triple*>(value);
    if(v.Last!=v.End) { v.Last->X=t->X; v.Last->Y=t->Y; v.Last->Z=t->Z; ++v.Last; }
    else Insert_Triple_Vector_TB(&v,v.Last,value);
}
REIMPL_REPLACE(0x14022fc80,leaf::Append_Triple_UA);
void* Assign_String_UA(void* self,const void* source) {
    auto* s=static_cast<const String*>(source);
    if(self!=source) Assign_String_TA(self,s->c_str(),s->Size);
    return self;
}
REIMPL_REPLACE(0x1401dc3c0,leaf::Assign_String_UA);
bool Allocate_And_Load_Geometry_UA(void* self,void* input) {
    void* p=game_stl::Game_New(0x60);
    if(p) p=engine::graphics::Initialize_Mesh_Collision_Data(p);
    static_cast<GeometryOwner*>(self)->Geometry=p;
    return Load_Geometry_TW(p,input);
}
REIMPL_REPLACE(0x140189a30,leaf::Allocate_And_Load_Geometry_UA);
void Set_Shadow_Source_UA(void* self,void* source) { engine::graphics::Set_Shadow_Source(self,source); }
void* Format_Player_Name_UA(void* result,const void* player) {
    auto* out=static_cast<String*>(result);
    // Seven prefix bytes plus signed int32 decimal fit in this local buffer.
    char buffer[32]="PLAYER_";
    const auto formatted=std::to_chars(buffer+7,buffer+sizeof(buffer),static_cast<const PlayerNumber*>(player)->Number);
    out->Capacity=15; out->Pointer=nullptr; out->Size=0;
    Assign_String_TA(out,buffer,static_cast<std::uint64_t>(formatted.ptr-buffer)); return result;
}
REIMPL_REPLACE(0x1404dc500,leaf::Format_Player_Name_UA);
void Assign_Global_Dwords_UA(const void* source) {
    auto* v=reimpl::at<Vector<std::uint32_t>>(0x140a7d058);
    if(v==source) return;
    auto* s=static_cast<const Vector<std::uint32_t>*>(source);
    auto* first=s->First;
    const auto bytes=reinterpret_cast<std::uintptr_t>(s->Last)-reinterpret_cast<std::uintptr_t>(first);
    if(v->capacity()<bytes/4) Reset_Dword_Capacity_SX(v,bytes/4);
    std::memmove(v->First,first,bytes); v->Last=reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(v->First)+bytes);
}
REIMPL_REPLACE(0x1402168a0,leaf::Assign_Global_Dwords_UA);
void Append_Referenced_Object_UA(void* self,void* object) {
    auto& v=static_cast<RefOwner*>(self)->Values;
    auto* p=static_cast<RefObject*>(object); auto* local=p;
    // Signature from call sites 0x1406c6652/66e/692: rcx is the embedded
    // reference counter; rdx at 6652 is an untouched copy of the object.
    if(p) reinterpret_cast<void(*)(void*,void*)>(p->References.VTable[0])(&p->References,p);
    if(v.Last!=v.End) { *v.Last=p; if(p) Ref(&p->References,0); ++v.Last; }
    else Insert_Reference_Reallocate_TA(&v,v.Last,reinterpret_cast<void* const*>(&local));
    if(p) Ref(&p->References,1);
}
REIMPL_REPLACE(0x1406c6630,leaf::Append_Referenced_Object_UA);
void Draw_With_Render_State_UA(void* mesh,std::uint32_t index,std::int32_t pass_r8,std::int32_t pass_r9) {
    if(!mesh)return;
    const int quality=index==8&&engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;
    engine::graphics::Draw_Primitive_Mesh(mesh,index,pass_r8,pass_r9,quality);
}
REIMPL_REPLACE(0x140180930,leaf::Draw_With_Render_State_UA);
void* Make_Lua_Table_With_Reference_UA(void* object) {
    if(!object) return nullptr;
    auto* table=luascript::Alloc_Lua_Table(); auto* owner=reinterpret_cast<LuaVectorOwner*>(table);
    auto* p=static_cast<Reference*>(object); auto* local=p;
    // Signature from call sites 0x140486893/8a8/8c5: rcx only, vtable in rdx is scratch.
    Ref(p,0);
    if(owner->Values.Last!=owner->Values.End) { *owner->Values.Last=p; Ref(p,0); ++owner->Values.Last; }
    else Insert_Ref_Vector_TB(&owner->Values,owner->Values.Last,&local);
    Ref(p,1); return table;
}
REIMPL_REPLACE(0x140486860,leaf::Make_Lua_Table_With_Reference_UA);
void Refresh_Gadget_Text_UA(void* self) {engine::ui::Refresh_IME_Locale_Text(self);}

REIMPL_REPLACE(0x1401f8500,leaf::Refresh_Gadget_Text_UA);
void Resize_String_UA(void* self,std::uint64_t count,char fill) {
    auto* s=static_cast<String*>(self); const auto old=s->Size;
    if(count<=old) { s->Size=count; const_cast<char*>(s->c_str())[count]=0; return; }
    auto extra=count-old;
    if(extra<=s->Capacity-old) { s->Size=count; auto* p=const_cast<char*>(s->c_str()); std::memset(p+old,fill,extra); p[count]=0; }
    else Grow_String_Fill_SX(self,extra,0,extra,fill);
}
REIMPL_REPLACE(0x140201910,leaf::Resize_String_UA);
std::uintptr_t Copy_Mapped_Wide_Text_UA(void* self,std::uint32_t key,void* result) {
    auto* s=static_cast<TextMapOwner*>(self); auto* out=static_cast<WString*>(result);
    if(((reinterpret_cast<std::uintptr_t>(s->End)-reinterpret_cast<std::uintptr_t>(s->Begin))&~std::uintptr_t{7})!=0) {
        void* node; Find_Node_By_Dword_Key_JK(&s->Map,&node,&key);
        if(node!=s->Sentinel) { auto* n=static_cast<MapNode*>(node); if(n->Source) { auto* text=n->Source->Text; if(out==text) return reinterpret_cast<std::uintptr_t>(node); return reinterpret_cast<std::uintptr_t>(Assign_Wide_Text_TC(out,text->c_str(),text->Size)); } }
    }
    out->Size=0; const_cast<wchar_t*>(out->c_str())[0]=0; return 0;
}
REIMPL_REPLACE(0x1401cead0,leaf::Copy_Mapped_Wide_Text_UA);
void Resize_Zero_Dwords_UA(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<std::uint32_t>*>(self); auto old=v->size();
    if(count<old) { v->Last=v->First+count; return; }
    if(count>old) { if(count>v->capacity()) { Grow_Zero_Dword_Vector_TB(v,count); return; } auto* last=v->Last; std::memset(last,0,(count-old)*4); v->Last=last+(count-old); }
}
REIMPL_REPLACE(0x1401584e0,leaf::Resize_Zero_Dwords_UA);
std::uint32_t Has_Effect_Categories_UA(void* self,void* source,void* target) {
    if(!Owner_Entity_Field_Check(self,source,target)) return 0;
    Vector<std::uint32_t> values; Collect_Effect_Categories_TT(self,&values,source,target);
    const bool any=values.First!=values.Last;
    if(values.First) game_stl::Deallocate_Bytes(values.First,values.capacity()*4);
    return any;
}
REIMPL_REPLACE(0x1405b20c0,leaf::Has_Effect_Categories_UA);
void Append_Empty_Parallel_Records_UA(void* self) {
    auto* s=static_cast<ParallelOwner*>(self); Triple zero{};
    if(s->Triples.Last==s->Triples.End) Insert_Triple_Vector_TB(&s->Triples,s->Triples.Last,&zero);
    else { s->Triples.Last->X=0; s->Triples.Last->Y=0; ++s->Triples.Last; s->Triples.Last[-1].Z=0; }
    PackedFlag12 flag{};
    if(s->Flags.Last==s->Flags.End) Insert_Flag12_SM(&s->Flags,s->Flags.Last,&flag);
    else { s->Flags.Last->Value=0; s->Flags.Last->Flag=0; ++s->Flags.Last; }
    const std::uint32_t dword=0; Append_Dword_UA(&s->Dwords,&dword);
}
REIMPL_REPLACE(0x1404100b0,leaf::Append_Empty_Parallel_Records_UA);
void* Assign_Gadget_State_UA(void* self,void* source) {
    return engine::graphics::Assign_Texture_Rect(self,source);
}

REIMPL_REPLACE(0x1401cb2a0,leaf::Assign_Gadget_State_UA);
void Resize_Strings_UA(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<String>*>(self); auto old=v->size();
    if(count<old) { auto* end=v->First+count; statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(end),reinterpret_cast<std::uint8_t*>(v->Last)); v->Last=end; }
    else if(count>old) { if(count>v->capacity()) { Grow_String_Vector_ST(v,count); return; } auto* p=v->Last; for(auto n=count-old;n;--n,++p) { p->Pointer=nullptr; p->Size=0; p->Capacity=15; } statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(p),reinterpret_cast<std::uint8_t*>(p)); v->Last=p; }
}
REIMPL_REPLACE(0x140253a40,leaf::Resize_Strings_UA);
void Resize_String_Pairs_UA(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<StringPair>*>(self); auto old=v->size();
    if(count<old) { auto* end=v->First+count; statics::Destroy_Range_Two_Strings<0x20,0,0x40>(reinterpret_cast<std::uint8_t*>(end),reinterpret_cast<std::uint8_t*>(v->Last)); v->Last=end; }
    else if(count>old) { if(count>v->capacity()) { Grow_String_Pairs_TA(v,count); return; } auto* p=v->Last; for(auto n=count-old;n;--n,++p) { p->First.Pointer=nullptr; p->First.Size=0; p->First.Capacity=15; p->Second.Pointer=nullptr; p->Second.Size=0; p->Second.Capacity=15; } statics::Destroy_Range_Two_Strings<0x20,0,0x40>(reinterpret_cast<std::uint8_t*>(p),reinterpret_cast<std::uint8_t*>(p)); v->Last=p; }
}
REIMPL_REPLACE(0x14007cf60,leaf::Resize_String_Pairs_UA);
// Entry implemented by game/net/connection_manager.cpp.

void* Insert_String_Range_UA(void* self,std::uint64_t position,const char* source,std::uint64_t count) {
    auto* s=static_cast<String*>(self); auto old=s->Size;
    if(old<position) { reimpl::original<void(*)()>(0x1400501e0)(); __assume(0); }
    if(s->Capacity-old<count) return Grow_Insert_String_ST(self,count,0,position,source,count);
    s->Size=old+count; auto* data=const_cast<char*>(s->c_str()); auto* dest=data+position; auto prefix=count;
    if(reinterpret_cast<std::uintptr_t>(dest)<reinterpret_cast<std::uintptr_t>(source)+count && reinterpret_cast<std::uintptr_t>(source)<=reinterpret_cast<std::uintptr_t>(data)+old) prefix=source<dest?static_cast<std::uint64_t>(dest-source):0;
    std::memmove(dest+count,dest,old-position+1); std::memmove(dest,source,prefix); std::memmove(dest+prefix,source+prefix+count,count-prefix); return self;
}
REIMPL_REPLACE(0x140320520,leaf::Insert_String_Range_UA);
void* Create_Movement_Coordinator_UA(void* self) {
    auto* s=static_cast<CoordinatorSystem*>(self); void* p;
    if(s->Mode!=1 && s->Mode!=2) return nullptr;
    p=game_stl::Game_New(0xb8);if(!p)return nullptr;
    // Both owned constructors initialize only inline state; publication is the
    // first potentially allocating operation after the raw object allocation.
    // A failed vector growth leaves this empty prefix unpublished.
    try {
        auto id=s->Next++;
        if(s->Mode==1)engine::modes::Construct_Land_Movement_Coordinator(p,id);
        else engine::modes::Construct_Space_Movement_Coordinator(p,id);
        if(s->Items.Last==s->Items.End)Insert_Qword_SV(&s->Items,s->Items.Last,&p);
        else {*s->Items.Last=p;++s->Items.Last;}
        return p;
    }catch(...){game_stl::Game_Delete(p,0xb8);throw;}
}
REIMPL_REPLACE(0x140426010,leaf::Create_Movement_Coordinator_UA);
} // namespace leaf
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct Color { float Values[4]; };
static_assert(sizeof(Color)==16);
struct Blend { std::uint32_t Kind; Color First,Second; };
FIELD(Blend,Kind,0); FIELD(Blend,First,4); FIELD(Blend,Second,0x14);
struct BlendOwner { std::uint8_t Pad[0x3b0]; void** Target; Blend* Colors; float Amount; };
FIELD(BlendOwner,Target,0x3b0); FIELD(BlendOwner,Colors,0x3b8); FIELD(BlendOwner,Amount,0x3c0);
struct NamedRecord112 { std::uint64_t Unknown; WString Name; std::uint8_t Gap[0x20]; Color Bounds; std::uint8_t Tail[0x18]; };
static_assert(sizeof(NamedRecord112)==0x70); FIELD(NamedRecord112,Name,8); FIELD(NamedRecord112,Bounds,0x48);
struct NamedRecords { std::uint8_t Pad[8]; NamedRecord112* Records; std::int32_t Count; };
FIELD(NamedRecords,Records,8); FIELD(NamedRecords,Count,0x10);
struct TooltipRecord { std::uint8_t Bytes[0x34]; };
static_assert(sizeof(TooltipRecord)==0x34);
struct TooltipState { Vector<TooltipRecord> Records; Vector<std::uint32_t> Floats; std::uint32_t Values[5]; std::uint8_t Flag; };
FIELD(TooltipState,Records,0); FIELD(TooltipState,Floats,0x18); FIELD(TooltipState,Values,0x30); FIELD(TooltipState,Flag,0x44);
struct TooltipOwner { std::uint8_t Pad[0x18]; TooltipState State; };
FIELD(TooltipOwner,State,0x18);
// The qword at +0x14 covers Weight and the coordinate pair at +0x18.
#pragma pack(push,4)
struct Cell28 { std::uint64_t A,B; std::uint32_t Enabled,Weight; std::uint16_t X,Y; };
#pragma pack(pop)
static_assert(sizeof(Cell28)==0x1c); FIELD(Cell28,A,0); FIELD(Cell28,B,8); FIELD(Cell28,Enabled,0x10); FIELD(Cell28,Weight,0x14); FIELD(Cell28,X,0x18); FIELD(Cell28,Y,0x1a);
struct CollisionGrid { std::int32_t Width,Height; float CellWidth,CellHeight,HalfWidth,HalfHeight; Cell28* Cells; };
FIELD(CollisionGrid,Width,0); FIELD(CollisionGrid,Height,4); FIELD(CollisionGrid,CellWidth,8); FIELD(CollisionGrid,CellHeight,0xc); FIELD(CollisionGrid,HalfWidth,0x10); FIELD(CollisionGrid,HalfHeight,0x14); FIELD(CollisionGrid,Cells,0x18);
struct LightingEntry { String Name; std::uint8_t Padding[0x178]; };
static_assert(sizeof(LightingEntry)==0x198);
struct LightingOwner { std::uint8_t Pad[0x90]; LightingEntry* Entries; std::int32_t Count; std::uint8_t Gap[4]; std::int32_t Current,Saved; };
FIELD(LightingOwner,Entries,0x90); FIELD(LightingOwner,Count,0x98); FIELD(LightingOwner,Current,0xa0); FIELD(LightingOwner,Saved,0xa4);
struct ConfigRecord { std::uint8_t Pad[0xa0]; std::int32_t Id; std::uint8_t Tail[0x134]; };
static_assert(sizeof(ConfigRecord)==0x1d8); FIELD(ConfigRecord,Id,0xa0);
struct ConfigVector { void* VTable; ConfigRecord* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(ConfigVector,Data,8); FIELD(ConfigVector,Count,0x10); FIELD(ConfigVector,Flags,0x14);
struct CustomImage { void* VTable; std::uint8_t Pad[0x90]; TextureRect Background; Color Tint; std::uint8_t Rectangles[0x18]; TextureRect Image; std::uint8_t DrawText[0xd0]; String Name; WString Text; };
FIELD(CustomImage,Background,0x98); FIELD(CustomImage,Tint,0x128); FIELD(CustomImage,Rectangles,0x138); FIELD(CustomImage,Image,0x150); FIELD(CustomImage,DrawText,0x1e0); FIELD(CustomImage,Name,0x2b0); FIELD(CustomImage,Text,0x2d0);
struct GuiListNode { GuiListNode* Next; GuiListNode* Prev; void* Object; };
FIELD(GuiListNode,Next,0); FIELD(GuiListNode,Prev,8); FIELD(GuiListNode,Object,0x10); static_assert(sizeof(GuiListNode)==0x18);
struct InputObject { std::uint8_t Pad[0x108]; std::uint8_t Always; };
FIELD(InputObject,Always,0x108);
struct InputListOwner { std::uint8_t Pad[0x90]; GuiListNode* Head; std::uint64_t Size; };
FIELD(InputListOwner,Head,0x90); FIELD(InputListOwner,Size,0x98);
struct BitVector { std::uint32_t* First; std::uint64_t Offset; std::uint64_t Capacity; std::uint64_t Size; };
FIELD(BitVector,First,0); FIELD(BitVector,Offset,8); FIELD(BitVector,Size,0x18);
struct ParallelResetOwner { std::uint8_t Pad[0x40]; Vector<void*> Sources; std::uint8_t Gap[0x60]; Vector<std::uint32_t> Dwords; BitVector Bits; Vector<std::uint32_t> Indices; };
FIELD(ParallelResetOwner,Sources,0x40); FIELD(ParallelResetOwner,Dwords,0xb8); FIELD(ParallelResetOwner,Bits,0xd0); FIELD(ParallelResetOwner,Indices,0xf0);
struct BitPosition { std::uint32_t* Word; std::uint64_t Bit; };
static_assert(sizeof(BitPosition)==16);
struct KeyRecord { std::uint32_t Value,Expiration,Hash,Padding; std::uint8_t Key[0x20]; };
static_assert(sizeof(KeyRecord)==0x30); FIELD(KeyRecord,Value,0); FIELD(KeyRecord,Expiration,4); FIELD(KeyRecord,Hash,8); FIELD(KeyRecord,Key,0x10);
struct GoalItem { void** VTable; std::uint8_t Pad[0x20]; void* Target; };
FIELD(GoalItem,VTable,0); FIELD(GoalItem,Target,0x28);
struct GoalOwner { std::uint8_t Pad[0x28]; void* Context; std::uint8_t Gap[0xb0]; Vector<GoalItem*> Items; foundation::IdentityMap Map; };
FIELD(GoalOwner,Context,0x28); FIELD(GoalOwner,Items,0xe0); FIELD(GoalOwner,Map,0xf8);
struct MatchObject { std::uint8_t Pad[0x30]; Reference Ref; std::uint8_t Gap[0x50]; void* Type; };
FIELD(MatchObject,Ref,0x30); FIELD(MatchObject,Type,0x88);
struct MatchNode { MatchNode* Next; MatchNode* Prev; void* Object; Vector<void*> Matches; };
FIELD(MatchNode,Next,0); FIELD(MatchNode,Object,0x10); FIELD(MatchNode,Matches,0x18);
struct MatchList { void* Pad; MatchNode* Head; };
FIELD(MatchList,Head,8);
struct MatchOwner { std::uint8_t Pad[0x40]; MatchList* List; };
FIELD(MatchOwner,List,0x40);
struct PacketSender { std::uint8_t Pad[0x218]; std::uint32_t Sequence,Id; };
FIELD(PacketSender,Sequence,0x218); FIELD(PacketSender,Id,0x21c);
struct SenderRecord { std::uint8_t Pad[0x70]; std::uint8_t Key[6]; std::uint8_t Gap[0x2a]; std::uint32_t Id; };
FIELD(SenderRecord,Key,0x70); FIELD(SenderRecord,Id,0xa0);
struct PacketFields { std::uint8_t Pad[0x78]; std::uint32_t Type; std::uint8_t Gap[4]; std::uint32_t Sequence; };
FIELD(PacketFields,Type,0x78); FIELD(PacketFields,Sequence,0x80);
struct ModelData { std::uint8_t Pad[0x28]; std::uint8_t* Records; };
FIELD(ModelData,Records,0x28);
struct IndexedRef { std::uint32_t Index; std::uint8_t Padding[4]; Reference* Object; };
FIELD(IndexedRef,Index,0); FIELD(IndexedRef,Object,8); static_assert(sizeof(IndexedRef)==16);
struct ModelOwner { std::uint8_t Pad[0xe8]; ModelData* Model; Vector<IndexedRef> Attachments; };
FIELD(ModelOwner,Model,0xe8); FIELD(ModelOwner,Attachments,0xf0);
struct AttachedObject { std::uint8_t Pad[0xb0]; void* Owner; };
FIELD(AttachedObject,Owner,0xb0);
}
namespace leaf {
void Blend_Line_Color_UA(void* self,float amount) {
    auto* s=static_cast<BlendOwner*>(self);
    if(amount!=s->Amount && s->Colors) {
        Color a,b,out;
        auto* first=Scale_And_Clamp_Color_BV(&s->Colors->First,&a,1.0f-amount);
        auto* second=Scale_And_Clamp_Color_BV(&s->Colors->Second,&b,amount);
        Add_Saturated_Color_CK(static_cast<const float*>(second),out.Values,static_cast<const float*>(first));

        if(*s->Target) Set_Quad_SD(*s->Target,&out);
        Reset_And_Seed_Line_Effect_TR(self,s->Colors->Kind!=2 && amount!=1.0f);

    } s->Amount=amount;
}
REIMPL_REPLACE(0x1405c31a0,leaf::Blend_Line_Color_UA);
void* Copy_Indexed_Name_And_Bounds_UA(void* self,void* result,std::int32_t index,void* bounds) {
    auto* s=static_cast<NamedRecords*>(self); auto* out=static_cast<WString*>(result);
    if(index>=0 && index<s->Count) {
        std::memcpy(bounds,&s->Records[index].Bounds,16);
        out->Pointer=nullptr; out->Size=0; out->Capacity=0;
        auto& text=s->Records[index].Name; auto size=text.Size; const auto* data=text.c_str(); std::uint64_t cap=7;
        if(size<8) std::memcpy(out,data,16);
        else { cap=size|7; if(cap>0x7ffffffffffffffeULL) cap=0x7ffffffffffffffeULL; out->Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(out,cap+1)); std::memmove(out->Pointer,data,size*2+2); }
        out->Size=size; out->Capacity=cap;
    } else { out->Pointer=nullptr; out->Size=0; out->Capacity=7; Assign_Wide_Text_TC(out,L"",0); }
    return result;
}
REIMPL_REPLACE(0x140054b50,leaf::Copy_Indexed_Name_And_Bounds_UA);
void Assign_Tooltip_State_UA(void* self,const void* source) {
    auto* s=static_cast<TooltipOwner*>(self); auto* in=static_cast<const TooltipState*>(source); auto& d=s->State;
    if(&d.Records!=&in->Records) Assign_Tooltip_Vector_SY(&d.Records,in->Records.First,in->Records.Last);
    if(&d.Floats!=&in->Floats) { auto* first=in->Floats.First; auto count=in->Floats.size(); if(d.Floats.capacity()<count) Discard_And_Grow_Dwords_ST(&d.Floats,count); auto* target=d.Floats.First; std::memmove(target,first,count*4); d.Floats.Last=target+count; }
    for(int i=0;i<5;++i) d.Values[i]=in->Values[i]; d.Flag=in->Flag;
    Float2_Vector_Resize_Filled(self,static_cast<std::uint32_t>(d.Records.size()));
}
REIMPL_REPLACE(0x1405c5df0,leaf::Assign_Tooltip_State_UA);
void Initialize_Collision_Cells_UA(void* self,std::int32_t width,std::int32_t height,float cellWidth,float cellHeight) {
    auto* s=static_cast<CollisionGrid*>(self); s->CellHeight=cellHeight; s->Width=width; s->Height=height; s->CellWidth=cellWidth;
    s->HalfHeight=cellHeight/2.0f; s->HalfWidth=cellWidth/2.0f; // 0x1408007d4 = 2.0f.
    if(s->Cells) game_stl::Game_Delete(s->Cells,0);
    auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height))));
    auto bytes=count>UINT64_MAX/28?UINT64_MAX:count*28;
    auto* cells=reimpl::call<Cell28*>(0x140769c9c,bytes);
    if(cells) for(std::uint64_t i=0;i<count;++i) { cells[i].A=0; cells[i].B=0; cells[i].Enabled=1; cells[i].Weight=1; cells[i].X=0; cells[i].Y=0; }
    s->Cells=cells;
    if(height>0) { std::uint16_t y=0; do { if(width>0) { std::uint16_t x=0; do { auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(x)+static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(width)); auto& c=s->Cells[index]; c.X=x; ++x; c.Y=y; } while(static_cast<std::int32_t>(x)<width); } ++y; } while(static_cast<std::int32_t>(y)<height); }
    Initialize_Collision_Grid_TG(&engine::modes::Collision_Grid());
}
REIMPL_REPLACE(0x1405116c0,leaf::Initialize_Collision_Cells_UA);
void Select_Cinematic_Lighting_UA(void* self,std::uint8_t enable) {
    auto* s=static_cast<LightingOwner*>(self);
    if(!enable) { if(s->Saved==-1) return; auto index=s->Saved<0?0:s->Saved; s->Current=index<s->Count?index:s->Count-1; Refresh_Light_Directions_LU(self); Apply_Animated_Lighting_SW(self); s->Saved=-1; return; }
    auto count=s->Count;
    for(std::int32_t i=0;i<count;++i) if(std::strcmp(s->Entries[i].Name.c_str(),"Cinematic")==0 && s->Current!=i) { s->Saved=s->Current; auto index=i<0?0:i; s->Current=index<s->Count?index:s->Count-1; Refresh_Light_Directions_LU(self); Apply_Animated_Lighting_SW(self); count=s->Count; }
}
REIMPL_REPLACE(0x1402769a0,leaf::Select_Cinematic_Lighting_UA);
bool Erase_Configuration_UA(void* self,std::int32_t index) {
    auto* s=static_cast<ConfigVector*>(self); if(index<0 || index>=s->Count) return false;
    auto count=s->Count-index-1; auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)+1);
    if(count) { if(s->Flags&0x80000000) std::memmove(s->Data+index,s->Data+next,static_cast<std::int64_t>(count)*0x1d8);
      else if(next<index) { auto src=s->Count-1; auto dst=index-1+count; for(auto n=count;n>0;--n) { Assign_Configuration_TR(s->Data+dst,s->Data+src); --src; --dst; } }
      else for(std::int32_t i=0;i<count;++i) Assign_Configuration_TR(s->Data+index+i,s->Data+next+i); }
    --s->Count; return true;
}
REIMPL_REPLACE(0x1400f50b0,leaf::Erase_Configuration_UA);
void Remove_Global_Configuration_UA(std::int32_t id) {
    auto* s=engine::net::Broadcaster_Field<ConfigVector>(0xe0); std::int32_t index=0;
    if(s->Count<=0) return; for(;index<s->Count;++index) if(s->Data[index].Id==id) break;
    if(index<s->Count) Erase_Configuration_UA(s,index);
}
REIMPL_REPLACE(0x1400ba890,leaf::Remove_Global_Configuration_UA);
void* Delete_Custom_Image_UA(void* self,std::uint32_t flags) {
    return engine::ui::Delete_Custom_Image(self,flags);
}
REIMPL_REPLACE(0x1401e9b40,leaf::Delete_Custom_Image_UA);
void* Delete_Vertical_Scrollbar_UA(void* self,std::uint32_t flags) {return engine::ui::Delete_Vertical_Scrollbar(self,flags);}
REIMPL_REPLACE(0x1401ebe90,leaf::Delete_Vertical_Scrollbar_UA);
std::uint32_t Dispatch_Input_To_List_UA(void* self,std::uint32_t kind,std::int32_t key,const float* point,std::uint32_t value) {
    auto* s=static_cast<InputListOwner*>(self); if(!s->Size) return 0;
    GuiListNode* first=nullptr; GuiListNode* tail=nullptr; std::uint64_t count=0;
    auto* originalHead=s->Head;
    for(auto* n=originalHead->Next;n!=originalHead;n=n->Next) { auto* copy=static_cast<GuiListNode*>(game_stl::Game_New(0x18)); copy->Object=n->Object; if(tail) { tail->Next=copy; copy->Prev=tail; } else first=copy; tail=copy; ++count; }
    auto* head=static_cast<GuiListNode*>(game_stl::Game_New(0x18)); bool handled=false;
    if(!count) { head->Next=head; head->Prev=head; }
    else { head->Next=first; head->Prev=tail; first->Prev=head; tail->Next=head; const auto last=static_cast<std::int32_t>(s->Size)-1; std::int32_t i=0; for(auto* n=head->Next;n!=head;n=n->Next,++i) { if(static_cast<InputObject*>(n->Object)->Always || i==last) if(Dispatch_Window_Input_TG(n->Object,kind,point,key,value)) handled=true; } }
    head->Prev->Next=nullptr; auto* n=head->Next; while(n) { auto* next=n->Next; game_stl::Game_Delete(n,0x18); n=next; } game_stl::Game_Delete(head,0x18); return handled;
}
REIMPL_REPLACE(0x1401c3660,leaf::Dispatch_Input_To_List_UA);
void Reset_Parallel_Tracking_UA(void* self) {
    auto* s=static_cast<ParallelResetOwner*>(self); const auto count=static_cast<std::uint32_t>(s->Sources.size()); const std::uint32_t zero=0; s->Dwords.Last=s->Dwords.First;
    if(!count) { s->Bits.Offset=reinterpret_cast<std::uintptr_t>(s->Bits.First); s->Bits.Size=0; s->Indices.Last=s->Indices.First; return; }
    if(count>s->Dwords.capacity()) Grow_Fill_Dword_Vector_TD(&s->Dwords,count,&zero);
    else s->Dwords.Last=leaf::Fill_Dwords_IK(&s->Dwords,s->Dwords.First,count,&zero);
    s->Bits.Offset=reinterpret_cast<std::uintptr_t>(s->Bits.First); s->Bits.Size=0; BitPosition pos{s->Bits.First,0},result; const std::uint8_t off=0;
    Fill_Bit_Gap_TS(&s->Bits,&result,&pos,count,&off);
    s->Indices.Last=s->Indices.First;
    if(count>s->Indices.capacity()) Grow_Filled_Dwords_ST(&s->Indices,count,&zero);
    else { auto* first=s->Indices.First; std::memset(first,0,static_cast<std::uint64_t>(count)*4); s->Indices.Last=first+count; }
}
REIMPL_REPLACE(0x1403f21e0,leaf::Reset_Parallel_Tracking_UA);
std::uint32_t Set_Keyed_Modifier_UA(void* self,const std::uint32_t* value,const std::int32_t* index,void* key,const char* name,float duration) {
    auto* v=static_cast<Vector<KeyRecord>*>(Tree_Vector_Value_TA(self,index)); if(v->capacity()<16) Rebuild_Key_Vector_KQ(v,16);
    std::uint32_t expiration=0;
    if(duration>0) { auto now=Get_Registry_Value10(); auto rate=Get_Global_Count_As_Float_RV(); expiration=static_cast<std::uint32_t>(static_cast<std::int64_t>(static_cast<double>(rate*duration)+0.5))+static_cast<std::uint32_t>(now); }
    else if(duration==-1.0f) expiration=UINT32_MAX;
    for(auto* p=v->First;p!=v->Last;++p) if(!leaf_h::Record_Key_Not_Equal_Raw(p->Key,key)) { p->Value=*value; p->Expiration=expiration; p->Hash=name?crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0):0; return 1; }
    // Stack record at rsp+0x20..0x5f, key at +0x10, stride 0x30.
    KeyRecord local; local.Value=*value; local.Expiration=expiration; Copy_Object_Key_Record_Entry(local.Key,key);
    local.Hash=name?crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0):0;
    if(v->Last==v->End) Insert_Key_Triple_TE(v,v->Last,&local);
    else { auto* p=v->Last; p->Value=local.Value; p->Expiration=local.Expiration; p->Hash=local.Hash; Copy_Object_Key_Record_Entry(p->Key,local.Key); ++v->Last; }
    Clear_Object_Key_Record(local.Key); return 1;
}
REIMPL_REPLACE(0x1403fe810,leaf::Set_Keyed_Modifier_UA);
std::uint32_t Append_To_Matching_Lists_UA(void* self,void* object) {
    auto* s=static_cast<MatchOwner*>(self); auto* p=static_cast<MatchObject*>(object); std::uint32_t matched=0;
    for(auto* n=s->List->Head->Next;n!=s->List->Head;n=n->Next) if(Resolve_Object_Type_BX(n->Object)==p->Type) {
        Invalidate_Generation_SF(object); void* local=object;
        // Signatures from 0x1404d2c27/3e/5d: embedded reference slots 0/1, rcx only.
        Ref(&p->Ref,0);
        if(n->Matches.Last!=n->Matches.End) { *n->Matches.Last=object; Ref(&p->Ref,0); ++n->Matches.Last; }
        else Insert_Reference_Reallocate_TA(&n->Matches,n->Matches.Last,&local);
        Ref(&p->Ref,1); matched=1;
    } return matched;
}
REIMPL_REPLACE(0x1404d2bd0,leaf::Append_To_Matching_Lists_UA);
void Broadcast_Record_Removal_UA(void* self,void* record) {
    auto* sender=net::Primary_Handler_As<void>(); if(!sender) return;
    auto* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0); if(!packet) return;
    // Signature from call site 0x14033967a: PacketClass::Reset, rcx only.
    Ref(static_cast<Reference*>(packet),0);
    auto* fields=static_cast<PacketFields*>(packet); auto* s=static_cast<PacketSender*>(self); auto* r=static_cast<SenderRecord*>(record);
    fields->Type=1; fields->Sequence=s->Sequence++;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    auto* bits=static_cast<BitStreamClass*>(packet); bits->Write_Bits(s->Id,32); bits->Write_Bits(10,8); bits->Write_Bits(Hash_Six_Byte_Key_RY(r->Key),32); bits->Write_Bits(r->Id,32);
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x140339630,leaf::Broadcast_Record_Removal_UA);
void Attach_Indexed_Object_UA(void* self,void* object,std::int32_t index) {
    if(!object) return; auto* s=static_cast<ModelOwner*>(self); auto* p=static_cast<Reference*>(object);
    // Invalidate before slot 11 records the transform for the new attachment.
    engine::graphics::Invalidate_Renderable_Motion(object);
    // Signature from 0x14012d7b6: rcx receiver, rdx record, r8d original index.
    reinterpret_cast<void(*)(void*,void*,std::int32_t)>(p->VTable[11])(p,s->Model->Records+static_cast<std::int64_t>(index)*0x30,index);
    Ref(p,0); static_cast<AttachedObject*>(object)->Owner=self; IndexedRef local; local.Index=index; local.Object=p;
    if(s->Attachments.Last==s->Attachments.End) Insert_Indexed_Reference_Reallocate_TD(&s->Attachments,s->Attachments.Last,&local);
    else { s->Attachments.Last->Index=index; s->Attachments.Last->Object=p; Ref(p,0); ++s->Attachments.Last; }
    engine::graphics::collision_children::Changed(self);
    alHModel_Update_Bounds_PH(self); auto* owner=engine::graphics::Find_Renderable_Scene_As<>(self);
    // Signature from 0x14012d82e: rcx receiver, rdx chain owner; r8 vtable scratch.
    if(owner) reinterpret_cast<void(*)(void*,void*)>(p->VTable[13])(p,owner);
    Ref(p,1);
}
REIMPL_REPLACE(0x14012d770,leaf::Attach_Indexed_Object_UA);
} // namespace leaf
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cmath>
namespace {
struct RenderMember { std::uint8_t Bytes[0x40]; };
struct IMEOwner { std::uint8_t Pad[0x240]; RenderMember Main; std::uint8_t Gap[0x58]; RenderMember D8,Middle,Next,Last; };
FIELD(IMEOwner,Main,0x240); FIELD(IMEOwner,D8,0x2d8); FIELD(IMEOwner,Middle,0x318); FIELD(IMEOwner,Next,0x358); FIELD(IMEOwner,Last,0x398);
struct ContextHolder { std::uint8_t Pad[0x28]; void* Context; };
FIELD(ContextHolder,Context,0x28);
struct NestedContext { std::uint8_t Pad[0x28]; void* Owner; };
FIELD(NestedContext,Owner,0x28);
struct FractionData { std::uint8_t Pad[0x190]; std::uint8_t List[0x10]; };
FIELD(FractionData,List,0x190);
struct FractionHolder { std::uint8_t Pad[0x40]; FractionData* Data; };
FIELD(FractionHolder,Data,0x40);
struct InterfaceEntry { void* Object; std::uint8_t Active,Kind,Retain,Padding; std::int32_t Id; std::uint8_t Gap[0x18]; std::uint8_t Visible; std::uint8_t Tail[0x3f]; };
static_assert(sizeof(InterfaceEntry)==0x68); FIELD(InterfaceEntry,Active,8); FIELD(InterfaceEntry,Kind,9); FIELD(InterfaceEntry,Retain,10); FIELD(InterfaceEntry,Id,12); FIELD(InterfaceEntry,Visible,0x28);
struct InterfaceMatrixHolder { std::uint8_t Pad[0x40]; void* Camera; };
FIELD(InterfaceMatrixHolder,Camera,0x40);
struct InterfaceOwner { std::uint8_t Pad[0xfc8]; Reference* Renderer; InterfaceMatrixHolder* Matrix; std::uint8_t Gap[0x1144]; std::int32_t Current; std::uint8_t Gap2[0x168]; InterfaceEntry Entries[10]; std::uint8_t Enabled,Disabled; };
FIELD(InterfaceOwner,Renderer,0xfc8); FIELD(InterfaceOwner,Matrix,0xfd0); FIELD(InterfaceOwner,Current,0x211c); FIELD(InterfaceOwner,Entries,0x2288); FIELD(InterfaceOwner,Enabled,0x2698); FIELD(InterfaceOwner,Disabled,0x2699);
struct SfxType { std::uint8_t Pad[0xf8]; String Name; };
FIELD(SfxType,Name,0xf8);
struct SfxObject { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Gap[0x244]; SfxType* Type; };
FIELD(SfxObject,Id,0x50); FIELD(SfxObject,Type,0x298);
// BaseComponentClass, RTTI 0x140863230; constructor stores below establish layout.
struct ComponentOwner { std::uint8_t Pad[0x358]; Color Tint; std::uint8_t Gap[0x4c]; std::uint32_t Layer; std::uint8_t Gap2[0x28]; std::uint8_t Flags; };
FIELD(ComponentOwner,Tint,0x358); FIELD(ComponentOwner,Layer,0x3b4); FIELD(ComponentOwner,Flags,0x3e0);
struct Component { void* VTable; std::uint64_t Links[7]; std::uint32_t Count; std::uint8_t Gap[4]; std::uint64_t Values[5]; Color Tint; ComponentOwner* Owner; std::uint64_t A,B,C; std::int32_t Index,Kind; std::uint64_t Mask,Handle; std::int32_t Pending; std::uint32_t Layer; std::uint8_t Flags; };
FIELD(Component,Links,8); FIELD(Component,Count,0x40); FIELD(Component,Values,0x48); FIELD(Component,Tint,0x70); FIELD(Component,Owner,0x80); FIELD(Component,A,0x88); FIELD(Component,B,0x90); FIELD(Component,C,0x98); FIELD(Component,Index,0xa0); FIELD(Component,Kind,0xa4); FIELD(Component,Mask,0xa8); FIELD(Component,Handle,0xb0); FIELD(Component,Pending,0xb8); FIELD(Component,Layer,0xbc); FIELD(Component,Flags,0xc0);
#pragma pack(push,4)
struct Listbox { void* VTable; std::uint8_t Pad[0x90]; std::uint64_t State; std::uint32_t Index; std::uint8_t Gap[4]; Vector<void*> Items; std::uint16_t FlagC0; std::uint8_t Gap1[2]; std::int32_t Selection; std::uint16_t FlagC8; std::uint8_t Gap2[6]; std::uint64_t D0,D8; std::uint8_t E0; std::uint8_t Gap3[3]; std::uint64_t E4; std::uint8_t Gap4[4]; Vector<void*> References; std::uint8_t DrawA[0x40],DrawB[0x40]; std::uint8_t Gap5[8]; std::uint8_t Flag190; std::uint8_t Gap6[3]; std::uint64_t Value194; std::uint32_t Value19c; std::uint16_t Flag1a0; std::uint8_t Gap7[6]; std::uint8_t Flag1a8; std::uint8_t Gap8[3]; float Load; game_stl::List List; Vector<void*> Buckets; std::uint64_t Mask,BucketCount; };
#pragma pack(pop)
FIELD(Listbox,State,0x98); FIELD(Listbox,Index,0xa0); FIELD(Listbox,Items,0xa8); FIELD(Listbox,FlagC0,0xc0); FIELD(Listbox,Selection,0xc4); FIELD(Listbox,FlagC8,0xc8); FIELD(Listbox,D0,0xd0); FIELD(Listbox,D8,0xd8); FIELD(Listbox,E0,0xe0); FIELD(Listbox,E4,0xe4); FIELD(Listbox,References,0xf0); FIELD(Listbox,DrawA,0x108); FIELD(Listbox,DrawB,0x148); FIELD(Listbox,Flag190,0x190); FIELD(Listbox,Value194,0x194); FIELD(Listbox,Value19c,0x19c); FIELD(Listbox,Flag1a0,0x1a0); FIELD(Listbox,Flag1a8,0x1a8); FIELD(Listbox,Load,0x1ac); FIELD(Listbox,List,0x1b0); FIELD(Listbox,Buckets,0x1c0); FIELD(Listbox,Mask,0x1d8); FIELD(Listbox,BucketCount,0x1e0);
struct Record104 { std::uint32_t Values[23]; std::uint8_t Flags[8]; std::uint8_t Padding[4]; };
static_assert(sizeof(Record104)==0x68); FIELD(Record104,Values,0); FIELD(Record104,Flags,0x5c);
struct Record104Owner { std::uint8_t Pad[0xe8]; Vector<Record104> Records; };
FIELD(Record104Owner,Records,0xe8);
struct PerceptionGridEntry { void* VTable; std::uint64_t A,B; std::int32_t Index; float Value; std::uint64_t C,D; std::uint32_t Flags; float Scale; std::int32_t Last; std::uint8_t Pad[4]; Vector<std::int32_t> Weights; Vector<std::uint64_t> Objects; Vector<Triple> Positions; Vector<std::int32_t> Scales; Vector<std::int32_t> Indices; };
FIELD(PerceptionGridEntry,A,8); FIELD(PerceptionGridEntry,B,0x10); FIELD(PerceptionGridEntry,Index,0x18); FIELD(PerceptionGridEntry,Value,0x1c); FIELD(PerceptionGridEntry,C,0x20); FIELD(PerceptionGridEntry,D,0x28); FIELD(PerceptionGridEntry,Flags,0x30); FIELD(PerceptionGridEntry,Scale,0x34); FIELD(PerceptionGridEntry,Last,0x38); FIELD(PerceptionGridEntry,Weights,0x40); FIELD(PerceptionGridEntry,Objects,0x58); FIELD(PerceptionGridEntry,Positions,0x70); FIELD(PerceptionGridEntry,Scales,0x88); FIELD(PerceptionGridEntry,Indices,0xa0);
std::uint64_t TableCount() { return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3))); }
}
namespace leaf {
void Reattach_IME_Render_Members_UA(void* self) {engine::ui::Reattach_IME_Editbox(self);}

REIMPL_REPLACE(0x1401f3b80,leaf::Reattach_IME_Render_Members_UA);
void* Reset_Goal_And_Fractions_UA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    Reset_Goal_Schedule_SO(self,pass_rdx,pass_r8,pass_r9); auto* s=static_cast<ContextHolder*>(self); auto* child=Find_Global_Child_SF(s->Context);
    auto* player=static_cast<Reference*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),child));
    // Signature from call site 0x1406b8811: rcx only, rdx vtable scratch, eax return.
    if(player && reinterpret_cast<std::int32_t(*)(void*)>(player->VTable[28])(player)==0) { auto* entry=static_cast<FractionHolder*>(Find_Current_Global_Child_ST(static_cast<NestedContext*>(s->Context)->Owner,0)); if(entry) return Consume_List_Fractions_KM(entry->Data->List); }
    return nullptr;
}
REIMPL_REPLACE(0x1406b87e0,leaf::Reset_Goal_And_Fractions_UA);
void Update_Interface_Entries_UA(void* self,std::uint8_t kind) {
    auto* s=static_cast<InterfaceOwner*>(self); if(s->Disabled || engine::graphics::Reduced_Graphics()) return;
    if(s->Enabled==1) for(auto& item:s->Entries) if(item.Active) {
        if((kind?item.Kind==0:item.Kind!=0) && s->Current==item.Id) { Position_Interface_Object_ST(self,&item); continue; }
        Set_Flag_Pair(item.Object,1); if(item.Id!=s->Current && !item.Retain) { item.Active=0; item.Visible=0; }
    }
    if(s->Renderer) { Apply_Camera_Range_TD(s->Matrix->Camera); std::uint32_t identity[12]; std::memcpy(identity,engine::math::Identity_Affine_Data<0>(),48); Set_Matrix_And_Enable_SQ(identity);
        // Signature from call site 0x1403024bd: rcx renderer, edx=0, no return read.
        reinterpret_cast<void(*)(void*,std::uint32_t)>(s->Renderer->VTable[10])(s->Renderer,0); }
    for(auto& item:s->Entries) if(item.Active) Set_Flag_Pair(item.Object,0);
}
REIMPL_REPLACE(0x1403023b0,leaf::Update_Interface_Entries_UA);
void Remove_Object_Sfx_UA(void* self,void* object) {
 audio::Remove_Object_SFX(*static_cast<audio::SoundManagerStorage*>(self),object,audio::Primary_Audio(),
  [](const audio::ActiveSFX& record,std::int32_t index,void* attached){
   auto* o=static_cast<SfxObject*>(attached);
   Debug_Printf("Object %p: Killing active (index %d) SFX event %s attached to object %s (ID %d)\012",attached,index,reinterpret_cast<const String*>(record.Definition)->c_str(),o->Type->Name.c_str(),o->Id);
  });
}
REIMPL_REPLACE(0x1402d4250,leaf::Remove_Object_Sfx_UA);
void* Construct_Base_Component_UA(void* self,void* owner) {
    auto* s=static_cast<Component*>(self); engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Base); for(auto& v:s->Links) v=0; s->Count=0; Float4_Set_One(s->Tint.Values);
    s->Flags=(s->Flags&0xe0)|0x20; s->A=0; s->B=0; s->C=0; s->Index=-1; s->Kind=9; s->Mask=0x3c6; s->Handle=0; s->Pending=-1; s->Owner=static_cast<ComponentOwner*>(owner);
    Associate_Named_Gadget_TS(engine::ui::Command_Bar(),self); auto* o=s->Owner; std::uint32_t layer=0;
    if(o) { s->Flags=(s->Flags&~2)|((o->Flags>>5)*2&2); s->Flags=(s->Flags&~4)|((o->Flags>>7)<<2); if(reinterpret_cast<std::uintptr_t>(o)+0x358) s->Tint=o->Tint; else { leaf_f::Float4_From_Byte_Args(s->Tint.Values,255,255,255,255); o=s->Owner; } }
    else { s->Flags=(s->Flags|2)&~4; leaf_f::Float4_From_Byte_Args(s->Tint.Values,255,255,255,255); o=s->Owner; }
    if(o) layer=o->Layer; s->Layer=layer; for(auto& v:s->Values) v=0; return self;
}
REIMPL_REPLACE(0x140348350,leaf::Construct_Base_Component_UA);
void* Construct_Listbox_UA(void* self) {return engine::ui::Construct_Listbox(self);}
REIMPL_REPLACE(0x1401cad80,leaf::Construct_Listbox_UA);
void Prepend_Record104_UA(void* self,const void* value) {
    auto& v=static_cast<Record104Owner*>(self)->Records; auto* end=v.Last; auto* first=v.First;
    if(end==v.End) Insert_Record104_SW(&v,first,value);
    else if(first==end) { Copy_Record_64_JR(end,value); ++v.Last; }
    else { Record104 local; Copy_Record_64_JR(&local,value); Copy_Record_64_JR(end,end-1); ++v.Last; for(auto* dest=end-1;dest!=first;--dest) std::memcpy(dest,dest-1,100); Copy_Record_64_JR(first,&local); }
}
REIMPL_REPLACE(0x1404205b0,leaf::Prepend_Record104_UA);

void Rebuild_Goal_Target_Map_UA(void* self) {
    auto* s=static_cast<GoalOwner*>(self); Apply_Pending_Player_Names_TV(self); auto* player=static_cast<Reference*>(Find_Global_Child_SF(s->Context));
    // Signatures from 0x1406b95ab (rcx, eax), 0x1406b960c (rcx, rax),
    // 0x1406b9623 (rcx, rdx output string); no other defined argument registers.
    if(!player || reinterpret_cast<std::int32_t(*)(void*)>(player->VTable[28])(player)!=1) return;
    foundation::clear_identity_map(&s->Map);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Items.size());++i) { auto* item=s->Items.First[i]; if(reinterpret_cast<void*(*)(void*)>(item->VTable[6])(item)) continue;
        String name; auto* text=reinterpret_cast<void*(*)(void*,void*)>(item->VTable[10])(item,&name);
        auto* target=reimpl::original<void*(*)(void*,const void*)>(0x1403b7b60)(player,text); if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        if(target) { foundation::IdentityInsertResult result; auto* out=static_cast<foundation::IdentityInsertResult*>(Insert_Identity_Zero_QP(&s->Map,&result,&target)); out->node->value=reinterpret_cast<std::uint64_t>(item); item->Target=target; }
    }
}
REIMPL_REPLACE(0x1406b9580,leaf::Rebuild_Goal_Target_Map_UA);
} // namespace leaf
#include <windows.h>
#include <cstdarg>
#include "game/io/file_class.hpp"
#include "game/mega/mega_file.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
namespace {
struct StoryNode { StoryNode* Left; StoryNode* Parent; StoryNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Hash; };
FIELD(StoryNode,Left,0); FIELD(StoryNode,Parent,8); FIELD(StoryNode,Right,0x10); FIELD(StoryNode,Nil,0x19); FIELD(StoryNode,Hash,0x20);
struct StoryScript { String Name; Vector<void*> Lines; };
FIELD(StoryScript,Name,0); FIELD(StoryScript,Lines,0x20); static_assert(sizeof(StoryScript)==0x38);
struct ArchiveMount { String Name; std::int32_t Id; std::uint8_t Pad[4]; std::uint8_t Archive[0x118]; std::uint32_t Flags; };
FIELD(ArchiveMount,Name,0); FIELD(ArchiveMount,Id,0x20); FIELD(ArchiveMount,Archive,0x28); FIELD(ArchiveMount,Flags,0x140);
struct ArchiveManager { game_stl::List Mounts; std::uint8_t Pad[0x10]; std::uint32_t Next; std::uint8_t Gap[4]; HANDLE Mutex; const char* Owner; };
FIELD(ArchiveManager,Mounts,0); FIELD(ArchiveManager,Next,0x20); FIELD(ArchiveManager,Mutex,0x28); FIELD(ArchiveManager,Owner,0x30);
}
namespace leaf {
std::uint32_t Format_String_UA(void* self,const char* format,...) {
    if(!format) return 0; char buffer[65536]; va_list args; va_start(args,format);
    const auto options=*(&foundation::formatting::Printf_Options());
    auto result=foundation::formatting::Narrow(options|1,buffer,std::uint64_t{65536},format,static_cast<void*>(nullptr),args); va_end(args);
    if(result<0) result=-1; if(result>0) Assign_String_TA(self,buffer,static_cast<std::uint64_t>(result));
    else if(result==-1) { auto* failure="String_Printf -- Failed!"; Assign_String_TA(self,failure,std::strlen(failure)); }
    return static_cast<std::uint32_t>(static_cast<String*>(self)->Size);
}
REIMPL_REPLACE(0x140200cd0,leaf::Format_String_UA);
void Add_Lua_Search_Directory_UA(const char* directory) {
    auto length=std::strlen(directory); engine::lua::Path_Text name_guard; auto& name=name_guard.Value; Assign_String_TA(&name,directory,length);
    const auto last=directory[static_cast<std::int32_t>(length)-1];
    if(last!='/' && last!='\\') { String slash; slash.Pointer=nullptr; slash.Size=1; slash.Capacity=15; slash.Buffer[0]='/'; slash.Buffer[1]=0;
        if(name.Capacity-name.Size<1) { Grow_String_Append_SW(&name,1,0,&slash,1); if(slash.Capacity>=16) game_stl::Deallocate_Bytes(slash.Pointer,slash.Capacity+1); }
        else { auto* p=const_cast<char*>(name.c_str()); auto n=name.Size++; p[n]='/'; p[n+1]=0; }
    }
    auto* v=(&engine::lua::Search_Directories()); auto* first=v->First; auto* lastEntry=v->Last; bool exists=false;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(lastEntry-first);++i) if(first[i].Size==name.Size && std::memcmp(first[i].c_str(),name.c_str(),name.Size)==0) { exists=true; break; }
    if(!exists) { if(lastEntry==v->End) Insert_String_Copy_Reallocate_TD(v,lastEntry,&name); else { Copy_String_Construct(lastEntry,&name); ++v->Last; } Refresh_Lua_Search_Path_TS(); }
}
REIMPL_REPLACE(0x140242cd0,leaf::Add_Lua_Search_Directory_UA);
std::uint32_t Load_Story_Dialog_UA(const char* name,char* supplied) {
    return engine::story::Load_Dialog(name,supplied);
}

REIMPL_REPLACE(0x14047d9c0,leaf::Load_Story_Dialog_UA);
void* Build_User_Data_Path_UA(void* result,const char* relative) {
    if(engine::development::Current().Enabled){
        auto path=engine::development::Current().Root/"userdata";
        if(relative&&*relative){const std::filesystem::path suffix(relative);if(suffix.is_absolute()||suffix.has_root_name())throw std::invalid_argument("Absolute user-data suffix");path/=suffix;}
        path=path.lexically_normal();if(!engine::development::Within(path,engine::development::Current().Root/"userdata"))throw std::invalid_argument("User-data traversal");
        std::filesystem::create_directories(path);String local{};local.Size=0;local.Capacity=15;const auto text=path.string();Assign_String_TA(&local,text.c_str(),text.size());std::memcpy(result,&local,sizeof local);return result;
    }
    String local; local.Pointer=nullptr; local.Size=0; local.Capacity=15; const auto* initial=relative?relative:reimpl::at<const char>(0x1407ff8a8); Assign_String_TA(&local,initial,std::strlen(initial));
    char path[272]; path[0]=0;
    if(*reimpl::at<std::uint8_t>(0x140a10ac8)) {
        OSVERSIONINFOA version{}; version.dwOSVersionInfoSize=0x94;
        using KnownFolder=HRESULT(*)(const GUID*,DWORD,HANDLE,wchar_t**);
        if((*reimpl::at<BOOL(WINAPI*)(OSVERSIONINFOA*)>(reimpl::Import::KERNEL32_GetVersionExA))(&version) && version.dwMajorVersion>=6) {
            auto fn=*reimpl::at<KnownFolder>(0x140a61a78);
            if(!fn) { auto module=(*reimpl::at<HMODULE(WINAPI*)(const char*)>(reimpl::Import::KERNEL32_LoadLibraryA))(reimpl::at<const char>(0x1408029d0)); *reimpl::at<HMODULE>(0x140a61a70)=module;
                if(module) { auto proc=(*reimpl::at<FARPROC(WINAPI*)(HMODULE,const char*)>(reimpl::Import::KERNEL32_GetProcAddress))(module,reimpl::at<const char>(0x1408029e0)); fn=*reimpl::at<KnownFolder>(0x140a61a78); if(proc) fn=reinterpret_cast<KnownFolder>(proc); *reimpl::at<KnownFolder>(0x140a61a78)=fn; } else fn=*reimpl::at<KnownFolder>(0x140a61a78); }
            // Signature from 0x1400573c3, confirmed SHGetKnownFolderPath export:
            // rcx GUID, edx flags=0, r8 token=0, r9 wide-path output; HRESULT eax.
            wchar_t* wide;
            if(fn && fn(reimpl::at<const GUID>(0x1408026a8),0,nullptr,&wide)>=0) { String converted; Construct_Utf8_From_Wide_BV(&converted,wide); std::strcpy(path,converted.c_str()); (*reimpl::at<void(WINAPI*)(void*)>(reimpl::Import::ole32_CoTaskMemFree))(wide); if(converted.Capacity>=16) game_stl::Deallocate_Bytes(converted.Pointer,converted.Capacity+1); }
        }
        using Folder=HRESULT(WINAPI*)(HWND,int,HANDLE,DWORD,char*); using Append=BOOL(WINAPI*)(char*,const char*);
        if((path[0] || (*reimpl::at<Folder>(reimpl::Import::SHELL32_SHGetFolderPathA))(nullptr,0x1a,nullptr,0,path)>=0) && (*reimpl::at<Append>(reimpl::Import::SHLWAPI_PathAppendA))(path,reimpl::at<const char>(0x1408029f8)) && (!relative || (*reimpl::at<Append>(reimpl::Import::SHLWAPI_PathAppendA))(path,relative))) {
            auto len=std::strlen(path); if(path[len-1]=='\\' || path[len-1]=='/') path[len-1]=0; Assign_String_TA(&local,path,std::strlen(path));
        }
    }
    std::memcpy(result,&local,sizeof(local)); return result;
}
REIMPL_REPLACE(0x140057290,leaf::Build_User_Data_Path_UA);
// Native implementation in game/io/archive_manager.cpp.
} // namespace leaf
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
namespace {
struct SteeringType { std::uint8_t Pad[0x15c]; float Radius; }; FIELD(SteeringType,Radius,0x15c);
struct SteeringObject { std::uint8_t Pad[0x84]; float Position[3]; std::uint8_t Gap[0x18]; SteeringType* Type; }; FIELD(SteeringObject,Position,0x84); FIELD(SteeringObject,Type,0xa8);
struct SteeringOwner { std::uint8_t Pad[0x28]; SteeringObject* Object; }; FIELD(SteeringOwner,Object,0x28);
struct SteeringPath { std::uint8_t Pad[0x18]; std::uint8_t Entries[0x18]; std::uint8_t Gap[0x3d]; std::uint8_t Active; }; FIELD(SteeringPath,Entries,0x18); FIELD(SteeringPath,Active,0x6d);
float SteeringLength(const float* v,bool yfirst) { return foundation::Square_Root(yfirst?(v[1]*v[1]+v[0]*v[0])+v[2]*v[2]:(v[0]*v[0]+v[1]*v[1])+v[2]*v[2]); }
void NormalizeSteering(float* v) { const float n=SteeringLength(v,true); if(n>0.0f) { const float f=1.0f/n; for(int i=0;i<3;++i) v[i]*=f; } }
}
namespace leaf {
void Compute_Path_Heading_UA(void* self,void* path,std::uint32_t index,const float* point,std::uint8_t obstacle,std::uint8_t force,float* result,float* steering) {
 auto* s=static_cast<SteeringOwner*>(self); auto* p=static_cast<SteeringPath*>(path); steering[0]=steering[1]=steering[2]=0.0f;
 auto position=[&]() { std::memcpy(result,s->Object->Position,12); };
 float temporary[16]; float zero[3]={}; float direction[3]={};
 if(!p) { position(); return; }
 if(!force) {
  if(!p->Active) { position(); return; }
  if(reimpl::original<bool(*)(void*)>(0x1405c5910)(path)) {
   std::memcpy(direction,Vector52_Last_Tail_Or_Global(p->Entries),12);
   if(direction[0]==0.0f && direction[1]==0.0f && direction[2]==0.0f) position();
   else std::memcpy(result,Direction_To_Euler_BV(temporary,zero,direction),12);
   return;
  }
 }
 if(!Get_Path_Segment_Delta(path,index,direction)) { if(!force) position(); else { const std::uint32_t bits[3]={0x5d5e0b6b,0x5d5e0b6b,0x5d5e0b6b}; std::memcpy(result,bits,12); } return; }
 direction[2]=0.0f; NormalizeSteering(direction);
 if(obstacle) {
  auto* receiver=*engine::modes::Manager_Field<Reference*,0x38>();
  // Signature from call site 0x14063978c: rcx receiver, rax result; slot 70.
  auto* manager=reinterpret_cast<void*(*)(void*)>(receiver->VTable[70])(receiver);
  if(manager) std::memcpy(steering,Compute_Obstacle_Steering_TR(manager,temporary,direction,s->Object),12);
 }
 if(SteeringLength(steering,false)>1.0f) normalize_constraint_vector(steering);
 NormalizeSteering(direction); float correction[3]={};
 if(force) std::memcpy(correction,Path_Lateral_Correction_MD(self,temporary,path,index,point),12);
 else if(s->Object->Type) { const float radius=s->Object->Type->Radius; correction[0]=radius*-direction[1]; correction[1]=radius*direction[0]; correction[2]=radius*0.0f; }
 const float factor=1.0f-SteeringLength(steering,false); for(int i=0;i<3;++i) direction[i]+=factor*correction[i];
 NormalizeSteering(direction); std::memcpy(result,Direction_To_Euler_BV(temporary,zero,direction),12);
}
REIMPL_REPLACE(0x140639550,leaf::Compute_Path_Heading_UA);
// Native implementation in game/net/nat_utility.cpp.
}
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
namespace {
struct BlendSettings { std::uint8_t Pad[8]; std::int32_t Target; float Blend; }; FIELD(BlendSettings,Target,8); FIELD(BlendSettings,Blend,12);
struct ColorFaction { std::uint8_t Pad[0x108]; std::uint8_t Special; }; FIELD(ColorFaction,Special,0x108);
struct ColorPlayer { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Gap[0x18]; ColorFaction* Faction; }; FIELD(ColorPlayer,Id,0x4c); FIELD(ColorPlayer,Faction,0x68);
struct ColorType { std::uint8_t Pad[0x27]; std::uint8_t Custom; }; FIELD(ColorType,Custom,0x27);
struct ColorObject { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Gap[0x184]; BlendSettings* Settings; std::uint8_t Gap2[0xb0]; ColorType* Type; }; FIELD(ColorObject,Owner,0x58); FIELD(ColorObject,Settings,0x1e0); FIELD(ColorObject,Type,0x298);
struct ColorOwner { std::uint8_t Pad[0x28]; ColorObject* Object; }; FIELD(ColorOwner,Object,0x28);
}
namespace leaf {
void* Compute_Owner_Color_UA(void* self,float* output) {
 auto* s=static_cast<ColorOwner*>(self); auto* settings=s->Object->Settings;
 if(!settings) { Float4_Set_One(output); return output; }
 if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>()),s->Object,1)) {
  auto* entry=First_Element_With_Flag_108((&engine::factions::Primary()));
  if(entry) Copy_Float4(output,static_cast<const float*>(Select_Field_By_Current(entry,0)));
  else engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(output,100,100,100,255);
  return output;
 }
 float color[4]; Float4_Set_One(color);
 auto lookup=[](std::int32_t id) { return static_cast<ColorPlayer*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id)); };
 auto tactical=[]() { return Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()); };
 auto* player=lookup(s->Object->Owner);
 auto copy=[](float* out,void* source) { std::memcpy(out,source,16); };
 if(settings->Target==-1 || settings->Target==player->Id) {
  void* source;
  if(!tactical() || player->Faction->Special) {
   if(!player->Faction->Special && s->Object->Type->Custom) source=Select_Object_Color_TD(s->Object,nullptr);
   else source=Select_Field_By_Current(player->Faction,0);
  } else if(!s->Object->Type->Custom) source=Lookup_Owner_Table_Element_SE(player);
  else source=Select_Object_Color_TD(s->Object,nullptr);
  copy(color,source);
 } else {
  auto* second=lookup(settings->Target); float a[4],b[4];
  Copy_Float4(a,static_cast<const float*>(Select_Field_By_Current(player->Faction,0))); Copy_Float4(b,static_cast<const float*>(Select_Field_By_Current(second->Faction,0)));
  if(tactical() && !player->Faction->Special && !second->Faction->Special && s->Object->Type->Custom) { copy(a,Select_Object_Color_TD(s->Object,nullptr)); copy(b,Select_Object_Color_TD(s->Object,second)); }
  if(tactical()) {
   if(!player->Faction->Special) copy(a,s->Object->Type->Custom?Select_Object_Color_TD(s->Object,player):Lookup_Owner_Table_Element_SE(player));
   if(!second->Faction->Special) copy(b,s->Object->Type->Custom?Select_Object_Color_TD(s->Object,second):Lookup_Owner_Table_Element_SE(second));
  }
  for(int i=0;i<4;++i) color[i]=(b[i]-a[i])*settings->Blend+a[i];

 }
 Copy_Float4(output,color);  return output;
}
REIMPL_REPLACE(0x1405013b0,leaf::Compute_Owner_Color_UA);
}
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
// alHModel: copy constructor 0x14012b330; vtables confirmed by RTTI.
struct ModelAttachment { std::uint32_t Index,Padding; Reference* Object; }; FIELD(ModelAttachment,Index,0); FIELD(ModelAttachment,Object,8);
struct ModelCloneObject { void** VTable; std::uint8_t Pad[0xa8]; void* Owner; }; FIELD(ModelCloneObject,Owner,0xb0);
struct ModelCopy { void* VTable; std::uint8_t Pad8[8]; void* VTable10; std::uint8_t Pad18[8]; void* VTable20; std::uint8_t Pad28[8]; std::uint8_t Flags; std::uint8_t Base[0x97]; String Name; void* Mesh; Vector<ModelAttachment> Attachments; std::uint32_t Transform[12]; std::uint8_t Gap138[4]; std::uint32_t Bounds[4]; std::uint8_t Gap14c[4]; void* Pointer150; std::uint32_t Values[6]; std::uint32_t Value170; std::uint8_t Gap174[4]; void* Pointer178; std::uint32_t Value180; std::uint8_t Gap184[4]; void* Pointer188; void* Pointer190; std::uint8_t Enabled; std::uint8_t Gap199[3]; float Scale[2]; std::uint32_t Value1a4; std::int32_t Sentinel; std::uint8_t Gap1ac[4]; void* ListVTable; void* ListNext; void* ListPrev; std::uint64_t ListCount,ListValue,ListTail; std::uint32_t Value1e0,Value1e4,Value1e8; std::uint8_t Gap1ec[4]; void* Pointer1f0; };
FIELD(ModelCopy,VTable,0); FIELD(ModelCopy,VTable10,0x10); FIELD(ModelCopy,VTable20,0x20); FIELD(ModelCopy,Flags,0x30); FIELD(ModelCopy,Name,0xc8); FIELD(ModelCopy,Mesh,0xe8); FIELD(ModelCopy,Attachments,0xf0); FIELD(ModelCopy,Transform,0x108); FIELD(ModelCopy,Bounds,0x13c); FIELD(ModelCopy,Pointer150,0x150); FIELD(ModelCopy,Values,0x158); FIELD(ModelCopy,Value170,0x170); FIELD(ModelCopy,Pointer178,0x178); FIELD(ModelCopy,Value180,0x180); FIELD(ModelCopy,Pointer188,0x188); FIELD(ModelCopy,Pointer190,0x190); FIELD(ModelCopy,Enabled,0x198); FIELD(ModelCopy,Scale,0x19c); FIELD(ModelCopy,Value1a4,0x1a4); FIELD(ModelCopy,Sentinel,0x1a8); FIELD(ModelCopy,ListVTable,0x1b0); FIELD(ModelCopy,ListNext,0x1b8); FIELD(ModelCopy,ListPrev,0x1c0); FIELD(ModelCopy,ListCount,0x1c8); FIELD(ModelCopy,ListValue,0x1d0); FIELD(ModelCopy,ListTail,0x1d8); FIELD(ModelCopy,Value1e0,0x1e0); FIELD(ModelCopy,Value1e4,0x1e4); FIELD(ModelCopy,Value1e8,0x1e8); FIELD(ModelCopy,Pointer1f0,0x1f0);
}
namespace leaf {
void* Copy_Construct_Model_UA(void* self,const void* source) {return engine::graphics::Copy_Hierarchy(self,source);}

}
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
namespace {
struct GoalPlayer { std::uint8_t Pad[0x478]; std::int32_t Evaluator; }; FIELD(GoalPlayer,Evaluator,0x478);
struct GoalEnvironment { std::uint8_t Pad[0x28]; GoalPlayer* Player; void* Goals; }; FIELD(GoalEnvironment,Player,0x28); FIELD(GoalEnvironment,Goals,0x30);
struct GoalGenerationOwner { std::uint8_t Pad[0x28]; GoalEnvironment* Environment; std::uint8_t Gap[8]; Reference* Perception; std::uint8_t Gap2[0x18]; void* Tracking; }; FIELD(GoalGenerationOwner,Environment,0x28); FIELD(GoalGenerationOwner,Perception,0x38); FIELD(GoalGenerationOwner,Tracking,0x58);
struct GoalDefinition { std::uint8_t Pad[0x20]; std::uint32_t Kind; std::uint8_t Gap[0x88]; float UnsetWeight; std::uint8_t Gap2[4]; float EmptyWeight; }; FIELD(GoalDefinition,Kind,0x20); FIELD(GoalDefinition,UnsetWeight,0xac); FIELD(GoalDefinition,EmptyWeight,0xb4);
struct GoalPair { GoalDefinition* Definition; void* Function; }; FIELD(GoalPair,Definition,0); FIELD(GoalPair,Function,8);
struct GoalGenerator { void** VTable; std::uint8_t Pad[0x20]; GoalGenerationOwner* Owner; std::uint8_t Gap[0xa8]; std::uint8_t Registered[0x18]; std::uint8_t Gap2[0x88]; std::int32_t Budget,GoalIndex,SourceIndex; std::uint8_t Complete; std::uint8_t Gap3[3]; std::int32_t Evaluations; }; FIELD(GoalGenerator,Owner,0x28); FIELD(GoalGenerator,Registered,0xd8); FIELD(GoalGenerator,Budget,0x178); FIELD(GoalGenerator,GoalIndex,0x17c); FIELD(GoalGenerator,SourceIndex,0x180); FIELD(GoalGenerator,Complete,0x184); FIELD(GoalGenerator,Evaluations,0x188);
struct GoalContext { std::uint8_t Map[0x40]; void* Perception; void* Target; GoalPlayer* Player; }; FIELD(GoalContext,Perception,0x40); FIELD(GoalContext,Target,0x48); FIELD(GoalContext,Player,0x50); static_assert(sizeof(GoalContext)==0x58);
}
namespace leaf {
void Generate_Instantiated_Goals_UA(void* self) {
 auto* s=static_cast<GoalGenerator*>(self); if(s->Complete) return;
 auto* environment=s->Owner->Environment; auto* player=environment->Player; auto* goalOwner=environment->Goals; auto* perception=s->Owner->Perception;
 // Signatures from call sites 0x1406cb168/17f: rcx only, slots 8/28, rax/eax results.
 auto* sources=reinterpret_cast<Vector<Reference*>*(*)(void*)>(perception->VTable[8])(perception);
 auto* child=static_cast<Reference*>(Find_Global_Child_SF(s->Owner));
 auto id=reinterpret_cast<std::uint32_t(*)(void*)>(child->VTable[28])(child);
 auto* goals=static_cast<Vector<GoalPair*>*>(Gated_Vector_Member_KM(goalOwner,id));
 for(std::int32_t work=0;work<s->Budget;++work) {
  const auto index=s->GoalIndex;
  if(index>=static_cast<std::int32_t>(goals->size())) { s->GoalIndex=s->SourceIndex=0; s->Complete=1; return; }
  auto* pair=goals->First[index]; auto* definition=pair->Definition;
  auto advance=[&]() { s->SourceIndex=0; s->GoalIndex=index+1; --work; };
  if(!Is_Enabled_Unblocked_Goal_CX(self,reinterpret_cast<std::uint64_t>(definition))) { advance(); continue; }
  const bool generic=definition->Kind==16; Reference* source=nullptr;
  if(!generic) {
   if(s->SourceIndex>=static_cast<std::int32_t>(sources->size())) { advance(); continue; }
   engine::simulation::Work_Profile::Hit(engine::simulation::Work_Profile::Sources);
   source=sources->First[s->SourceIndex];
   // Signature from 0x1406cb49b: rcx source, edx kind, r8 environment; slot 4, al predicate.
   if(!reinterpret_cast<bool(*)(void*,std::uint32_t,void*)>(source->VTable[4])(source,definition->Kind,environment)) { ++s->SourceIndex; --work; continue; }
  }
  engine::simulation::Work_Profile::Span candidate(engine::simulation::Work_Profile::Candidates);
  auto* allocation=game_stl::Game_New(0x98); auto* instance=allocation?static_cast<Reference*>(InstantiatedGoalClass_Construct_RH(allocation,self,pair,source)):nullptr;
  if(instance) Ref(instance,0);
  // Signatures from 0x1406cb282/4f3 and 40f/651: rcx generator, rdx instance; slots 9/10, al predicates.
  if(reinterpret_cast<bool(*)(void*,void*)>(s->VTable[9])(self,instance)) {
   if(generic) { ++s->GoalIndex; s->SourceIndex=0; } else ++s->SourceIndex;
   --work; if(instance) Ref(instance,1); continue;
  }
  ++s->Evaluations; GoalContext context; double value=0.0;
  Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(perception));
  Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),player->Evaluator);
  if(generic) context.Player=player;
  else {
   // Signature from 0x1406cb538: rcx source, slot 5, rax pointer result.
   auto* target=reinterpret_cast<void*(*)(void*)>(source->VTable[5])(source);
   Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),target);
  }
  if(Owner_Index_Lookup_Field30(s->Owner)) { auto* ownerPlayer=static_cast<GoalPlayer*>(Owner_Index_Lookup_Field30(s->Owner)); Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),ownerPlayer->Evaluator); }
  if(auto* global=static_cast<GoalPlayer*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>()))) Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),global->Evaluator);
  if(!generic) { context.Target=source; context.Player=player; }
  // IAT 0x1407fd668: PerceptionFunctionClass::Evaluate(this,context,double*).
  if(engine::ai::Evaluate_Perception(pair->Function,&context,&value)) {
   const auto unset=static_cast<std::int32_t>(Count_Unset_Goal_Flags_OU(s->Owner->Tracking,reinterpret_cast<std::uint64_t>(definition),source));
   const float weighted=static_cast<float>(unset)*definition->UnsetWeight;
   const auto empty=static_cast<std::int32_t>(Count_Empty_High_Target_Entries_OV(s->Owner->Tracking,reinterpret_cast<std::uintptr_t>(definition),source));
   value+=static_cast<double>(weighted+static_cast<float>(empty)*definition->EmptyWeight);
   // The original COMISD branches also enter this path for unordered results.
   if(!(value<=0.0)) { Clamp_Store_Value_50(instance,static_cast<float>(value)); Set_Float54_Clamped_DC(instance,static_cast<float>(value));
    if(reinterpret_cast<bool(*)(void*,void*)>(s->VTable[10])(self,instance)) Register_Goal_TW(s->Registered,&instance);
   }
  }
  if(generic) { ++s->GoalIndex; s->SourceIndex=0; } else ++s->SourceIndex;
  foundation::Destroy_Trivial_Hash_Map32(&context); if(instance) Ref(instance,1);
 }
}
REIMPL_REPLACE(0x1406cb120,leaf::Generate_Instantiated_Goals_UA);
}
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <cmath>
#include <intrin.h>
namespace leaf {
bool Fit_Camera_To_Box_UA(void* self,const float* direction,const void* bounds,const void* camera,std::uint8_t debug) {
    return engine::graphics::Fit_Camera_To_Box(self,direction,bounds,camera,debug);
}
}
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
