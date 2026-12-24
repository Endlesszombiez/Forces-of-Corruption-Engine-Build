#include "game/maps/catalog.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/video/playback.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/render/lightning.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/ui/editbox.hpp"
#include "game/ui/slider.hpp"
#include "game/ui/slider.hpp"
#include "game/ui/control_images.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/render/atlas_index.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/io/content_root.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_statistics.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/callbacks.hpp"
#include "game/net/packet_pool.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "leaf_api_tj.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/lua/script/lua_script.hpp"
#include <algorithm>
#include <cstring>
namespace {
// GUI gadget prefix, evidenced by copies in 1401d5f20; original name unknown.
struct Gadget_TJ {
    void* Vtable;
    std::uint32_t Id;
    std::uint8_t Pad0c[4];
    game_stl::String Name;
    std::uint32_t Kind;
    std::uint32_t Bounds[4];
    std::uint32_t Values[4];
    std::uint8_t Pad54[4];
    game_stl::WString Caption;
};
static_assert(offsetof(Gadget_TJ,Id)==8);
static_assert(offsetof(Gadget_TJ,Name)==0x10);
static_assert(offsetof(Gadget_TJ,Kind)==0x30);
static_assert(offsetof(Gadget_TJ,Bounds)==0x34);
static_assert(offsetof(Gadget_TJ,Values)==0x44);
static_assert(offsetof(Gadget_TJ,Caption)==0x58);
struct Texture_Rect_TJ { std::uint8_t Storage[0x90]; };
// Trackbar slider reset fields, from 1401d7880 and constructor 1401d49e0.
struct Slider_TJ {
    std::uint8_t Pad00[0xa4];
    std::uint8_t Active;
    std::uint8_t PadA5[3];
    std::int32_t Selection;
    std::uint8_t PadAc[4];
    std::uint64_t State[6];
    game_stl::Vector<Texture_Rect_TJ> Rects;
    Texture_Rect_TJ Textures[5];
    std::uint8_t Pad3c8[0x120];
    std::uint64_t Tail[4];
};
static_assert(offsetof(Slider_TJ,Active)==0xa4);
static_assert(offsetof(Slider_TJ,Selection)==0xa8);
static_assert(offsetof(Slider_TJ,State)==0xb0);
static_assert(offsetof(Slider_TJ,Rects)==0xe0);
static_assert(offsetof(Slider_TJ,Textures)==0xf8);
static_assert(offsetof(Slider_TJ,Tail)==0x4e8);
struct Name_List_Owner_TJ { std::uint8_t Pad[0x1b0]; DynamicVectorClass<std::string> Names; };
static_assert(offsetof(Name_List_Owner_TJ,Names)==0x1b0);
struct Target_Owner_TJ { std::uint8_t Pad[0xd0]; std::uint8_t Identity[0x10]; game_stl::Vector<void*> Targets; };
static_assert(offsetof(Target_Owner_TJ,Identity)==0xd0);
static_assert(offsetof(Target_Owner_TJ,Targets)==0xe0);
}
namespace leaf {
void* Clone_Trackbar_Gadget_TJ(void* self){return engine::ui::Clone_Slider(self);}
REIMPL_REPLACE(0x1401d5f20,leaf::Clone_Trackbar_Gadget_TJ);
void* Reset_Trackbar_Textures_TJ(void* self){return engine::ui::Reset_Slider(self);}
REIMPL_REPLACE(0x1401d7880,leaf::Reset_Trackbar_Textures_TJ);
void Append_Name_TJ(void* object,const char* text) {
    game_stl::String temporary{}; game_stl::Construct_Empty(&temporary);
    Assign_String_TA(&temporary,text,std::strlen(text));
    auto& names=static_cast<Name_List_Owner_TJ*>(object)->Names;
    if(names.ActiveCount>=names.VectorMax) {
        const auto cap=names.VectorMax;
        foundation::set_string_vector_capacity(&names,static_cast<std::uint32_t>(cap+std::max(cap/10,10)),0,1);
    }
    auto* dest=reinterpret_cast<game_stl::String*>(names.Vector+names.ActiveCount++);
    if(dest!=&temporary) Assign_String_TA(dest,temporary.c_str(),temporary.Size);
    game_stl::Tidy(&temporary);
}
REIMPL_REPLACE(0x140141cb0,leaf::Append_Name_TJ);
std::uint32_t Contains_Any_Token_TJ(void* text,void* patterns) {
    game_stl::String copy; Copy_String_Construct(&copy,text);
    std::int32_t offset=0;
    for(;;) {
        char* token=Tokenize_In_Place_KJ(&offset,const_cast<char*>(copy.c_str()),reimpl::at<const char>(0x140804260));
        if(!token) { game_stl::Tidy(&copy); return 0; }
        game_stl::String pattern{}; game_stl::Construct_Empty(&pattern);
        Assign_String_TA(&pattern,token,std::strlen(token));
        auto result=reimpl::original<std::int32_t(*)(void*,void*,std::uint8_t,std::uint8_t)>(0x140200da0)(patterns,&pattern,1,0);
        game_stl::Tidy(&pattern);
        if(result!=-1) { game_stl::Tidy(&copy); return 1; }
    }
}
REIMPL_REPLACE(0x1400792d0,leaf::Contains_Any_Token_TJ);
void* Query_No_Active_Object_TJ() {
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(sizeof(luascript::LuaBool)));
    if(!value) return nullptr;
    const bool inactive=*engine::video::Field<void*,0x140b30690>()==nullptr;
    value->RefCount=0; value->Value=inactive;
    engine::lua::Initialize_Bool_Header(value);
    auto* table=luascript::Alloc_Lua_Table();
    // LuaValue<bool,5> slots 0/1: AddRef/Release, 1405405a8/1405405da.
    luascript::Push(table,value);
    return table;
}
REIMPL_REPLACE(0x140540550,leaf::Query_No_Active_Object_TJ);
std::uint32_t Load_Tactical_Targets_TJ(void* object,void* stream) {
    auto* self=static_cast<Target_Owner_TJ*>(object);
    auto* reader=static_cast<ChunkReaderClass*>(stream);
    std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0) {
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==1) {
                    std::uint64_t saved=0;
                    ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,object ? reinterpret_cast<std::uint64_t>(&self->Identity) : 0);
                } else ok=0;
                reader->Close_Micro_Chunk();
            }
        } else if(id==3) {
            while(reader->Open_Chunk()) {
                const auto child=reader->Cur_Chunk_Id();
                if(child==4 || child==5) {
                    void* storage=game_stl::Game_New(0x38);
                    void* target=storage ? (child==4 ? Construct_TacticalUnitAITargetLocation(storage,reinterpret_cast<std::uintptr_t>(object)) : Construct_TacticalRegionAITargetLocation(storage,reinterpret_cast<std::uintptr_t>(object))) : nullptr;
                    if(target) {
                        // Signature from call site 1406ba7f8: rcx target, rdx reader; AL used.
                        using Load=std::uint8_t(*)(void*,void*);
                        ok &= (*static_cast<Load**>(target))[12](target,stream);
                        // Signature from call sites 1406ba809/824/847: rcx only, ref slots 0/1.
                        using Ref=void(*)(void*);
                        (*static_cast<Ref**>(target))[0](target);
                        if(self->Targets.Last==self->Targets.End) Insert_Reference_SV(&self->Targets,self->Targets.Last,&target);
                        else { *self->Targets.Last=target; (*static_cast<Ref**>(target))[0](target); ++self->Targets.Last; }
                        (*static_cast<Ref**>(target))[1](target);
                    }
                } else ok=0;
                reader->Close_Chunk();
            }
        } else ok=0;
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1406ba730,leaf::Load_Tactical_Targets_TJ);
}

// ---- Position queues and moved string formatting ---------------------------
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/anim/animation_bits.hpp"
namespace {
struct Triple_TJ { float X,Y,Z; };
static_assert(sizeof(Triple_TJ)==12 && offsetof(Triple_TJ,X)==0 && offsetof(Triple_TJ,Y)==4 && offsetof(Triple_TJ,Z)==8);
struct Queue_Context_TJ { std::uint8_t Pad[0x28]; void* Child; };
static_assert(offsetof(Queue_Context_TJ,Child)==0x28);
struct Queue_Link_TJ { std::uint8_t Pad[0x10]; Queue_Context_TJ* Context; };
static_assert(offsetof(Queue_Link_TJ,Context)==0x10);
// Eleven pointer queues, bit sets, and pending position queues from 14073efd0.
struct Position_Queues_TJ {
    std::uint8_t Pad00[0x10]; Queue_Link_TJ* Link;
    game_stl::Vector<std::uint64_t> Results[11];
    AnimationBits Bits[11];
    std::uint8_t Pad1d0[0x30];
    game_stl::Vector<Triple_TJ> Positions[11];
};
static_assert(offsetof(Position_Queues_TJ,Link)==0x10);
static_assert(offsetof(Position_Queues_TJ,Results)==0x18);
static_assert(offsetof(Position_Queues_TJ,Bits)==0x120);
static_assert(offsetof(Position_Queues_TJ,Positions)==0x200);
struct Goal_Id_TJ { std::uint8_t Pad[0x28]; std::uint32_t Id; };
static_assert(offsetof(Goal_Id_TJ,Id)==0x28);
struct Goal_TJ { void* Vtable; Goal_Id_TJ* Category; };
static_assert(offsetof(Goal_TJ,Category)==8);
}
namespace leaf {
void Resolve_Position_Queues_TJ(void* object) {
    auto* self=static_cast<Position_Queues_TJ*>(object);
    void* child=Find_Global_Child_SF(self->Link->Context->Child);
    if(!child) return;
    // Signature from call site 14073effe: rcx child, EAX compared to 1.
    using Kind=std::int32_t(*)(void*);
    if((*static_cast<Kind**>(child))[28](child)!=1) return;
    for(unsigned group=0;group<11;++group) {
        auto& out=self->Results[group]; auto& positions=self->Positions[group];
        out.Last=out.First;
        for(std::int32_t i=0;i<static_cast<std::int32_t>(positions.Last-positions.First);++i) {
            Triple_TJ position=positions.First[i]; std::uint64_t result=0;
            if(position.X!=1.0e18f || position.Y!=1.0e18f || position.Z!=1.0e18f) {
                // Signature from call site 14073f0f0: rcx child, rdx triple; RAX stored.
                using Resolve=std::uint64_t(*)(void*,Triple_TJ*);
                result=(*static_cast<Resolve**>(child))[48](child,&position);
            }
            if(out.Last==out.End) Insert_Qword_Vector_TB(&out,out.Last,&result);
            else *out.Last++=result;
        }
        positions.Last=positions.First;
    }
    // Signature from call site 14073f16e: rcx child; EAX used for the bit count.
    auto count=(*static_cast<Kind**>(child))[49](child);
    for(auto& bits:self->Bits) resize_animation_bits(&bits,count);
}
REIMPL_REPLACE(0x14073efd0,leaf::Resolve_Position_Queues_TJ);
void* Format_Goal_Category_TJ(void* object,void* output) {
    auto* self=static_cast<Goal_TJ*>(object);
    game_stl::String prefix;
    std::memcpy(prefix.Buffer,"Goal category: ",15);
    prefix.Buffer[15]=0; prefix.Size=15; prefix.Capacity=15;
    game_stl::String category;
    void* manager=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
    // Signature from call site 140613069: rcx manager, rdx output, r8d id;
    // r9 is the vtable scratch. RAX is a string pointer.
    using Lookup=void*(*)(void*,void*,std::uint32_t);
    void* text=(*static_cast<Lookup**>(manager))[5](manager,&category,self->Category->Id);
    // 14061306d reads an uninitialized home byte into EDX, but 140058010
    // never reads its second argument (verified throughout its disassembly).
    Concatenate_Moved_Strings_SV(output,0,&prefix,text);
    game_stl::Tidy(&prefix); game_stl::Tidy(&category);
    return output;
}
REIMPL_REPLACE(0x140613000,leaf::Format_Goal_Category_TJ);
}

namespace {
// Force-plan pointer chain, offsets taken directly from 1406955ad-5ce.
struct Plan_Controller_TJ { std::uint8_t Pad[0x58]; void* Current; };
struct Plan_Manager_TJ { std::uint8_t Pad[0x88]; Plan_Controller_TJ* Controller; };
struct Plan_System_TJ { std::uint8_t Pad[0xf0]; Plan_Manager_TJ* Manager; };
struct Plan_Force_TJ { std::uint8_t Pad[0xa0]; Plan_System_TJ* System; std::uint8_t PadA8[0x32]; std::uint8_t Special; };
struct Plan_Options_TJ { std::uint8_t Pad[0x2b]; std::uint8_t Override; };
struct Plan_Check_TJ { std::uint8_t Pad[0x20]; Plan_Options_TJ* Options; std::uint8_t Pad28[8]; void* Player; Plan_Force_TJ* Force; };
struct Plan_Player_TJ { std::uint8_t Pad[0x360]; void* Child; };
struct Plan_Child_TJ { std::uint8_t Pad[0x38]; void* Players; };
static_assert(offsetof(Plan_Controller_TJ,Current)==0x58);
static_assert(offsetof(Plan_Manager_TJ,Controller)==0x88);
static_assert(offsetof(Plan_System_TJ,Manager)==0xf0);
static_assert(offsetof(Plan_Force_TJ,System)==0xa0);
static_assert(offsetof(Plan_Force_TJ,Special)==0xda);
static_assert(offsetof(Plan_Options_TJ,Override)==0x2b);
static_assert(offsetof(Plan_Check_TJ,Options)==0x20);
static_assert(offsetof(Plan_Check_TJ,Player)==0x30);
static_assert(offsetof(Plan_Check_TJ,Force)==0x38);
static_assert(offsetof(Plan_Player_TJ,Child)==0x360);
static_assert(offsetof(Plan_Child_TJ,Players)==0x38);
}
namespace leaf {
std::uintptr_t Check_Plan_Relationship_TJ(void* object,void* other) {
    auto* self=static_cast<Plan_Check_TJ*>(object);
    auto* controller=self->Force->System->Manager->Controller;
    void* player=controller->Current; std::uintptr_t current=0;
    // Signature from call site 1406955dd: rcx receiver, entry rdx other,
    // r8 controller loaded at 5c7; full RAX tested.
    if(player) {
        using Current=std::uintptr_t(*)(void*,void*,void*);
        current=(*static_cast<Current**>(player))[6](player,other,controller);
    }
    if(!self->Player && current==0) return 1;
    auto* owner=static_cast<Plan_Player_TJ*>(Get_Force_Plan_Player_SB(self->Force));
    auto* child=static_cast<Plan_Child_TJ*>(Find_Current_Global_Child_ST(owner->Child,0));
    void* players=child->Players; std::uint32_t relation=0;
    using Get=void*(*)(void*);
    using Data=void*(*)(void*,std::uint32_t);
    if(self->Player) {
        // Signature from call site 14069563f: rcx player, edx=3; RAX object.
        void* data=(*static_cast<Data**>(self->Player))[2](self->Player,3);
        auto index=gameobject::Planetary_Index(data);
        // Signature from call site 140695653: rcx players, RAX array holder.
        void* array=(*static_cast<Get**>(players))[8](players);
        player=(*static_cast<void***>(array))[index];
    } else relation=2;
    if(self->Force && self->Force->Special) relation=3;
    if(self->Options->Override) relation=5;
    // Signature from call site 140695692: rcx other, edx=3; RAX object.
    void* data=(*static_cast<Data**>(other))[2](other,3);
    // Signature from call site 14069569e: rcx player, rdx vtable scratch; RAX object.
    void* check=(*static_cast<Get**>(player))[7](player);
    auto index=gameobject::Planetary_Index(data);
    // Signature from call site 1406956b5: rcx players; rdx vtable scratch.
    void* array=(*static_cast<Get**>(players))[8](players);
    void* target=(*static_cast<void***>(array))[index];
    // Signature from call site 1406956e7: rcx check, rdx target, r8d relation,
    // r9d=0; tail-forward preserves RAX under rule 5.
    using Check=std::uintptr_t(*)(void*,void*,std::uint32_t,std::uint32_t);
    return (*static_cast<Check**>(check))[5](check,target,relation,0);
}
REIMPL_REPLACE(0x1406955a0,leaf::Check_Plan_Relationship_TJ);
}

namespace {
// Movement trace cache: 14053af01 stores layer, 14053afb0 stores first frame.
struct Trace_Cache_TJ {
    std::int32_t First_Frame; std::uint8_t Pad04[4];
    game_stl::Vector<Triple_TJ> Points;
    std::uint8_t Pad20[0x30]; std::int32_t Layer;
    std::uint8_t Pad54; std::uint8_t Recording;
};
struct Trace_Type_TJ { std::uint8_t Pad[0x63e]; std::uint8_t Enabled; };
struct Trace_Object_TJ { void* Vtable; std::uint8_t Pad08[0x70]; Triple_TJ Position; Triple_TJ Direction; std::uint8_t Pad90[0x228]; Trace_Type_TJ* Type; };
static_assert(offsetof(Trace_Cache_TJ,First_Frame)==0);
static_assert(offsetof(Trace_Cache_TJ,Points)==8);
static_assert(offsetof(Trace_Cache_TJ,Layer)==0x50);
static_assert(offsetof(Trace_Cache_TJ,Recording)==0x55);
static_assert(offsetof(Trace_Type_TJ,Enabled)==0x63e);
static_assert(offsetof(Trace_Object_TJ,Position)==0x78);
static_assert(offsetof(Trace_Object_TJ,Direction)==0x84);
static_assert(offsetof(Trace_Object_TJ,Type)==0x2b8);
}
namespace leaf {
void Collect_Movement_Trace_TJ(void* object,void* target) {
    auto* unit=static_cast<Trace_Object_TJ*>(target);
    if(!unit || !unit->Type || !unit->Type->Enabled) return;
    // Signature from call site 14053ae70: rcx unit, edx=1, RAX receiver.
    using Get=void*(*)(void*,std::uint32_t);
    void* movement=(*static_cast<Get**>(target))[2](target,1);
    if(!movement) return;
    // Signature from call sites 14053ae85/ae99: rcx movement; AL predicate.
    using Predicate=std::uint8_t(*)(void*);
    if(!(*static_cast<Predicate**>(movement))[68](movement) || !(*static_cast<Predicate**>(movement))[66](movement)) return;
    std::uint8_t created[16];
    std::int32_t frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    auto* cache=static_cast<Trace_Cache_TJ*>(Ensure_Object_Mask_RG(object,target,created));
    if(!cache) return;
    auto layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(target),static_cast<std::uint8_t>(0)));
    auto old=cache->Layer;
    Reset_Id_Record(cache);
    cache->Layer=layer;
    Triple_TJ position=unit->Position,direction=unit->Direction,point,output_direction{};
    std::uint8_t record=0;
    // Signature from call sites 14053af91/14053b03d: rcx movement, edx frame,
    // r8/r9 input triples, three stack output pointers; AL controls iteration.
    using Step=std::uint8_t(*)(void*,std::int32_t,Triple_TJ*,Triple_TJ*,Triple_TJ*,Triple_TJ*,std::uint8_t*);
    while((*static_cast<Step**>(movement))[60](movement,frame,&position,&direction,&point,&output_direction,&record)) {
        if(record) {
            if(!cache->Recording) { cache->Recording=1; cache->First_Frame=frame; }
            if(cache->Points.Last==cache->Points.End) Insert_Triple_Vector_TB(&cache->Points,cache->Points.Last,&point);
            else *cache->Points.Last++=point;
        }
        position=point; direction=output_direction; ++frame;
    }
    cache->Recording=0;
    Mark_First_Entry_For_Each_Bit(object,static_cast<std::uint32_t>(layer));
    Mark_First_Entry_For_Each_Bit(object,static_cast<std::uint32_t>(old));
}
REIMPL_REPLACE(0x14053ae20,leaf::Collect_Movement_Trace_TJ);
}

#include <windows.h>
#include <limits>
#include <stdexcept>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
namespace {
// Dynamic vector layout and new[] count cookie, used by the three resizing routines.
template<class T> struct Dynamic_TJ { void* Vtable; T* Data; std::int32_t Count; std::uint32_t Capacity; };
template<class T> struct Array_TJ { std::uint64_t Count; T Elements[1]; };
struct Key_Name_TJ { std::uint32_t Key; std::uint8_t Pad04[4]; game_stl::String Name; };
struct Registered_Text_TJ { std::uint64_t Key,Value; };
struct Name_Reference_TJ { game_stl::String Name; Registered_Text_TJ Reference; };
struct Registry_Text_TJ { game_stl::String Name; std::uint64_t Value; };
struct Registry_Pair_TJ { Registry_Text_TJ First,Second; };
static_assert(sizeof(Key_Name_TJ)==0x28 && offsetof(Key_Name_TJ,Key)==0 && offsetof(Key_Name_TJ,Name)==8);
static_assert(sizeof(Name_Reference_TJ)==0x30 && offsetof(Name_Reference_TJ,Name)==0 && offsetof(Name_Reference_TJ,Reference)==0x20);
static_assert(sizeof(Registry_Text_TJ)==0x28 && offsetof(Registry_Text_TJ,Name)==0 && offsetof(Registry_Text_TJ,Value)==0x20);
static_assert(sizeof(Registry_Pair_TJ)==0x50 && offsetof(Registry_Pair_TJ,First)==0 && offsetof(Registry_Pair_TJ,Second)==0x28);
static_assert(offsetof(Dynamic_TJ<Key_Name_TJ>,Data)==8);
static_assert(offsetof(Dynamic_TJ<Key_Name_TJ>,Count)==0x10);
static_assert(offsetof(Dynamic_TJ<Key_Name_TJ>,Capacity)==0x14);
static_assert(offsetof(Array_TJ<Key_Name_TJ>,Elements)==8);
HANDLE Process_Heap_TJ() {
    return (*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
}
template<class T,class Construct,class Copy,class Destroy>
void Resize_Dynamic_TJ(Dynamic_TJ<T>* self,std::int32_t requested,std::uint8_t set_count,std::uint8_t copy_old,Construct construct,Copy copy,Destroy destroy,void(*clear)(void*)) {
    if(requested==0) clear(self);
    else {
        const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
        const bool had_storage=self->Data!=nullptr;
        T* data=nullptr;
        if(self->Capacity&0x80000000u) {
            const auto bytes=count*sizeof(T);
            if(had_storage) data=static_cast<T*>((*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_TJ(),0,self->Data,bytes));
            else data=static_cast<T*>((*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_TJ(),0,bytes));
        } else {
            auto bytes=count>std::numeric_limits<std::uint64_t>::max()/sizeof(T) ? std::numeric_limits<std::uint64_t>::max() : count*sizeof(T);
            bytes=bytes>std::numeric_limits<std::uint64_t>::max()-8 ? std::numeric_limits<std::uint64_t>::max() : bytes+8;
            auto* block=static_cast<Array_TJ<T>*>(reimpl::call<void*>(0x140769c9c,bytes));
            if(block) {
                block->Count=count; data=block->Elements;
                for(std::uint64_t i=0;i<count;++i) construct(data+i);
            }
            if(had_storage) {
                if(copy_old) {
                    const auto capacity=static_cast<std::int32_t>(self->Capacity<<1)>>1;
                    const auto n=std::min(requested,capacity);
                    for(std::int32_t i=0;i<n;++i) copy(data+i,self->Data+i);
                }
                destroy(self->Data);
            }
        }
        self->Data=data;
        self->Capacity=(self->Capacity&0x80000000u)|(static_cast<std::uint32_t>(requested)&0x7fffffffu);
        self->Count=had_storage ? std::min(self->Count,requested) : 0;
    }
    if(set_count) self->Count=static_cast<std::int32_t>(self->Capacity<<1)>>1;
}
}
namespace leaf {
void Resize_Key_Name_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) {
    Resize_Dynamic_TJ(static_cast<Dynamic_TJ<Key_Name_TJ>*>(object),count,set_count,copy_old,
        [](Key_Name_TJ* p) { p->Name.Pointer=nullptr; p->Name.Size=0; p->Name.Capacity=15; },
        [](Key_Name_TJ* d,const Key_Name_TJ* s) { d->Key=s->Key; if(&d->Name!=&s->Name) Assign_String_TA(&d->Name,s->Name.c_str(),s->Name.Size); },
        [](Key_Name_TJ* p) { Destroy_Record28_Vector(p,3); },
        reimpl::original<void(*)(void*)>(0x14002cbc0));
}
REIMPL_REPLACE(0x14002cc80,leaf::Resize_Key_Name_Array_TJ);
void Resize_Name_Reference_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) {
    engine::resources::Resize_Campaign_Override_Names(object,count,set_count,copy_old);
}
REIMPL_REPLACE(0x140479af0,leaf::Resize_Name_Reference_Array_TJ);
void Resize_Registry_Pair_Array_TJ(void* object,std::int32_t count,std::uint8_t set_count,std::uint8_t copy_old) {
    auto* self=static_cast<Dynamic_TJ<Registry_Pair_TJ>*>(object);
    if(count<0) throw std::length_error("Negative registry pair capacity");
    if(!count) { Clear_Registry_Record50_Vector_OJ(self); return; }
    const auto bytes=static_cast<std::size_t>(count)*sizeof(Registry_Pair_TJ);
    if(self->Capacity&0x80000000u) {
        // Preserve the native raw heap-storage branch; it does not construct records.
        auto* data=static_cast<Registry_Pair_TJ*>(self->Data?HeapReAlloc(GetProcessHeap(),0,self->Data,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
        if(!data) throw std::bad_alloc();
        self->Data=data;self->Count=std::min(self->Count,count);self->Capacity=0x80000000u|count;
        if(set_count)self->Count=count;
        return;
    }
    auto* block=static_cast<Array_TJ<Registry_Pair_TJ>*>(foundation::Allocate(bytes+8));
    block->Count=count;auto* data=block->Elements;std::int32_t constructed=0;
    try {
        for(;constructed<count;++constructed) {
            Construct_Faction_Reference_CJ(&data[constructed].First);
            try { Construct_Music_Event_Reference_CG(&data[constructed].Second); }
            catch(...) { foundation::Destroy_Named_Reference(&data[constructed].First,foundation::Named_Reference_Kind::Faction);throw; }
        }
        if(copy_old&&self->Data)for(std::int32_t i=0;i<std::min(count,static_cast<std::int32_t>(self->Capacity));++i)
            Assign_Name_Value_Pair_TX(data+i,self->Data+i);
    } catch(...) {
        while(constructed) {auto& r=data[--constructed];audio::Destroy_Music_Reference(&r.Second);foundation::Destroy_Named_Reference(&r.First,foundation::Named_Reference_Kind::Faction);}
        foundation::Deallocate(block);throw;
    }
    const auto active=self->Data?std::min(self->Count,count):0;
    Clear_Registry_Record50_Vector_OJ(self);
    self->Data=data;self->Count=set_count?count:active;self->Capacity=count;
}
REIMPL_REPLACE(0x14033ed90,leaf::Resize_Registry_Pair_Array_TJ);
}

#include <immintrin.h>
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
namespace {
struct Mesh_TJ {
    std::uint8_t Pad00[0x20]; std::int32_t Vertices,Primitives,Format;
    std::uint8_t Pad2c[4]; std::uint32_t Stride; std::int32_t Levels;
    std::uint8_t Scale_Level; std::uint8_t Pad39[7];
    game_stl::Vector<std::int32_t> Primitive_Levels,Vertex_Levels;
    void* Indices; void* Vertices_Buffer; std::uint8_t Pad80[0x20]; void* Snapshot;
};
struct Draw_Stats_TJ { float Vertices,Calls; std::uint8_t Pad[0x28]; };
static_assert(offsetof(Mesh_TJ,Vertices)==0x20);
static_assert(offsetof(Mesh_TJ,Primitives)==0x24);
static_assert(offsetof(Mesh_TJ,Format)==0x28);
static_assert(offsetof(Mesh_TJ,Stride)==0x30);
static_assert(offsetof(Mesh_TJ,Levels)==0x34);
static_assert(offsetof(Mesh_TJ,Scale_Level)==0x38);
static_assert(offsetof(Mesh_TJ,Primitive_Levels)==0x40);
static_assert(offsetof(Mesh_TJ,Vertex_Levels)==0x58);
static_assert(offsetof(Mesh_TJ,Indices)==0x70);
static_assert(offsetof(Mesh_TJ,Vertices_Buffer)==0x78);
static_assert(offsetof(Mesh_TJ,Snapshot)==0xa0);
static_assert(sizeof(Draw_Stats_TJ)==0x30 && offsetof(Draw_Stats_TJ,Vertices)==0 && offsetof(Draw_Stats_TJ,Calls)==4);
struct Cluster_Unit_TJ { std::uint8_t Pad[0x78]; float X,Y; };
struct Unit_Cluster_TJ { game_stl::Vector<std::uint64_t> Units; float MinX,MinY,MaxX,MaxY; };
static_assert(offsetof(Cluster_Unit_TJ,X)==0x78 && offsetof(Cluster_Unit_TJ,Y)==0x7c);
static_assert(offsetof(Unit_Cluster_TJ,Units)==0 && offsetof(Unit_Cluster_TJ,MinX)==0x18 && offsetof(Unit_Cluster_TJ,MinY)==0x1c && offsetof(Unit_Cluster_TJ,MaxX)==0x20 && offsetof(Unit_Cluster_TJ,MaxY)==0x24);
void Add_Cluster_Unit_TJ(Unit_Cluster_TJ* group,std::uint64_t value) {
    auto* unit=reinterpret_cast<Cluster_Unit_TJ*>(value);
    if(group->Units.Last==group->Units.First) { group->MinX=group->MaxX=unit->X; group->MinY=group->MaxY=unit->Y; }
    else {
        if(group->MinX>unit->X) group->MinX=unit->X;
        if(unit->X>group->MaxX) group->MaxX=unit->X;
        if(group->MinY>unit->Y) group->MinY=unit->Y;
        if(unit->Y>group->MaxY) group->MaxY=unit->Y;
    }
    if(group->Units.Last==group->Units.End) leaf::Insert_Qword_Vector_TB(&group->Units,group->Units.Last,&value);
    else *group->Units.Last++=value;
}
float Min_Scalar_TJ(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_Scalar_TJ(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
}
namespace leaf {
std::uintptr_t Draw_Mesh_Level_TJ(void* self,std::uint8_t snapshot) {return engine::graphics::Draw_Mesh_Level(self,snapshot);}
// Registered by render/mesh_render.cpp.
void Cluster_Nearby_Units_TJ(void*,void* input,float threshold,void* output) {
    auto* units=static_cast<Dynamic_TJ<std::uint64_t>*>(input);
    auto* groups=static_cast<Dynamic_TJ<Unit_Cluster_TJ*>*>(output);
    for(std::int32_t i=0;i<units->Count;++i) {
        auto* storage=static_cast<Unit_Cluster_TJ*>(game_stl::Game_New(0x28));
        if(storage) storage->Units={nullptr,nullptr,nullptr};
        Add_Cluster_Unit_TJ(storage,units->Data[i]);
        auto cap=static_cast<std::int32_t>(groups->Capacity<<1)>>1;
        if(groups->Count>=cap) Resize_Pointer_Vector_BV(groups,static_cast<std::uint32_t>(cap+std::max(cap/10,10)),0,1);
        groups->Data[groups->Count++]=storage;
    }
    bool merged;
    do {
        merged=false;
        for(std::int32_t i=0;i<groups->Count;++i) {
            auto* a=groups->Data[i]; Unit_Cluster_TJ* nearest=nullptr;
            std::int32_t nearest_index=-1;
            float best=(1000000.0f);
            for(std::int32_t j=i+1;j<groups->Count;++j) {
                auto* b=groups->Data[j];
                float distance=Max_Scalar_TJ(a->MaxX,b->MaxX)-Min_Scalar_TJ(a->MinX,b->MinX);
                if(!(distance>threshold)) {
                    distance=Max_Scalar_TJ(a->MaxY,b->MaxY)-Min_Scalar_TJ(a->MinY,b->MinY);
                    if(!(distance>threshold)) {
                        float total=0; bool too_far=false;
                        for(std::int32_t x=0;x<static_cast<std::int32_t>(a->Units.Last-a->Units.First) && !too_far;++x) {
                            auto* u=reinterpret_cast<Cluster_Unit_TJ*>(a->Units.First[x]);
                            const auto ux=u->X,uy=u->Y;
                            for(std::int32_t y=0;y<static_cast<std::int32_t>(b->Units.Last-b->Units.First);++y) {
                                auto* v=reinterpret_cast<Cluster_Unit_TJ*>(b->Units.First[y]);
                                float dx=v->X-ux,dy=v->Y-uy;
                                distance=foundation::Square_Root(dy*dy+dx*dx);
                                if(distance>threshold) { too_far=true; break; }
                                total+=distance;
                            }
                        }
                        if(!too_far) {
                            auto n=static_cast<std::int32_t>(a->Units.Last-a->Units.First)*static_cast<std::int32_t>(b->Units.Last-b->Units.First);
                            distance=total/static_cast<float>(n);
                        }
                    }
                }
                if(best>distance && threshold>distance) { best=distance; nearest=b; nearest_index=j; }
            }
            if(nearest) {
                for(std::int32_t k=0;k<static_cast<std::int32_t>(nearest->Units.Last-nearest->Units.First);++k) Add_Cluster_Unit_TJ(a,nearest->Units.First[k]);
                if(nearest->Units.First) game_stl::Free_Storage(&nearest->Units);
                game_stl::Game_Delete(nearest,0x28);
                if(nearest_index>=0 && nearest_index<groups->Count) {
                    for(auto k=nearest_index;k+1<groups->Count;++k) groups->Data[k]=groups->Data[k+1];
                    --groups->Count;
                }
                merged=true;
            }
        }
    } while(merged);
}
REIMPL_REPLACE(0x14029d5f0,leaf::Cluster_Nearby_Units_TJ);
}

#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
namespace {
struct Membership_TJ { void* Next; void* Previous; void* Object; void* Owner; void* Other; };
struct Build_List_TJ { void* Vtable; Membership_TJ Sentinel; std::int32_t Count,Mode,Tag; std::uint8_t Pad3c[4]; void* Tail; };
struct Build_Load_TJ { game_stl::Vector<std::uint64_t> Saved; void* List; };
static_assert(offsetof(Build_List_TJ,Sentinel)==8);
static_assert(offsetof(Build_List_TJ,Count)==0x30);
static_assert(offsetof(Build_List_TJ,Mode)==0x34);
static_assert(offsetof(Build_List_TJ,Tag)==0x38);
static_assert(offsetof(Build_List_TJ,Tail)==0x40);
static_assert(sizeof(Build_List_TJ)==0x48);
static_assert(offsetof(Build_Load_TJ,Saved)==0);
static_assert(offsetof(Build_Load_TJ,List)==0x18);
struct Goal_Record_TJ {
    std::uint32_t Values[7]; std::uint8_t Pad1c[4];
    game_stl::Vector<std::uint32_t> A;
    std::uint32_t State[7]; std::uint8_t Flag54; std::uint8_t Pad55[3];
    std::uint64_t Value58; game_stl::Vector<std::uint64_t> B;
    game_stl::Vector<std::uint32_t> C; std::uint16_t Flags90; std::uint8_t Pad92[6];
    game_stl::Vector<std::uint64_t> D; std::uint16_t FlagsB0; std::uint8_t PadB2[6];
};
struct Goal_Container_TJ { std::uint8_t Pad[0x20]; Plan_Controller_TJ* Controller; std::uint8_t Pad28[0xa8]; game_stl::Vector<std::uint64_t> Types; };
struct Identity_Value_TJ { std::uint64_t Key; std::uint32_t Value; std::uint8_t Pad[4]; };
struct Insert_Result_TJ { void* Node; std::uint8_t Inserted; std::uint8_t Pad[7]; };
struct Identity_Node_TJ { std::uint8_t Pad[0x18]; std::uint32_t Value; };
static_assert(sizeof(Goal_Record_TJ)==0xb8);
static_assert(offsetof(Goal_Record_TJ,Values)==0);
static_assert(offsetof(Goal_Record_TJ,A)==0x20);
static_assert(offsetof(Goal_Record_TJ,State)==0x38);
static_assert(offsetof(Goal_Record_TJ,Flag54)==0x54);
static_assert(offsetof(Goal_Record_TJ,Value58)==0x58);
static_assert(offsetof(Goal_Record_TJ,B)==0x60);
static_assert(offsetof(Goal_Record_TJ,C)==0x78);
static_assert(offsetof(Goal_Record_TJ,Flags90)==0x90);
static_assert(offsetof(Goal_Record_TJ,D)==0x98);
static_assert(offsetof(Goal_Record_TJ,FlagsB0)==0xb0);
static_assert(offsetof(Goal_Container_TJ,Controller)==0x20);
static_assert(offsetof(Goal_Container_TJ,Types)==0xd0);
static_assert(offsetof(Identity_Value_TJ,Key)==0 && offsetof(Identity_Value_TJ,Value)==8);
static_assert(offsetof(Insert_Result_TJ,Node)==0 && offsetof(Insert_Result_TJ,Inserted)==8);
static_assert(offsetof(Identity_Node_TJ,Value)==0x18);
}
namespace leaf {
std::uint32_t Load_Build_Task_List_TJ(void* stream,void** output) {
    auto* reader=static_cast<ChunkReaderClass*>(stream);
    Build_Load_TJ* state=nullptr; std::int32_t count=0,index=0; std::uint8_t ok=1;
    while(reader->Open_Micro_Chunk()) {
        const auto id=reader->Cur_Micro_Chunk_Id();
        if(id==5) {
            std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
            foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(state->Saved.First+index++),saved,0,0);
        } else if(id==6) {
            ok &= static_cast<std::uint8_t>(reader->Read(&count,4,nullptr));
            if(!*output) {
                auto* list=static_cast<Build_List_TJ*>(game_stl::Game_New(0x48));
                if(list) {
                    list->Count=0; list->Sentinel={&list->Sentinel,nullptr,nullptr,nullptr,nullptr};
                    list->Sentinel.Previous=&list->Sentinel;
                    list->Mode=1; list->Tag=-999; list->Tail=nullptr;
                    reimpl::use_original_vtable(list,0x1408b3c00);
                }
                *output=list;
            } else while(reimpl::original<void*(*)(void*)>(0x1405260e0)(*output)) {
                void* out; Take_First_Membership(*output,&out);
            }
            state=static_cast<Build_Load_TJ*>(game_stl::Game_New(0x20));
            if(state) *state={{nullptr,nullptr,nullptr},nullptr};
            state->List=*output;
            foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1406477f0)),state);
            auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            auto old=state->Saved.size();
            if(requested<old) state->Saved.Last=state->Saved.First+requested;
            else if(requested>old) {
                if(requested<=state->Saved.capacity()) { std::memset(state->Saved.Last,0,static_cast<std::size_t>((requested-old)*8)); state->Saved.Last=state->Saved.First+requested; }
                else Grow_Zero_Qwords_SW(&state->Saved,requested);
            }
        }
        reader->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1406475b0,leaf::Load_Build_Task_List_TJ);
std::uint32_t Register_Goal_Type_TJ(void* object,void* type) {
    auto* self=static_cast<Goal_Container_TJ*>(object);
    const bool starbase=leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5c,-1);
    const bool ground=!starbase && leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5b,-1);
    if(starbase || ground) {
        void* receiver=self->Controller->Current;
        // Signature from call sites 1406c1ff7/2045: only rcx receiver defined.
        using Get=void*(*)(void*);
        void* planet=(*static_cast<Get**>(receiver))[6](receiver);
        // Signature from call sites 1406c2008/2056: rcx planet, edx=3;
        // r8 is the vtable scratch. RAX is the behavior.
        using Data=void*(*)(void*,std::uint32_t);
        void* behavior=(*static_cast<Data**>(planet))[2](planet,3);
        void* next=starbase ? Next_Starbase_Type_NE(behavior,planet) : PlanetaryBehaviorClass_Next_Ground_Base_NK(behavior,planet);
        if(next) type=next;
    }
    Identity_Value_TJ value{reinterpret_cast<std::uint64_t>(type),static_cast<std::uint32_t>(self->Types.size()),{}};
    Insert_Result_TJ result;
    Insert_Identity_Dword_QJ(reinterpret_cast<void*>(&engine::ai::Selection_Cache_Identity_Map()),&result,&value);
    if(result.Inserted) {
        auto raw=reinterpret_cast<std::uint64_t>(type);
        if(self->Types.Last==self->Types.End) Insert_Qword_Vector_TB(&self->Types,self->Types.Last,&raw);
        else *self->Types.Last++=raw;
        Goal_Record_TJ record{};
        record.Values[1]=record.Values[2]=record.Values[3]=record.Values[4]=record.Values[5]=0xffffffff;
        auto* records=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Goal_Record_TJ>>(engine::ai::Selection_Buffer::GoalRecords);
        if(records->Last==records->End) Insert_Goal_Record_SV(records,records->Last,&record);
        else { Move_Record_B8(records,records->Last,&record); ++records->Last; }
        if(record.D.First) game_stl::Free_Storage(&record.D);
        if(record.C.First) game_stl::Free_Storage(&record.C);
        if(record.B.First) game_stl::Free_Storage(&record.B);
        if(record.A.First) game_stl::Free_Storage(&record.A);
    }
    return static_cast<Identity_Node_TJ*>(result.Node)->Value;
}
REIMPL_REPLACE(0x1406c1fb0,leaf::Register_Goal_Type_TJ);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
struct Slot_Pair_TJ { std::uint64_t Key; void* Value; };
struct Slot_State_TJ {
    std::uint32_t Id; float Weight; Dynamic_TJ<void*> Primary;
    std::uint32_t Primary_Count,Index,Count; std::uint8_t Pad2c[4];
    Dynamic_TJ<void*> Secondary; game_stl::String Name;
};
struct Global_Game_TJ { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Slot_Pair_TJ,Value)==8 && sizeof(Slot_Pair_TJ)==16);
static_assert(offsetof(Slot_State_TJ,Id)==0 && offsetof(Slot_State_TJ,Weight)==4);
static_assert(offsetof(Slot_State_TJ,Primary)==8 && offsetof(Slot_State_TJ,Primary_Count)==0x20);
static_assert(offsetof(Slot_State_TJ,Index)==0x24 && offsetof(Slot_State_TJ,Count)==0x28);
static_assert(offsetof(Slot_State_TJ,Secondary)==0x30 && offsetof(Slot_State_TJ,Name)==0x48);
static_assert(offsetof(Global_Game_TJ,Registry)==0x18);
void Push_Dynamic_Pointer_TJ(Dynamic_TJ<void*>* vector,void* value) {
    auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
    if(vector->Count>=capacity) leaf::Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
    vector->Data[vector->Count++]=value;
}
void Assign_Dynamic_Pointers_TJ(Dynamic_TJ<void*>* dest,const Dynamic_TJ<void*>* source) {
    if(dest==source) return;
    foundation::free_dynamic_vector_storage(dest); dest->Capacity=source->Capacity;
    const auto capacity=static_cast<std::int32_t>(source->Capacity<<1)>>1;
    if(capacity) {
        leaf::Resize_Pointer_Vector_BV(dest,static_cast<std::uint32_t>(capacity),0,1);
        for(std::int32_t i=0;i<source->Count;++i) dest->Data[i]=source->Data[i];
        dest->Count=source->Count;
    }
}
void Free_Temporary_Pointers_TJ(Dynamic_TJ<void*>* vector) {
    foundation::free_dynamic_vector_storage(vector);
}
}
namespace leaf {
void Populate_Slot_State_TJ(void* object,void* source,std::uint32_t id) {
    if(!source) return;
    auto* self=static_cast<Slot_State_TJ*>(object);
    self->Id=id;
    auto* name=reimpl::original<game_stl::String*(*)(void*,std::uint32_t)>(0x140371410)(source,id);
    if(!name) { self->Name.Size=0; const_cast<char*>(self->Name.c_str())[0]=0; }
    else if(&self->Name!=name) Assign_String_TA(&self->Name,name->c_str(),name->Size);
    self->Weight=reimpl::original<float(*)(void*,std::uint32_t)>(0x140371330)(source,id);
    auto* primary=reimpl::original<Dynamic_TJ<Slot_Pair_TJ>*(*)(void*,std::uint32_t)>(0x140371590)(source,id);
    auto count=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140371550)(source,id);
    if(count>0 && primary && primary->Count>0) {
        Dynamic_TJ<void*> temporary;
        reimpl::original<void*(*)(void*,std::uint8_t,std::int32_t)>(0x1400cc820)(&temporary,1,primary->Count);
        for(std::int32_t i=0;i<primary->Count;++i) if(auto value=primary->Data[i].Value) Push_Dynamic_Pointer_TJ(&temporary,value);
        auto result=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x140371550)(source,id);
        Assign_Dynamic_Pointers_TJ(&self->Primary,&temporary);
        self->Primary_Count=result;
        Free_Temporary_Pointers_TJ(&temporary);
    }
    auto index=reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x1403714d0)(source,id);
    if(index!=-1 && reimpl::original<std::int32_t(*)(void*,std::uint32_t)>(0x140371490)(source,id)>0) {
        auto n=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x140371490)(source,id);
        self->Index=reimpl::original<std::uint32_t(*)(void*,std::uint32_t)>(0x1403714d0)(source,id); self->Count=n;
    }
    auto* secondary=reimpl::original<Dynamic_TJ<Slot_Pair_TJ>*(*)(void*,std::uint32_t)>(0x140371510)(source,id);
    if(secondary && secondary->Count>0) {
        Dynamic_TJ<void*> temporary;
        reimpl::original<void*(*)(void*,std::uint8_t,std::int32_t)>(0x1400cc820)(&temporary,1,secondary->Count);
        for(std::int32_t i=0;i<secondary->Count;++i) {
            auto value=secondary->Data[i].Value;
            if(value) {
                auto* list=static_cast<Dynamic_TJ<void*>*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Global_Game_TJ*,0x38>())->Registry,value,nullptr));
                if(list->Count>0) Push_Dynamic_Pointer_TJ(&temporary,value);
            }
        }
        if(temporary.Count>0) Assign_Dynamic_Pointers_TJ(&self->Secondary,&temporary);
        Free_Temporary_Pointers_TJ(&temporary);
    }
}
REIMPL_REPLACE(0x14052c570,leaf::Populate_Slot_State_TJ);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
namespace {
struct Object_Key_TJ { std::int32_t Id; std::uint32_t Pad04; void* Type; std::uint64_t Key; std::int32_t Extra; std::uint32_t Pad1c; };
struct Effect_Record_TJ { float Weight; std::int32_t Duration; std::uint32_t Name_Crc; std::uint8_t Pad0c[4]; Object_Key_TJ Key; };
struct Effect_Type_TJ { std::uint8_t Pad[0x120]; game_stl::String Name; };
struct Effect_Unit_TJ { std::uint8_t Pad[0x298]; Effect_Type_TJ* Type; };
struct Effect_Context_TJ { std::uint8_t Pad[0xb8]; void* Records; };
struct Effect_TJ { std::uint8_t Pad[0x178]; float Weight; std::int32_t Id; };
struct Effect_Record_Owner_TJ { std::uint8_t Pad[0x2a8]; std::uint8_t Map[0x10]; };
struct Pointer_Node_TJ { Pointer_Node_TJ* Next; Pointer_Node_TJ* Previous; std::int32_t Key; std::uint8_t Pad14[4]; game_stl::Vector<std::uint64_t> Values; };
struct Pointer_Bucket_TJ { Pointer_Node_TJ* First; Pointer_Node_TJ* Last; };
struct Pointer_Map_TJ { std::uint64_t Unknown; Pointer_Node_TJ* Head; std::uint64_t Size; Pointer_Bucket_TJ* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; std::uint64_t Count; };
struct Pointer_Map_Owner_TJ { std::uint8_t Pad[0x18]; Pointer_Map_TJ Map; };
struct Pointer_Entry_TJ { std::int32_t Key; std::uint8_t Pad04[4]; game_stl::Vector<std::uint64_t> Values; };
static_assert(sizeof(Object_Key_TJ)==0x20 && offsetof(Object_Key_TJ,Id)==0 && offsetof(Object_Key_TJ,Type)==8 && offsetof(Object_Key_TJ,Key)==0x10 && offsetof(Object_Key_TJ,Extra)==0x18);
static_assert(offsetof(Effect_Record_TJ,Weight)==0 && offsetof(Effect_Record_TJ,Duration)==4 && offsetof(Effect_Record_TJ,Name_Crc)==8 && offsetof(Effect_Record_TJ,Key)==0x10 && sizeof(Effect_Record_TJ)==0x30);
static_assert(offsetof(Effect_Type_TJ,Name)==0x120);
static_assert(offsetof(Effect_Unit_TJ,Type)==0x298);
static_assert(offsetof(Effect_Context_TJ,Records)==0xb8);
static_assert(offsetof(Effect_TJ,Weight)==0x178 && offsetof(Effect_TJ,Id)==0x17c);
static_assert(offsetof(Effect_Record_Owner_TJ,Map)==0x2a8);
static_assert(offsetof(Pointer_Node_TJ,Next)==0 && offsetof(Pointer_Node_TJ,Previous)==8 && offsetof(Pointer_Node_TJ,Key)==0x10 && offsetof(Pointer_Node_TJ,Values)==0x18);
static_assert(offsetof(Pointer_Map_TJ,Head)==8 && offsetof(Pointer_Map_TJ,Buckets)==0x18 && offsetof(Pointer_Map_TJ,Mask)==0x30);
static_assert(offsetof(Pointer_Map_Owner_TJ,Map)==0x18);
static_assert(offsetof(Pointer_Entry_TJ,Key)==0 && offsetof(Pointer_Entry_TJ,Values)==8);
}
namespace leaf {
bool Record_And_Apply_Effect_TJ(void* object,void* source,void* target) {
    // Signature from call site 140703162: rcx effect plus entry rdx source,
    // r8 target passed unchanged; AL predicate.
    using Enabled=std::uint8_t(*)(void*,void*,void*);
    if(!(*static_cast<Enabled**>(object))[5](object,source,target)) return false;
    auto* context=static_cast<Effect_Context_TJ*>(target);
    if(!context->Records) return false;
    auto* name=&static_cast<Effect_Unit_TJ*>(source)->Type->Name;
    game_stl::String copy;
    // Inlined copy constructor has precisely the Copy_String_Construct layout.
    Copy_String_Construct(&copy,name);
    Object_Key_TJ key;
    auto* returned=Init_Object_Key_From_Name(object,&key,source,0);
    auto* self=static_cast<Effect_TJ*>(object);
    auto* owner=static_cast<Effect_Record_Owner_TJ*>(context->Records);
    auto* records=static_cast<game_stl::Vector<Effect_Record_TJ>*>(Tree_Vector_Value_TA(&owner->Map,&self->Id));
    if(records->capacity()<16) Rebuild_Key_Vector_KQ(records,16);
    Effect_Record_TJ value;
    value.Weight=self->Weight;
    value.Duration=-1; // Constant -1.0f at 140891814 takes the equality branch.
    Copy_Object_Key_Record_Entry(&value.Key,returned);
    const char* text=copy.c_str();
    value.Name_Crc=text ? crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0) : 0;
    if(records->Last==records->End) Insert_Key_Triple_TE(records,records->Last,&value);
    else {
        auto* dest=records->Last;
        dest->Weight=value.Weight; dest->Duration=value.Duration; dest->Name_Crc=value.Name_Crc;
        Copy_Object_Key_Record_Entry(&dest->Key,&value.Key); ++records->Last;
    }
    Clear_Object_Key_Record(&value.Key); Clear_Object_Key_Record(&key); game_stl::Tidy(&copy);
    Apply_Named_Object_Effect(object,source,target,0,1);
    Apply_Effect_To_Two_Objects_CG(object,source,target);
    return true;
}
REIMPL_REPLACE(0x140703140,leaf::Record_And_Apply_Effect_TJ);
std::uint32_t Load_Pointer_Map_TJ(void* object,void* stream) {
    auto& map=static_cast<Pointer_Map_Owner_TJ*>(object)->Map;
    auto* reader=static_cast<ChunkReaderClass*>(stream);
    Clear_Formation_Path_Map_KY(&map);
    std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        if(reader->Cur_Chunk_Id()!=8) ok=0;
        else {
            std::int32_t key=0x3fffff;
            game_stl::Vector<std::uint64_t> pointers{};
            while(reader->Open_Chunk()) {
                const auto id=reader->Cur_Chunk_Id();
                if(id==9) {
                    while(reader->Open_Micro_Chunk()) {
                        if(reader->Cur_Micro_Chunk_Id()==4) reader->Read(&key,4,nullptr);
                        reader->Close_Micro_Chunk();
                    }
                } else if(id==10) {
                    pointers.Last=pointers.First; std::uint8_t valid=1;
                    while(reader->Open_Micro_Chunk()) {
                        if(reader->Cur_Micro_Chunk_Id()==3) {
                            std::uint64_t value;
                            valid &= static_cast<std::uint8_t>(reader->Read(&value,8,nullptr));
                            if(valid) {
                                if(pointers.Last==pointers.End) Insert_Qword_Vector_TB(&pointers,pointers.Last,&value);
                                else *pointers.Last++=value;
                            }
                        }
                        reader->Close_Micro_Chunk();
                    }
                    ok &= valid;
                }
                reader->Close_Chunk();
            }
            if(key!=0x3fffff) {
                Pointer_Entry_TJ value; value.Key=key; value.Values={};
                if(pointers.First!=pointers.Last) {
                    auto n=pointers.size();
                    value.Values.First=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(&value.Values,n));
                    value.Values.End=value.Values.First+n;
                    std::memmove(value.Values.First,pointers.First,static_cast<std::size_t>(n*8));
                    value.Values.Last=value.Values.End;
                }
                Insert_Result_TJ result;
                Insert_Pointer_Vector_LS(&map,&result,&value);
                auto hash=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;
                auto signed_hash=static_cast<std::int32_t>((hash%0x1f31d)*0x41a7-(hash/0x1f31d)*0xb14);
                if(signed_hash<0) signed_hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(signed_hash)+0x7fffffff);
                auto& bucket=map.Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(signed_hash))&map.Mask];
                auto* node=bucket.Last;
                if(node!=map.Head) {
                    while(node->Key>key) { if(node==bucket.First) { node=nullptr; break; } node=node->Previous; }
                    if(node && node->Key<key) node=nullptr;
                } else node=nullptr;
                if(!node) node=map.Head;
                for(std::uint32_t i=0;i<node->Values.size();++i)
                    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(node->Values.First+i),node->Values.First[i],0,0);
                if(value.Values.First) game_stl::Free_Storage(&value.Values);
            }
            if(pointers.First) game_stl::Free_Storage(&pointers);
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14041d830,leaf::Load_Pointer_Map_TJ);
}
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
namespace {
// GUI style record returned by 1401c3140; fields copied by 1401e4360.
struct Caption_Style_TJ {
    game_stl::WString Text; void* Font; std::uint32_t Flags;
    std::uint32_t Metrics[4]; std::uint32_t Color[4];
    std::uint8_t Adjust,Adjust2; std::uint8_t Pad4e[2]; std::uint32_t Align,Wrap;
};
static_assert(offsetof(Caption_Style_TJ,Text)==0 && offsetof(Caption_Style_TJ,Font)==0x20);
static_assert(offsetof(Caption_Style_TJ,Flags)==0x28 && offsetof(Caption_Style_TJ,Metrics)==0x2c);
static_assert(offsetof(Caption_Style_TJ,Color)==0x3c && offsetof(Caption_Style_TJ,Adjust)==0x4c && offsetof(Caption_Style_TJ,Adjust2)==0x4d);
static_assert(offsetof(Caption_Style_TJ,Align)==0x50 && offsetof(Caption_Style_TJ,Wrap)==0x54);
struct Panel_Parent_TJ { std::uint32_t Id; std::uint8_t Pad04[0xb4]; float X,Y; };
static_assert(offsetof(Panel_Parent_TJ,Id)==0 && offsetof(Panel_Parent_TJ,X)==0xb8 && offsetof(Panel_Parent_TJ,Y)==0xbc);
struct Framed_Panel_TJ {
    std::uint8_t Pad00[0x10]; game_stl::String Name; std::int32_t Style;
    std::uint8_t Pad34[0xc]; std::int32_t Pixel_Height; float X,Y,Width,Height;
    std::uint8_t Pad54[0x2c]; Panel_Parent_TJ* Parent; std::uint8_t Pad88[0x10];
    Caption_Style_TJ Caption; std::uint8_t Padf0[0x34]; float Text_Height;
    std::uint8_t Pad128[0x38]; game_stl::Vector<Texture_Rect_TJ> Rects;
    std::uint8_t Pad178[0xc8]; std::uint8_t Text_Primitive[0x40]; float Border_X,Border_Y;
};
static_assert(offsetof(Framed_Panel_TJ,Name)==0x10 && offsetof(Framed_Panel_TJ,Style)==0x30);
static_assert(offsetof(Framed_Panel_TJ,Pixel_Height)==0x40 && offsetof(Framed_Panel_TJ,X)==0x44 && offsetof(Framed_Panel_TJ,Y)==0x48 && offsetof(Framed_Panel_TJ,Width)==0x4c && offsetof(Framed_Panel_TJ,Height)==0x50);
static_assert(offsetof(Framed_Panel_TJ,Parent)==0x80 && offsetof(Framed_Panel_TJ,Caption)==0x98 && offsetof(Framed_Panel_TJ,Text_Height)==0x124);
static_assert(offsetof(Framed_Panel_TJ,Rects)==0x160 && offsetof(Framed_Panel_TJ,Text_Primitive)==0x240 && offsetof(Framed_Panel_TJ,Border_X)==0x280 && offsetof(Framed_Panel_TJ,Border_Y)==0x284);
struct Pixel_Rect_TJ { std::uint32_t X,Y,Width,Height; };
static_assert(sizeof(Pixel_Rect_TJ)==0x10 && offsetof(Pixel_Rect_TJ,X)==0 && offsetof(Pixel_Rect_TJ,Y)==4 && offsetof(Pixel_Rect_TJ,Width)==8 && offsetof(Pixel_Rect_TJ,Height)==0xc);
void Add_Render_Item_TJ(void* item) {
    reimpl::original<void(*)(void*,void*)>(0x14025c190)(engine::ui::Primary_UI_Scene<void*>(),item);
}

}
namespace leaf {
void Layout_Framed_Panel_TJ(void* object) {engine::ui::Rebuild_Editbox(object);}
REIMPL_REPLACE(0x1401e4360,leaf::Layout_Framed_Panel_TJ);
}
namespace {
// Minimap data: disassembly 140103d38..1401040af.
struct Minimap_Data_TJ { std::uint8_t Pad00[0xbc]; float Width,Height; std::uint8_t Padc4[0xc]; float (*Positions)[2]; std::int32_t Count; };
struct Minimap_Type_TJ { std::uint8_t Pad00[0x3098]; game_stl::String Icon; };
static_assert(offsetof(Minimap_Data_TJ,Width)==0xbc && offsetof(Minimap_Data_TJ,Height)==0xc0 && offsetof(Minimap_Data_TJ,Positions)==0xd0 && offsetof(Minimap_Data_TJ,Count)==0xd8);
static_assert(offsetof(Minimap_Type_TJ,Icon)==0x3098);
}
namespace leaf {
void Rebuild_Minimap_Markers_TJ(void* object,std::int32_t key,const char* name,const void* first,const void* second) {
    auto* markers=reinterpret_cast<Dynamic_TJ<void*>*>(&engine::ui::Minimap_Marker_Vector());
    for(std::int32_t i=0;i<markers->Count;++i) if(auto p=markers->Data[i]) {
        // Signature from call site 140103a98: rcx object, edx deleting flags=1.
        (*static_cast<void*(***)(void*,std::uint32_t)>(p))[0](p,1);
    }
    if(markers->Data) {
        Free_Temporary_Pointers_TJ(markers);
        markers->Capacity &= 0x80000000u; markers->Data=nullptr; markers->Count=0;
    }
    if(key==-1) key=engine::ui::Current_UI_Dialog();
    if(!object) return;
    game_stl::String text; game_stl::Construct_Empty(&text); Assign_String_TA(&text,name,std::strlen(name));
    float offset[2],extent[2];
    Find_Placed_Offset_JK(engine::ui::Primary_GUI_Field<void,0>(),offset,key,&text); game_stl::Tidy(&text);
    Assign_String_TA(&text,name,std::strlen(name));
    engine::ui::Query_Named_Control_Extent_As<float>(engine::ui::Primary_GUI_Field<void,0>(),extent,key,&text);
    game_stl::Tidy(&text);
    const float margin=(0x1.99999ap-4f)* (0.5f); // 0.1 * 0.5
    offset[0]+=extent[0]*margin; offset[1]+=extent[1]*margin;
    const float scale=(1.0f)-(0x1.99999ap-4f);
    extent[0]*=scale; extent[1]*=scale;
    std::int32_t screen_width,screen_height;
    reimpl::original<void(*)(std::int32_t*,std::int32_t*,void*)>(0x14013cf20)(&screen_width,&screen_height,nullptr);
    const float right=extent[0]+offset[0],bottom=extent[1]+offset[1];
    float color[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    auto* self=static_cast<Minimap_Data_TJ*>(object);
    const float width=self->Width,height=self->Height;
    if(width!=0.0f && height!=0.0f) for(std::int32_t i=0;i<self->Count;++i) {
        auto type_id=Query_Common_Lobby_Record_Value_CW(i,first,second);
        if(type_id==-1) continue;
        auto* type=reimpl::original<Minimap_Type_TJ*(*)(void*,std::int32_t)>(0x140331d10)((&engine::factions::Primary()),type_id);
        if(!type || !type->Icon.Size) continue;
        Pixel_Rect_TJ pixel;
        if (!reimpl::original<std::uint8_t(*)(const char*,std::uint32_t*,std::uint32_t*,std::uint32_t*,std::uint32_t*)>(0x14034c510)(type->Icon.c_str(),&pixel.X,&pixel.Y,&pixel.Width,&pixel.Height)) continue;
        const float icon_width=static_cast<float>(pixel.Width)/static_cast<float>(screen_width);
        const float icon_height=static_cast<float>(pixel.Height)/static_cast<float>(screen_height);
        float px=self->Positions[i][0],py=self->Positions[i][1];
        if(static_cast<const engine::maps::Record*>(object)->Type == 2) { float half=1.0f/ (2.0f); py+=height*half; px+=width*half; }
        px/=width; py/=height;
        // COMISS followed by MINSS: unordered input stays NaN.
        px=px<0.0f?0.0f:(1.0f<px?1.0f:px);
        py=py<0.0f?0.0f:(1.0f<py?1.0f:py);
        float x=(right-offset[0])*px+offset[0];
        float y=(1.0f-py)*(bottom-offset[1])+offset[1];
        x-=icon_width* 0.5f; y-=icon_height* 0.5f;
        auto* storage=game_stl::Game_New(0x90);
        void* rectangle=nullptr;
        if(storage) {
            void* texture=atlas::Command_Bar_Texture_As<void>();
            // Signature from call sites 140103f36/140103f73: rcx texture only.
            using Ref=void(*)(void*);
            if(texture) (*static_cast<Ref**>(texture))[0](texture);
            rectangle=Construct_Texture_Rect_OW(storage,x,y,icon_width,icon_height,texture);
            if(texture) (*static_cast<Ref**>(texture))[1](texture);
        }
        if(!rectangle) continue;
        Set_Texture_Pixel_Rect_BQ(rectangle,pixel.X,pixel.Y,pixel.Width,pixel.Height);
        // Signature from call site 140103fa7: rcx rectangle, rdx float4.
        (*static_cast<void(***)(void*,const float*)>(rectangle))[5](rectangle,color);
        // Inlined DynamicVector resize preserves its heap flag and old entries.
        Push_Dynamic_Pointer_TJ(markers,rectangle);
        Add_Render_Item_TJ(rectangle);
        auto* parents=reinterpret_cast<Dynamic_TJ<void*>*>(&engine::ui::Point_Label_Vector());
        if(i<parents->Count && parents->Data[i]) {
            Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),parents->Data[i]);
            Insert_Child_After_BW(engine::ui::Primary_UI_Scene<void*>(),parents->Data[i],rectangle);
        }
    }

}
REIMPL_REPLACE(0x140103a40,leaf::Rebuild_Minimap_Markers_TJ);
}
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
// Bone effect definition and target state, from 14071b970.
struct Bone_Effect_TJ { std::uint8_t Pad00[0x180]; float Mode; std::uint8_t Pad184[4]; game_stl::String Template; game_stl::String Source_Bone,Target_Bone; };
struct Bone_Unit_TJ { std::uint8_t Pad00[0x2a0]; void* Model; };
struct Bone_State_TJ { std::uint8_t Pad00[0x1a8]; Dynamic_TJ<void*> Effects,Targets; game_stl::Vector<std::int32_t> Source_Bones,Target_Bones; };
struct Bone_Matrix_TJ { float Row0[3],X,Row1[3],Y,Row2[3],Z; };
static_assert(offsetof(Bone_Effect_TJ,Mode)==0x180 && offsetof(Bone_Effect_TJ,Template)==0x188 && offsetof(Bone_Effect_TJ,Source_Bone)==0x1a8 && offsetof(Bone_Effect_TJ,Target_Bone)==0x1c8);
static_assert(offsetof(Bone_Unit_TJ,Model)==0x2a0);
static_assert(offsetof(Bone_State_TJ,Effects)==0x1a8 && offsetof(Bone_State_TJ,Targets)==0x1c0 && offsetof(Bone_State_TJ,Source_Bones)==0x1d8 && offsetof(Bone_State_TJ,Target_Bones)==0x1f0);
static_assert(sizeof(Bone_Matrix_TJ)==0x30 && offsetof(Bone_Matrix_TJ,X)==0xc && offsetof(Bone_Matrix_TJ,Y)==0x1c && offsetof(Bone_Matrix_TJ,Z)==0x2c);
std::int32_t Bone_Position_TJ(Bone_Unit_TJ* unit,const game_stl::String& bone,Triple_TJ* position) {
     ::gameobject::Position_With_Type_Offset<void*, Triple_TJ*>(unit,position);
    auto index=leaf::Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(unit->Model),bone.c_str());
    if(index>=0) {
        Bone_Matrix_TJ matrix;
        leaf::alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(unit->Model),index,&matrix);
        position->X=matrix.X; position->Y=matrix.Y; position->Z=matrix.Z;
    }
    return index;
}
}
namespace leaf {
void Attach_Bone_Effects_TJ(void* object,void* source,void* state) {
    if(!source || !state || !static_cast<Bone_Unit_TJ*>(source)->Model) return;
    auto* self=static_cast<Bone_Effect_TJ*>(object); auto* data=static_cast<Bone_State_TJ*>(state);
    Triple_TJ source_position;
    auto source_bone=Bone_Position_TJ(static_cast<Bone_Unit_TJ*>(source),self->Source_Bone,&source_position);
    using Ref=void(*)(void*);
    for(std::int32_t i=0;i<data->Targets.Count;++i) {
        auto* target=static_cast<Bone_Unit_TJ*>(data->Targets.Data[i]);
        if(!target || !target->Model) continue;
        Triple_TJ target_position;
        auto target_bone=Bone_Position_TJ(target,self->Target_Bone,&target_position);
        Triple_TJ src=source_position,dst=target_position;
        void* effect=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),&src.X,&dst.X,&self->Template,1);
        if(effect) {
            void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(source));
            if(scene) {
                // Signature from call site 14071bb66: rcx scene; rdx is vtable scratch.
                void* receiver=(*static_cast<void*(***)(void*)>(scene))[15](scene);
                if(receiver) {
                    // Signature from call site 14071bb77: rcx receiver, rdx effect; r8 vtable scratch.
                    (*static_cast<void(***)(void*,void*)>(receiver))[21](receiver,effect);
                }
            }
            Add_Vector_Dword_BV(&data->Source_Bones,&source_bone); Add_Vector_Dword_BV(&data->Target_Bones,&target_bone);
            // Signature from call sites 14071bba4/14071bc07/14071bc14/14071bc1c: rcx reference only.
            (*static_cast<Ref**>(effect))[0](effect);
            auto& refs=data->Effects; const auto capacity=static_cast<std::int32_t>(refs.Capacity<<1)>>1;
            if(refs.Count>=capacity) Resize_Texture_References_PO(&refs,capacity+std::max(capacity/10,10),0,1);
            auto* slot=refs.Data+refs.Count++;
            if(*slot!=effect) {
                if(*slot) (*static_cast<Ref**>(*slot))[1](*slot);
                *slot=effect; (*static_cast<Ref**>(effect))[0](effect);
            }
            (*static_cast<Ref**>(effect))[1](effect);
        }
        if(self->Mode==0.0f) Count_Selected_Behaviors_PU(target,1,1);
    }
    if(data->Targets.Count>0 && data->Targets.Data[0]) Apply_Effect_To_Two_Objects_CG(object,source,data->Targets.Data[0]);
}
REIMPL_REPLACE(0x14071b970,leaf::Attach_Bone_Effects_TJ);
}
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Affected_Groups_TJ { void* Vtable; game_stl::Vector<void*> Groups; };
struct Query_Unit_TJ { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x24]; float X,Y; std::uint8_t Pad80[0xc]; float Heading; };
struct Footprint_Query_TJ {
    float Width,Height,Cosine,Sine,X,Y,End_X,End_Y,Start_Frame,End_Frame;
    std::uint32_t Id,Other_Id; std::uint64_t Unknown30; std::int32_t Layer; std::uint32_t Pad3c;
    game_stl::Vector<std::uint32_t>* Output; std::uint8_t Stack_Tail[8];
};
static_assert(offsetof(Affected_Groups_TJ,Groups)==8);
static_assert(offsetof(Query_Unit_TJ,Id)==0x50 && offsetof(Query_Unit_TJ,X)==0x78 && offsetof(Query_Unit_TJ,Y)==0x7c && offsetof(Query_Unit_TJ,Heading)==0x8c);
static_assert(offsetof(Footprint_Query_TJ,Width)==0 && offsetof(Footprint_Query_TJ,Height)==4 && offsetof(Footprint_Query_TJ,Cosine)==8 && offsetof(Footprint_Query_TJ,Sine)==0xc);
static_assert(offsetof(Footprint_Query_TJ,X)==0x10 && offsetof(Footprint_Query_TJ,Y)==0x14 && offsetof(Footprint_Query_TJ,End_X)==0x18 && offsetof(Footprint_Query_TJ,End_Y)==0x1c);
static_assert(offsetof(Footprint_Query_TJ,Start_Frame)==0x20 && offsetof(Footprint_Query_TJ,End_Frame)==0x24 && offsetof(Footprint_Query_TJ,Id)==0x28 && offsetof(Footprint_Query_TJ,Layer)==0x38 && offsetof(Footprint_Query_TJ,Output)==0x40 && sizeof(Footprint_Query_TJ)==0x50);
}
namespace leaf {
void Notify_Affected_Groups_TJ(void* object,void* input,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* self=static_cast<Affected_Groups_TJ*>(object);
    game_stl::Vector<std::uint32_t> ids{}; game_stl::Vector<std::uint64_t> matches{};
    auto* game=*engine::modes::Manager_Field<Global_Game_TJ*,0x38>();
    // Signature from call site 140426834: rcx game, entry rdx/r8/r9 untouched.
    using Get_Obstacles=void*(*)(void*,void*,std::uintptr_t,std::uintptr_t);
    void* obstacles=(*reinterpret_cast<Get_Obstacles**>(game))[71](game,input,pass_r8,pass_r9);
    auto* units=static_cast<game_stl::Vector<Query_Unit_TJ*>*>(input);
    auto find_group=[&](void* target)->void* {
        if(target) for(std::uint32_t i=0;i<self->Groups.size();++i) {
            auto* group=self->Groups.First[i];
            if(group && Group_Contains_Object_CA(group,target)==1) return group;
        }
        return nullptr;
    };
    if(obstacles) {
        for(std::uint32_t i=0;i<units->size();++i) {
            auto* unit=units->First[i]; if(!unit) continue;
            if(ids.First!=ids.Last) ids.Last=ids.First;
            float angle=(((0x1.921fb6p+1f)* (2.0f))/ (360.0f))*unit->Heading;
            std::uint32_t bits; std::memcpy(&bits,&angle,4);
            const bool trig=(bits&0x7f800000u)>0x1d000000u;
            float sine=trig?foundation::Sine(angle):angle;
            float cosine=trig?foundation::Cosine(angle):1.0f;
            Footprint_Query_TJ query;
            leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
            query.Output=&ids; query.X=unit->X; query.Y=unit->Y; query.End_X=unit->X; query.End_Y=unit->Y;
            query.Layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(unit),static_cast<std::uint8_t>(1)));
            query.Id=unit->Id;
            query.Start_Frame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
            auto frames=static_cast<std::uint32_t>(*engine::config::Game_Constants_Field<std::int32_t,0x1464>())*static_cast<std::uint32_t>(*engine::config::Game_Constants_Field<std::int32_t,0x1468>());
            query.Cosine=cosine; query.Sine=sine;
            query.End_Frame=static_cast<float>(static_cast<std::int32_t>(frames))+query.Start_Frame;
            collision::Collision_Object_Dimensions(unit,&query.Width,&query.Height);
            leaf::Query_Collision_Mask_Entry(obstacles,&query);
            for(std::uint32_t j=0;j<ids.size();++j) {
                auto* target=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Global_Game_TJ*,0x38>())->Registry,ids.First[j]);
                if(!find_group(target)) continue;
                auto value=reinterpret_cast<std::uint64_t>(target);
                if(std::find(matches.First,matches.Last,value)!=matches.Last) continue;
                if(matches.Last==matches.End) Insert_Qword_Vector_TB(&matches,matches.Last,&value);
                else *matches.Last++=value;
            }
        }
        const auto count=matches.size();
        for(std::uint32_t i=0;i<count;++i)
            reimpl::original<void(*)(void*)>(0x1404f7e30)(find_group(reinterpret_cast<void*>(matches.First[i])));
    }
    if(ids.First) game_stl::Free_Storage(&ids);
    if(matches.First) game_stl::Free_Storage(&matches);
}
REIMPL_REPLACE(0x1404267e0,leaf::Notify_Affected_Groups_TJ);
}
#include "game/core/debug.hpp"
#include "game/core/thread_lock.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
namespace {
struct Packet_Value_TJ { std::uint8_t Pad00[0x60]; void* Reference_Vtable; };
struct Packet_Node_TJ { Packet_Node_TJ* Next; Packet_Node_TJ* Previous; Packet_Value_TJ* Value; };
struct Packet_List_TJ { Packet_Node_TJ* Head; std::uint64_t Size; };
// PacketHandlerClass (shutdown debug string); vtable 140852d40, destructor 1402054c0.
struct Packet_Handler_TJ {
    void* Vtable; std::uint8_t Pad08[0x20];
    std::uint8_t Container28[0x18],Container40[0x18],Container58[0x18],Container70[0x18];
    Packet_List_TJ List; void* Connection; std::uint8_t Pada0[8]; CRITICAL_SECTION Critical;
    ThreadLockMutexClass Lock; std::uint8_t Pade0[8]; std::uint8_t Containere8[0x18],Container100[0x18];
};
static_assert(offsetof(Packet_Value_TJ,Reference_Vtable)==0x60);
static_assert(offsetof(Packet_Node_TJ,Next)==0 && offsetof(Packet_Node_TJ,Previous)==8 && offsetof(Packet_Node_TJ,Value)==0x10 && sizeof(Packet_Node_TJ)==0x18);
static_assert(offsetof(Packet_List_TJ,Head)==0 && offsetof(Packet_List_TJ,Size)==8);
static_assert(offsetof(Packet_Handler_TJ,Vtable)==0 && offsetof(Packet_Handler_TJ,Container28)==0x28 && offsetof(Packet_Handler_TJ,Container40)==0x40 && offsetof(Packet_Handler_TJ,Container58)==0x58 && offsetof(Packet_Handler_TJ,Container70)==0x70);
static_assert(offsetof(Packet_Handler_TJ,List)==0x88 && offsetof(Packet_Handler_TJ,Connection)==0x98 && offsetof(Packet_Handler_TJ,Critical)==0xa8 && offsetof(Packet_Handler_TJ,Lock)==0xd0);
static_assert(offsetof(Packet_Handler_TJ,Containere8)==0xe8 && offsetof(Packet_Handler_TJ,Container100)==0x100);
}
namespace leaf {

}
