#include "game/gameobject/aim_query.hpp"
#include "game/gameobject/firing_arc.hpp"
#include "game/application/development_session.hpp"
#include "game/simulation/work_profile.hpp"
#include <cstdlib>
#include "game/production/saved_queue.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/ui/cycle_log.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/render/game_scene.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/production/faction_factors.hpp"
#include <limits>
#include "game/config/production.hpp"
#include "game/production/construction_record.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/commands.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/ui/custom_image.hpp"
#include "game/audio/sfx_active.hpp"
#include "game/render/draw_text.hpp"
#include "game/text/text_record.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/audio/sample_pool.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/mesh_readback.hpp"
#include "game/render/model_access.hpp"
#include "game/net/primary_network.hpp"
#include <memory>
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_uc.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>
#include <windows.h>
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/net/bit_stream.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/foundation/root_class.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"

namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using U64=std::uint64_t;
using UP=std::uintptr_t;
template<class T> using Vector=game_stl::Vector<T>;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Original class names unknown. Layouts follow the loads/stores in the assigned functions.
struct Triple { U32 X,Y,Z; }; static_assert(sizeof(Triple)==12);
struct TripleOwner { U8 Pad[8];Vector<Triple> Values; };FIELD(TripleOwner,Values,8);
struct Record104 { U8 Data[0x68]; };static_assert(sizeof(Record104)==0x68);
struct RecordOwner { U8 Pad[0xf8];Vector<Record104> Values; };FIELD(RecordOwner,Values,0xf8);
struct LightOwner { U8 Pad[0x30];void* Object; };FIELD(LightOwner,Object,0x30);
struct Light { U8 Pad[0xbd];U8 Enabled; };FIELD(Light,Enabled,0xbd);
// SimpleSceneClass and RtsSceneClass, confirmed RTTI 1408598f0/140859fc0.
struct SimpleScene { U8 Pad[0x78];void* Reference; };FIELD(SimpleScene,Reference,0x78);
struct RtsScene { U8 Pad[0x80];void* Reference;U8 VectorMember[0x18]; };FIELD(RtsScene,Reference,0x80);FIELD(RtsScene,VectorMember,0x88);
struct NameValue { U8 Name[0x10];U32 Value;U8 Pad[4]; };FIELD(NameValue,Value,0x10);static_assert(sizeof(NameValue)==0x18);
using WideColor=engine::ui::Cycle_Log_Line;FIELD(WideColor,Text,0);FIELD(WideColor,Color,0x20);
struct IndexedReference { void** Vtable;U8 Pad[0x148];U32 Index; };FIELD(IndexedReference,Vtable,0);FIELD(IndexedReference,Index,0x150);
struct RefOwner { U8 Pad[0x3a0];Vector<void*> References; };FIELD(RefOwner,References,0x3a0);
struct TreeNode { TreeNode* Left;TreeNode* Parent;TreeNode* Right;std::uint16_t Flags;U8 Pad[0x66]; };
FIELD(TreeNode,Left,0);FIELD(TreeNode,Parent,8);FIELD(TreeNode,Right,0x10);FIELD(TreeNode,Flags,0x18);static_assert(sizeof(TreeNode)==0x80);
struct Tree { TreeNode* Head;U64 Size; };FIELD(Tree,Head,0);FIELD(Tree,Size,8);
struct CurrentWideRecord { U8 Pad[0x98];game_stl::WString Text;U8 First[16];U8 Second[16];U32 Result;U8 PadDC[4];void* Current; };
FIELD(CurrentWideRecord,Text,0x98);FIELD(CurrentWideRecord,First,0xb8);FIELD(CurrentWideRecord,Second,0xc8);FIELD(CurrentWideRecord,Result,0xd8);FIELD(CurrentWideRecord,Current,0xe0);
struct QuadOwner { U8 Pad[0x80];U32 Count; };FIELD(QuadOwner,Count,0x80);
struct FractionNode { FractionNode* Left;FractionNode* Parent;FractionNode* Right;U8 Color,Nil;U8 Pad[2];std::int32_t Type;float Fraction; };
FIELD(FractionNode,Left,0);FIELD(FractionNode,Parent,8);FIELD(FractionNode,Right,0x10);FIELD(FractionNode,Nil,0x19);FIELD(FractionNode,Type,0x1c);FIELD(FractionNode,Fraction,0x20);
struct FractionOwner { U8 Pad[0x2d0];FractionNode* Head; };FIELD(FractionOwner,Head,0x2d0);
struct DualStringRecord { U64 Object;U32 Id;U8 Pad[4];game_stl::String Name;game_stl::WString Text;U32 A,B,C;U8 D,E;U8 Pad5e[2];U8 Data[16]; };
FIELD(DualStringRecord,Object,0);FIELD(DualStringRecord,Id,8);FIELD(DualStringRecord,Name,0x10);FIELD(DualStringRecord,Text,0x30);FIELD(DualStringRecord,A,0x50);FIELD(DualStringRecord,B,0x54);FIELD(DualStringRecord,C,0x58);FIELD(DualStringRecord,D,0x5c);FIELD(DualStringRecord,E,0x5d);FIELD(DualStringRecord,Data,0x60);
struct WeightedRecord { double Weight;U64 Mask;void* Reference;void* Object;U64 Flags; };
FIELD(WeightedRecord,Weight,0);FIELD(WeightedRecord,Mask,8);FIELD(WeightedRecord,Reference,0x10);FIELD(WeightedRecord,Object,0x18);FIELD(WeightedRecord,Flags,0x20);static_assert(sizeof(WeightedRecord)==0x28);
struct WeightedOwner { U8 Pad[0x28];Vector<WeightedRecord> Records; };FIELD(WeightedOwner,Records,0x28);
struct PacketOwner { U8 Pad[0x218];U32 Sequence,Sender; };FIELD(PacketOwner,Sequence,0x218);FIELD(PacketOwner,Sender,0x21c);
struct PacketFields { U8 Pad[0x78];U32 Kind;U8 Pad7c[4];U32 Sequence; };FIELD(PacketFields,Kind,0x78);FIELD(PacketFields,Sequence,0x80);
struct PacketKey { U8 Pad[0x70];U8 Key[0x20];U8 Flag; };FIELD(PacketKey,Key,0x70);FIELD(PacketKey,Flag,0x90);
struct AIEntry { U8 Pad[0x68];U8 Enabled; };FIELD(AIEntry,Enabled,0x68);
struct AIOwner { U8 Pad[0x38];Vector<void*> Entries; };FIELD(AIOwner,Entries,0x38);
struct ReferenceAndIds { U8 Pad[0x10];Vector<void*> References[119];Vector<U32> Ids[119]; };
FIELD(ReferenceAndIds,References,0x10);FIELD(ReferenceAndIds,Ids,0xb38);
struct ThreadText { U8 Pad[0xb0];game_stl::String Text;U32 Flags; };FIELD(ThreadText,Text,0xb0);FIELD(ThreadText,Flags,0xd0);
struct ZeroRecord24 { U64 First,Second;U8 Flag;U8 Pad[7]; };FIELD(ZeroRecord24,First,0);FIELD(ZeroRecord24,Second,8);FIELD(ZeroRecord24,Flag,0x10);static_assert(sizeof(ZeroRecord24)==0x18);
struct HandlerOwner { U32 State;U8 Pad4[4];char* Name;U8 Pad10[12];U8 Active;U8 Pad1d[11];void* Handler;U8 Owned;U8 Pad31[0x27];void* First;void* Second; };
FIELD(HandlerOwner,State,0);FIELD(HandlerOwner,Name,8);FIELD(HandlerOwner,Active,0x1c);FIELD(HandlerOwner,Handler,0x28);FIELD(HandlerOwner,Owned,0x30);FIELD(HandlerOwner,First,0x58);FIELD(HandlerOwner,Second,0x60);
struct PropertyPair { U64 First,Second;game_stl::String Name; };FIELD(PropertyPair,First,0);FIELD(PropertyPair,Second,8);FIELD(PropertyPair,Name,0x10);static_assert(sizeof(PropertyPair)==0x30);
// GUIGadgetCustomImageClass; embedded TextureRectClass objects each occupy 0x90.
struct CustomImage { void* Vtable;U32 Id;U8 PadC[4];game_stl::String Name;U32 Kind;U8 Rectangle[16];U32 A,B,C,D;U8 Pad54[4];game_stl::WString Text;U8 Pad78[0x20];U8 Texture[0x90];float Color[4];U64 Zero138,Zero140,Zero148;U8 Texture2[0x90];U8 DrawText[0xc8];std::uint16_t Flags;U8 Pad2aa[6];game_stl::String ImageName;game_stl::WString ImageText; };
FIELD(CustomImage,Vtable,0);FIELD(CustomImage,Id,8);FIELD(CustomImage,Name,0x10);FIELD(CustomImage,Kind,0x30);FIELD(CustomImage,Rectangle,0x34);FIELD(CustomImage,A,0x44);FIELD(CustomImage,B,0x48);FIELD(CustomImage,C,0x4c);FIELD(CustomImage,D,0x50);FIELD(CustomImage,Text,0x58);FIELD(CustomImage,Texture,0x98);FIELD(CustomImage,Color,0x128);FIELD(CustomImage,Zero138,0x138);FIELD(CustomImage,Zero140,0x140);FIELD(CustomImage,Zero148,0x148);FIELD(CustomImage,Texture2,0x150);FIELD(CustomImage,DrawText,0x1e0);FIELD(CustomImage,Flags,0x2a8);FIELD(CustomImage,ImageName,0x2b0);FIELD(CustomImage,ImageText,0x2d0);static_assert(sizeof(CustomImage)==0x2f0);
struct TextSource { U8 Pad[0xc];U32 Id; };FIELD(TextSource,Id,0xc);
struct RegisteredText { void* Reference;U8 Pad[0xc];U32 Id;TextSource* Source;game_stl::WString Text;U8 First,Second;U8 Pad42[0xa];U32 Flags; };
FIELD(RegisteredText,Reference,0);FIELD(RegisteredText,Id,0x14);FIELD(RegisteredText,Source,0x18);FIELD(RegisteredText,Text,0x20);FIELD(RegisteredText,First,0x40);FIELD(RegisteredText,Second,0x41);FIELD(RegisteredText,Flags,0x4c);
struct Command { void** Vtable;game_stl::String Name; };FIELD(Command,Vtable,0);FIELD(Command,Name,8);
struct Console { U8 Pad[0x30];Vector<void*> Commands; };FIELD(Console,Commands,0x30);
struct TripleVectorRecord { Vector<U64> Qwords;Vector<Record104> Tooltips;Vector<U32> Dwords;U32 A,B,C,D,E;U8 Flag;U8 Pad5d[3];U32 F,G,H;U8 I,J;U8 Pad6e[2]; };
FIELD(TripleVectorRecord,Qwords,0);FIELD(TripleVectorRecord,Tooltips,0x18);FIELD(TripleVectorRecord,Dwords,0x30);FIELD(TripleVectorRecord,A,0x48);FIELD(TripleVectorRecord,B,0x4c);FIELD(TripleVectorRecord,C,0x50);FIELD(TripleVectorRecord,D,0x54);FIELD(TripleVectorRecord,E,0x58);FIELD(TripleVectorRecord,Flag,0x5c);FIELD(TripleVectorRecord,F,0x60);FIELD(TripleVectorRecord,G,0x64);FIELD(TripleVectorRecord,H,0x68);FIELD(TripleVectorRecord,I,0x6c);FIELD(TripleVectorRecord,J,0x6d);static_assert(sizeof(TripleVectorRecord)==0x70);
struct TypeLink { void* Type;TypeLink* Next; };FIELD(TypeLink,Next,8);
struct NamedTyped { void** Vtable;U8 Pad8[8];game_stl::String Name; };FIELD(NamedTyped,Vtable,0);FIELD(NamedTyped,Name,0x10);
struct NameNode { NameNode* Next;NameNode* Previous;std::int32_t Key;U8 Pad14[4];NamedTyped* Value; };FIELD(NameNode,Previous,8);FIELD(NameNode,Key,0x10);FIELD(NameNode,Value,0x18);
struct NameBucket { NameNode* First;NameNode* Last; };FIELD(NameBucket,First,0);FIELD(NameBucket,Last,8);
struct NameHash { U8 Pad[0x10];NameNode* Head;U8 Pad18[8];NameBucket* Buckets;U8 Pad28[0x10];U64 Mask; };FIELD(NameHash,Head,0x10);FIELD(NameHash,Buckets,0x20);FIELD(NameHash,Mask,0x38);
struct ControlEntry { std::int32_t Id;U8 Pad[0xdc];U8 Disabled; };FIELD(ControlEntry,Id,0);FIELD(ControlEntry,Disabled,0xe0);
struct ControlNode { ControlNode* Next;ControlNode* Prev;ControlEntry* Entry; };FIELD(ControlNode,Next,0);FIELD(ControlNode,Entry,0x10);
struct ControlOwner { U8 Pad[0x90];ControlNode* Head;U64 Count; };FIELD(ControlOwner,Head,0x90);FIELD(ControlOwner,Count,0x98);
struct TextEvent { U32 Type;U32 A,B;U8 Flag;U8 PadD[3];U64 C;U32 D;U8 Pad1c[4];game_stl::WString Text; };FIELD(TextEvent,Type,0);FIELD(TextEvent,A,4);FIELD(TextEvent,B,8);FIELD(TextEvent,Flag,0xc);FIELD(TextEvent,C,0x10);FIELD(TextEvent,D,0x18);FIELD(TextEvent,Text,0x20);static_assert(sizeof(TextEvent)==0x40);
struct Component { void** Vtable;U8 Pad8[0x30];U64 State;U32 Count;U8 Pad44[0x7c];U8 Flags; };FIELD(Component,Vtable,0);FIELD(Component,State,0x38);FIELD(Component,Count,0x40);FIELD(Component,Flags,0xc0);
struct ComponentOwner { U8 Pad[0x2150];void* Panel;U8 Pad2158[8];Component* Selected;U8 Pad2168[8];Component** Components;std::int32_t Count;U8 Pad217c[0x2e];U8 Suppress;U8 Pad21ab[0xd];std::int32_t FirstCount,SecondCount; };
FIELD(ComponentOwner,Panel,0x2150);FIELD(ComponentOwner,Selected,0x2160);FIELD(ComponentOwner,Components,0x2170);FIELD(ComponentOwner,Count,0x2178);FIELD(ComponentOwner,Suppress,0x21aa);FIELD(ComponentOwner,FirstCount,0x21b8);FIELD(ComponentOwner,SecondCount,0x21bc);
struct Connection { U8 Pad[0x40];U8 Address[8]; };FIELD(Connection,Address,0x40);
struct Connections { DynamicVectorClass<Connection*> Values;void* Handler;const char* Name;U8 Pad[0x10];std::uint16_t Port; };FIELD(Connections,Values,0);FIELD(Connections,Handler,0x18);FIELD(Connections,Name,0x20);FIELD(Connections,Port,0x38);
struct OverrideNode { OverrideNode* Next;OverrideNode* Prev;U32 A,B,C;U8 Pad1c[4];U8 Key[0x20]; };FIELD(OverrideNode,Next,0);FIELD(OverrideNode,Prev,8);FIELD(OverrideNode,A,0x10);FIELD(OverrideNode,B,0x14);FIELD(OverrideNode,C,0x18);FIELD(OverrideNode,Key,0x20);static_assert(sizeof(OverrideNode)==0x40);
struct OverrideRecord { U64 A,B;U32 C;U8 Pad14[4];OverrideNode* Head;U64 Count;float Maximum,Minimum;U8 HasMaximum,HasMinimum;U8 Pad32[6];U32 D,E;game_stl::String Name;U8 F,G,H; };
FIELD(OverrideRecord,A,0);FIELD(OverrideRecord,B,8);FIELD(OverrideRecord,C,0x10);FIELD(OverrideRecord,Head,0x18);FIELD(OverrideRecord,Count,0x20);FIELD(OverrideRecord,Maximum,0x28);FIELD(OverrideRecord,Minimum,0x2c);FIELD(OverrideRecord,HasMaximum,0x30);FIELD(OverrideRecord,HasMinimum,0x31);FIELD(OverrideRecord,D,0x38);FIELD(OverrideRecord,E,0x3c);FIELD(OverrideRecord,Name,0x40);FIELD(OverrideRecord,F,0x60);FIELD(OverrideRecord,G,0x61);FIELD(OverrideRecord,H,0x62);
struct AttachedObject { U8 Pad[0x38];U8 SignalMember[8]; };FIELD(AttachedObject,SignalMember,0x38);
struct AttachRecord { U8 Pad[0x10];AttachedObject* Object;U8 Pad18[0x18];void* Owner; };FIELD(AttachRecord,Object,0x10);FIELD(AttachRecord,Owner,0x30);
struct ParallelOwner { U8 Pad[0x58];Vector<U64> Types;Vector<U32> First;U8 Pad88[0x30];Vector<U32> Second;U8 PadD0[0x38];Vector<U64> Objects;Vector<U32> Third; };
FIELD(ParallelOwner,Types,0x58);FIELD(ParallelOwner,First,0x70);FIELD(ParallelOwner,Second,0xb8);FIELD(ParallelOwner,Objects,0x108);FIELD(ParallelOwner,Third,0x120);
struct StoryParameters { U8 Pad[0x18];game_stl::String Name;U8 Pad38[4];U32 Kind;U8 Pad40[0x10];game_stl::String Parameters[3]; };FIELD(StoryParameters,Name,0x18);FIELD(StoryParameters,Kind,0x3c);FIELD(StoryParameters,Parameters,0x50);
struct ButtonData { U8 Pad[8];U8 Second[0x18];U8 First[0x18]; };FIELD(ButtonData,Second,8);FIELD(ButtonData,First,0x20);
struct Panel { U8 Pad[0xd0];ButtonData* Data; };FIELD(Panel,Data,0xd0);
// Signature from call sites 140266c45, 140272d68/91: RCX only, result ignored (slot 1).
void Release_UC(void* p) { if(p) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[1])(p); }
}
namespace leaf {
void* Append_Qword_UC(void* self,const void* value) {
    auto* v=static_cast<Vector<U64>*>(self);
    if(v->Last==v->End) return Insert_Qword_SV(v,v->Last,value);
    U64 n=*static_cast<const U64*>(value);*v->Last=n;++v->Last;return reinterpret_cast<void*>(n);
}
REIMPL_REPLACE(0x14051f720,leaf::Append_Qword_UC);
void* Append_Triple_UC(void* self,const void* value) {
    auto& v=static_cast<TripleOwner*>(self)->Values;auto* p=static_cast<const Triple*>(value);
    if(v.Last==v.End) return Insert_Triple_Vector_TB(&v,v.Last,value);
    v.Last->X=p->X;v.Last->Y=p->Y;v.Last->Z=p->Z;return ++v.Last;
}
REIMPL_REPLACE(0x140537e20,leaf::Append_Triple_UC);
void Set_Animated_Lighting_UC(void* self,U8 enabled,UP pass_r8,UP pass_r9) {
    void* p=static_cast<LightOwner*>(self)->Object;
    if(p) {
        // Signature from call site 14044b0f5: RCX receiver, DL and entry R8/R9 preserved.
        auto* light=reinterpret_cast<Light*(*)(void*,U8,UP,UP)>((*static_cast<void***>(p))[32])(p,enabled,pass_r8,pass_r9);
        light->Enabled=enabled;Apply_Animated_Lighting_SW(light);
    }
}
REIMPL_REPLACE(0x14044b0e0,leaf::Set_Animated_Lighting_UC);
void* Append_Record104_UC(void* self,const void* value) {
    auto& v=static_cast<RecordOwner*>(self)->Values;
    if(v.Last==v.End) return Insert_Record104_SW(&v,v.Last,value);
    void* result=Copy_Record_64_JR(v.Last,value);++v.Last;return result;
}
REIMPL_REPLACE(0x140420a00,leaf::Append_Record104_UC);
void* Delete_Simple_Scene_UC(void* self,U32 flags) {
    return engine::graphics::Delete_Simple_Game_Scene(self,flags);
}
REIMPL_REPLACE(0x140266c20,leaf::Delete_Simple_Scene_UC);
UP Append_Name_Value_UC(void* self,const void* value) {
    auto* v=static_cast<Vector<NameValue>*>(self);auto* last=v->Last;
    if(last==v->End) return reinterpret_cast<UP>(Insert_Name_Value_TE(v,last,value));
    Copy_Registered_String_QE(last,value);U32 result=static_cast<const NameValue*>(value)->Value;last->Value=result;++v->Last;return result;
}
REIMPL_REPLACE(0x14051f830,leaf::Append_Name_Value_UC);
void* Copy_Wide_Color_UC(void* self,const void* source) {
    auto* d=static_cast<WideColor*>(self);auto* s=static_cast<const WideColor*>(source);
    d->Text.Capacity=7;d->Text.Pointer=nullptr;d->Text.Size=0;Float4_Set_One(d->Color);
    if(d!=s) Assign_Wide_Text_TC(&d->Text,s->Text.c_str(),s->Text.Size);
    std::memcpy(d->Color,s->Color,16);return self;
}
REIMPL_REPLACE(0x14009f1e0,leaf::Copy_Wide_Color_UC);
void* Delete_Rts_Scene_UC(void* self,U32 flags) {
    return engine::graphics::Delete_Rts_Scene(self,flags);
}
REIMPL_REPLACE(0x140272d40,leaf::Delete_Rts_Scene_UC);
UP Append_Indexed_Reference_UC(void* self,void* object,UP pass_r8,UP pass_r9) {
    auto& v=static_cast<RefOwner*>(self)->References;auto* p=static_cast<IndexedReference*>(object);
    p->Index=static_cast<U32>(v.Last-v.First);
    // Signature from call site 1403b5a90: RCX=RDX=object, incoming R8/R9; slot 0 AddRef.
    reinterpret_cast<void(*)(void*,void*,UP,UP)>(p->Vtable[0])(p,p,pass_r8,pass_r9);
    if(v.Last==v.End) Insert_Ref_Vector_TB(&v,v.Last,&object);
    else { *v.Last=p;
        // Signature from call site 1403b5aa5: RCX only defined after preceding call.
        reinterpret_cast<void(*)(void*)>(p->Vtable[0])(p);++v.Last;
    }
    // Signature from tail call 1403b5acb: slot 1 Release. Other registers are volatile leftovers.
    return reinterpret_cast<UP(*)(void*,UP,UP,UP)>(p->Vtable[1])(p,0,0,0);
}
REIMPL_REPLACE(0x1403b5a60,leaf::Append_Indexed_Reference_UC);

void* Assign_Dword_Vector_UC(void* self,const void* source) {
    auto* d=static_cast<Vector<U32>*>(self);auto* s=static_cast<const Vector<U32>*>(source);
    if(d!=s) { auto* first=s->First;auto bytes=reinterpret_cast<UP>(s->Last)-reinterpret_cast<UP>(first);auto* target=d->First;
        if(static_cast<U64>(static_cast<std::int64_t>(bytes)>>2)>static_cast<U64>(d->End-target)) {Reset_Dword_Capacity_SX(d,static_cast<U64>(static_cast<std::int64_t>(bytes)>>2));target=d->First;}
        std::memmove(target,first,bytes);d->Last=reinterpret_cast<U32*>(reinterpret_cast<UP>(target)+bytes);
    }return self;
}
REIMPL_REPLACE(0x1404783b0,leaf::Assign_Dword_Vector_UC);
U32 Copy_Current_Wide_Record_UC(void* self,void* text,void* first,void* second) {
    auto* p=static_cast<CurrentWideRecord*>(self);if(!p->Current) return (std::uint32_t{0xffffffffu});
    if(text!=&p->Text) Assign_Wide_Text_TC(text,p->Text.c_str(),p->Text.Size);
    std::memcpy(first,p->First,16);std::memcpy(second,p->Second,16);return p->Result;
}
REIMPL_REPLACE(0x1401e8460,leaf::Copy_Current_Wide_Record_UC);
void Resize_Zero_Bytes_UC(void* self,U64 count) {
    auto* p=static_cast<Vector<U8>*>(self);auto* last=p->Last;auto size=static_cast<U64>(last-p->First);
    if(count<size) p->Last=p->First+count;
    else if(count>size) {if(count>static_cast<U64>(p->End-p->First)) {Grow_Zero_Bytes_SU(self,count);return;}
        auto extra=count-size;std::memset(last,0,extra);p->Last=last+extra;}
}
REIMPL_REPLACE(0x14007ced0,leaf::Resize_Zero_Bytes_UC);
void Flush_Quads_And_Set_Count_UC(void* self,void*,U32 count) {
    // Callee ignores the original RCX/RDX setup and has no meaningful return.
    Batch_Quad_Vertices_TL();static_cast<QuadOwner*>(self)->Count=count;
}
REIMPL_REPLACE(0x14013b650,leaf::Flush_Quads_And_Set_Count_UC);
void Resize_Zero_Qwords_UC(void* self,U64 count) {
    auto* v=static_cast<Vector<U64>*>(self);auto* last=v->Last;auto size=v->size();
    if(count<size) v->Last=v->First+count;
    else if(count>size) {if(count>v->capacity()) {Grow_Zero_Qwords_SW(v,count);return;}auto extra=count-size;std::memset(last,0,extra*8);v->Last=last+extra;}
}
REIMPL_REPLACE(0x14053b0a0,leaf::Resize_Zero_Qwords_UC);
bool Append_Wide_String_UC(void* self,const void* text) {
    auto* v=static_cast<DynamicVectorClass<game_stl::WString>*>(self);auto* s=static_cast<const game_stl::WString*>(text);
    auto count=v->ActiveCount;auto cap=v->VectorMax;
    if(count>=cap) {auto extra=cap/10;if(extra<10) extra=10;Resize_Dynamic_WStrings_TW(v,cap+extra,false,true);count=v->ActiveCount;}
    auto* target=v->Vector+count;v->ActiveCount=count+1;if(target!=s) Assign_Wide_Text_TC(target,s->c_str(),s->Size);return true;
}
REIMPL_REPLACE(0x1402268e0,leaf::Append_Wide_String_UC);
void Apply_Type_Fractions_UC(void* self) {
    auto* p=static_cast<FractionOwner*>(self);auto* n=p->Head->Left;
    while(n!=p->Head) {Set_Type_Enabled_Fraction_TL(n->Type,n->Fraction);
        if(!n->Right->Nil) {n=n->Right;while(!n->Left->Nil) n=n->Left;}
        else {auto* parent=n->Parent;while(!parent->Nil && n==parent->Right) {n=parent;parent=parent->Parent;}n=parent;}
    }
}
REIMPL_REPLACE(0x1404b71c0,leaf::Apply_Type_Fractions_UC);
void* Assign_Dual_String_Record_UC(void* self,const void* source) {
    auto* d=static_cast<DualStringRecord*>(self);auto* s=static_cast<const DualStringRecord*>(source);
    d->Object=s->Object;d->Id=s->Id;if(&d->Name!=&s->Name) Assign_String_TA(&d->Name,s->Name.c_str(),s->Name.Size);
    if(&d->Text!=&s->Text) Assign_Wide_Text_TC(&d->Text,s->Text.c_str(),s->Text.Size);
    d->A=s->A;d->B=s->B;d->C=s->C;d->D=s->D;d->E=s->E;std::memcpy(d->Data,s->Data,16);return self;
}
REIMPL_REPLACE(0x1402dc4c0,leaf::Assign_Dual_String_Record_UC);
void Append_Weighted_Reference_UC(void* self,void* object,double weight) {
    auto* p=static_cast<WeightedOwner*>(self);WeightedRecord value;value.Weight=0;value.Mask=0;Clear_Pair16_Base(&value.Reference);value.Flags=0;
    auto* last=p->Records.Last;if(last==p->Records.End) Insert_Owned_Record40_SZ(&p->Records,last,&value);
    else {last->Weight=value.Weight;last->Mask=value.Mask;Copy_Registered_String_QE(&last->Reference,&value.Reference);last->Flags=value.Flags;++p->Records.Last;}
    Release_Owned_Pointer_Base(&value.Reference);p->Records.Last[-1].Weight=weight;p->Records.Last[-1].Object=object;
}
REIMPL_REPLACE(0x14068d8b0,leaf::Append_Weighted_Reference_UC);
U32 Load_Grid_Vector_UC(void*,void* input,void* output) {
    auto* r=static_cast<ChunkReaderClass*>(input);auto* v=static_cast<Vector<void*>*>(output);U8 result=1;
    if(r->Open_Chunk()) {U64 zero=0;do {if(v->Last==v->End) Insert_Qword_Vector_TB(v,v->Last,&zero);else {*v->Last=nullptr;++v->Last;}
        if(r->Cur_Chunk_Id()==12) result&=static_cast<U8>(Load_Perception_Grid_List_TV(r,&v->Last[-1]));else {--v->Last;result=0;}
        r->Close_Chunk();}while(r->Open_Chunk());}return result;
}
REIMPL_REPLACE(0x140657b00,leaf::Load_Grid_Vector_UC);
void Send_Wide_Packet_UC(void* self,const void* text) {
    auto* s=static_cast<const game_stl::WString*>(text);if(s->Size>=0xf0) return;void* sender=net::Primary_Handler_As<void>();if(!sender) return;
    void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet) return;
    // Signature from call site 1403395a4: RCX only; RDX is vtable scratch. PacketClass::Reset slot 0.
    static_cast<BitStreamClass*>(packet)->Reset();
    auto* fields=static_cast<PacketFields*>(packet);auto* owner=static_cast<PacketOwner*>(self);fields->Kind=1;U32 seq=owner->Sequence;owner->Sequence=seq+1;fields->Sequence=seq;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    auto* stream=static_cast<BitStreamClass*>(packet);stream->Write_Bits(owner->Sender,32);stream->Write_Bits(3,8);stream->Write_Wide_String(*reinterpret_cast<const std::wstring*>(s));
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x140339550,leaf::Send_Wide_Packet_UC);
void Ensure_Tactical_AI_UC(void* self,void* object,UP pass_r8,UP pass_r9) {
    if(!object) return;auto* p=static_cast<AIOwner*>(self);auto* cursor=p->Entries.First;
    if(cursor!=p->Entries.Last) {do {void* found=Find_Global_Child_SF(*cursor);auto* end=p->Entries.Last;if(found==object) {if(cursor!=end) {static_cast<AIEntry*>(*cursor)->Enabled=1;return;}break;}++cursor;}while(cursor!=p->Entries.Last);}
    // Signature from call site 1404b02a0: RCX defined; other entry arguments survive only on an empty list.
    bool empty=p->Entries.First==p->Entries.Last;
    auto id=reinterpret_cast<U32(*)(void*,UP,UP,UP)>((*static_cast<void***>(object))[28])(object,empty?reinterpret_cast<UP>(object):0,empty?pass_r8:0,empty?pass_r9:0);
    void* entry=Create_Tactical_AI_Manager_OD(static_cast<std::int32_t>(id),self);if(!entry) return;static_cast<AIEntry*>(entry)->Enabled=1;
    if(p->Entries.Last==p->Entries.End) Insert_Qword_SV(&p->Entries,p->Entries.Last,&entry);else {*p->Entries.Last=entry;++p->Entries.Last;}
}
REIMPL_REPLACE(0x1404b0250,leaf::Ensure_Tactical_AI_UC);

void Send_Key_Packet_UC(void* self,void* object) {
    void* sender=net::Primary_Handler_As<void>();if(!sender||!object) return;void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet) return;
    // Signature from call site 140334a33: RCX only, RDX vtable scratch. PacketClass Reset, slot 0.
    reinterpret_cast<void(*)(void*)>((*static_cast<void***>(packet))[0])(packet);
    auto* fields=static_cast<PacketFields*>(packet);auto* owner=static_cast<PacketOwner*>(self);fields->Kind=1;U32 seq=owner->Sequence;owner->Sequence=seq+1;fields->Sequence=seq;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);auto* stream=static_cast<BitStreamClass*>(packet);
    stream->Write_Bits(owner->Sender,32);stream->Write_Bits(8,8);auto* key=static_cast<PacketKey*>(object);auto hash=Hash_Six_Byte_Key_RY(key->Key);stream->Write_Bits(hash,32);stream->Write_Bits(key->Flag,8);Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x1403349e0,leaf::Send_Key_Packet_UC);
void* Assign_Dynamic_Strings_UC(void* self,void* source) {
    auto* d=static_cast<DynamicVectorClass<std::string>*>(self);auto* s=static_cast<DynamicVectorClass<std::string>*>(source);
    if(d!=s) {foundation::clear_string_vector(d);d->VectorMax=s->VectorMax;d->IsAllocated=s->IsAllocated;auto cap=d->VectorMax;
        if(cap) {foundation::set_string_vector_capacity(d,static_cast<U32>(cap),0,1);auto count=s->ActiveCount;
            for(std::int32_t i=0;i<count;++i) {auto* a=reinterpret_cast<game_stl::String*>(d->Vector+i);auto* b=reinterpret_cast<game_stl::String*>(s->Vector+i);if(a!=b) Assign_String_TA(a,b->c_str(),b->Size);count=s->ActiveCount;}d->ActiveCount=count;}}
    return self;
}
REIMPL_REPLACE(0x140289940,leaf::Assign_Dynamic_Strings_UC);
char* Thread_Path_Stem_UC(const char* path) {
    auto** blocks=reinterpret_cast<ThreadText**>(__readgsqword(0x58));auto* p=blocks[*reimpl::at<U32>(0x140b3b9a0)];
    if(!(p->Flags&1)) {p->Text.Capacity=15;p->Flags|=1;p->Text.Pointer=nullptr;p->Text.Size=0;reimpl::original<void(*)(void*)>(0x14076a4e0)(reimpl::at<void>(0x1407ece00));}
    Assign_String_TA(&p->Text,path,std::strlen(path));char* text=const_cast<char*>(p->Text.c_str());char* a=std::strrchr(text,'\\');char* b=std::strrchr(text,'/');if(reinterpret_cast<UP>(b)>reinterpret_cast<UP>(a)) a=b;
    if(a) {*a=0;text=a+1;}char* dot=std::strrchr(text,'.');if(dot) *dot=0;return text;
}
REIMPL_REPLACE(0x1402011a0,leaf::Thread_Path_Stem_UC);
void Resize_Zero_Records24_UC(void* self,U64 count) {
    auto* v=static_cast<Vector<ZeroRecord24>*>(self);auto size=v->size();if(count<size) v->Last=v->First+count;
    else if(count>size) {if(count>v->capacity()) {Grow_Zero_Records24_SZ(v,count);return;}auto* last=v->Last;for(U64 n=count-size;n;--n,++last) {last->First=0;last->Second=0;last->Flag=0;}v->Last=last;}
}
REIMPL_REPLACE(0x14053d530,leaf::Resize_Zero_Records24_UC);

// Entry implemented by game/net/connection.cpp.
void* Convert_Ansi_Wide_UC(void* self,const void* source) {
    auto* d=static_cast<game_stl::WString*>(self);auto* s=static_cast<const game_stl::String*>(source);auto size=s->Size;
    using Convert=int(WINAPI*)(UINT,DWORD,LPCCH,int,LPWSTR,int);auto convert=*reimpl::at<Convert>(reimpl::Import::KERNEL32_MultiByteToWideChar);
    int count=size?convert(1,0,s->c_str(),static_cast<int>(size),nullptr,0):0;
    if(!count) {d->Capacity=7;d->Pointer=nullptr;d->Size=0;Assign_Wide_Text_TC(d,L"",0);}
    else {game_stl::WString temp;temp.Pointer=nullptr;temp.Size=0;temp.Capacity=7;Append_Wide_Fill_SX(&temp,static_cast<U64>(count),0);convert(1,0,s->c_str(),static_cast<int>(size),const_cast<wchar_t*>(temp.c_str()),count);*d=temp;}return self;
}
REIMPL_REPLACE(0x1402009a0,leaf::Convert_Ansi_Wide_UC);
void* Create_Property_Pair_UC(void* input,const void* name) {
    if(!input)return nullptr;
    auto* p=static_cast<PropertyPair*>(game_stl::Game_New(0x30));p->First=0;p->Second=0;game_stl::Construct_Empty(&p->Name);
    struct Guard{void* P;~Guard(){if(P)engine::ai::Release_Proposal_Pair(nullptr,P);}}guard{p};
    auto* text=static_cast<const game_stl::String*>(name);Assign_String_TA(&p->Name,text->c_str(),text->Size);
    if(!(Parse_Required_Property_Pair_LB(p,input)&0xff))return nullptr;
    guard.P=nullptr;return p;
}
REIMPL_REPLACE(0x140724840,leaf::Create_Property_Pair_UC);
void* Clone_Custom_Image_UC(void* self) {
    Bind_Custom_Image_Production_Sound(); return engine::ui::Clone_Custom_Image(self);
}
REIMPL_REPLACE(0x1401ea7f0,leaf::Clone_Custom_Image_UC);
void Set_Registered_Text_UC(void* self,const void* text,void* source,U8 first,U8 second,U32 flags) {
    engine::text::Set_Text_Record(self,text,source,first,second,flags);
}
REIMPL_REPLACE(0x14026dd90,leaf::Set_Registered_Text_UC);
void Register_Console_Command_UC(void* self,void* command) {
 engine::console::Register_Command(self,command);
}
REIMPL_REPLACE(0x14007d950,leaf::Register_Console_Command_UC);
void* Assign_Triple_Vector_Record_UC(void* self,const void* source) {
    auto* d=static_cast<TripleVectorRecord*>(self);auto* s=static_cast<const TripleVectorRecord*>(source);
    // The byte in R9 loaded from the home area is unused by both recovered helpers.
    if(d!=s) Assign_Qword_Vector_SO(&d->Qwords,s->Qwords.First,s->Qwords.Last);
    if(&d->Tooltips!=&s->Tooltips) Assign_Tooltip_Vector_SY(&d->Tooltips,s->Tooltips.First,s->Tooltips.Last);
    if(&d->Dwords!=&s->Dwords) {auto* first=s->Dwords.First;auto bytes=reinterpret_cast<UP>(s->Dwords.Last)-reinterpret_cast<UP>(first);auto* target=d->Dwords.First;
        auto count=static_cast<U64>(static_cast<std::int64_t>(bytes)>>2);if(count>d->Dwords.capacity()) {Discard_And_Grow_Dwords_ST(&d->Dwords,count);target=d->Dwords.First;}std::memmove(target,first,bytes);d->Dwords.Last=reinterpret_cast<U32*>(reinterpret_cast<UP>(target)+bytes);}
    d->A=s->A;d->B=s->B;d->C=s->C;d->D=s->D;d->E=s->E;d->Flag=s->Flag;d->F=s->F;d->G=s->G;d->H=s->H;d->I=s->I;d->J=s->J;return self;
}
REIMPL_REPLACE(0x140554200,leaf::Assign_Triple_Vector_Record_UC);
void* Copy_Triple_Vector_Range_UC(const void* first,const void* last,void* output) {
    auto* p=static_cast<const TripleVectorRecord*>(first);auto* end=static_cast<const TripleVectorRecord*>(last);auto* d=static_cast<TripleVectorRecord*>(output);
    while(p!=end) {Assign_Triple_Vector_Record_UC(d,p);++p;++d;}return d;
}
REIMPL_REPLACE(0x140553b60,leaf::Copy_Triple_Vector_Range_UC);
bool Find_Typed_Name_UC(void* self,U32 key,void* output) {
    auto* p=static_cast<NameHash*>(self);U32 value=(key^0xdeadbeef)&0x7fffffff;U32 quotient=value/0x1f31d;
    auto mixed=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-quotient*0xb14);if(mixed<0) mixed=static_cast<std::int32_t>(static_cast<U32>(mixed)+0x7fffffff);
    auto& bucket=p->Buckets[static_cast<U64>(static_cast<std::int64_t>(mixed))&p->Mask];auto* n=bucket.Last;if(n==p->Head) return false;
    auto signedKey=static_cast<std::int32_t>(key);while(n->Key>signedKey) {if(n==bucket.First) return false;n=n->Previous;}if(n->Key<signedKey) return false;if(!n) n=p->Head;if(n==p->Head||!n->Value) return false;
    auto* object=n->Value;
    // Signature from call site 1405f428e: RCX object, RDX sentinel, R8 output, R9D hash quotient remain defined.
    auto* link=reinterpret_cast<TypeLink*(*)(void*,void*,void*,U32)>(object->Vtable[4])(object,p->Head,output,quotient);
    for(;link;link=link->Next) if(engine::lua::Type_Matches(link,0x140a157d0)) {if(output!=&object->Name) Assign_String_TA(output,object->Name.c_str(),object->Name.Size);return true;}return false;
}
REIMPL_REPLACE(0x1405f41e0,leaf::Find_Typed_Name_UC);
bool Extract_Path_Component_UC(const void* prefix,const void* path,void* output) {
    auto* a=static_cast<const game_stl::String*>(prefix);auto* p=static_cast<const game_stl::String*>(path);
    auto match=reimpl::original<U64(*)(game_stl::String*,const game_stl::String*,U64)>(0x14021bc60)(const_cast<game_stl::String*>(p),a,0);if(static_cast<U32>(match)!=0) return false;
    U64 start=a->Size+1;auto size=p->Size;auto* data=p->c_str();const char* found=start<size?static_cast<const char*>(std::memchr(data+start,'\\',size-start)):nullptr;
    std::int32_t index=found?static_cast<std::int32_t>(found-data):-1;if(index==-1) return false;game_stl::String temp;temp.Pointer=nullptr;temp.Size=0;temp.Capacity=15;
    U64 count=static_cast<U64>(static_cast<std::int64_t>(index))-a->Size-1;if(size<start) {reimpl::original<void(*)()>(0x1400501e0)();__assume(0);}if(size-start<count) count=size-start;
    Assign_String_TA(&temp,p->c_str()+start,count);Move_Assign_String_KX_Entry(output,&temp);if(temp.Capacity>=16) game_stl::Deallocate_Bytes(temp.Pointer,temp.Capacity+1);return true;
}
REIMPL_REPLACE(0x14021bd60,leaf::Extract_Path_Component_UC);
void Set_Named_Control_Text_UC(void* self,std::int32_t id,const void* name,const void* text) {
    auto* p=static_cast<ControlOwner*>(self);if(!p->Count) return;auto* n=p->Head->Next;while(n!=p->Head) {auto* e=n->Entry;if(!e->Disabled&&e->Id==id) {
        if(!e) return;void* control=Find_Entry_By_Name(e,static_cast<const std::string*>(name));if(!control) return;TextEvent event;event.Text.Capacity=7;event.Text.Pointer=nullptr;event.Flag=0;event.C=0;event.D=0;event.Text.Size=0;event.Type=25;event.A=0;event.B=0;
        auto* s=static_cast<const game_stl::WString*>(text);if(&event.Text!=s) Assign_Wide_Text_TC(&event.Text,s->c_str(),s->Size);
        // Signature from call site 1401c2834: slot 14, RCX control, RDX event; remaining argument registers volatile.
        reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(control))[14])(control,&event);
        event.A=0;event.B=0;event.Flag=0;event.C=0;event.D=0;event.Text.Size=0;event.Type=0xffffffff;*const_cast<wchar_t*>(event.Text.c_str())=0;
        if(event.Text.Capacity>=8) game_stl::Deallocate_Bytes(event.Text.Pointer,event.Text.Capacity*2+2);return;
    }n=n->Next;}
}
REIMPL_REPLACE(0x1401c2760,leaf::Set_Named_Control_Text_UC);
void Select_Component_UC(void* self,void* object,UP pass_r8,UP pass_r9) {
    auto* p=static_cast<ComponentOwner*>(self);auto* chosen=static_cast<Component*>(object);if(chosen&&(chosen->Flags&4)) return;
    if(p->Selected) {
        // Signature from call site 1403def3f: slot 17, RCX receiver, EDX=0, entry R8/R9 preserved.
        reinterpret_cast<void(*)(void*,U32,UP,UP)>(p->Selected->Vtable[17])(p->Selected,0,pass_r8,pass_r9);
        p->Selected->State=0;p->Selected->Count=0;
        if(reimpl::original<bool(*)(void*)>(0x14034ce40)(p->Selected)) for(std::int32_t i=0;i<p->Count;++i) if(p->Components[i]!=p->Selected) {
            // Signature from call site 1403def99: RCX and EDX=0 only defined after earlier calls.
            auto* c=p->Components[i];reinterpret_cast<void(*)(void*,U32)>(c->Vtable[17])(c,0);p->Components[i]->State=0;p->Components[i]->Count=0;
        }
    }
    if(chosen&&!reimpl::original<bool(*)(void*)>(0x14034ce20)(chosen)) {p->Selected=nullptr;return;}p->Selected=chosen;
    if(!p->Suppress) {if(p->Components) for(std::int32_t i=0;i<p->Count;++i) if(p->Components[i]==chosen&&i!=-1) return;Unselect_Campaign_Components_TE(self);}
}
REIMPL_REPLACE(0x1403def00,leaf::Select_Component_UC);
// Entry implemented by game/net/connection_manager.cpp.

void* Assign_Override_Record_UC(void* self,const void* source) {
    auto* d=static_cast<OverrideRecord*>(self);auto* s=static_cast<const OverrideRecord*>(source);d->A=s->A;d->B=s->B;d->C=s->C;d->D=s->D;d->E=s->E;if(&d->Name!=&s->Name) Assign_String_TA(&d->Name,s->Name.c_str(),s->Name.Size);d->F=s->F;d->G=s->G;d->H=s->H;
    Clear_Node_List(&d->Head);auto* n=s->Head->Next;while(n!=s->Head) {auto* head=d->Head;if(d->Count==0x3ffffffffffffffULL) {reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));__assume(0);}
        auto* copy=static_cast<OverrideNode*>(game_stl::Game_New(0x40));copy->A=n->A;copy->B=n->B;copy->C=n->C;Copy_Object_Key_Record_Entry(copy->Key,n->Key);++d->Count;auto* prev=head->Prev;copy->Next=head;copy->Prev=prev;head->Prev=copy;prev->Next=copy;n=n->Next;}
    if(d->HasMaximum) {if(s->HasMaximum) d->Maximum=d->Maximum>s->Maximum?d->Maximum:s->Maximum;}else if(s->HasMaximum) {d->Maximum=s->Maximum;d->HasMaximum=1;}
    if(d->HasMinimum) {if(s->HasMinimum) d->Minimum=d->Minimum<s->Minimum?d->Minimum:s->Minimum;}else if(s->HasMinimum) {d->Minimum=s->Minimum;d->HasMinimum=1;}return self;
}
REIMPL_REPLACE(0x1404b3f10,leaf::Assign_Override_Record_UC);
bool Attach_Object_Parallel_Vectors_UC(void* self,void** record) {
    auto** slot=reinterpret_cast<AttachRecord**>(record);auto* p=static_cast<ParallelOwner*>(self);if(!(*slot)->Object||(*slot)->Owner) return false;
    U64 type=reinterpret_cast<U64>(GameObject_Get_Effective_Type_OV((*slot)->Object));if(p->Types.Last==p->Types.End) Insert_Qword_Vector_TB(&p->Types,p->Types.Last,&type);else {*p->Types.Last=type;++p->Types.Last;}
    auto append=[](Vector<U32>& v,U32 value) {if(v.Last==v.End) Insert_Dword_Reallocate_TA(&v,v.Last,&value);else {*v.Last=value;++v.Last;}};
    append(p->First,0xfffffffe);append(p->Second,0);append(p->Third,0xffffffff);
    auto* o=(*slot)->Object;void* signal=o?o->SignalMember:nullptr;void* generator=statics::Signal_Generator();Attach_Signal_If_Present_QP(generator,signal,self,0x1a);
    o=(*slot)->Object;signal=o?o->SignalMember:nullptr;generator=statics::Signal_Generator();Attach_Signal_If_Present_QP(generator,signal,self,0x10);
    auto* value=reinterpret_cast<const U64*>(&(*slot)->Object);if(p->Objects.Last==p->Objects.End) Insert_Qword_Vector_TB(&p->Objects,p->Objects.Last,value);else {*p->Objects.Last=*value;++p->Objects.Last;}(*slot)->Owner=self;return true;
}
REIMPL_REPLACE(0x1406bfb40,leaf::Attach_Object_Parallel_Vectors_UC);
void Replace_Story_Parameters_UC(void* self,const void* match,const void* replacement) {
    auto* p=static_cast<StoryParameters*>(self);if(p->Kind==18) return;auto* key=static_cast<const game_stl::String*>(match);auto* value=static_cast<const game_stl::String*>(replacement);game_stl::String temp;temp.Pointer=nullptr;temp.Size=0;temp.Capacity=15;char buffer[256];
    for(std::int32_t i=0;i<3;++i) {auto& field=p->Parameters[i];const char* src=field.c_str();char* dst=buffer;char c;do {c=*src++;*dst++=c;}while(c);foundation::Uppercase(buffer);Assign_String_TA(&temp,buffer,std::strlen(buffer));
        if(temp.Size==key->Size&&std::memcmp(temp.c_str(),key->c_str(),temp.Size)==0) {if(&field!=value) Assign_String_TA(&field,value->c_str(),value->Size);Story_Log_Printf_NL("EVENT %s, Param %d, replacing %s with %s\015\012",p->Name.c_str(),i,key->c_str(),value->c_str());}}
    if(temp.Capacity>=16) game_stl::Deallocate_Bytes(temp.Pointer,temp.Capacity+1);
}
REIMPL_REPLACE(0x14045db20,leaf::Replace_Story_Parameters_UC);
void Populate_Component_Buttons_UC(void* self,U8 enabled) {
    if(!enabled) {for(std::int32_t id=0x50;id<=0x59;++id) {void* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));
        // Signature from call site 1403e6578: slot 15, RCX receiver and DL=1; R8 is vtable scratch.
        reinterpret_cast<void(*)(void*,U8)>((*static_cast<void***>(button))[15])(button,1);Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(~UP{0}),0);}return;}
    auto* p=static_cast<ComponentOwner*>(self);auto count=Owned_Named_Category_Count(0x50);auto* data=static_cast<Panel*>(p->Panel)->Data;
    auto* first=reinterpret_cast<DynamicVectorClass<void*>*>(data->First);p->FirstCount=first->ActiveCount;Populate_Buttons_TK(self,first,first->ActiveCount<count?first->ActiveCount:count,count,0x50);
    count=Owned_Named_Category_Count(0x55);data=static_cast<Panel*>(p->Panel)->Data;auto* second=reinterpret_cast<DynamicVectorClass<void*>*>(data->Second);p->SecondCount=second->ActiveCount;Populate_Buttons_TK(self,second,second->ActiveCount<count?second->ActiveCount:count,count,0x55);
}
REIMPL_REPLACE(0x1403e6550,leaf::Populate_Component_Buttons_UC);
}

namespace {
struct CollisionStateUC { U8 Pad[0xec];U32 State; };FIELD(CollisionStateUC,State,0xec);
struct CollisionObjectUC { void** Vtable;U8 Pad[0xa0];CollisionStateUC* State; };FIELD(CollisionObjectUC,State,0xa8);
struct CollisionOwnerUC { U8 Pad[0xb8];U32 Count; };FIELD(CollisionOwnerUC,Count,0xb8);
struct SelectionObjectUC { U8 Pad[0xc8];U8 Selected,Enabled;U8 PadCA[0x13e];U32 Id; };FIELD(SelectionObjectUC,Selected,0xc8);FIELD(SelectionObjectUC,Enabled,0xc9);FIELD(SelectionObjectUC,Id,0x208);
struct SelectionNodeUC { SelectionNodeUC* Left;SelectionNodeUC* Parent;SelectionNodeUC* Right;U8 Color,Nil;U8 Pad[0xe];SelectionObjectUC* Object; };FIELD(SelectionNodeUC,Nil,0x19);FIELD(SelectionNodeUC,Object,0x28);
struct SelectionOwnerUC { U8 Pad[8];SelectionNodeUC* Head;U64 Count; };FIELD(SelectionOwnerUC,Head,8);FIELD(SelectionOwnerUC,Count,0x10);
}
namespace leaf {
std::uintptr_t Create_Indexed_Collision_UC(void* self,void* object) {
    auto* o=static_cast<CollisionObjectUC*>(object);if(!o||!o->State) return 0;
    o->State->State=0;auto* p=static_cast<CollisionOwnerUC*>(self);U32 index=p->Count;p->Count=index+1;
    auto* result=reimpl::original<void*(*)(void*,std::int32_t)>(0x140687db0)(object,static_cast<std::int32_t>(index));
    if(result) {Index_Referenced_Objects_TS(self,result);return 0;}
    // Signature from call site 1405090e6: RCX object and EDX=1; other registers volatile.
    result=reinterpret_cast<void*(*)(void*,U32)>(o->Vtable[2])(object,1);if(!result) return 0;
    // Signature from call site 140509100: RCX result, EDX=0; R8 is vtable scratch. Rule 9 preserves all integer positions.
    return reinterpret_cast<UP(*)(void*,U32,UP,UP)>((*static_cast<void***>(result))[40])(result,0,0,0);
}
REIMPL_REPLACE(0x140509090,leaf::Create_Indexed_Collision_UC);
void Resize_Reference_Lists_UC(void* self,U64 count) {
    auto* v=static_cast<Vector<game_stl::List>*>(self);auto size=v->size();
    if(count<size) {auto* end=v->First+count;Destroy_Reference_List_Range_MC(end,v->Last);v->Last=end;}
    else if(count>size) {
        if(count>v->capacity()) {
            // The original home byte is unspecified; the recovered construction helper ignores its value.
            U8 ignored=0;Grow_Reference_Lists_TE(self,count,&ignored);return;
        }
        v->Last=engine::lua::Construct_Event_Lists(v->Last,count-size);
    }
}
REIMPL_REPLACE(0x14025aed0,leaf::Resize_Reference_Lists_UC);
std::uint32_t Collect_Selected_Objects_UC(void* self,void* output,U8 selected,U8 requireEnabled) {
    auto* p=static_cast<SelectionOwnerUC*>(self);auto* v=static_cast<Vector<SelectionObjectUC*>*>(output);v->Last=v->First;if(p->Count<1) return 0;
    for(auto* n=p->Head->Left;n!=p->Head;) {
        auto* object=n->Object;
        if(object&&(!requireEnabled||object->Enabled)&&object->Selected==selected) {
            bool duplicate=false;if(!selected) for(auto* it=v->First;it!=v->Last;++it) if((*it)->Id==object->Id) {duplicate=true;break;}
            if(!duplicate) {if(v->Last==v->End) Insert_Qword_Vector_TB(v,v->Last,reinterpret_cast<const U64*>(&object));else *v->Last++=object;}
        }
        if(n->Right->Nil) {auto* parent=n->Parent;while(!parent->Nil&&n==parent->Right) {n=parent;parent=parent->Parent;}n=parent;}
        else {n=n->Right;while(!n->Left->Nil) n=n->Left;}
    }
    return static_cast<U32>(v->size());
}
REIMPL_REPLACE(0x140478f90,leaf::Collect_Selected_Objects_UC);
}

namespace {
struct Float3UC { float X,Y,Z; };static_assert(sizeof(Float3UC)==12);
}
namespace leaf {
std::uint32_t Remove_Or_Fade_Audio_UC(void* self,void* object,float duration) {
 return audio::Stop_SFX_Definition(*static_cast<audio::SoundManagerStorage*>(self),object,duration,*engine::simulation::Synchronizer_Field<std::int32_t,0x20>(),audio::Primary_Audio());
}
REIMPL_REPLACE(0x1402d5a30,leaf::Remove_Or_Fade_Audio_UC);
bool Read_Mesh_Buffers_UC(void* self) { return engine::graphics::Read_Mesh_CPU_Arrays_Entry(self); }
}

namespace {
struct PathTypeUC { U8 Pad[0x48];U32 Kind; };FIELD(PathTypeUC,Kind,0x48);
struct PathDataUC { U8 Pad[0x36];U8 Enabled; };FIELD(PathDataUC,Enabled,0x36);
struct PathObjectUC { U8 Pad[0x84];Float3UC Angles;U8 Pad90[0x18];PathTypeUC* Type;U8 PadB0[0x1e8];PathDataUC* Data; };FIELD(PathObjectUC,Angles,0x84);FIELD(PathObjectUC,Type,0xa8);FIELD(PathObjectUC,Data,0x298);
struct PathOwnerUC { U8 Pad[0x28];PathObjectUC* Object; };FIELD(PathOwnerUC,Object,0x28);
struct PathUC { U8 Pad[0x18];Vector<U8> Entries;U8 Pad30[0x30];U32 Cursor;U8 Pad64[9];U8 Active; };FIELD(PathUC,Entries,0x18);FIELD(PathUC,Cursor,0x60);FIELD(PathUC,Active,0x6d);
}
namespace leaf {
void* Compute_Path_Angles_UC(void* self,void* output,void* path) {
    auto* p=static_cast<PathOwnerUC*>(self);auto* out=static_cast<Float3UC*>(output);auto* route=static_cast<PathUC*>(path);
    if(!route) {*out=p->Object->Angles;return output;}
    auto* type=p->Object->Type;
    if(!route->Active) {
        U8 enabled=p->Object->Data->Enabled;bool end=Is_Animation_At_End_ST(p->Object);
        if(type->Kind==16&&!end&&enabled) {float direction[2];Degrees_To_Cos_Sin_LB_Entry(&p->Object->Angles,direction);float angle=Scaled_Field_38C_By_Mode(p->Object->Data);if(Type_Code_Or_Zero(self)!=13) {U32 bits;std::memcpy(&bits,&angle,4);bits^=0x80000000;std::memcpy(&angle,&bits,4);}Rotate_Vec2_By_Angle_KS_Entry(direction,angle);Float3UC to{direction[0],direction[1],0},zero{};Direction_To_Euler_BV(output,&zero,&to);}
        else *out=p->Object->Angles;
        return output;
    }
    Float3UC zero{};
    if(leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) {Direction_To_Euler_BV(output,&zero,Vector52_Last_Tail_Or_Global(&route->Entries));return output;}
    Float3UC direction{};if(!Get_Path_Segment_Delta(path,route->Cursor,&direction.X)) {*out={};return output;}
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 140640e5b: slot 70, only RCX defined after the preceding call; RAX pointer result.
    void* obstacle=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(manager))[70])(manager);
    if(obstacle) {Float3UC scratch;float* extra=Compute_Obstacle_Steering_TR(obstacle,&scratch.X,&direction.X,p->Object);direction.X+=extra[0];direction.Y+=extra[1];direction.Z+=extra[2];normalize_constraint_vector(&direction.X);}
    Direction_To_Euler_BV(output,&zero,&direction);return output;
}
REIMPL_REPLACE(0x140640cc0,leaf::Compute_Path_Angles_UC);
}

namespace {
// MultiLinkedListClass<GameObjectClass>, RTTI at vtable 14085b970.
struct MembershipListUC { void** Vtable;void* SentinelNext;void* SentinelPrev;U64 A,B,C;U32 Count,Mode;std::int32_t Id;U8 Pad3C[4];void* Tail; };
FIELD(MembershipListUC,SentinelNext,8);FIELD(MembershipListUC,SentinelPrev,0x10);FIELD(MembershipListUC,A,0x18);FIELD(MembershipListUC,B,0x20);FIELD(MembershipListUC,C,0x28);FIELD(MembershipListUC,Count,0x30);FIELD(MembershipListUC,Mode,0x34);FIELD(MembershipListUC,Id,0x38);FIELD(MembershipListUC,Tail,0x40);static_assert(sizeof(MembershipListUC)==0x48);
struct MembershipLoadUC { Vector<U64> Objects;void* List; };FIELD(MembershipLoadUC,List,0x18);static_assert(sizeof(MembershipLoadUC)==0x20);
struct AngleConfigUC { U8 Pad[0x48];U32 Kind;U8 Pad4C[2];U8 Bone;U8 Pad4F[0x1b1];float Yaw,Pitch;U8 Pad208[0x2bc];float BoneYaw; };FIELD(AngleConfigUC,Kind,0x48);FIELD(AngleConfigUC,Bone,0x4e);FIELD(AngleConfigUC,Yaw,0x200);FIELD(AngleConfigUC,Pitch,0x204);FIELD(AngleConfigUC,BoneYaw,0x4c4);
struct AngleObjectUC { U8 Pad[0x2a0];void* Render; };FIELD(AngleObjectUC,Render,0x2a0);
struct AngleOwnerUC { U8 Pad[0x10];AngleObjectUC* Object;U8 Pad18[8];AngleConfigUC* Config;U8 Pad28[4];std::int32_t Bone; };FIELD(AngleOwnerUC,Object,0x10);FIELD(AngleOwnerUC,Config,0x20);FIELD(AngleOwnerUC,Bone,0x2c);
struct RenderHolderUC { U8 Pad[0x48];void* Model; };FIELD(RenderHolderUC,Model,0x48);
}
namespace leaf {
std::uint32_t Load_Membership_List_UC(void* input,void** output) {
    auto* reader=static_cast<ChunkReaderClass*>(input);MembershipLoadUC* context=nullptr;std::int32_t count=0,index=0;U8 result=1;
    while(reader->Open_Micro_Chunk()) {
        auto id=reader->Cur_Micro_Chunk_Id();
        if(id==6) {
            result&=static_cast<U8>(reader->Read(&count,4,nullptr));auto* list=static_cast<MembershipListUC*>(*output);
            if(!list) {list=static_cast<MembershipListUC*>(engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects));*output=list;}
            else while(statics::List_First_Or_Null<8,0x18>(reinterpret_cast<U8*>(list))) {void* scratch[2];Take_First_Membership(list,scratch);}
            context=static_cast<MembershipLoadUC*>(game_stl::Game_New(0x20));if(context) {context->List=nullptr;context->Objects={nullptr,nullptr,nullptr};}context->List=*output;
            foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1404f97d0)),context);
            Resize_Zero_Qwords_UC(&context->Objects,static_cast<U64>(static_cast<std::int64_t>(count)));
        } else if(id==5) {U64 saved=0;result&=static_cast<U8>(reader->Read(&saved,8,nullptr));foundation::enqueue_reference_fixup(reinterpret_cast<U64>(context->Objects.First+index),saved,0,0);++index;}
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1404f9590,leaf::Load_Membership_List_UC);
bool Within_Attachment_Angles_UC(void* self,const float* point) {
    static const auto mode=[] {
        if (!engine::development::Background()) return 0;
        const auto value=engine::development::Environment("EAW_FORK_AIM");
        // Callers outside a nearby search only get the arc classification.
        return value=="arc" || value=="search" ? 1 : value=="verify" || value=="search-verify" ? 2 : 0;
    }();
    Aim_Angles once;
    once.Classify=mode!=0;
    once.Verify=mode==2;
    return Test_Attachment_Angles(self, point, once);
}
bool Test_Search_Angles(void* self, const float* point, Search_Aim& search) {
    Aim_Angles once;
    once.Classify=true;
    once.Verify=search.Verify;
    once.Search=&search;
    return Test_Attachment_Angles(self, point, once);
}
bool Test_Attachment_Angles(void* self, const float* point, Aim_Angles& angles_cache) {
    auto* p=static_cast<AngleOwnerUC*>(self);auto* config=p->Config;if(config->Kind-5>5||!p->Object) return false;
    auto* inverse = angles_cache.Inverse;
    bool reused=false;
    if (!angles_cache.Ready || config->Bone) {
        float matrix[12];std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),sizeof(matrix));
        if(!config->Bone) {
            float position[3]{};if(!Get_Attachment_Matrices_TM(self,position,matrix,nullptr)) return false;
            matrix[3]=position[0];matrix[7]=position[1];matrix[11]=position[2];
        } else {
            auto* holder=static_cast<RenderHolderUC*>(p->Object->Render);void* render=holder->Model;
            if(render) {
                // Signature from call site 140383e17: RCX receiver only; prior helper clobbered all other volatile arguments.
                auto* type=reinterpret_cast<TypeLink*(*)(void*)>((*static_cast<void***>(render))[4])(render);
                while(type&&type!=engine::graphics::Hierarchy_Type<TypeLink>()) type=type->Next;if(!type) render=nullptr;
            }
            alHModel_Copy_Matrix_NF(render,p->Bone,matrix);
        }
        // Preserve every lazy pose/parent callback. Reuse only the inverse
        // of the exact 12 floats returned by the most recent call.
        if (angles_cache.Search) {
            using Profile=engine::simulation::Work_Profile;
            const auto result=angles_cache.Search->Resolve(matrix,angles_cache.Inverse,Invert_Uniform_Scale_Transform_BW);
            if (result==Search_Aim::Result::Mismatch) {
                std::fprintf(stderr,"Fork search inverse mismatch=1\n");
                std::fflush(stderr);
                std::abort();
            }
            reused=result==Search_Aim::Result::Hit;
            Profile::Hit(reused ? Profile::InverseHits : Profile::InverseMisses);
        } else if (config->Bone && angles_cache.Classify && angles_cache.Bone_Ready &&
            !std::memcmp(matrix,angles_cache.Bone_Matrix,sizeof matrix)) {
            reused=true;
        } else {
            Invert_Uniform_Scale_Transform_BW(matrix,inverse);
            angles_cache.Bone_Ready=config->Bone && angles_cache.Classify;
            if (angles_cache.Bone_Ready) std::memcpy(angles_cache.Bone_Matrix,matrix,sizeof matrix);
        }
        angles_cache.Ready = !config->Bone;
    }
    float transformed[3];
    for(int i=0;i<3;++i) transformed[i]=((inverse[i*4]*point[0]+inverse[i*4+1]*point[1])+inverse[i*4+2]*point[2])+inverse[i*4+3];
    const auto exact=[&] {
    float zero[3]{},angles[4];Direction_To_Euler_BV(angles,zero,transformed);
    if(config->Bone) {float angle=::Wrap_Degrees_180(angles[2]+90.0f);U32 bits;std::memcpy(&bits,&angle,4);bits&=0x7fffffff;std::memcpy(&angle,&bits,4);return !(angle>p->Config->BoneYaw);}
    float yaw=angles[2];if(yaw>180.0f) yaw-=360.0f;float absYaw=static_cast<float>(foundation::Absolute(static_cast<double>(yaw)));if(absYaw>p->Config->Yaw/2.0f) return false;
    float pitch=static_cast<float>(foundation::Absolute(static_cast<double>(angles[1])));return !(pitch>p->Config->Pitch/2.0f);
    };
    if (!angles_cache.Classify) return exact();
    using namespace engine::targeting;
    const auto result=Test_Arc(transformed,config->Bone!=0,
        config->Bone ? config->BoneYaw : config->Yaw*.5f,config->Bone ? 0.f : config->Pitch*.5f);
    const bool answer=result==Arc::Uncertain ? exact() : result==Arc::Inside;
    if (angles_cache.Verify) {
        if (result!=Arc::Uncertain && answer!=exact()) {
            std::fprintf(stderr,"Fork firing arcs mismatch=1\n");
            std::fflush(stderr);
            std::abort();
        }
        static thread_local std::uint64_t classified=0, fallback=0, hits=0;
        if (result==Arc::Uncertain) ++fallback; else ++classified;
        hits+=reused;
        const auto n=classified+fallback;
        if (!(n&(n-1))) std::fprintf(stderr,
            "Fork firing arcs classified=%llu exact=%llu reused=%llu mismatch=0\n",classified,fallback,hits);
    }
    return answer;
}
REIMPL_REPLACE(0x140383ba0,leaf::Within_Attachment_Angles_UC);
}

namespace {
struct TaskUC { void** Vtable;U8 Pad[0x98];void* Object; };FIELD(TaskUC,Object,0xa0);
struct TaskEntryUC { TaskUC* Task;std::int32_t Last,Interval; };FIELD(TaskEntryUC,Last,8);FIELD(TaskEntryUC,Interval,0xc);static_assert(sizeof(TaskEntryUC)==16);
struct TaskOwnerUC { U8 Pad[0x18];Vector<TaskEntryUC> Tasks;Vector<void*> Candidates;void* Disabled; };FIELD(TaskOwnerUC,Tasks,0x18);FIELD(TaskOwnerUC,Candidates,0x30);FIELD(TaskOwnerUC,Disabled,0x48);
struct TaskTypeUC { U8 Pad[0xf8];game_stl::String Name; };FIELD(TaskTypeUC,Name,0xf8);
struct TaskCandidateUC { U8 Pad[0x50];U32 Id;U8 Pad54[0x244];TaskTypeUC* Type; };FIELD(TaskCandidateUC,Id,0x50);FIELD(TaskCandidateUC,Type,0x298);
}
namespace leaf {
void Update_Weighted_Tasks_UC(void* self,std::int32_t tick) {
    auto* p=static_cast<TaskOwnerUC*>(self);if(p->Disabled) return;Vector<U64> pending{};
    for(auto* candidate=p->Candidates.First;candidate!=p->Candidates.Last;++candidate) {
        if(!*candidate) continue;bool present=false;for(auto* entry=p->Tasks.First;entry!=p->Tasks.Last;++entry) if(entry->Task&&entry->Task->Object==*candidate) {present=true;break;}
        if(!present) {U64 value=reinterpret_cast<U64>(*candidate);if(pending.Last==pending.End) Insert_Qword_Vector_TB(&pending,pending.Last,&value);else *pending.Last++=value;}
    }
    for(auto* it=pending.First;it!=pending.Last;++it) if(*it&&!static_cast<U8>(Select_Weighted_Target_TV(self,reinterpret_cast<void*>(*it)))) {auto* object=reinterpret_cast<TaskCandidateUC*>(*it);Debug_Printf("WARNING - Cannot find something for %s(id=%d) to do!\012",object->Type->Name.c_str(),object->Id);}
    auto* entry=p->Tasks.First;
    while(entry!=p->Tasks.Last) {
        auto* task=entry->Task;
        if(task) {
            U32 pass=static_cast<U32>(entry->Interval);
            if(entry->Interval>0) {pass+=static_cast<U32>(entry->Last);if(static_cast<std::int32_t>(pass)<=tick) {
                // Signature from call site 1406ab85f: RCX task, EDX tick, R8 task all defined.
                reinterpret_cast<void(*)(void*,std::int32_t,void*)>(task->Vtable[7])(task,tick,task);task=entry->Task;entry->Last=tick;pass=0;
            }}
            // Signature from call site 1406ab86f: RCX/R8 task; EDX interval or wrapped deadline on the no-update path, volatile otherwise; AL result.
            U8 finished=reinterpret_cast<U8(*)(void*,U32,void*)>(task->Vtable[8])(task,pass,task);
            if(finished!=1) {++entry;continue;}
            task=entry->Task;
            // Signature from call site 1406ab87c: RCX task only defined after prior call.
            reinterpret_cast<void(*)(void*)>(task->Vtable[9])(task);task=entry->Task;
            if(task) reinterpret_cast<void*(*)(void*,U32)>(task->Vtable[0])(task,1);entry->Task=nullptr;
        }
        std::memmove(entry,entry+1,static_cast<std::size_t>(p->Tasks.Last-(entry+1))*sizeof(TaskEntryUC));--p->Tasks.Last;
    }
    if(pending.First) game_stl::Deallocate_Bytes(pending.First,pending.capacity()*8);
}
REIMPL_REPLACE(0x1406ab6f0,leaf::Update_Weighted_Tasks_UC);
}

namespace {
struct PriceFactionUC { U8 Pad[0x10b];U8 Disabled; };FIELD(PriceFactionUC,Disabled,0x10b);
struct PricePlayerUC { U8 Pad[0x62];U8 Disabled;U8 Pad63[5];PriceFactionUC* Faction;U8 Pad70[0x2f0];void* Adjustment;U8 Pad368[0x58];U8 FixedPrice; };FIELD(PricePlayerUC,Disabled,0x62);FIELD(PricePlayerUC,Faction,0x68);FIELD(PricePlayerUC,Adjustment,0x360);FIELD(PricePlayerUC,FixedPrice,0x3c0);
struct PriceTechUC { U8 Pad[0x148];std::int32_t Level; };FIELD(PriceTechUC,Level,0x148);
struct PriceObjectUC { U8 Pad[0x58];std::int32_t Owner;U8 Pad5C[0x5c];PriceTechUC* Tech;U8 PadC0[0x10];void* Modifiers; };FIELD(PriceObjectUC,Owner,0x58);FIELD(PriceObjectUC,Tech,0xb8);FIELD(PriceObjectUC,Modifiers,0xd0);
struct PriceKeyUC { U64 Unknown;UP Key; };FIELD(PriceKeyUC,Key,8);static_assert(sizeof(PriceKeyUC)==16);
struct PriceTypeUC { U8 Pad[0xc4];U8 Divide;U8 PadC5[0x7a7];std::int32_t TechCount;U8 Pad870[0x2c];std::int32_t Level;U8 Pad8A0[0x66c];U32 Special;U8 PadF10[0x10];PriceKeyUC* Keys;std::int32_t KeyCount; };FIELD(PriceTypeUC,Divide,0xc4);FIELD(PriceTypeUC,TechCount,0x86c);FIELD(PriceTypeUC,Level,0x89c);FIELD(PriceTypeUC,Special,0xf0c);FIELD(PriceTypeUC,Keys,0xf20);FIELD(PriceTypeUC,KeyCount,0xf28);
struct PriceAdjustmentUC { U8 Pad[0x28];float Multiplier; };FIELD(PriceAdjustmentUC,Multiplier,0x28);
}
namespace leaf {
float Compute_Production_Price_UC(void*,void* type,void* object) {
    if(!type) return (std::numeric_limits<float>::max)();auto* p=static_cast<PriceObjectUC*>(object);auto* t=static_cast<PriceTypeUC*>(type);
    auto lookup=[&]() {return static_cast<PricePlayerUC*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Owner));};
    if(lookup()->FixedPrice) return 5.0f;float base=Slot2_Child_Or_Scaled_890(type,nullptr),modifier=1.0f;
    if(p->Modifiers) modifier=Reduce_Key_Modifiers_TT(p->Modifiers,object,reinterpret_cast<U64>(type));
    float tier=1.0f;auto* tech=p->Tech;
    bool allowed=true;if(t->TechCount>0) {if(t->Special>0) allowed=false;else if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x5f,-1)) allowed=false;}
    if(allowed&&Player_Is_Ready(type)&&tech&&static_cast<U32>(tech->Level)-1<=4) {
        auto difference=static_cast<std::int32_t>(static_cast<U32>(tech->Level)-static_cast<U32>(t->Level)-1);if(difference>=0) {U32 index=static_cast<U32>(difference);if(index>3) index=4;tier=engine::config::Current_Production_Configuration().Tech_Speed[index];}
    }
    U32 total=0;tech=p->Tech;if(tech&&t->Divide==1) for(std::int32_t i=0;i<t->KeyCount;++i) if(t->Keys[i].Key) total+=static_cast<U32>(Count_Entries_With_Key(tech,t->Keys[i].Key));
    std::int32_t divisor=static_cast<std::int32_t>(total);if(divisor<1) divisor=1;float adjustment=1.0f;
    if(lookup()) {auto* player=lookup();if(player->Adjustment&&!player->Disabled) {player=lookup();adjustment=static_cast<PriceAdjustmentUC*>(Get_Adjustment_KZ(player->Adjustment))->Multiplier;}}
    bool promoted=Target_Field_2f4_Not_Minus_One(object);float faction=1.0f;auto* player=lookup();if(player&&player->Faction&&!player->Faction->Disabled) faction=engine::production::Faction_Time_Factor(player->Faction,static_cast<std::int32_t>(promoted));
    return ((((modifier*base)*tier)*adjustment)*faction)/static_cast<float>(divisor);
}
REIMPL_REPLACE(0x140400370,leaf::Compute_Production_Price_UC);
}

namespace {
struct ConnectionDescriptionUC { game_stl::WString Text[12];std::uint16_t Flags;U8 Pad182[6];game_stl::WString Access,Link;U64 Bandwidth; };
FIELD(ConnectionDescriptionUC,Text,0);FIELD(ConnectionDescriptionUC,Flags,0x180);FIELD(ConnectionDescriptionUC,Access,0x188);FIELD(ConnectionDescriptionUC,Link,0x1a8);FIELD(ConnectionDescriptionUC,Bandwidth,0x1c8);static_assert(sizeof(ConnectionDescriptionUC)==0x1d0);
ConnectionDescriptionUC* Allocate_Descriptions_UC(U64 count) {
    U64 bytes=count>0xffffffffffffffffULL/0x1d0?0xffffffffffffffffULL:count*0x1d0;if(bytes>0xfffffffffffffff7ULL) bytes=0xffffffffffffffffULL;else bytes+=8;
    auto* block=static_cast<U64*>(reimpl::original<void*(*)(U64)>(0x140769c9c)(bytes));if(!block) return nullptr;*block=count;auto* storage=reinterpret_cast<ConnectionDescriptionUC*>(block+1);
    for(U64 i=0;i<count;++i) {auto& record=storage[i];auto empty=[](game_stl::WString& s) {s.Pointer=nullptr;s.Size=0;s.Capacity=7;};for(auto& text:record.Text) empty(text);record.Flags=0;empty(record.Access);empty(record.Link);record.Bandwidth=0;}
    return storage;
}
}
namespace leaf {
void Resize_Connection_Descriptions_UC(void* self,std::int32_t count,U8 setCount,U8 preserve) {
    auto* v=static_cast<DynamicVectorClass<ConnectionDescriptionUC>*>(self);
    if(!count) {
        if(v->Vector) {if(v->IsAllocated) statics::Free_Vector_Class_Storage(reinterpret_cast<statics::VectorClassLayout*>(self));else Destroy_Wide_Record_Array_KP(v->Vector,3);v->VectorMax=0;v->Vector=nullptr;v->ActiveCount=0;}
    } else {
        U64 size=static_cast<U64>(static_cast<std::int64_t>(count));ConnectionDescriptionUC* storage;
        if(v->IsAllocated) {
            using Heap=void*(*)();void* heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
            if(v->Vector) storage=static_cast<ConnectionDescriptionUC*>((*reimpl::at<void*(*)(void*,U32,void*,U64)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,v->Vector,size*0x1d0));
            else storage=static_cast<ConnectionDescriptionUC*>((*reimpl::at<void*(*)(void*,U32,U64)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,size*0x1d0));
        } else {
            storage=Allocate_Descriptions_UC(size);
            if(v->Vector) {if(preserve) {std::int32_t limit=count<v->VectorMax?count:v->VectorMax;for(std::int32_t i=0;i<limit;++i) Copy_Connection_Description_TU(storage+i,v->Vector+i);}Destroy_Wide_Record_Array_KP(v->Vector,3);}
        }
        if(v->Vector) {if(v->ActiveCount>count) v->ActiveCount=count;}else v->ActiveCount=0;
        v->Vector=storage;v->VectorMax=static_cast<std::int32_t>(static_cast<U32>(count)&0x7fffffff);
    }
    if(setCount) v->ActiveCount=v->VectorMax;
}
REIMPL_REPLACE(0x140226b50,leaf::Resize_Connection_Descriptions_UC);
}

namespace {
struct PathRecord52UC { Float3UC Position;U8 Pad[40]; };FIELD(PathRecord52UC,Position,0);static_assert(sizeof(PathRecord52UC)==52);
struct MovementDataUC { U8 Pad[0x200];Vector<PathRecord52UC> Path; };FIELD(MovementDataUC,Path,0x200);
struct MovementObjectUC { U8 Pad[0x78];Float3UC Position;U8 Pad84[0x24];MovementDataUC* Data; };FIELD(MovementObjectUC,Position,0x78);FIELD(MovementObjectUC,Data,0xa8);
void Fast_Normalize2_UC(float& x,float& y) {
    float length=x*x+y*y;if(length>0.0f) {std::int32_t bits;std::memcpy(&bits,&length,4);bits=static_cast<std::int32_t>(0x5f375a86-(bits>>1));float inverse;std::memcpy(&inverse,&bits,4);float half=length*0.5f;inverse*=1.5f-(half*inverse)*inverse;inverse*=1.5f-(half*inverse)*inverse;x*=inverse;y*=inverse;}
}
void Normalize2_UC(float& x,float& y,bool reverseOrder=false) {
    float squared=reverseOrder?y*y+x*x:x*x+y*y;float length=foundation::Square_Root(squared);if(length>0.0f) {float inverse=1.0f/length;x*=inverse;y*=inverse;}
}
}
namespace leaf {
void Advance_Movement_Path_UC(void* self) {
    auto* p=static_cast<MovementObjectUC*>(self);if(!p->Data) return;auto* path=&p->Data->Path;if(static_cast<U32>(path->size())<2) return;
    auto* second=static_cast<Float3UC*>(Get_Entry_Clamped(path,1));float baseX=second->X,baseY=second->Y;auto* first=static_cast<Float3UC*>(Get_Entry_Clamped(path,0));float x=baseX-first->X,y=baseY-first->Y;Fast_Normalize2_UC(x,y);
    if(static_cast<std::int32_t>(path->size())==2) {float nx=x,ny=y;Normalize2_UC(nx,ny,true);float dot=(p->Position.X-baseX)*nx+ny*(p->Position.Y-baseY);if(!(static_cast<double>(dot)<-0.001)) {Build_Movement_Preview_TT(self,path,0.0f);return;}}
    while(static_cast<U32>(path->size())>=3) {
        second=static_cast<Float3UC*>(Get_Entry_Clamped(path,1));baseX=second->X;baseY=second->Y;auto* third=static_cast<Float3UC*>(Get_Entry_Clamped(path,2));float nextX=third->X-baseX,nextY=third->Y-baseY;Fast_Normalize2_UC(nextX,nextY);
        float bisectX=x+nextX,bisectY=y+nextY;
        if(bisectX==0.0f&&bisectY==0.0f) Normalize2_UC(x,y,true);
        else {Fast_Normalize2_UC(bisectX,bisectY);x=bisectX;y=bisectY;Normalize2_UC(x,y);}
        float dot=(p->Position.Y-baseY)*y+x*(p->Position.X-baseX);if(static_cast<double>(dot)<-0.001) break;
        reimpl::original<void(*)(void*,U32)>(0x140550670)(path,0);x=nextX;y=nextY;
    }
    reimpl::original<void(*)(void*,U32,const void*)>(0x140550c60)(path,0,&p->Position);
}
REIMPL_REPLACE(0x14050aad0,leaf::Advance_Movement_Path_UC);
}

namespace {
using BuildItemPackedUC=engine::production::Construction_Record;
struct BuildNodeUC { U8 Pad[0x18];U8 Records[0x28]; };FIELD(BuildNodeUC,Records,0x18);
struct BuildOwnerUC { U8 Pad[8];DynamicVectorClass<BuildItemPackedUC*> First,Second;void* States[2];U8 FirstTree[0x40];U8 SecondTree[0x40]; };FIELD(BuildOwnerUC,First,8);FIELD(BuildOwnerUC,Second,0x20);FIELD(BuildOwnerUC,States,0x38);FIELD(BuildOwnerUC,FirstTree,0x48);FIELD(BuildOwnerUC,SecondTree,0x88);
}
namespace leaf {
std::uint32_t Load_Construction_State_UC(void* self,void* input) {
    auto* p=static_cast<BuildOwnerUC*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    engine::production::Saved_Queue queues[2];bool seen[2]{};
    std::int32_t savedId=0;U8 result=1;std::size_t state=0;
    while(reader->Open_Chunk()) {
        auto id=reader->Cur_Chunk_Id();
        if(id==7) {
            if(state>=2)result=0;
            else result&=static_cast<U8>(Load_Build_State_TV(p->States[state++],input));
        }
        else if(id==8||id==11) {
            void* object=nullptr;savedId=0;
            while(reader->Open_Chunk()) {auto child=reader->Cur_Chunk_Id();
                if(child==(id==8?9U:12U)) {while(reader->Open_Micro_Chunk()) {if(reader->Cur_Micro_Chunk_Id()==(id==8?9U:10U)) {result&=static_cast<U8>(reader->Read(&savedId,4,nullptr));object=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<U32>(savedId));}result&=static_cast<U8>(reader->Close_Micro_Chunk());}}
                else if(child==(id==8?10U:13U)&&object) {BuildNodeUC* node[2];auto** found=static_cast<BuildNodeUC**>(Insert_Identity_Tree_QP(id==8?static_cast<void*>(p->FirstTree):p->SecondTree,node,&object));result&=Load_Keyed_Records_TK((*found)->Records,input);}
                result&=static_cast<U8>(reader->Close_Chunk());
            }
        } else if(id==14||id==15) {
            const auto group=id-14;
            if(seen[group]||!queues[group].Read(*reader))result=0;
            seen[group]=true;
        }
        if(!reader->Close_Chunk())return 0;
    }
    if(!result||state!=2||!seen[0]||!seen[1])return 0;
    // Resolve all type IDs before appending either queue.
    void* types[2][engine::production::Saved_Queue::Capacity];
    for(int side=0;side<2;++side)for(int i=0;i<queues[side].Count;++i){
        types[side][i]=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),queues[side].Type[i]);
        if(!types[side][i])return 0;
    }
    for(int side=0;side<2;++side){
        const auto& q=queues[side];
        auto* v=side?&p->Second:&p->First;
        for(int i=0;i<q.Count;++i){
            if(v->ActiveCount>=v->VectorMax){
                auto extra=v->VectorMax/10;
                if(extra<10)extra=10;
                Resize_Pointer_Vector_BV(v,static_cast<U32>(v->VectorMax+extra),0,1);
            }
            auto* item=static_cast<BuildItemPackedUC*>(game_stl::Game_New(sizeof(BuildItemPackedUC)));
            if(!item)return 0;
            *item={};
            engine::production::Install_Construction_Table(item);
            item->Type=types[side][i];
            item->Time=q.Time[i];
            item->Player=q.Player[i];
            item->Flags=q.Flags[i];
            item->Cost=q.Cost[i];
            item->Building=q.Building[i];
            item->Remaining=q.Remaining[i];
            Set_Registry_Value_And_Scaled(item->Clock,item->Remaining);
            const auto rate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
            item->Clock[1]=q.Restore_Ticks(i,rate,static_cast<std::int32_t>(item->Clock[1]));
            v->Vector[v->ActiveCount++]=item;
        }
    }
    return result;
}
REIMPL_REPLACE(0x14055a350,leaf::Load_Construction_State_UC);
}

namespace {
struct FormationDataUC { U8 Pad[0x48];U32 Kind;U8 Pad4C[0xa0];float Speed;U8 PadF0[0x24];float Forward,Side;U8 Pad11C[0x10];float DriftForward,DriftSide; };
FIELD(FormationDataUC,Kind,0x48);FIELD(FormationDataUC,Speed,0xec);FIELD(FormationDataUC,Forward,0x114);FIELD(FormationDataUC,Side,0x118);FIELD(FormationDataUC,DriftForward,0x12c);FIELD(FormationDataUC,DriftSide,0x130);
struct FormationObjectUC { void** Vtable;U8 Pad8[0x70];Float3UC Position,Angles;U8 Pad90[0x18];FormationDataUC* Data;U8 PadB0[0x1e8];void* Type;U8 Pad2A0[0x10];FormationObjectUC* Leader; };
FIELD(FormationObjectUC,Position,0x78);FIELD(FormationObjectUC,Angles,0x84);FIELD(FormationObjectUC,Data,0xa8);FIELD(FormationObjectUC,Type,0x298);FIELD(FormationObjectUC,Leader,0x2b0);
struct FormationOwnerUC { void** Vtable;U8 Pad8[0x20];FormationObjectUC* Object; };FIELD(FormationOwnerUC,Object,0x28);
void Heading_Sin_Cos_UC(float angle,float& sine,float& cosine) {
    U32 bits;std::memcpy(&bits,&angle,4);if((bits&0x7f800000)>0x1d000000) {sine=foundation::Sine(angle);cosine=foundation::Cosine(angle);}else {sine=angle;cosine=1.0f;}
}
float Formation_Abs_UC(float value) {return static_cast<float>(foundation::Absolute(static_cast<double>(value)));}
}
namespace leaf {
void Compute_Formation_Steering_UC(void* self,float* output) {
    auto* p=static_cast<FormationOwnerUC*>(self);auto* object=p->Object;void* type=object->Type;auto* data=object->Data;if(!type||!data||!object->Leader) return;
    auto* leader=object->Leader;
    // GameObjectClass/IRootClass slot 2 (140395ac0), Get_Interface(int32_t); interface 1 is LocomotorBehaviorClass.
    void* locomotor=static_cast<IRootClass*>(static_cast<void*>(leader))->Get_Interface(1);if(!locomotor) return;
    // Locomotor slot 63: 14042c9f0 and Fleet 14042c630 both return the float3 output pointer; R8B selects the mode.
    using Heading=Float3UC*(*)(void*,Float3UC*,U8);Float3UC heading;
    reinterpret_cast<Heading>((*static_cast<void***>(locomotor))[63])(locomotor,&heading,0);
    auto leaderPosition=leader->Position;float radians=((3.1415927410125732f*2.0f)/360.0f)*heading.Z;float s,c;Heading_Sin_Cos_UC(radians,s,c);float z=0.0f;
    float length=foundation::Square_Root((c*c+s*s)+0.0f);if(length>0) {float inverse=1.0f/length;c=inverse*c;s=inverse*s;z=inverse*0.0f;}
    object=p->Object;float dx=object->Position.X-leaderPosition.X,dy=object->Position.Y-leaderPosition.Y,dz=object->Position.Z-leaderPosition.Z;
    float forwardError=(c*dx+s*dy)+z*dz,sideError=(-s*dx+c*dy)+dz*0.0f;
    leader=object->Leader;if(!leader) return;locomotor=static_cast<IRootClass*>(static_cast<void*>(leader))->Get_Interface(1);if(!locomotor) return;
    auto* returned=reinterpret_cast<Heading>((*static_cast<void***>(locomotor))[63])(locomotor,&heading,0);
    radians=((3.1415927410125732f*2.0f)/360.0f)*returned->Z;float leaderSin,leaderCos;Heading_Sin_Cos_UC(radians,leaderSin,leaderCos);length=foundation::Square_Root(leaderCos*leaderCos+leaderSin*leaderSin);if(length>0) {float inverse=1.0f/length;leaderSin=inverse*leaderSin;leaderCos=inverse*leaderCos;}
    float perpendicularX=-leaderSin,perpendicularY=leaderCos;float desiredForward=data->Forward,desiredSide=data->Side;
    reimpl::original<void(*)(void*)>(0x14042c270)(p->Object);desiredForward+=data->DriftForward;desiredSide+=data->DriftSide;
    object=p->Object;leader=object->Leader;if(!leader||!leader->Data) return;auto* leaderData=leader->Data;
    float maximum=collision::Collision_Type_Speed(type,object);float error=desiredForward-forwardError;float side=desiredSide-sideError;float speed=leaderData->Speed;
    // Formation response parameters at 0x140a4430c through 0x140a44318.
    constexpr float forward_deadband=1.0f, forward_range=10.0f, side_range=10.0f, max_blend=0.5f;
    if(Formation_Abs_UC(error)>forward_deadband) {
        float fraction;
        if(error<0) {fraction=(-error)/ forward_range;if(fraction<0) fraction=0;else if(fraction>1) fraction=1;speed=(0.0f-speed)*(fraction*fraction)+speed;}
        else {fraction=error/ forward_range;if(fraction<0) fraction=0;else if(fraction>1) fraction=1;speed=(maximum-speed)*fraction+speed;}
    } else speed=leaderData->Speed;
    if(data->Kind==16) speed=0;Step_Locomotor_Speed_CS(self,speed);
    float distance=data->Speed;float headingRate=reimpl::original<float(*)(void*)>(0x14062c3d0)(self);
    float blend=Formation_Abs_UC(side)/ side_range;if(blend<0) blend=0;else if(blend>max_blend) blend=max_blend;
    if(!(side>0)) {perpendicularX=leaderSin;perpendicularY=-leaderCos;}
    Float3UC direction{leaderCos+blend*(perpendicularX-leaderCos),(perpendicularY-leaderSin)*blend+leaderSin,blend*0.0f+0.0f};
    // GameModeClass slot 70, declared in game_interfaces.hpp; land returns +390 and other modes return null.
    auto* mode=game::Active_Game_Mode();void* obstacle=mode->VTable->Unknown_Slot_70(mode);
    if(obstacle) {Float3UC scratch;float* extra=Compute_Obstacle_Steering_TR(obstacle,&scratch.X,&direction.X,p->Object);direction.X+=extra[0];direction.Y+=extra[1];direction.Z+=extra[2];}
    Float3UC zero{};U8 angleStorage[0xb0];auto* result=static_cast<Float3UC*>(Direction_To_Euler_BV(angleStorage,&zero,&direction));output[0]=result->X;output[1]=result->Y;output[2]=result->Z;Turn_Owner_Heading_JM(self,output,&headingRate);
    radians=((3.1415927410125732f*2.0f)/360.0f)*p->Object->Angles.Z;float finalSin,finalCos;Heading_Sin_Cos_UC(radians,finalSin,finalCos);object=p->Object;Float3UC position{finalCos*distance+object->Position.X,finalSin*distance+object->Position.Y,object->Position.Z+0.0f};
    // Locomotor slot 95: 14042d6a0 reads RCX and float3 pointer RDX; Fleet's 14001fa90 is empty.
    reinterpret_cast<void(*)(void*,const Float3UC*)>(p->Vtable[95])(self,&position);
}
REIMPL_REPLACE(0x14062d620,leaf::Compute_Formation_Steering_UC);
}
