#include "game/saves/dialog_state.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/leaf/leaf_ka/position_query.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/static_templates.hpp"
#include "game/story/queued_events.hpp"
#include "game/leaf/leaf_fl/leaf_api_fl.hpp"
#include "game/ui/control_notification.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/terrain_tasks.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/statics/msvc_stl.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <string>
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
// Recovered leaf group yd. Local layouts follow the original disassembly.

namespace {
// Original names unknown; fields named for their uses in these routines.
struct WaterTask_YD { std::uint8_t pad[0x68]; void* Effects; };
static_assert(offsetof(WaterTask_YD,Effects)==0x68);
struct CameraOwner_YD { std::uint8_t pad[0x348]; std::uint8_t Active; std::uint8_t pad349; std::uint8_t Selected; std::uint8_t pad34b[0x31]; std::uint32_t Count; };
static_assert(offsetof(CameraOwner_YD,Active)==0x348);
static_assert(offsetof(CameraOwner_YD,Selected)==0x34a);
static_assert(offsetof(CameraOwner_YD,Count)==0x37c);
struct Mode_YD { void** Vtable; std::uint8_t pad08[0x28]; void* Retreat; std::uint8_t pad38[0x68]; std::uint8_t Story; };
static_assert(offsetof(Mode_YD,Vtable)==0x0);
static_assert(offsetof(Mode_YD,Retreat)==0x30);
static_assert(offsetof(Mode_YD,Story)==0xa0);
struct CommandBar_YD { std::uint8_t pad[0x211c]; std::uint32_t Mode; std::uint8_t pad2120[0xc]; float Mouse[2]; std::uint8_t pad2134[0x78]; std::uint8_t DialActive; };
static_assert(offsetof(CommandBar_YD,Mode)==0x211c);
static_assert(offsetof(CommandBar_YD,Mouse)==0x212c);
static_assert(offsetof(CommandBar_YD,DialActive)==0x21ac);
struct DialOwner_YD { std::uint8_t pad[0x1110]; std::uint8_t Vector[0x18]; std::uint8_t Dirty; };
static_assert(offsetof(DialOwner_YD,Vector)==0x1110);
static_assert(offsetof(DialOwner_YD,Dirty)==0x1128);
struct CallbackTable_YD { std::uint8_t pad[0x40]; std::uintptr_t (*Drop)(void*,std::uintptr_t,std::uintptr_t); };
static_assert(offsetof(CallbackTable_YD,Drop)==0x40);
struct DropOwner_YD { std::uint8_t pad[0x98]; CallbackTable_YD* Callbacks; };
static_assert(offsetof(DropOwner_YD,Callbacks)==0x98);
struct Weather_YD { std::uint8_t pad[0x34]; std::uint32_t Kind; float Intensity; std::uint8_t pad3c[4]; void* Loop; void* Event; std::uint32_t MinTime; std::uint32_t MaxTime; std::int32_t NextTime; };
static_assert(offsetof(Weather_YD,Kind)==0x34);
static_assert(offsetof(Weather_YD,Intensity)==0x38);
static_assert(offsetof(Weather_YD,Loop)==0x40);
static_assert(offsetof(Weather_YD,Event)==0x48);
static_assert(offsetof(Weather_YD,MinTime)==0x50);
static_assert(offsetof(Weather_YD,MaxTime)==0x54);
static_assert(offsetof(Weather_YD,NextTime)==0x58);
struct PlayerAudio_YD { std::uint8_t pad[0x1ae0]; struct { void* Sound; std::uint64_t Other; } Weather[10]; };
static_assert(offsetof(PlayerAudio_YD,Weather)==0x1ae0);
struct Player_YD { std::uint8_t pad[0x68]; PlayerAudio_YD* Audio; };
static_assert(offsetof(Player_YD,Audio)==0x68);
struct HintOwner_YD { std::uint8_t pad[0x3a0]; game_stl::Vector<void*> Hints; };
static_assert(offsetof(HintOwner_YD,Hints)==0x3a0);
struct TypeWrapper_YD { std::uint8_t pad[0x20]; std::uint32_t Kind; std::uint8_t pad24[4]; void* Type; void* Script; };
static_assert(offsetof(TypeWrapper_YD,Kind)==0x20);
static_assert(offsetof(TypeWrapper_YD,Type)==0x28);
static_assert(offsetof(TypeWrapper_YD,Script)==0x30);
struct CacheNode_YD { std::uint8_t pad[0x20]; TypeWrapper_YD* Value; };
static_assert(offsetof(CacheNode_YD,Value)==0x20);
struct CacheResult_YD { CacheNode_YD* Node; std::uint8_t Inserted; std::uint8_t pad[7]; };
static_assert(offsetof(CacheResult_YD,Node)==0x0);
static_assert(offsetof(CacheResult_YD,Inserted)==0x8);
struct CacheKey_YD { void* Type; void* Script; std::uint64_t Extra; };
static_assert(offsetof(CacheKey_YD,Type)==0x0);
static_assert(offsetof(CacheKey_YD,Script)==0x8);
static_assert(offsetof(CacheKey_YD,Extra)==0x10);
// Signature from call sites 0x1403b8c2e/58/80 and 0x14060523d/24a/2be/2cb:
// slots 0/1 take RCX only (RDX at the latter sites is the vtable scratch); return ignored.
void Ref_YD(void* p,std::size_t slot) { reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[slot])(p); }
Mode_YD* Mode_Global_YD() { return *engine::modes::Manager_Field<Mode_YD*,0x38>(); }
void* Widget_YD(std::uint32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(static_cast<std::int32_t>(id))); }
void Sound_YD(const char* text,std::size_t size,std::size_t capacity) {
    game_stl::String name;
    name.Size=size; name.Capacity=capacity;
    if(capacity>=16) { name.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); std::memcpy(name.Pointer,text,size+1); }
    else std::memcpy(name.Buffer,text,size+1);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);
    game_stl::Tidy(&name);
}
}
namespace leaf {
// The only direct caller, 0x1405f0408, ignores RAX; Append_Spaced_Ribbon_Point_XP is void.
std::uintptr_t Water_Render_YD(void* self,void* context) {return engine::graphics::Draw_Terrain_Water_Task(self,context);}

void Select_Camera_Tracks_YD(void* self,void* object) {
    auto* owner=static_cast<CameraOwner_YD*>(self); owner->Selected=0; owner->Count=0;
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>()) {
        auto* mode=Mode_Global_YD();
        // Signature from call site 0x1402cc73c: RCX mode, RDX untouched object parameter.
        auto fn=reinterpret_cast<std::int32_t(*)(void*,void*)>(mode->Vtable[28]);
        if(fn(mode,object)==2) { owner->Selected=Set_Object_Camera_Tracks_XM(self,mode,object); if(owner->Selected) { owner->Count=1; owner->Active=1; } }
    }
}
REIMPL_REPLACE(0x1402cc700,leaf::Select_Camera_Tracks_YD);
bool Click_Mouse_Widget_YD(void* self) {
    auto* owner=static_cast<CommandBar_YD*>(self); float mouse[2]={owner->Mouse[0],owner->Mouse[1]}; void* selected=nullptr;
    if(!Select_Mouse_Widget_XP(self,mouse,&selected)) return false;
    if(selected!=Widget_YD(owner->Mode==1?1:0xe2)) return false;
    void* widget=Widget_YD(owner->Mode==1?1:0xe2);
    // Signatures from call sites 0x1402e73d6/0x1402e73e8: RCX, DL / EDX respectively.
    reinterpret_cast<void(*)(void*,std::uint8_t)>((*static_cast<void***>(widget))[65])(widget,1);
    reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(widget))[58])(widget,1);
    const char* text=Text_CStr_Or_Null_Entry(widget);
    Post_GUI_Item_Clicked_UQ(&Mode_Global_YD()->Story,text);
    return true;
}
REIMPL_REPLACE(0x1402e7350,leaf::Click_Mouse_Widget_YD);
std::uintptr_t Drop_Fleet_YD(void* self,std::uintptr_t second,std::uintptr_t third) {
    auto* owner=static_cast<DropOwner_YD*>(self);
    if(!owner->Callbacks || !owner->Callbacks->Drop) return 0;
    Sound_YD("GUI_Drop_Fleet",14,15);
    // Signature from call site 0x14034da16: RCX self, RDX/R8 saved input parameters; returns RAX.
    return owner->Callbacks->Drop(self,second,third);
}
REIMPL_REPLACE(0x14034d940,leaf::Drop_Fleet_YD);
std::uintptr_t Activate_Dial_YD(void* self) {
    auto* owner=static_cast<CommandBar_YD*>(self);
    if(!owner->DialActive) { auto* dial=static_cast<DialOwner_YD*>(self); dial->Dirty=1; foundation::free_dynamic_vector_storage(dial->Vector); Sound_YD("GUI_Dial_Switch_SFX",19,31); }
    owner->DialActive=1;
    void* widget=Widget_YD(0x47); if(!widget) return 0;
    auto fn=reinterpret_cast<std::uintptr_t(*)(void*,void*,std::uint32_t)>((*static_cast<void***>(widget))[20]);
    void* value=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), 0)));
    // Signature from call site 0x1403deaa9: RCX widget, RDX result, R8D zero; returns RAX.
    return fn(widget,value,0);
}
REIMPL_REPLACE(0x1403de9b0,leaf::Activate_Dial_YD);
void Weather_Fade_To_YD(void* self,float intensity) {
    auto* w=static_cast<Weather_YD*>(self);
    if(intensity<0.0f || intensity>1.0f || w->Kind>4 || w->Intensity<0.0f || w->Intensity>1.0f || intensity==w->Intensity) return;
    if(w->Kind && Evaluate_Bool_Modifiers_NT(Current_Pointer(::players::Primary_Field<void>()))==1) {
        auto* p=static_cast<Player_YD*>(Current_Pointer(::players::Primary_Field<void>()));
        if(p->Audio) {
            void* event=nullptr;
            if(intensity==0.0f && w->Intensity>0.0f) event=p->Audio->Weather[w->Kind+5].Sound;
            else if(intensity>0.0f && w->Intensity==0.0f) event=p->Audio->Weather[w->Kind].Sound;
            if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
        }
    }
    void* loop=Find_Weather_Audio_Loop_CV(self,w->Kind,intensity);
    if(w->Loop) { if(loop && loop==w->Loop) return; Fade_Out_Weather_Loop(self,w->Loop); }
    if(loop) {
        const auto* text=static_cast<const game_stl::String*>(loop);
        leaf::Debug_Printf_RZ("WeatherAudioManagerClass::Fade_In_New_Loop(): %s\012",text->c_str());
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),loop,3.0f,0,0);
    }
    std::uint32_t first=0,second=0;
    void* event=Find_Weather_Audio_Event_CV(self,w->Kind,intensity,&first,&second);
    w->MinTime=first; w->MaxTime=second; w->Intensity=intensity; w->Loop=loop; w->Event=event;
    float time=foundation::random_range(foundation::Free_Random_State_Field<std::uint32_t>(),std::bit_cast<float>(first),std::bit_cast<float>(second));
    w->NextTime=static_cast<std::int32_t>(time*static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()));
}
REIMPL_REPLACE(0x140323340,leaf::Weather_Fade_To_YD);
void* Create_Type_Wrapper_YD(void* type,void* script) {
    return engine::lua::Wrap_Type(type,script);
}
REIMPL_REPLACE(0x1406051b0,leaf::Create_Type_Wrapper_YD);
}

namespace {
struct HashNode_YD { HashNode_YD* Next; HashNode_YD* Prev; void* Key; std::uint8_t pad18[0x18]; void* Owner; };
static_assert(offsetof(HashNode_YD,Next)==0x0);
static_assert(offsetof(HashNode_YD,Prev)==8);
static_assert(offsetof(HashNode_YD,Key)==0x10);
static_assert(offsetof(HashNode_YD,Owner)==0x30);
struct HashBucket_YD { HashNode_YD* First; HashNode_YD* Last; };
static_assert(offsetof(HashBucket_YD,First)==0x0);
static_assert(offsetof(HashBucket_YD,Last)==0x8);
struct Hash_YD { std::uint64_t Proxy; HashNode_YD* Head; std::uint64_t Count; HashBucket_YD* Buckets; std::uint8_t pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Hash_YD,Head)==8);
static_assert(offsetof(Hash_YD,Buckets)==0x18);
static_assert(offsetof(Hash_YD,Mask)==0x30);
struct ReferenceManager_YD { void** Vtable; std::uint8_t pad08[0x38]; Hash_YD* Map; };
static_assert(offsetof(ReferenceManager_YD,Vtable)==0x0);
static_assert(offsetof(ReferenceManager_YD,Map)==0x40);
struct Chain50_YD { std::uint8_t pad[0x38]; ReferenceManager_YD* Manager; };
static_assert(offsetof(Chain50_YD,Manager)==0x38);
struct Chain28_YD { std::uint8_t pad[0x50]; Chain50_YD* Next; };
static_assert(offsetof(Chain28_YD,Next)==0x50);
struct Chain90_YD { std::uint8_t pad[0x28]; Chain28_YD* Next; };
static_assert(offsetof(Chain90_YD,Next)==0x28);
struct Chain20_YD { std::uint8_t pad[0x90]; Chain90_YD* Next; };
static_assert(offsetof(Chain20_YD,Next)==0x90);
struct ReferenceOwner_YD { std::uint8_t pad[0x20]; Chain20_YD* Root; std::uint8_t pad28[0xd8]; std::uint8_t Enabled; std::uint8_t pad101[7]; void** First; void** Last; std::uint8_t pad118[0x80]; std::int32_t Count; };
static_assert(offsetof(ReferenceOwner_YD,Root)==0x20);
static_assert(offsetof(ReferenceOwner_YD,Enabled)==0x100);
static_assert(offsetof(ReferenceOwner_YD,First)==0x108);
static_assert(offsetof(ReferenceOwner_YD,Last)==0x110);
static_assert(offsetof(ReferenceOwner_YD,Count)==0x198);
ReferenceManager_YD* Manager_YD(ReferenceOwner_YD* o) { return o->Root->Next->Next->Next->Manager; }
struct TechType_YD { std::uint8_t pad[0xc1]; std::uint8_t Unlockable; std::uint8_t Announce; std::uint8_t padc3[0x7d9]; std::int32_t Level; };
static_assert(offsetof(TechType_YD,Unlockable)==0xc1);
static_assert(offsetof(TechType_YD,Announce)==0xc2);
static_assert(offsetof(TechType_YD,Level)==0x89c);
struct PointerDynamic_YD { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(PointerDynamic_YD,Data)==8);
static_assert(offsetof(PointerDynamic_YD,Count)==0x10);
static_assert(offsetof(PointerDynamic_YD,Capacity)==0x14);
struct TechAudio_YD { std::uint8_t pad[0x670]; void* UnlockSound; };
static_assert(offsetof(TechAudio_YD,UnlockSound)==0x670);
struct TechPlayer_YD { std::uint8_t pad[0x4c]; std::int32_t Id; std::uint8_t pad50[0x18]; TechAudio_YD* Audio; std::uint8_t pad70[0x14]; std::int32_t Level; std::int32_t MaxLevel; std::uint8_t pad8c[0x11c]; PointerDynamic_YD Unlocked; };
static_assert(offsetof(TechPlayer_YD,Id)==0x4c);
static_assert(offsetof(TechPlayer_YD,Audio)==0x68);
static_assert(offsetof(TechPlayer_YD,Level)==0x84);
static_assert(offsetof(TechPlayer_YD,MaxLevel)==0x88);
static_assert(offsetof(TechPlayer_YD,Unlocked)==0x1a8);
struct RetreatAudio_YD { std::uint8_t pad[0x2200]; void* Default; std::uint8_t pad2208[8]; void* Three; std::uint8_t pad2218[8]; void* Four; std::uint8_t pad2228[8]; void* Six; };
static_assert(offsetof(RetreatAudio_YD,Default)==0x2200);
static_assert(offsetof(RetreatAudio_YD,Three)==0x2210);
static_assert(offsetof(RetreatAudio_YD,Four)==0x2220);
static_assert(offsetof(RetreatAudio_YD,Six)==0x2230);
struct RetreatPlayer_YD { std::uint8_t pad[0x68]; RetreatAudio_YD* Audio; };
static_assert(offsetof(RetreatPlayer_YD,Audio)==0x68);
struct ObjectType_YD { std::uint8_t pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(ObjectType_YD,Name)==0xf8);
struct SelectedObject_YD { void** Vtable; std::uint8_t pad08[0x48]; std::uint32_t Id; std::uint8_t pad54[0xbc]; void* Link; std::uint8_t pad118[0x180]; ObjectType_YD* Type; std::uint8_t pad2a0[0xd8]; std::int8_t AbilityIndex; };
static_assert(offsetof(SelectedObject_YD,Vtable)==0x0);
static_assert(offsetof(SelectedObject_YD,Id)==0x50);
static_assert(offsetof(SelectedObject_YD,Link)==0x110);
static_assert(offsetof(SelectedObject_YD,Type)==0x298);
static_assert(offsetof(SelectedObject_YD,AbilityIndex)==0x378);
struct SelectionBar_YD { std::uint8_t pad[0x1b18]; PointerDynamic_YD Objects; };
static_assert(offsetof(SelectionBar_YD,Objects)==0x1b18);
struct ProductionBar_YD { std::uint8_t pad[0x2150]; SelectedObject_YD* Planet; };
static_assert(offsetof(ProductionBar_YD,Planet)==0x2150);
struct ProductionButton_YD { std::uint8_t pad[0xa8]; std::int32_t Index; };
static_assert(offsetof(ProductionButton_YD,Index)==0xa8);
void Debug_YD(std::uintptr_t fmt,const char* text) { leaf::Debug_Printf_RZ(reimpl::at<const char>(fmt),text); }
}
namespace leaf {
void Clear_Reference_Ownership_YD(void* self) {
    auto* o=static_cast<ReferenceOwner_YD*>(self); if(!o->Enabled) return;
    if(o->Count) {
        auto* m=Manager_YD(o);
        // Signature from call site 0x1406c236c: RCX manager, RDX self, return ignored (slot 30).
        reinterpret_cast<void(*)(void*,void*)>(m->Vtable[30])(m,self);
        if(o->Count) Clear_Object_References_XP(Manager_YD(o),self);
    }
    auto* m=Manager_YD(o); void** first=o->First;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(o->Last-first);++i) {
        if(first[i]) {
            auto* map=m->Map;
            std::uint64_t bucket=Get_Obfuscated_Id_SC(map,first[i]) & map->Mask;
            auto* node=map->Buckets[bucket].Last;
            if(node!=map->Head) {
                auto* limit=map->Buckets[bucket].First;
                while(Compare_Record_Order_RY(map,first[i],node->Key)) { if(node==limit) { node=map->Head; break; } node=node->Prev; }
                if(node!=map->Head && Compare_Record_Order_RY(map,node->Key,first[i])) node=map->Head;
            }
            if(node!=m->Map->Head && node->Owner==self) node->Owner=nullptr;
        }
        first=o->First;
    }
}
REIMPL_REPLACE(0x1406c2320,leaf::Clear_Reference_Ownership_YD);
std::int32_t Set_Technology_Level_YD(void* self,std::int32_t level,std::uint8_t unlock,std::uint8_t announce) {
    auto* p=static_cast<TechPlayer_YD*>(self);
    if(level<=0) level=0; if(level>p->MaxLevel) level=p->MaxLevel; p->Level=level;
    Post_Technology_Story_Event_FI(&Mode_Global_YD()->Story,level,self);
    bool changed=false;
    if(unlock==1) {
        const auto count=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());
        for(std::int32_t i=0;i<count;++i) {
            auto* type=foundation::Type_Directory_Element_As<TechType_YD>(foundation::Type_Directory_Field<void,0x0>(),i);
            if(!type || !leaf::List_Contains_Pointer(type,p->Audio) || type->Level>=p->Level || !type->Unlockable) continue;
            bool found=false; for(std::int32_t j=0;j<p->Unlocked.Count;++j) if(p->Unlocked.Data[j]==type) { found=true; break; }
            if(found || !type->Announce) continue;
            found=false; for(std::int32_t j=0;j<p->Unlocked.Count;++j) if(p->Unlocked.Data[j]==type) { found=true; break; }
            if(!found) {
                const auto capacity=static_cast<std::int32_t>(p->Unlocked.Capacity<<1)>>1;
                if(p->Unlocked.Count>=capacity) { std::int32_t grow=capacity/10; if(grow<10) grow=10; leaf::Resize_Pointer_Vector_BV(&p->Unlocked,capacity+grow,0,1); }
                p->Unlocked.Data[p->Unlocked.Count]=type; ++p->Unlocked.Count;
            }
            changed=true;
        }
    }
    if(announce==1 && changed && p->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && p->Audio && p->Audio->UnlockSound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),p->Audio->UnlockSound,0.0f,0,0);
    return p->Level;
}
REIMPL_REPLACE(0x140288980,leaf::Set_Technology_Level_YD);
void Retreat_Clicked_YD(std::uintptr_t,void* button) {
    auto* mode=Mode_Global_YD(); if(!mode) return;
    // Signature from call site 0x14030d5ec: RCX mode and untouched RDX button; EAX consumed.
    if(reinterpret_cast<std::int32_t(*)(void*,void*)>(mode->Vtable[28])(mode,button)!=1) return;
    auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Post_Generic_Story_Trigger_UR(&Mode_Global_YD()->Story,"retreat_clicked");
    void* retreat=Mode_Global_YD()->Retreat; if(!retreat) return;
    auto code=Request_Retreat_TE(retreat,id,1);
    if(code) {
        auto* player=static_cast<RetreatPlayer_YD*>(Current_Pointer(::players::Primary_Field<void>()));
        void* sound=player->Audio->Default;
        if(code==3) sound=static_cast<RetreatPlayer_YD*>(Current_Pointer(::players::Primary_Field<void>()))->Audio->Three;
        else if(code==4) sound=static_cast<RetreatPlayer_YD*>(Current_Pointer(::players::Primary_Field<void>()))->Audio->Four;
        else if(code==6) sound=static_cast<RetreatPlayer_YD*>(Current_Pointer(::players::Primary_Field<void>()))->Audio->Six;
        if(sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    }
    // Signature from call site 0x14030d6fc: RCX, EDX=0, R8B=1, XMM3=0.5, dword stack=3.
    reinterpret_cast<void(*)(void*,std::uint32_t,std::uint8_t,float,std::uint32_t)>((*static_cast<void***>(button))[36])(button,0,1,0.5f,3);
}
REIMPL_REPLACE(0x14030d5d0,leaf::Retreat_Clicked_YD);
void Convert_Area_Ability_YD(void* self,std::uint32_t kind) {
    auto* bar=static_cast<SelectionBar_YD*>(self); if(kind!=0x19 || bar->Objects.Count<=0) return;
    auto* object=static_cast<SelectedObject_YD*>(bar->Objects.Data[0]);
    // Signature from call sites 0x1402f92be/0x1402f9310: RCX object, EDX behavior id; RAX pointer.
    auto get=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2]);
    if(object->AbilityIndex!=-1) { void* behavior=get(object,0x46); if(!behavior) return; if(!Slot_Value_Nonpositive(behavior,0x19)) { Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0); return; } }
    if(get(object,0x16)) { if(!object->Link) return; object=static_cast<SelectedObject_YD*>(Get_First_Node_Link(object->Link)); if(!object) return; }
    leaf::Debug_Printf_RZ("CommandBarClass::Invoke_Instant_Area_Effect_Convert_Ability - %s (%d)\012",object->Type->Name.c_str(),0x19);
    void* event=game_stl::Game_New(0x268); if(event) event=Construct_SetUnitAbilityModeEvent_Entry(event,1);
    float position[3]={0,0,0}; auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    leaf::Initialize_Object_Command_BU(event,&bar->Objects,0x19,player,position,1,0x3fffff);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1402f9270,leaf::Convert_Area_Ability_YD);
void Cancel_Production_YD(void* self,void* control) {
    auto* bar=static_cast<ProductionBar_YD*>(self); if(!control || !bar->Planet) return;
    Debug_Printf_RZ("CommandBarClass::Cancel_Production() - Planet %s\n",bar->Planet->Type->Name.c_str());
    auto type=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(control),0);
    const auto index=static_cast<ProductionButton_YD*>(control)->Index;
    if(static_cast<std::int32_t>(type)==-1) return;
    foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::int32_t>(type));
    void* event=events::Create_Production_Event();
    leaf::Store_Record_0x48_To_0x5c(event,static_cast<std::int32_t>(type),bar->Planet->Id,-1,1,index<0x55,index-(index<0x55?0x50:0x55));
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    game_stl::String sound;game_stl::Construct_Empty(&sound);std::memcpy(sound.Buffer,"GUI_Cancel_SFX",15);sound.Size=14;
    Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);game_stl::Tidy(&sound);
}
REIMPL_REPLACE(0x1403cb2f0,leaf::Cancel_Production_YD);
}

namespace {
struct GUIEvent_YD { std::int32_t Kind; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(GUIEvent_YD,Kind)==0x0);
static_assert(offsetof(GUIEvent_YD,Name)==8);
struct HeroRecord_YD { std::uint8_t pad[0x61]; std::uint8_t Enabled; std::uint8_t tail[6]; };
static_assert(offsetof(HeroRecord_YD,Enabled)==0x61);
static_assert(sizeof(HeroRecord_YD)==0x68);
struct CreditPlayer_YD { std::uint8_t pad[0x70]; float Credits; };
static_assert(offsetof(CreditPlayer_YD,Credits)==0x70);
game_stl::String Make_String_YD(std::uintptr_t va,std::uint64_t size,std::uint64_t capacity) {
    game_stl::String s; s.Size=size; s.Capacity=capacity;
    if(capacity>=16) { s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); std::memcpy(s.Pointer,reimpl::at<const char>(va),size+1); }
    else std::memcpy(s.Buffer,reimpl::at<const char>(va),size+1);
    return s;
}
struct SpatialEntry_YD { std::uint8_t pad[0x28]; float X,Y,Width,Height; std::uint8_t tail[0x20]; std::int32_t Index; };
static_assert(offsetof(SpatialEntry_YD,Y)==0x2c);
static_assert(offsetof(SpatialEntry_YD,Width)==0x30);
static_assert(offsetof(SpatialEntry_YD,Height)==0x34);
static_assert(offsetof(SpatialEntry_YD,X)==0x28);
static_assert(offsetof(SpatialEntry_YD,Index)==0x58);
struct SpatialTree_YD { float X,Y,Width,Height; std::uint64_t Children[3]; };
static_assert(offsetof(SpatialTree_YD,X)==0x0);
static_assert(offsetof(SpatialTree_YD,Y)==0x4);
static_assert(offsetof(SpatialTree_YD,Width)==0x8);
static_assert(offsetof(SpatialTree_YD,Height)==0xc);
static_assert(offsetof(SpatialTree_YD,Children)==0x10);
static_assert(sizeof(SpatialTree_YD)==0x28);
struct SpatialOwner_YD { game_stl::Vector<SpatialEntry_YD*> Entries; SpatialTree_YD* Tree; std::uint32_t Unknown20; std::int32_t FirstStep,LastStep; };
static_assert(offsetof(SpatialOwner_YD,Entries)==0x0);
static_assert(offsetof(SpatialOwner_YD,Tree)==0x18);
static_assert(offsetof(SpatialOwner_YD,FirstStep)==0x24);
static_assert(offsetof(SpatialOwner_YD,LastStep)==0x28);
struct ModeRegistry_YD { std::uint8_t pad[0x18]; void* Registry; };
static_assert(offsetof(ModeRegistry_YD,Registry)==0x18);
struct TypedObject_YD { std::uint8_t pad[0x298]; ObjectType_YD* Type; };
static_assert(offsetof(TypedObject_YD,Type)==0x298);
float Min_YD(float a,float b) { return a<b?a:b; }
float Max_YD(float a,float b) { return a>b?a:b; }
}
namespace leaf {
void Neutralize_Hero_Event_YD(void* eventPointer) {
    auto* e=static_cast<GUIEvent_YD*>(eventPointer);
    if(e->Kind==0) { leaf::Close_Neutralize_Hero_Dialog(); return; }
    if(e->Kind!=1) return;
    if((e->Name.Size==0x21 && std::memcmp(e->Name.c_str(),"IDC_NEUTRALIZE_HERO_CANCEL_BUTTON",0x21)==0) || (e->Name.Size==0x17 && std::memcmp(e->Name.c_str(),"IDC_DIALOG_CLOSE_BUTTON",0x17)==0)) leaf::Close_Neutralize_Hero_Dialog();
    if(e->Name.Size!=0x1a || std::memcmp(e->Name.c_str(),"IDC_NEUTRALIZE_HERO_BUTTON",0x1a)!=0 || *reimpl::at<std::uint32_t>(0x140a11b6c)==0x3fffff) return;
    auto name=Make_String_YD(0x140816310,0x1b,0x1f);
    auto index=engine::ui::Selected_Named_Listbox_Row_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11b68),&name);
    game_stl::Tidy(&name);
    auto* begin=*reimpl::at<HeroRecord_YD*>(0x140a620b0); auto* end=*reimpl::at<HeroRecord_YD*>(0x140a620b8);
    if(index<0 || index>=static_cast<std::int32_t>(end-begin)) return;
    auto* record=begin+index;
    if(record->Enabled) {
        auto* player=static_cast<CreditPlayer_YD*>(Current_Pointer(::players::Primary_Field<void>()));
        float price=leaf::Sum_Clamped_Float_List_BX(record);
        // COMISS/JBE also accepts unordered prices.
        if(!(price>player->Credits)) {
            void* command=game_stl::Game_New(0x158); if(command) command=leaf::SpecialAbilityEvent_Construct_QE(command);
            reimpl::original<void*(*)(void*,void*,std::uint32_t,void*)>(0x1404b5420)(command,record,*reimpl::at<std::uint32_t>(0x140a11b6c),*reimpl::at<void*>(0x140a620a8));
            leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command);
            leaf::Close_Neutralize_Hero_Dialog(); return;
        }
    }
    Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
}
REIMPL_REPLACE(0x1400d2250,leaf::Neutralize_Hero_Event_YD);
std::uintptr_t Save_Game_Confirmed_YD(std::int32_t choice) {
    if(choice!=1) return 0;
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        if(engine::saves::Save_Dialog().Active) {
            leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::saves::Save_Dialog().Dialog,1);
            engine::saves::Save_Dialog().Dialog=-1; engine::saves::Save_Dialog().Active=0;
        }
        void* command=game_stl::Game_New(0x70); if(command) command=reimpl::original<void*(*)(void*)>(0x14048fa80)(command);
        reimpl::original<void(*)(void*,std::uint32_t,const void*)>(0x14048fc50)(command,engine::saves::Save_Dialog().Replace_Slot,&engine::saves::Pending_Title());
        return leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),command);
    }
    if(engine::ui::Deferred_Dialog().Active) leaf::Cancel_Deferred_Entry_QX();
    game_stl::String dialog{};
    game_stl::Construct_Empty(&dialog);
    leaf::Assign_String_TA(&dialog,engine::saves::Dialog_Text(0x140815488),0x14);
    game_stl::WString right,center,left,caption;
    for(auto* str:{&right,&center,&left,&caption}) { str->Pointer=nullptr; str->Size=0; str->Capacity=7; }
    leaf::Assign_Wide_Text_TC(&right,L"",0);
    leaf::Assign_Wide_Text_TC(&center,L"",0);
    leaf::Assign_Wide_Text_TC(&left,L"",0);
    leaf::Assign_Wide_Text_TC(&caption,engine::saves::Dialog_Wide_Text(0x140816980),0x18);
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reinterpret_cast<void*>(reimpl::original<void(*)(std::int32_t)>(0x1400e0aa0))),&caption,&left,&center,&right,nullptr,nullptr,nullptr,&dialog,0);
    game_stl::Tidy(&caption); game_stl::Tidy(&left); game_stl::Tidy(&center); game_stl::Tidy(&right);
    Sound_YD("GUI_Text_Hint_SFX",0x11,0x1f);
    auto now=engine::timing::Clock_Ticks();
    Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now-engine::timing::Clock_Origin(),*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(),3);
    engine::saves::Save_Dialog().Confirmation=1; game_stl::Tidy(&dialog); return 0;
}
REIMPL_REPLACE(0x1400df8c0,leaf::Save_Game_Confirmed_YD);
void Build_Swept_Bounds_YD(void* self,std::int32_t start,std::int32_t finish,void* idsPointer,float expansion,bool(*callback)(void*,void*,void*)) {
    auto* owner=static_cast<SpatialOwner_YD*>(self); auto* ids=static_cast<game_stl::Vector<std::uint32_t>*>(idsPointer);
    Clear_Node_Tree_And_Entries_UQ(self); owner->FirstStep=start; owner->LastStep=finish;
    leaf::Resize_Qwords_Zero_TY(self,0);
    float facing[2]={1.0f,0.0f}, from[3]={0,0,0},to[3]={0,0,0};
    auto* mode=Mode_Global_YD();
    // Signature from call site 0x1406b4899: RCX mode only, RAX tracking tree.
    void* tree=reinterpret_cast<void*(*)(void*)>(mode->Vtable[71])(mode); if(!tree) return;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids->Last-ids->First);++i) {
        void* object=collision::Find_Object_By_Id(reinterpret_cast<ModeRegistry_YD*>(Mode_Global_YD())->Registry,ids->First[i]); if(!object) continue;
        auto* type=static_cast<TypedObject_YD*>(object)->Type;
        if(!Find_Triple_By_Id_KA_Entry(tree,ids->First[i],start,from)) { Debug_YD(0x1408bde40,type->Name.c_str()); continue; }
        if(!Find_Triple_By_Id_KA_Entry(tree,ids->First[i],finish,to)) { Debug_YD(0x1408bdea0,type->Name.c_str()); continue; }
        if(!Get_Path_Direction_LA(tree,ids->First[i],finish,facing)) { Debug_YD(0x1408bdf00,type->Name.c_str()); continue; }
        auto* entry=static_cast<SpatialEntry_YD*>(game_stl::Game_New(0x5c));
        if(entry) { std::memset(entry,0,0x58); entry->Index=-1; }
        leaf::Build_Swept_Object_Bounds_PQ(entry,ids->First[i],from,to,facing,expansion,callback);
        if(owner->Entries.Last==owner->Entries.End) leaf::Insert_Qword_Vector_TB(&owner->Entries,owner->Entries.Last,reinterpret_cast<const std::uint64_t*>(&entry));
        else { *owner->Entries.Last=entry; ++owner->Entries.Last; }
    }
    if(owner->Entries.First==owner->Entries.Last) return;
    auto* first=owner->Entries.First[0]; float x=first->X,y=first->Y,w=first->Width,h=first->Height;
    const auto count=static_cast<std::uint64_t>(owner->Entries.Last-owner->Entries.First);
    for(std::uint32_t i=1;i<count;++i) if(auto* e=owner->Entries.First[i]) {
        if(!(w>0.0f) || !(h>0.0f)) { x=e->X; y=e->Y; w=e->Width; h=e->Height; }
        else if(e->Width>0.0f && e->Height>0.0f) { float nx=Min_YD(x,e->X),ny=Min_YD(y,e->Y); w=Max_YD(w+x,e->Width+e->X)-nx; h=Max_YD(h+y,e->Height+e->Y)-ny; x=nx; y=ny; }
    }
    auto* root=static_cast<SpatialTree_YD*>(game_stl::Game_New(0x28)); if(root) { root->X=x; root->Y=y; root->Width=w; root->Height=h; root->Children[0]=0; root->Children[1]=0; root->Children[2]=0; }
    owner->Tree=root;
    Bucket_Sort_Positions_XS(root,self,0,0,static_cast<std::uint32_t>(owner->Entries.Last-owner->Entries.First)-1);
    Build_Rectangle_Tree_XU(owner->Tree,self,0,0,static_cast<std::uint32_t>(owner->Entries.Last-owner->Entries.First)-1);
}
REIMPL_REPLACE(0x1406b4810,leaf::Build_Swept_Bounds_YD);
}

namespace {
struct FleetGUI_YD { std::uint8_t pad[0x90]; void* Parent; };
static_assert(offsetof(FleetGUI_YD,Parent)==0x90);
struct FleetRow_YD { SelectedObject_YD* Planet; SelectedObject_YD* Fleets[3]; FleetGUI_YD* Widgets[3]; std::uint8_t pad38[0x150]; };
static_assert(offsetof(FleetRow_YD,Planet)==0x0);
static_assert(offsetof(FleetRow_YD,Fleets)==0x8);
static_assert(offsetof(FleetRow_YD,Widgets)==0x20);
static_assert(sizeof(FleetRow_YD)==0x188);
struct FleetBar_YD { std::uint8_t pad[0xde0]; FleetRow_YD* Rows; std::int32_t Count; std::uint8_t paddec[0x1374]; FleetGUI_YD* Destination; std::uint8_t pad2168[0x38]; FleetGUI_YD* Source; std::uint8_t pad21a8[0x688]; bool(*Check)(std::uintptr_t,std::int64_t,FleetRow_YD*); std::uint8_t pad2838[0x70]; void(*Notify)(std::uint32_t,void*,void*,std::uint32_t); void*(*Gate)(); };
static_assert(offsetof(FleetBar_YD,Rows)==0xde0);
static_assert(offsetof(FleetBar_YD,Count)==0xde8);
static_assert(offsetof(FleetBar_YD,Destination)==0x2160);
static_assert(offsetof(FleetBar_YD,Source)==0x21a0);
static_assert(offsetof(FleetBar_YD,Check)==0x2830);
static_assert(offsetof(FleetBar_YD,Notify)==0x28a8);
static_assert(offsetof(FleetBar_YD,Gate)==0x28b0);
struct FleetMouse_YD { std::uint8_t pad[0x212c]; float Mouse[2]; };
static_assert(offsetof(FleetMouse_YD,Mouse)==0x212c);
struct ObjectOwner_YD { std::uint8_t pad[0x58]; std::uint32_t Owner; };
static_assert(offsetof(ObjectOwner_YD,Owner)==0x58);
struct ArrivalAudio_YD { std::uint8_t pad[0x2180]; void* Battle; std::uint8_t pad2188[0x270]; void* Sounds[19]; };
static_assert(offsetof(ArrivalAudio_YD,Battle)==0x2180);
static_assert(offsetof(ArrivalAudio_YD,Sounds)==0x23f8);
struct ArrivalPlayer_YD { std::uint8_t pad[0x4c]; std::int32_t Id; std::uint8_t pad50[0x18]; ArrivalAudio_YD* Audio; };
static_assert(offsetof(ArrivalPlayer_YD,Id)==0x4c);
static_assert(offsetof(ArrivalPlayer_YD,Audio)==0x68);
struct ArrivalType_YD { std::uint8_t pad[0x1f]; std::uint8_t Space; };
static_assert(offsetof(ArrivalType_YD,Space)==0x1f);
struct ArrivalObject_YD { std::uint8_t pad[0x298]; ArrivalType_YD* Type; std::uint8_t pad2a0[0x100]; std::uint8_t Flags; };
static_assert(offsetof(ArrivalObject_YD,Type)==0x298);
static_assert(offsetof(ArrivalObject_YD,Flags)==0x3a0);
struct ArrivalModeOwner_YD { Mode_YD* Mode; };
static_assert(offsetof(ArrivalModeOwner_YD,Mode)==0);
void* Fleet_Event_YD() { void* e=game_stl::Game_New(0x68); return e?leaf::Construct_FleetManagementEvent_Entry(e):nullptr; }
}
namespace leaf {
void Drop_Fleet_Between_Slots_YD(void* self) {
    auto* bar=static_cast<FleetBar_YD*>(self);
    // Destination is the held icon (+0x2160), Source is the current hover.
    // The campaign can refresh a row between mouse down and release.
    if(!bar || !bar->Rows || bar->Count<=0 || !bar->Check || !bar->Destination || !bar->Source ||
       bar->Destination==bar->Source || bar->Destination->Parent!=bar->Source->Parent) return;
    auto resolve=[&](FleetGUI_YD* widget,std::int32_t& row,std::int32_t& slot) {
        auto* node=reinterpret_cast<leaf_c::ParentSlotNode*>(widget);
        const auto r=leaf_c::Root_Slot(node,0), s=leaf_c::Root_Slot(node,1);
        if(r>=static_cast<std::uint32_t>(bar->Count) || s>=3) return false;
        row=static_cast<std::int32_t>(r);
        slot=static_cast<std::int32_t>(s);
        return bar->Rows[row].Planet && bar->Rows[row].Widgets[slot]==widget;
    };
    std::int32_t src,srcSlot,dst,dstSlot;
    if(!resolve(bar->Source,src,srcSlot) || !resolve(bar->Destination,dst,dstSlot)) return;
    auto* target=bar->Rows[dst].Fleets[dstSlot];
    if(!target) return; // An empty hover is a legal drop zone, an empty held slot is stale.
    auto* fromPlanet=bar->Rows[src].Planet; auto* toPlanet=bar->Rows[dst].Planet;
    // Signature from call site 0x1403d4d62: RCX sign-extended src, RDX dst, R8 row table; AL tested.
    bool valid=bar->Check(static_cast<std::uintptr_t>(static_cast<std::int64_t>(src)),dst,bar->Rows);
    if(!valid && bar->Gate) {
        // Signature from call site 0x1403d4d78: RCX holds the target address (scratch), no defined arguments.
        void* gate=bar->Gate(); void* player=Current_Pointer(::players::Primary_Field<void>());
        valid=leaf::Find_Fleet_Path_XA(self,toPlanet,fromPlanet,target,player,gate);
    }
    if(src!=dst && valid) {
        // Signature from call site 0x1403d4dd7: RCX object, EDX 4, slot 2 returns RAX pointer.
        void* containment=reinterpret_cast<void*(*)(void*,std::uint32_t)>(target->Vtable[2])(target,4);
        if(containment && !leaf::Containment_Can_Leave_CI(containment)) return;
        void* e=Fleet_Event_YD();
        leaf::Set_Object_Reference_Ids(e,0x3fffff,target->Id,0x3fffff,8,srcSlot,0x3fffff,0x3fffff);
        leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),e);
        // Signature from call site 0x1403d4e6e: ECX 17, RDX mouse, R8 planet, R9D zero.
        if(bar->Notify) bar->Notify(0x11,static_cast<FleetMouse_YD*>(self)->Mouse,fromPlanet,0);
        return;
    }
    if(srcSlot==dstSlot) return;
    auto& row=bar->Rows[src]; auto* old=row.Fleets[dstSlot]; auto* source=row.Fleets[srcSlot]; auto* planet=row.Planet;
    if(!old || old==source) return;
    if(!source) { leaf::Transfer_GUI_Fleet_WJ(self,bar->Source,bar->Destination); return; }
    void* a=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),reinterpret_cast<ObjectOwner_YD*>(old)->Owner);
    void* b=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),reinterpret_cast<ObjectOwner_YD*>(source)->Owner);
    if(a!=b || !*engine::tutorial::Field<std::uint8_t>(0x29b)) return;
    Sound_YD("GUI_Drop_Fleet",14,15); void* e=Fleet_Event_YD();
    leaf::Set_Object_Reference_Ids(e,planet->Id,source->Id,old->Id,3,0,0x3fffff,0x3fffff);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),e);
    Post_Generic_Story_Trigger_UR(&Mode_Global_YD()->Story,"merge_fleets");
}
REIMPL_REPLACE(0x1403d4c80,leaf::Drop_Fleet_Between_Slots_YD);
void Play_Arrival_Audio_YD(void* self,void* receiverPointer,void* playerPointer) {
    if(!receiverPointer || !playerPointer) return;
    auto* player=static_cast<ArrivalPlayer_YD*>(playerPointer); bool other=false,space=false;
    auto count=[] { return static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>()); };
    for(std::int32_t i=0;i<count();++i) {
        auto* p=static_cast<ArrivalPlayer_YD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        if(p==player) {
            float point[3]={0,0,0};
            auto* list=static_cast<PointerDynamic_YD*>(leaf::Filter_Objects_KX(reinterpret_cast<ModeRegistry_YD*>(Mode_Global_YD())->Registry,-1,player->Id,-1,point,0.0f,0x7fffffff,-1));
            for(std::int32_t j=0;j<list->Count;++j) { auto* obj=static_cast<ArrivalObject_YD*>(list->Data[j]); if(obj && !(obj->Flags&0xc2) && obj->Type->Space!=static_cast<std::uint8_t>(other)) { space=true; break; } }
        } else if(collision::Owners_Related(p,player)==1) {
            float point[3]={0,0,0};
            auto* list=static_cast<PointerDynamic_YD*>(leaf::Filter_Objects_KX(reinterpret_cast<ModeRegistry_YD*>(Mode_Global_YD())->Registry,0x2c,p->Id,-1,point,0.0f,0x7fffffff,-1));
            if(list && list->Count>0) { other=true; break; }
        }
    }
    bool own=receiverPointer==playerPointer;
    if(!own && collision::Owners_Related(playerPointer,receiverPointer)!=1) return;
    // Signature from call sites 0x140343922/0x140343a3e/0x140343ab9/0x140343b02:
    // mode slot 28 takes RCX only and returns EAX, compared with 1 or 2.
    auto getmode=[self] { void* m=static_cast<ArrivalModeOwner_YD*>(self)->Mode; return reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(m))[28])(m); };
    std::int32_t mode=getmode(); void* sound;
    if(mode==1) {
        if(other) sound=player->Audio->Sounds[own?12:14];
        else { bool indexed=leaf::Has_Index_RZ(engine::modes::Manager_Field<void,0x0>()); sound=player->Audio->Sounds[indexed?(own?8:10):(own?0:2)]; }
    } else {
        if(getmode()!=2) return;
        if(other) sound=own?(space?player->Audio->Sounds[16]:player->Audio->Battle):player->Audio->Sounds[18];
        else { bool indexed=leaf::Has_Index_RZ(engine::modes::Manager_Field<void,0x0>()); sound=player->Audio->Sounds[indexed?(own?8:10):(own?4:6)]; }
    }
    if(sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
}
REIMPL_REPLACE(0x140343810,leaf::Play_Arrival_Audio_YD);
}

namespace {
#pragma pack(push,4)
struct WidgetEvent_YD { std::int32_t Kind; std::uint32_t Padding; game_stl::String Name; std::uint8_t Flag; std::uint8_t pad29[3]; std::uint64_t Value; std::uint32_t Other; float Progress; std::uint32_t Value3c; game_stl::WString Text; std::uint64_t Tail[2]; };
static_assert(offsetof(WidgetEvent_YD,Kind)==0x0);
#pragma pack(pop)
static_assert(offsetof(WidgetEvent_YD,Name)==8);
static_assert(offsetof(WidgetEvent_YD,Flag)==0x28);
static_assert(offsetof(WidgetEvent_YD,Value)==0x2c);
static_assert(offsetof(WidgetEvent_YD,Other)==0x34);
static_assert(offsetof(WidgetEvent_YD,Progress)==0x38);
static_assert(offsetof(WidgetEvent_YD,Value3c)==0x3c);
static_assert(offsetof(WidgetEvent_YD,Text)==0x40);
static_assert(offsetof(WidgetEvent_YD,Tail)==0x60);
static_assert(sizeof(WidgetEvent_YD)==0x70);
struct Mouse_YD { std::int32_t Kind; float X,Y; };
static_assert(offsetof(Mouse_YD,Kind)==0x0);
static_assert(offsetof(Mouse_YD,X)==4);
static_assert(offsetof(Mouse_YD,Y)==8);
struct Texture_YD { void** Vtable; std::uint8_t pad08[0x88]; };
static_assert(offsetof(Texture_YD,Vtable)==0x0);
static_assert(sizeof(Texture_YD)==0x90);
struct Button_YD { std::uint8_t pad[0x10]; game_stl::String Name; std::uint8_t pad30[0x48]; std::uint8_t Enabled; std::uint8_t pad79[7]; void** Callbacks; std::uint8_t pad88[0x58]; void* Target; std::uint8_t Checked; std::uint8_t pade9[0x127]; Texture_YD Texture; std::uint32_t Normal[4]; std::uint32_t Pressed[4]; std::uint8_t pad2c0[0xd8]; std::uint8_t Hover; std::uint8_t pad399[3]; float X,Y,Width,Height; };
static_assert(offsetof(Button_YD,Name)==0x10);
static_assert(offsetof(Button_YD,Enabled)==0x78);
static_assert(offsetof(Button_YD,Callbacks)==0x80);
static_assert(offsetof(Button_YD,Target)==0xe0);
static_assert(offsetof(Button_YD,Checked)==0xe8);
static_assert(offsetof(Button_YD,Texture)==0x210);
static_assert(offsetof(Button_YD,Normal)==0x2a0);
static_assert(offsetof(Button_YD,Pressed)==0x2b0);
static_assert(offsetof(Button_YD,Hover)==0x398);
static_assert(offsetof(Button_YD,X)==0x39c);
static_assert(offsetof(Button_YD,Y)==0x3a0);
static_assert(offsetof(Button_YD,Width)==0x3a4);
static_assert(offsetof(Button_YD,Height)==0x3a8);
struct Scrollbar_YD { std::uint8_t pad[0x10]; game_stl::String Name; std::uint32_t Kind; std::uint8_t pad34[0x44]; std::uint8_t Enabled; std::uint8_t pad79[7]; void** Callbacks; std::uint8_t pad88[8]; std::uint8_t Drag; std::uint8_t pad91[0xb]; float Progress,Range; std::uint8_t Active; std::uint8_t pada5[3]; std::int32_t Repeat; std::uint8_t LeftHot,RightHot; std::uint8_t padae[2]; float Offset; std::uint8_t padb4[4]; float Width; std::uint8_t padbc[4]; float LeftBounds[4],RightBounds[4]; std::uint8_t pade0[0x18]; Texture_YD Thumb,Left,Right; std::uint8_t pad2a8[0x120]; std::uint32_t LeftNormal[4],LeftPressed[4]; std::uint8_t pad3e8[0x10]; std::uint32_t RightNormal[4],RightPressed[4]; };
static_assert(offsetof(Scrollbar_YD,Name)==0x10);
static_assert(offsetof(Scrollbar_YD,Kind)==0x30);
static_assert(offsetof(Scrollbar_YD,Enabled)==0x78);
static_assert(offsetof(Scrollbar_YD,Callbacks)==0x80);
static_assert(offsetof(Scrollbar_YD,Drag)==0x90);
static_assert(offsetof(Scrollbar_YD,Progress)==0x9c);
static_assert(offsetof(Scrollbar_YD,Range)==0xa0);
static_assert(offsetof(Scrollbar_YD,Active)==0xa4);
static_assert(offsetof(Scrollbar_YD,Repeat)==0xa8);
static_assert(offsetof(Scrollbar_YD,LeftHot)==0xac);
static_assert(offsetof(Scrollbar_YD,RightHot)==0xad);
static_assert(offsetof(Scrollbar_YD,Offset)==0xb0);
static_assert(offsetof(Scrollbar_YD,Width)==0xb8);
static_assert(offsetof(Scrollbar_YD,LeftBounds)==0xc0);
static_assert(offsetof(Scrollbar_YD,RightBounds)==0xd0);
static_assert(offsetof(Scrollbar_YD,Thumb)==0xf8);
static_assert(offsetof(Scrollbar_YD,Left)==0x188);
static_assert(offsetof(Scrollbar_YD,Right)==0x218);
static_assert(offsetof(Scrollbar_YD,LeftNormal)==0x3c8);
static_assert(offsetof(Scrollbar_YD,LeftPressed)==0x3d8);
static_assert(offsetof(Scrollbar_YD,RightNormal)==0x3f8);
static_assert(offsetof(Scrollbar_YD,RightPressed)==0x408);
void Texture_Rect_YD(void* p,const std::uint32_t* r) { leaf::Set_Texture_Pixel_Rect_BQ(p,r[0],r[1],r[2],r[3]); }
void Send_Widget_Event_YD(void** callbacks,const game_stl::String& name,std::int32_t kind,float progress=0.0f) {
    WidgetEvent_YD e{};engine::ui::Control_Message_Guard owned(e.Name,e.Text); e.Kind=kind; e.Name.Pointer=nullptr; e.Name.Size=0; e.Name.Capacity=15;
    e.Flag=0; e.Value=0; e.Other=0; e.Progress=0; e.Text.Pointer=nullptr; e.Text.Size=0; e.Text.Capacity=7; e.Tail[0]=0; e.Tail[1]=0;
    leaf::Assign_String_TA(&e.Name,name.c_str(),name.Size);
    if(kind==4) e.Progress=progress;
    // Signature from call sites 0x1401e8b01/0x1401e8c4d and
    // 0x1401d7f4e/0x1401d825c/0x1401d84b9: RCX event, slot 29; return ignored.
    engine::ui::Notify_Control(callbacks,&e);
}
float Texture_Value_YD(Texture_YD* t,std::size_t slot) {
    // Signature from call sites 0x1401d7dcd..0x1401d8087: RCX texture only; slots 14-17 return XMM0 float.
    return reinterpret_cast<float(*)(void*)>(t->Vtable[slot])(t);
}
void Scroll_Finish_X_YD(Scrollbar_YD* s,void** table,float x,float y) {
    // Signature from call sites 0x1401d7eb0/0x1401d81be/0x1401d841b:
    // RCX thumb, XMM1 x, XMM2 y, return ignored (slot 2).
    reinterpret_cast<void(*)(void*,float,float)>(table[2])(&s->Thumb,x,y);
    s->Progress=leaf::Scroll_Progress_PT(s);
    Send_Widget_Event_YD(s->Callbacks,s->Name,4,s->Progress);
}
}
namespace leaf {
void Dialog_Button_Input_YD(void* self,void* input) {
    auto* b=static_cast<Button_YD*>(self); auto* e=static_cast<Mouse_YD*>(input);
    bool notify=false;
    if(e->Kind==0xe) notify=b->Enabled==1;
    else if(e->Kind==0x13) { if(b->Enabled==1) b->Hover=1; }
    else if(e->Kind==0x14) { if(b->Enabled==1) { b->Hover=0; if(!b->Checked) Texture_Rect_YD(&b->Texture,b->Normal); } }
    else if(e->Kind==0 && b->Enabled==1) {
        std::uint8_t previous=b->Checked;
        if(!previous) { leaf_fl::Notify_Unflagged_Entry(engine::ui::Primary_GUI_Field<void,0>(),*reinterpret_cast<std::int32_t*>(b->Callbacks)); previous=b->Checked; }
        b->Checked=previous==0;
        if(!previous) Texture_Rect_YD(&b->Texture,b->Pressed);
        Send_Widget_Event_YD(b->Callbacks,b->Name,previous?9:8); notify=true;
    }
    if(notify && b->Target) {
        // Signature from call site 0x1401e8d3a: RCX target, EDX zero-extended checked; slot 10.
        reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(b->Target))[10])(b->Target,b->Checked);
    }
    auto inside=[&] { return e->X>=b->X && e->Y>=b->Y && !(e->X>b->X+b->Width) && !(e->Y>b->Y+b->Height); };
    if(e->Kind==0) { if(b->Enabled!=1 || !inside()) return; engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Press"); }
    if(e->Kind==0x13 && b->Enabled==1 && inside()) engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Hilight");
}
REIMPL_REPLACE(0x1401e8970,leaf::Dialog_Button_Input_YD);
void Horizontal_Scrollbar_Input_YD(void* self,void* input) {
    auto* s=static_cast<Scrollbar_YD*>(self); auto* p=static_cast<Mouse_YD*>(input);
    if(s->Kind!=6) { leaf::Update_Scrollbar_Pointer_TR(self,input); return; }
    leaf::Save_Current_Dword_SD(self); if(!s->Enabled) return;
    if(s->Repeat>=0) s->Repeat=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Repeat)+1);
    auto left=s->LeftHot,right=s->RightHot; s->LeftHot=0; s->RightHot=0;
    if(s->Drag==1) {
        float value=p->X-s->Offset; value-=Texture_Value_YD(&s->Thumb,16)*0.5f; value=Max_YD(value,0.0f);
        value=Min_YD(s->Width-Texture_Value_YD(&s->Thumb,16),value);
        float range=s->Range;
        if(range!=0.0f && range==range) {
            range-=1.0f; float extent=s->Width-Texture_Value_YD(&s->Thumb,16);
            if(extent==0.0f || extent!=extent) value=0.0f;
            else { float half=0.5f/range; half*=extent; half+=value; float factor=range/extent; value=static_cast<float>(static_cast<std::int32_t>(half*factor))/factor; }
        }
        value+=Texture_Value_YD(&s->Right,14)+s->Offset;
        float old=Texture_Value_YD(&s->Thumb,14);
        if(old!=value && old==old && value==value) { auto** table=s->Thumb.Vtable; float y=Texture_Value_YD(&s->Thumb,15); Scroll_Finish_X_YD(s,table,value,y); }
    } else if(s->Active!=1) { Texture_Rect_YD(&s->Left,s->LeftNormal); Texture_Rect_YD(&s->Right,s->RightNormal); }
    else {
        float x=Texture_Value_YD(&s->Thumb,14); x-=Texture_Value_YD(&s->Right,14);
        float width=Texture_Value_YD(&s->Thumb,16),height=Texture_Value_YD(&s->Thumb,17);
        if(p->X>=x && p->Y>=0.0f && !(p->X>x+width) && !(p->Y>height)) { Texture_Rect_YD(&s->Right,s->RightNormal); Texture_Rect_YD(&s->Left,s->LeftNormal); }
        else if(leaf::Point_In_Rect_Inclusive_U(self,&p->X,s->LeftBounds)==1) {
            s->LeftHot=1;
            if(s->Repeat<0) Texture_Rect_YD(&s->Right,s->RightPressed);
            else if(s->Repeat>10 && (s->Repeat&1)) {
                float value=s->Progress-1.0f/(s->Range-1.0f); value=Min_YD(Max_YD(value,0.0f),1.0f); s->Progress=value;
                auto** table=s->Thumb.Vtable; float y=Texture_Value_YD(&s->Thumb,15); float target=leaf::Scaled_Clamped_Offset_A(self); Scroll_Finish_X_YD(s,table,target,y);
            }
            Texture_Rect_YD(&s->Left,s->LeftNormal);
        } else {
            if(leaf::Point_In_Rect_Inclusive_U(self,&p->X,s->RightBounds)==1) {
                s->RightHot=1;
                if(s->Repeat<0) Texture_Rect_YD(&s->Left,s->LeftPressed);
                else if(s->Repeat>10 && (s->Repeat&1)) {
                    float value=1.0f/(s->Range-1.0f)+s->Progress; value=Min_YD(Max_YD(value,0.0f),1.0f); s->Progress=value;
                    auto** table=s->Thumb.Vtable; float y=Texture_Value_YD(&s->Thumb,15); float target=leaf::Scaled_Clamped_Offset_A(self); Scroll_Finish_X_YD(s,table,target,y);
                }
            } else Texture_Rect_YD(&s->Left,s->LeftNormal);
            Texture_Rect_YD(&s->Right,s->RightNormal);
        }
    }
    if(s->Enabled==1 && ((!left && s->LeftHot==1)||(!right && s->RightHot==1))) engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Hilight");
}
REIMPL_REPLACE(0x1401d7cf0,leaf::Horizontal_Scrollbar_Input_YD);
}

namespace {
struct ListRecord_YD { game_stl::WString Name; float Primary[4],Secondary[4]; std::int32_t Value; std::uint32_t Padding; void* Object; };
static_assert(sizeof(ListRecord_YD)==0x50);
static_assert(offsetof(ListRecord_YD,Name)==0);
static_assert(offsetof(ListRecord_YD,Primary)==0x20);
static_assert(offsetof(ListRecord_YD,Secondary)==0x30);
static_assert(offsetof(ListRecord_YD,Value)==0x40);
static_assert(offsetof(ListRecord_YD,Object)==0x48);
// WIN32_FIND_DATAA occupies the original 0x140-byte stack region.
struct FindData_YD { std::uint8_t Prefix[0x2c]; char Name[260]; std::uint8_t Tail[0x10]; };
static_assert(offsetof(FindData_YD,Name)==0x2c);
static_assert(sizeof(FindData_YD)==0x140);
const std::string* String_View_YD(const game_stl::String* s) { return reinterpret_cast<const std::string*>(s); }
game_stl::String Fixed_String_YD(std::uintptr_t va,std::uint64_t size,std::uint64_t capacity) {
    game_stl::String s; s.Size=size; s.Capacity=capacity;
    char* dst=s.Buffer;
    if(capacity>=16) { s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1)); dst=s.Pointer; }
    std::memcpy(dst,reimpl::at<const char>(va),size); dst[size]=0; return s;
}
game_stl::String SFX_Key_YD() {
    game_stl::String s; const std::uint64_t a=0x495846535f434449; const std::uint32_t b=0x494c5f44; const std::uint16_t c=0x5453;
    std::memcpy(s.Buffer,&a,8); std::memcpy(s.Buffer+8,&b,4); std::memcpy(s.Buffer+12,&c,2); s.Buffer[14]=0; s.Size=14; s.Capacity=15; return s;
}
void Init_List_Record_YD(ListRecord_YD* r) { engine::ui::Construct_Listbox_Column(r); }
void Destroy_List_Record_YD(ListRecord_YD* r) { engine::ui::Destroy_Listbox_Column(r); }
void Push_List_Record_YD(game_stl::Vector<ListRecord_YD>* v,const ListRecord_YD* r) {
    if(v->Last==v->End) leaf::Insert_Record80_SU(v,v->Last,r);
    else { engine::ui::Copy_Listbox_Column(v->Last,r); ++v->Last; }
}
void Destroy_List_Vector_YD(game_stl::Vector<ListRecord_YD>* v) {
    if(v->First) { for(auto* r=v->First;r!=v->Last;++r) Destroy_List_Record_YD(r); game_stl::Free_Storage(v); }
}
void Move_Wide_YD(game_stl::WString* to,game_stl::WString* from) {
    if(to!=from) { game_stl::Tidy(to); std::memcpy(to,from,sizeof(*to)); from->Size=0; from->Capacity=7; from->Buffer[0]=0; }
}
void Add_List_Row_YD(std::int32_t id,const game_stl::String* key,void* rows,std::uint32_t index) {
    engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),id,key,rows,index,0,0,0,0);
}
void Finish_List_YD(std::int32_t id,game_stl::String* key) { engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),id,key); }
struct SFXSample_YD { game_stl::String Name; std::uint8_t pad20[0x38]; std::uint8_t* First; std::uint8_t* Last; };
static_assert(offsetof(SFXSample_YD,Name)==0);
static_assert(offsetof(SFXSample_YD,First)==0x58);
static_assert(offsetof(SFXSample_YD,Last)==0x60);
struct SFXNode_YD { SFXNode_YD* Left; SFXNode_YD* Parent; SFXNode_YD* Right; std::uint8_t Color,Nil; std::uint8_t pad1a[6]; game_stl::String Key; };
static_assert(offsetof(SFXNode_YD,Left)==0);
static_assert(offsetof(SFXNode_YD,Parent)==8);
static_assert(offsetof(SFXNode_YD,Right)==0x10);
static_assert(offsetof(SFXNode_YD,Nil)==0x19);
static_assert(offsetof(SFXNode_YD,Key)==0x20);
int Compare_String_YD(const game_stl::String& a,const game_stl::String& b) {
    auto n=a.Size<b.Size?a.Size:b.Size; int c=std::memcmp(a.c_str(),b.c_str(),n);
    return c?c:(a.Size<b.Size?-1:(a.Size>b.Size?1:0));
}
bool Has_SFX_Key_YD(const game_stl::String& key) {
    auto* head=*reimpl::at<SFXNode_YD*>(0x140a621b0); auto* lower=head;
    for(auto* n=head->Parent;!n->Nil;) { if(Compare_String_YD(n->Key,key)<0) n=n->Right; else { lower=n; n=n->Left; } }
    return !lower->Nil && Compare_String_YD(key,lower->Key)>=0 && lower!=head;
}
struct IncomeRecord_YD { std::uint64_t Unknown; game_stl::WString Name; void* Icon; float Credits; std::int32_t Base,Trade,Mining,Mines; std::uint32_t Padding; std::uint8_t MineIcon[0x160]; };
static_assert(sizeof(IncomeRecord_YD)==0x1a8);
static_assert(offsetof(IncomeRecord_YD,Name)==8);
static_assert(offsetof(IncomeRecord_YD,Icon)==0x28);
static_assert(offsetof(IncomeRecord_YD,Credits)==0x30);
static_assert(offsetof(IncomeRecord_YD,Base)==0x34);
static_assert(offsetof(IncomeRecord_YD,Trade)==0x38);
static_assert(offsetof(IncomeRecord_YD,Mining)==0x3c);
static_assert(offsetof(IncomeRecord_YD,Mines)==0x40);
static_assert(offsetof(IncomeRecord_YD,MineIcon)==0x48);
void Income_Text_YD(const game_stl::String& key,const game_stl::WString& value,bool copyKey) {
    game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    leaf::Assign_Wide_Text_TC(&text,value.c_str(),std::wcslen(value.c_str()));
    if(copyKey) {
        game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15;
        leaf::Assign_String_TA(&name,key.c_str(),std::strlen(key.c_str()));
        leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),String_View_YD(&name),&text);
        game_stl::Tidy(&name);
    } else leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),String_View_YD(&key),&text);
    game_stl::Tidy(&text);
}
}
namespace leaf {
void Open_Load_Map_Dialog_YD() {
    if(*reimpl::at<std::uint8_t>(0x140a61f80)==1) return;
    *reimpl::at<std::uint8_t>(0x140a61f81)=0;
    auto key=Fixed_String_YD(0x140815520,0x13,31);
    *reimpl::at<std::int32_t>(0x140a11808)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&key,reimpl::at<void>(0x1400c0860),0,1,1.0f,1); game_stl::Tidy(&key);
    key=Fixed_String_YD(0x1407ffb28,0x17,31);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11808),String_View_YD(&key),0); game_stl::Tidy(&key);
    char pattern[0x110]; std::strcpy(pattern,".\\Data\\Art\\Maps\\");
    // Original appends immediate little-endian '*.TED' including NUL.
    const std::uint32_t ext=0x45542e2a; const std::uint16_t end=0x44; auto len=std::strlen(pattern);
    std::memcpy(pattern+len,&ext,4); std::memcpy(pattern+len+4,&end,2);
    FindData_YD data; void* handle=Find_First_Archive_File_UL(The_Archive_Manager(),pattern,&data); std::uint32_t index=0;
    while(handle!=reinterpret_cast<void*>(~std::uintptr_t{0})) {
        // The original leaves the iterator unchanged for '.' and '..'.
        if(data.Name[0]=='.' && (!data.Name[1] || (data.Name[1]=='.' && !data.Name[2]))) continue;
        char path[0x110]; std::strcpy(path,".\\Data\\Art\\Maps\\"); std::strcat(path,data.Name);
        game_stl::Vector<ListRecord_YD> rows{nullptr,nullptr,nullptr}; ListRecord_YD row; Init_List_Record_YD(&row);
        game_stl::String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15; Assign_String_TA(&name,path,std::strlen(path));
        game_stl::WString wide; auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,String_View_YD(&name)));
        Move_Wide_YD(&row.Name,result); game_stl::Tidy(&wide); game_stl::Tidy(&name); row.Value=0; Push_List_Record_YD(&rows,&row);
        key=Fixed_String_YD(0x140815540,0x13,31); Add_List_Row_YD(*reimpl::at<std::int32_t>(0x140a11808),&key,&rows,index++); game_stl::Tidy(&key);
        if(!Find_Next_Archive_Or_Disk_File_UO(The_Archive_Manager(),handle,&data)) {
            engine_io::Close_Search(The_Archive_Manager(),handle); handle=reinterpret_cast<void*>(~std::uintptr_t{0});
        }
        Destroy_List_Record_YD(&row); Destroy_List_Vector_YD(&rows);
    }
    key=Fixed_String_YD(0x140815540,0x13,31);
    Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11808),String_View_YD(&key),reimpl::at<void>(0x1400c0d60),0); game_stl::Tidy(&key);
    key=Fixed_String_YD(0x140815540,0x13,31); Finish_List_YD(*reimpl::at<std::int32_t>(0x140a11808),&key); game_stl::Tidy(&key);
    *reimpl::at<std::int32_t>(0x140a1180c)=-1; *reimpl::at<std::uint8_t>(0x140a61f80)=1;
}
REIMPL_REPLACE(0x1400bf9b0,leaf::Open_Load_Map_Dialog_YD);
void Refresh_SFX_List_YD() {
    auto key=SFX_Key_YD();
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),&key,0); game_stl::Tidy(&key);
    auto count=static_cast<std::uint32_t>(foundation::Pointer_Vector_50_Size(audio::Primary_Sound_Manager_Field<void,0x0>()));
    for(std::uint32_t index=0;index<count;++index) {
        game_stl::Vector<ListRecord_YD> rows{nullptr,nullptr,nullptr}; ListRecord_YD first,second; Init_List_Record_YD(&first); Init_List_Record_YD(&second);
        auto* sample=static_cast<SFXSample_YD*>(foundation::Pointer_Vector_50_Element(audio::Primary_Sound_Manager_Field<void,0x0>(),index));
        if(sample) {
            game_stl::String name; name.Size=sample->Name.Size;
            if(name.Size<16) { name.Capacity=15; std::memcpy(name.Buffer,sample->Name.c_str(),16); }
            else { name.Capacity=name.Size|15; if(name.Capacity>0x7fffffffffffffff) name.Capacity=0x7fffffffffffffff; name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(name.Capacity+1)); std::memcpy(name.Pointer,sample->Name.c_str(),name.Size+1); }
            std::memcpy(first.Secondary,engine::graphics::Palette_Color(10),16);
            std::memcpy(first.Primary,engine::graphics::Palette_Color(10),16);
            bool missing=!Has_SFX_Key_YD(name);
            if(!missing || !*reimpl::at<std::uint8_t>(0x140a62199)) {
                if(missing && *reimpl::at<std::uint8_t>(0x140a11c90)) {
                    std::memcpy(first.Secondary,engine::graphics::Palette_Color(1),16);
                    std::memcpy(first.Primary,engine::graphics::Palette_Color(1),16);
                }
                game_stl::WString wide; auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,String_View_YD(&name)));
                Move_Wide_YD(&first.Name,result); game_stl::Tidy(&wide); first.Value=0; Push_List_Record_YD(&rows,&first);
                std::memcpy(second.Primary,first.Primary,16); std::memcpy(second.Secondary,first.Primary,16);
                Format_Wide_String_TZ(&second.Name,reimpl::at<const wchar_t>(0x1407ffa20),(sample->Last-sample->First)>>5); second.Value=0x3f666666; Push_List_Record_YD(&rows,&second);
                key=SFX_Key_YD(); Add_List_Row_YD(*reimpl::at<std::int32_t>(0x140a11c88),&key,&rows,index); game_stl::Tidy(&key);
            }
            game_stl::Tidy(&name);
        }
        Destroy_List_Record_YD(&second); Destroy_List_Record_YD(&first); Destroy_List_Vector_YD(&rows);
    }
    key=SFX_Key_YD(); Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c88),String_View_YD(&key),reimpl::at<void>(0x1400e8ee0),0); game_stl::Tidy(&key);
    key=SFX_Key_YD(); Finish_List_YD(*reimpl::at<std::int32_t>(0x140a11c88),&key); game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x1400e6e60,leaf::Refresh_SFX_List_YD);
void Update_Planet_Income_Row_YD(std::int32_t index,std::uint32_t row) {
    auto* first=*reimpl::at<IncomeRecord_YD*>(0x140a62538); auto* last=*reimpl::at<IncomeRecord_YD*>(0x140a62540);
    if(index>=static_cast<std::int32_t>(last-first)) return;
    IncomeRecord_YD record; Copy_Effect_Description_XU(&record,first+index);
    game_stl::String key; key.Pointer=nullptr; key.Size=0; key.Capacity=15;
    game_stl::WString value; value.Pointer=nullptr; value.Size=0; value.Capacity=7;
    Assign_Wide_Text_TC(&value,record.Name.c_str(),record.Name.Size);
    auto formatKey=[&](std::uintptr_t va) { Format_String_UA(&key,reimpl::at<const char>(va),row); };
    auto visible=[&](std::uint8_t flag) { Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),String_View_YD(&key),flag); };
    auto action=[&](engine::ui::Named_Custom_Image_Action operation) { operation(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),&key); };
    formatKey(0x140816620); Income_Text_YD(key,value,false);
    formatKey(0x140816650); float color[8];
    auto* white=engine::graphics::Color_Constructor<float*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),&key,record.Icon,white,1,1);
     action(&engine::ui::Clear_Named_Custom_Image_Border_Color);
    engine::ui::Set_Named_Custom_Image_Scrolling(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),&key,1); visible(1); Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),String_View_YD(&key));
    formatKey(0x140816668); Format_Wide_String_TZ(&value,reimpl::at<const wchar_t>(0x140816868),static_cast<double>(record.Credits)); Income_Text_YD(key,value,true);
    auto number=[&](std::uintptr_t va,std::int32_t n,std::uintptr_t fmt=0x1407ffa20) { formatKey(va); Format_Wide_String_TZ(&value,reimpl::at<const wchar_t>(fmt),n); Income_Text_YD(key,value,true); visible(1); };
    number(0x1408183d0,record.Base); number(0x1408183f0,record.Trade);
    formatKey(0x140818410); visible(0); action(&engine::ui::Clear_Named_Custom_Image_Border_Color);
    formatKey(0x140818430); visible(0);
    number(0x140818458,record.Mining);
    if(record.Mines>0) {
        formatKey(0x140818410);
        white=engine::graphics::Color_Constructor<float*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
        Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),String_View_YD(&key),reinterpret_cast<const std::string*>(record.MineIcon),white,2,1);
         visible(1);
        number(0x140818430,record.Mines,0x140804eb0);
    }
    number(0x140818478,static_cast<std::int32_t>(static_cast<std::uint32_t>(record.Mining)+static_cast<std::uint32_t>(record.Trade)+static_cast<std::uint32_t>(record.Base)));
    game_stl::Tidy(&value); game_stl::Tidy(&key); Destroy_Inspection_Record_OK(&record);
}
REIMPL_REPLACE(0x1401122a0,leaf::Update_Planet_Income_Row_YD);
}
