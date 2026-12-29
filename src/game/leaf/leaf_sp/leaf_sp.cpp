#include "game/behaviors/locomotor_runtime.hpp"
#include "game/render/rigid_scene.hpp"
#include "game/render/frame_upload.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/build_task_reference_list.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_link.hpp"
#include <cmath>
#include "game/statics/record104_storage.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/render/ref_count.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/xml/document.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "leaf_api_sp.hpp"
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"

namespace {
// Original names unknown. Layouts are limited to fields used by these routines.
struct Connection_SP {
    std::int32_t State; std::uint8_t Pad04[12]; const char* Name;
    std::uint8_t Pad18[0x28]; std::uint64_t Address;
};
static_assert(offsetof(Connection_SP, State)==0);
static_assert(offsetof(Connection_SP, Name)==0x10);
static_assert(offsetof(Connection_SP, Address)==0x40);
struct Membership_SP { void** Vtable; };
static_assert(offsetof(Membership_SP,Vtable)==0);
struct Record16_SP { std::uint64_t Key; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
static_assert(sizeof(Record16_SP)==16);
static_assert(offsetof(Record16_SP,Key)==0);
static_assert(offsetof(Record16_SP,Value)==8);
static_assert(offsetof(Record16_SP,Flag)==12);
struct Record72_SP { std::uint8_t Data[72]; };
static_assert(sizeof(Record72_SP)==72);
struct Keyboard_SP { std::uint8_t Pad[0x8e0]; std::uint8_t Held[4]; };
static_assert(offsetof(Keyboard_SP,Held)==0x8e0);
struct Mode_SP { std::uint8_t Pad[0x28]; void* Interaction; };
static_assert(offsetof(Mode_SP,Interaction)==0x28);
struct Terrain_Normal_SP {
    std::uint8_t Pad00[0x20]; void* Terrain; std::uint8_t Pad28[8]; float X; float Y;
    std::uint8_t Pad38[0x6c]; float Position[3]; std::uint8_t PadB0[0x168]; std::uint32_t Packed;
};
static_assert(offsetof(Terrain_Normal_SP,Terrain)==0x20);
static_assert(offsetof(Terrain_Normal_SP,X)==0x30);
static_assert(offsetof(Terrain_Normal_SP,Y)==0x34);
static_assert(offsetof(Terrain_Normal_SP,Position)==0xa4);
static_assert(offsetof(Terrain_Normal_SP,Packed)==0x218);
}
namespace leaf {
// Constant receiver and xmm1 are both set by this thunk.
std::int32_t Refresh_Global_Scaled_Count_SP() {
    return Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(),*engine::config::Game_Constants_Field<float,0x180>());
}
REIMPL_REPLACE(0x1404b1ff0,leaf::Refresh_Global_Scaled_Count_SP);

bool Connection_Error_Callback_SP(void* object,std::int32_t error) {
    auto* self=static_cast<Connection_SP*>(object);
    if(error==0) {
        char* address=reimpl::original<char*(*)(const void*)>(0x140202430)(&self->Address);
        Debug_Printf("ConnectionClass::Error_Handler_Callback -- Connection to %s:%s has timed out!\012",address,self->Name);
        self->State=6;
    } else if(error==1) {
        const char* name=self->Name;
        const bool established=self->State==4;
        char* address=reimpl::original<char*(*)(const void*)>(0x140202430)(&self->Address);
        Debug_Printf((established ? "ConnectionClass::Error_Handler_Callback -- Connection to %s:%s has become unreachable!\n" : "ConnectionClass::Error_Handler_Callback -- Ignoring ICMP port unreachable from %s:%s as connection hasn't yet been established\n"),address,name);
        if(established) self->State=7;
        else return true;
    }
    return false;
}
REIMPL_REPLACE(0x14020a6f0,leaf::Connection_Error_Callback_SP);

// ReferenceListClass<AIBuildTaskClass>, original vtable 0x140890508.
void* Delete_AI_Build_Task_Reference_List_SP(void* object,std::uint32_t flags) {
    engine::ai::Install_Build_Task_Reference_List_Table(object);
    while(statics::List_First_Or_Null<0x8,0x40>(static_cast<std::uint8_t*>(object))) {
        void* out;
        void* member=Take_First_Membership(object,&out);
        if(member && reinterpret_cast<std::uintptr_t>(member)!=0x40) {
            auto* reference=reinterpret_cast<Membership_SP*>(static_cast<std::uint8_t*>(member)-0x10);
            // signature from call site 0x140524d66: rcx is member-0x10;
            // the preceding direct call leaves no other defined argument registers.
            reinterpret_cast<void(*)(void*)>(reference->Vtable[1])(reference);
        }
    }
    Set_Generic_Multi_Linked_List_Vtable_RW(object);
    if(flags&1) foundation::Deallocate_Sized(object,0x48);
    return object;
}
REIMPL_REPLACE(0x140524d20,leaf::Delete_AI_Build_Task_Reference_List_SP);

void Reallocate_Empty_Record16_Vector_SP(void* object,std::uint64_t requested) {
    auto* vector=static_cast<game_stl::Vector<Record16_SP>*>(object);
    constexpr std::uint64_t maximum=0xfffffffffffffff;
    if(requested>maximum) Throw_Container_Length_RX();
    const auto old=static_cast<std::uint64_t>(vector->End-vector->First);
    std::uint64_t capacity=maximum;
    if(old<=maximum-(old>>1)) { capacity=old+(old>>1); if(capacity<requested) capacity=requested; }
    if(vector->First) {
        for(auto* record=vector->First;record!=vector->Last;++record) { record->Key=0;record->Value=0;record->Flag=0; }
        game_stl::Deallocate_Bytes(vector->First,static_cast<std::uint64_t>(vector->End-vector->First)*16);
        vector->First=nullptr;vector->Last=nullptr;vector->End=nullptr;
    }
    auto* storage=static_cast<Record16_SP*>(game_stl::Allocate_Bytes(capacity*16));
    vector->First=storage;vector->Last=storage;vector->End=storage+capacity;
}
REIMPL_REPLACE(0x1403ee4c0,leaf::Reallocate_Empty_Record16_Vector_SP);



bool Handle_Key_Release_SP(void* object,std::int32_t key) {
    if(*engine::modes::Manager_Field<std::uint8_t,0x1e4>()) return false;
    auto* mode=*engine::modes::Manager_Field<Mode_SP*,0x38>();
    if(!mode) return false;
    if(mode->Interaction && leaf::Counts_Clear_And_Flag20_Set_R(mode->Interaction)==true) return false;
    const auto binding=Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key);
    if(binding>=0x45 && binding<=0x48) {
        static_cast<Keyboard_SP*>(object)->Held[binding-0x45]=0;return true;
    }
    if(key==0x10) Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(),0);
    else if(key==0x74) Queue_Selection_Event_29();
    return false;
}
REIMPL_REPLACE(0x140033580,leaf::Handle_Key_Release_SP);

void Pack_Terrain_Normal_SP(void* object) {
    auto* self=static_cast<Terrain_Normal_SP*>(object);
    float position[3]; std::memcpy(position,self->Position,sizeof(position));
    float normal[3];
    Sample_Terrain_SK(self->Terrain,position[0],position[1],position,normal);
    float x=self->X,y=self->Y;
    float z=-((y*normal[1]+x*normal[0])*(1.0f/normal[2]));
    float square=y*y+x*x+z*z;
    if(square>0.0f) {
        std::int32_t bits;std::memcpy(&bits,&square,4);bits=0x5f375a86-(bits>>1);
        float inverse;std::memcpy(&inverse,&bits,4);
        float half=square*0.5f;
        inverse=(1.5f-(half*inverse)*inverse)*inverse;
        inverse=(1.5f-(inverse*half)*inverse)*inverse;
        x=inverse*x;y=inverse*y;z=inverse*z;
    }
    const auto r=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss((x+1.0f)*127.5f)))&255;
    const auto g=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss((y+1.0f)*127.5f)))&255;
    const auto b=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss((z+1.0f)*127.5f)))&255;
    self->Packed=((r<<8)|g)<<8|b;
}
REIMPL_REPLACE(0x1401524a0,leaf::Pack_Terrain_Normal_SP);
} // namespace leaf

namespace {
std::uint64_t Grow_SP(std::uint64_t old,std::uint64_t requested,std::uint64_t maximum,bool throw_overflow) {
    if(old>maximum-(old>>1)) {
        if(throw_overflow) leaf::Throw_Bad_Array_New_Length_Entry();
        return maximum;
    }
    const auto grown=old+(old>>1);
    return grown<requested?requested:grown;
}
// POD record copies deliberately leave original padding bytes untouched.
struct Pod40_SP { std::uint64_t Key; std::uint32_t Values[7]; std::uint8_t Padding[4]; };
static_assert(sizeof(Pod40_SP)==40);
static_assert(offsetof(Pod40_SP,Key)==0);
static_assert(offsetof(Pod40_SP,Values)==8);
struct Values40_SP { std::uint32_t Values[7]; std::uint8_t Padding[4]; std::uint64_t Tail; };
static_assert(sizeof(Values40_SP)==40);
static_assert(offsetof(Values40_SP,Values)==0);
static_assert(offsetof(Values40_SP,Tail)==32);
struct Words24_SP { std::uint32_t Values[6]; };
static_assert(sizeof(Words24_SP)==24);
struct Opaque104_SP { std::uint8_t Data[104]; };
static_assert(sizeof(Opaque104_SP)==104);
struct Named40_SP { game_stl::String Name;std::int32_t Value;std::uint8_t Padding[4]; };
static_assert(sizeof(Named40_SP)==40);
struct Named24_SP { std::uint8_t Name[16];std::uint32_t Value;std::uint8_t Padding[4]; };
static_assert(sizeof(Named24_SP)==24);
static_assert(offsetof(Named24_SP,Value)==16);
struct Goal184_SP { std::uint8_t Data[184]; };
static_assert(sizeof(Goal184_SP)==184);
struct Texture24_SP { void* Texture;std::uint32_t Value;std::uint8_t Padding[4];void* Shader; };
static_assert(sizeof(Texture24_SP)==24);
static_assert(offsetof(Texture24_SP,Texture)==0);
static_assert(offsetof(Texture24_SP,Value)==8);
static_assert(offsetof(Texture24_SP,Shader)==16);
struct ReferenceObject_SP { std::uint8_t Padding[0x30]; Membership_SP Reference; };
static_assert(offsetof(ReferenceObject_SP,Reference)==0x30);
}
namespace leaf {




void Assign_Words24_Vector_SP(void* object,const void* first,const void* last) {
    auto* v=static_cast<game_stl::Vector<Words24_SP>*>(object);
    auto* begin=static_cast<const Words24_SP*>(first);auto* end=static_cast<const Words24_SP*>(last);
    const auto count=static_cast<std::uint64_t>(end-begin);auto size=v->size();
    if(size<count && v->capacity()<count) {
        constexpr std::uint64_t maximum=0xaaaaaaaaaaaaaaa;
        if(count>maximum) Throw_Container_Length_RX();
        const auto capacity=Grow_SP(v->capacity(),count,maximum,false);
        size=0;
        if(v->First) { game_stl::Deallocate_Bytes(v->First,v->capacity()*24);v->First=nullptr;v->Last=nullptr;v->End=nullptr; }
        auto* data=static_cast<Words24_SP*>(statics::Allocate<24>(object,capacity));
        v->First=data;v->Last=data;v->End=data+capacity;
    }
    auto* dst=v->First;
    if(size<count) {
        auto* middle=begin+size;
        for(auto* src=begin;src!=middle;++src,++dst)for(int i=0;i<6;++i)dst->Values[i]=src->Values[i];
        dst=v->Last;
        for(auto* src=middle;src!=end;++src,++dst)for(int i=0;i<6;++i)dst->Values[i]=src->Values[i];
    } else {
        for(auto* src=begin;src!=end;++src,++dst)for(int i=0;i<6;++i)dst->Values[i]=src->Values[i];
    }
    v->Last=dst;
}
REIMPL_REPLACE(0x1403666d0,leaf::Assign_Words24_Vector_SP);

void Assign_Record104_Vector_SP(void* object,const void* first,const void* last) {
    auto* v=static_cast<game_stl::Vector<Opaque104_SP>*>(object);
    auto* begin=static_cast<const Opaque104_SP*>(first);auto* end=static_cast<const Opaque104_SP*>(last);
    const auto count=static_cast<std::uint64_t>(end-begin);auto size=v->size();
    if(size<count && v->capacity()<count) {
        constexpr std::uint64_t maximum=0x276276276276276;
        if(count>maximum) Throw_Container_Length_RX();
        const auto capacity=Grow_SP(v->capacity(),count,maximum,false);size=0;
        if(v->First) { game_stl::Deallocate_Bytes(v->First,v->capacity()*104);v->First=nullptr;v->Last=nullptr;v->End=nullptr; }
        auto* data=static_cast<Opaque104_SP*>(statics::Allocate_Record104_Storage(object,capacity));
        v->First=data;v->Last=data;v->End=data+capacity;
    }
    if(size<count) {
        auto* middle=begin+size;
        Copy_Record_Bodies104_Range_JR(begin,middle,v->First);
        auto* dst=v->Last;
        for(auto* src=middle;src!=end;++src,++dst) Copy_Record_64_JR(dst,src);
        v->Last=dst;
    } else {
        Copy_Record_Bodies104_Range_JR(begin,end,v->First);
        v->Last=v->First+count;
    }
}
REIMPL_REPLACE(0x14040a860,leaf::Assign_Record104_Vector_SP);

void Assign_Named40_Vector_SP(void* object,void* first,void* last) {
    auto* v=static_cast<game_stl::Vector<Named40_SP>*>(object);
    auto* begin=static_cast<Named40_SP*>(first);auto* end=static_cast<Named40_SP*>(last);
    const auto count=static_cast<std::uint64_t>(end-begin);auto size=v->size();
    if(size<count && v->capacity()<count) {
        constexpr std::uint64_t maximum=0x666666666666666;
        if(count>maximum) Throw_Container_Length_RX();
        const auto capacity=Grow_SP(v->capacity(),count,maximum,false);size=0;
        if(v->First) {
            reimpl::original<void(*)(void*,void*,void*)>(0x14032f9f0)(v->First,v->Last,object);
            game_stl::Deallocate_Bytes(v->First,v->capacity()*40);v->First=nullptr;v->Last=nullptr;v->End=nullptr;
        }
        auto* data=static_cast<Named40_SP*>(statics::Allocate<40>(object,capacity));
        v->First=data;v->Last=data;v->End=data+capacity;
    }
    if(size<count) {
        auto* middle=begin+size;
        reimpl::original<void*(*)(void*,void*,void*)>(0x140366930)(begin,middle,v->First);
        v->Last=static_cast<Named40_SP*>(Copy_String_Value_Range_KM(object,middle,end,v->Last));
    } else {
        auto* new_end=v->First+count;
        reimpl::original<void*(*)(void*,void*,void*)>(0x140366930)(begin,end,v->First);
        reimpl::original<void(*)(void*,void*,void*)>(0x14032f9f0)(new_end,v->Last,object);
        v->Last=new_end;
    }
}
REIMPL_REPLACE(0x1405a5a80,leaf::Assign_Named40_Vector_SP);










} // namespace leaf

namespace {
struct Faction_SP {
    game_stl::String Name; std::uint8_t Pad20[0xe8]; std::uint8_t Neutral;
    std::uint8_t Pad109[0x2df]; game_stl::String* Friendly;std::int32_t FriendlyCount;
    std::uint8_t Pad3F4[12];game_stl::String* Hostile;std::int32_t HostileCount;
};
static_assert(offsetof(Faction_SP,Name)==0);
static_assert(offsetof(Faction_SP,Neutral)==0x108);
static_assert(offsetof(Faction_SP,Friendly)==0x3e8);
static_assert(offsetof(Faction_SP,FriendlyCount)==0x3f0);
static_assert(offsetof(Faction_SP,Hostile)==0x400);
static_assert(offsetof(Faction_SP,HostileCount)==0x408);
struct Player_SP { std::uint8_t Pad00[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[0x18];Faction_SP* Faction; };
static_assert(offsetof(Player_SP,Name)==0x28);
static_assert(offsetof(Player_SP,Id)==0x4c);
static_assert(offsetof(Player_SP,Faction)==0x68);
struct Players_SP {std::uint8_t Pad[0x20];Player_SP** Data;std::int32_t Count;};
static_assert(offsetof(Players_SP,Data)==0x20);
static_assert(offsetof(Players_SP,Count)==0x28);
struct Word40_SP {std::uint8_t Word[8];std::uint32_t Values[7];std::uint8_t Padding[4];};
static_assert(sizeof(Word40_SP)==40);
static_assert(offsetof(Word40_SP,Word)==0);
static_assert(offsetof(Word40_SP,Values)==8);
struct DynamicWord40_SP {void* Vtable;Word40_SP* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(DynamicWord40_SP,Data)==8);
static_assert(offsetof(DynamicWord40_SP,Count)==16);
static_assert(offsetof(DynamicWord40_SP,Capacity)==20);
struct XmlOwner_SP { std::uint8_t Padding[0x12a8]; std::uint8_t Map[16]; };
static_assert(offsetof(XmlOwner_SP,Map)==0x12a8);
// String copy/assignment as inlined by 0x1401c6c10; capacity rounding is observable.
void Assign_Xml_String_SP(game_stl::String* dst,const game_stl::String* src) {
    const auto size=src->Size;const auto old=dst->Capacity;
    auto* source=src->c_str();
    if(size>old) {
        constexpr std::uint64_t maximum=0x7fffffffffffffff;
        if(size>maximum) leaf::Throw_Vector_Too_Long_RW();
        auto capacity=size|15;
        if(capacity>maximum || old>maximum-(old>>1)) capacity=maximum;
        else if(capacity<old+(old>>1)) capacity=old+(old>>1);
        char* data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        dst->Size=size;dst->Capacity=capacity;
        std::memmove(data,source,size);data[size]=0;
        if(old>15)game_stl::Deallocate_Bytes(dst->Pointer,old+1);
        dst->Pointer=data;
    } else {
        dst->Size=size;auto* data=old>15?dst->Pointer:dst->Buffer;
        std::memmove(data,source,size);data[size]=0;
    }
}
}
namespace leaf {
void Set_Player_Relations_SP(void* object) {
    auto* self=static_cast<Players_SP*>(object);
    for(std::int32_t i=0;i<self->Count;++i) {
        auto* player=self->Data[i];auto* faction=player->Faction;
        Set_Indexed_Dword_SC(player,player->Id,0);
        Debug_Printf("Player %ls(%s) is friendly towards %ls(%s)\012",player->Name.c_str(),faction->Name.c_str(),player->Name.c_str(),faction->Name.c_str());
        for(std::int32_t j=0;j<self->Count;++j) {
            if(j==i)continue;
            auto* other=self->Data[j];auto* other_faction=other->Faction;
            const char* message=nullptr;
            if(faction->Neutral || other_faction->Neutral) {Set_Indexed_Dword_SC(player,other->Id,2);message="Player %ls(%s) is hostile towards %ls(%s)\n";}
            else if(faction==other_faction) {Set_Indexed_Dword_SC(player,other->Id,0);message="Player %ls(%s) is friendly towards %ls(%s)\n";}
            else {
                bool friendly=false;
                for(std::int32_t k=0;k<faction->FriendlyCount;++k) {
                    if(foundation::Compare_Case_Insensitive(faction->Friendly[k].c_str(),other_faction->Name.c_str())==0) {
                        Set_Indexed_Dword_SC(player,other->Id,0);
                        Debug_Printf("Player %ls(%s) is friendly towards %ls(%s)\012",player->Name.c_str(),faction->Name.c_str(),other->Name.c_str(),other_faction->Name.c_str());
                        friendly=true;break;
                    }
                }
                bool hostile=false;
                for(std::int32_t k=0;k<faction->HostileCount;++k) {
                    if(foundation::Compare_Case_Insensitive(faction->Hostile[k].c_str(),other_faction->Name.c_str())==0) {
                        Set_Indexed_Dword_SC(player,other->Id,1);hostile=true;message="Player %ls(%s) has undefined feelings towards %ls(%s)\n";break;
                    }
                }
                if(!hostile && !friendly)message="Player %ls(%s) is neutral towards %ls(%s)\n";
            }
            if(message)Debug_Printf(message,player->Name.c_str(),faction->Name.c_str(),other->Name.c_str(),other_faction->Name.c_str());
        }
    }
}
REIMPL_REPLACE(0x140294360,leaf::Set_Player_Relations_SP);

void Reset_Player_Relations_SP(void* object) {
    auto* self=static_cast<game_stl::Vector<Player_SP*>*>(object);
    auto count=[&] {return static_cast<std::int32_t>(self->Last-self->First);};
    for(std::int32_t i=0;i<count();++i) {
        auto* player=self->First[i];if(!player)continue;
        Debug_Printf("PlayerID %d (%S %s): ",player->Id,player->Name.c_str(),player->Faction->Name.c_str());
        for(std::int32_t j=0;j<count();++j) {
            auto* other=self->First[j];if(!other)continue;
            std::uint32_t relation;
            if(reimpl::original<bool(*)(void*)>(0x140294e10)(player)==true)relation=2;
            else if(player==other)relation=0;
            else if(other->Faction && other->Faction->Neutral)relation=2;
            else relation=player->Faction==other->Faction?0:1;
            Set_Indexed_Dword_SC(player,other->Id,relation);
        }
    }
}
REIMPL_REPLACE(0x140297300,leaf::Reset_Player_Relations_SP);

std::uint64_t Read_Xml_Name_Values_SP(void* object,void* cursor) {
    game_stl::String name{},text{};game_stl::Construct_Empty(&name);game_stl::Construct_Empty(&text);
    std::uint64_t result=0;
    for(;;) {
        if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,reinterpret_cast<std::string*>(&name)))<0)break;
        game_stl::String pair[2]{};game_stl::Construct_Empty(&pair[0]);game_stl::Construct_Empty(&pair[1]);
        Assign_Xml_String_SP(&pair[0],&name);
        bool failed=static_cast<std::int32_t>(engine_xml::Enter(cursor))<0;
        if(!failed)failed=static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,reinterpret_cast<std::string*>(&text)))<0;
        if(!failed) {
            Assign_Xml_String_SP(&pair[1],&text);
            std::uint8_t out[16];
            Insert_Name_String_LJ(static_cast<XmlOwner_SP*>(object)->Map,out,pair);
            failed=static_cast<std::int32_t>(engine_xml::Leave(cursor))<0;
        }
        std::int32_t status=0;
        if(!failed)status=static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor));
        game_stl::Tidy(&pair[1]);game_stl::Tidy(&pair[0]);
        if(failed)break;
        if(status<0) {result=1;break;}
    }
    game_stl::Tidy(&text);game_stl::Tidy(&name);return result;
}
REIMPL_REPLACE(0x1401c6c10,leaf::Read_Xml_Name_Values_SP);

void Set_Word40_Dynamic_Capacity_SP(void* object,std::int32_t requested,std::uint8_t set_count,std::uint8_t copy_old) {
    auto* self=static_cast<DynamicWord40_SP*>(object);
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
    if(requested==0) ::foundation::free_dynamic_vector_storage(object);
    else {
        const bool existed=self->Data!=nullptr;
        Word40_SP* data;
        if(self->Capacity&0x80000000) {
            using Heap=void*;
            auto heap=(*reimpl::at<Heap(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            if(existed)data=static_cast<Word40_SP*>((*reimpl::at<void*(*)(Heap,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,self->Data,count*40));
            else data=static_cast<Word40_SP*>((*reimpl::at<void*(*)(Heap,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,count*40));
        } else {
            const auto bytes=count>UINT64_MAX/40?UINT64_MAX:count*40;
            data=reimpl::call<Word40_SP*>(0x140769c9c,bytes);
            if(data)for(std::uint64_t i=0;i<count;++i) {
                reimpl::original<void*(*)(void*,std::int32_t,std::uint16_t)>(0x140202370)(data[i].Word,0,0);
                for(int j=0;j<7;++j)data[i].Values[j]=0;
            }
            if(existed) {
                if(copy_old) {
                    const auto old_capacity=static_cast<std::int32_t>(self->Capacity<<1)>>1;
                    const auto limit=requested<old_capacity?requested:old_capacity;
                    for(std::int32_t i=0;i<limit;++i) {
                        Copy_Word_RW(data[i].Word,self->Data[i].Word);
                        for(int j=0;j<7;++j)data[i].Values[j]=self->Data[i].Values[j];
                    }
                }
                reimpl::call<void>(0x140769c94,self->Data,std::uint64_t{0});
            }
        }
        self->Data=data;self->Capacity=(self->Capacity&0x80000000)|(static_cast<std::uint32_t>(requested)&0x7fffffff);
        self->Count=existed?(self->Count<requested?self->Count:requested):0;
    }
    if(set_count)self->Count=static_cast<std::int32_t>(self->Capacity<<1)>>1;
}
REIMPL_REPLACE(0x14021ec90,leaf::Set_Word40_Dynamic_Capacity_SP);
} // namespace leaf

namespace {
struct Vec3_SP {float X,Y,Z;};
static_assert(sizeof(Vec3_SP)==12);
struct Matrix34_SP {float Rows[3][4];};
static_assert(sizeof(Matrix34_SP)==48);
struct CursorTarget_SP {std::uint8_t Pad[0x3e2];std::int8_t StateA;std::uint8_t Pad3E3[2];std::int8_t StateB;};
static_assert(offsetof(CursorTarget_SP,StateA)==0x3e2);
static_assert(offsetof(CursorTarget_SP,StateB)==0x3e5);
struct ModelOwner_SP {std::uint8_t Pad[0xc8];void* Model;};
static_assert(offsetof(ModelOwner_SP,Model)==0xc8);
struct Cursor_SP {
 std::uint8_t Pad00[0x30];float X,Y;std::uint8_t Pad38[0x48];CursorTarget_SP* Target;ModelOwner_SP* Model;
 std::uint8_t Pad90[0x10];std::int32_t Bone;std::uint8_t PadA4[0x1c];std::uint8_t Flags;
};
static_assert(offsetof(Cursor_SP,X)==0x30);static_assert(offsetof(Cursor_SP,Y)==0x34);
static_assert(offsetof(Cursor_SP,Target)==0x80);static_assert(offsetof(Cursor_SP,Model)==0x88);
static_assert(offsetof(Cursor_SP,Bone)==0xa0);static_assert(offsetof(Cursor_SP,Flags)==0xc0);
struct DebugVertex_SP {Vec3_SP Position;std::uint32_t Color;std::uint64_t UV;};
static_assert(sizeof(DebugVertex_SP)==24);
static_assert(offsetof(DebugVertex_SP,Position)==0);static_assert(offsetof(DebugVertex_SP,Color)==12);static_assert(offsetof(DebugVertex_SP,UV)==16);
struct SplineDebug_SP {
 std::uint8_t Pad00[0x20];std::uint8_t Spline[0xcc];std::int32_t Selected;void* Terrain;
 std::uint8_t PadF8[8];float Height;std::uint8_t Pad104[0xa4];std::int32_t HeightMode;
};
static_assert(offsetof(SplineDebug_SP,Spline)==0x20);static_assert(offsetof(SplineDebug_SP,Selected)==0xec);
static_assert(offsetof(SplineDebug_SP,Terrain)==0xf0);static_assert(offsetof(SplineDebug_SP,Height)==0x100);static_assert(offsetof(SplineDebug_SP,HeightMode)==0x1a8);
struct RetreatType_SP {std::uint8_t Pad00[0x2d];std::uint8_t Safe;std::uint8_t Pad2E[0xca];game_stl::String Name;};
static_assert(offsetof(RetreatType_SP,Safe)==0x2d);static_assert(offsetof(RetreatType_SP,Name)==0xf8);
struct RetreatUnit_SP {
 std::uint8_t Pad00[0x298];RetreatType_SP* Type;std::uint8_t Pad2A0[0x93];std::int8_t Mobile;
 std::uint8_t Pad334[0x6c];std::uint8_t Flags;
};
static_assert(offsetof(RetreatUnit_SP,Type)==0x298);static_assert(offsetof(RetreatUnit_SP,Mobile)==0x333);static_assert(offsetof(RetreatUnit_SP,Flags)==0x3a0);
struct DynamicUnits_SP {void* Vtable;RetreatUnit_SP** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(DynamicUnits_SP,Data)==8);static_assert(offsetof(DynamicUnits_SP,Count)==16);static_assert(offsetof(DynamicUnits_SP,Capacity)==20);
struct Retreat_SP {std::uint8_t Pad00[0x30];DynamicUnits_SP Units;};
static_assert(offsetof(Retreat_SP,Units)==0x30);
struct ModeRegistry_SP {std::uint8_t Pad00[0x18];void* Registry;};static_assert(offsetof(ModeRegistry_SP,Registry)==0x18);
struct RenderBindings_SP {
 std::uint8_t Pad00[0x68];void* Binder;std::uint8_t Pad70[0x20];std::int32_t Mode;
 std::uint8_t Pad94[0x10];std::uint32_t Transform;void* TransformBinding;
 std::uint8_t PadB0[8];void* Base;void* Indexed;std::uint8_t PadC8[0x10];void* IndexedD8;
 std::uint8_t PadE0[0x10];void* IndexedF0;std::uint8_t PadF8[0x10];void* Basis;
 std::uint8_t Pad110[0x10];void* InverseBasis;std::uint8_t Pad128[0x10];void** First;void** Last;
 std::uint8_t Pad148[0x90];void* ContextA;void* ContextB;
};
static_assert(offsetof(RenderBindings_SP,Binder)==0x68);static_assert(offsetof(RenderBindings_SP,Mode)==0x90);
static_assert(offsetof(RenderBindings_SP,Transform)==0xa4);static_assert(offsetof(RenderBindings_SP,TransformBinding)==0xa8);
static_assert(offsetof(RenderBindings_SP,Base)==0xb8);static_assert(offsetof(RenderBindings_SP,Indexed)==0xc0);
static_assert(offsetof(RenderBindings_SP,IndexedD8)==0xd8);static_assert(offsetof(RenderBindings_SP,IndexedF0)==0xf0);
static_assert(offsetof(RenderBindings_SP,Basis)==0x108);static_assert(offsetof(RenderBindings_SP,InverseBasis)==0x120);
static_assert(offsetof(RenderBindings_SP,First)==0x138);static_assert(offsetof(RenderBindings_SP,Last)==0x140);
static_assert(offsetof(RenderBindings_SP,ContextA)==0x1d8);static_assert(offsetof(RenderBindings_SP,ContextB)==0x1e0);
struct Behavior_SP {void** Vtable;std::uint8_t Reference[8];};
static_assert(offsetof(Behavior_SP,Vtable)==0);static_assert(offsetof(Behavior_SP,Reference)==8);
struct BehaviorOwner_SP {
 std::uint8_t Pad00[0x100];std::uint8_t* Parent;std::uint8_t Pad108[0x170];Behavior_SP** Behaviors;
 std::uint8_t Pad280[8];std::int8_t Count;std::uint8_t Pad289[7];std::int32_t Active;
 std::uint8_t Pad294[0x24];void* Registry;std::uint8_t Pad2C0[0x72];std::uint8_t Indices[106];
 std::uint8_t Pad39C[2];std::uint8_t Flag;
};
static_assert(offsetof(BehaviorOwner_SP,Parent)==0x100);static_assert(offsetof(BehaviorOwner_SP,Behaviors)==0x278);
static_assert(offsetof(BehaviorOwner_SP,Count)==0x288);static_assert(offsetof(BehaviorOwner_SP,Active)==0x290);
static_assert(offsetof(BehaviorOwner_SP,Registry)==0x2b8);static_assert(offsetof(BehaviorOwner_SP,Indices)==0x332);static_assert(offsetof(BehaviorOwner_SP,Flag)==0x39e);
}
namespace leaf {
void* Get_Cursor_Position_SP(void* object,void* output) {
 auto* self=static_cast<Cursor_SP*>(object);auto* out=static_cast<Vec3_SP*>(output);auto* target=self->Target;
 const bool ray=(self->Flags&8)?(!target || target->StateB<0 || target->StateA<0):(target && target->StateA<0);
 Vec3_SP position;
 if(ray) {
  void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
  if(camera) {
   // signature from call sites 0x14034c7f8/0x14034c800: rcx=camera; retain/release slots 0/1.
   auto** table=*static_cast<void***>(camera);reinterpret_cast<void(*)(void*)>(table[0])(camera);
   table=*static_cast<void***>(camera);reinterpret_cast<void(*)(void*)>(table[1])(camera);
  }
  float direction[4];
  Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(self->X)),_mm_cvttss_si32(_mm_set_ss(self->Y)),&position.X,direction);
 } else {
  if(self->Bone==-1){out->X=0;out->Y=0;out->Z=0;return out;}
  void* model=game::Get_Hierarchy_Model(self->Model->Model);
  Matrix34_SP matrix;alHModel_Copy_Matrix_NF(model,self->Bone,&matrix);
  position={matrix.Rows[0][3],matrix.Rows[1][3],matrix.Rows[2][3]};
 }
 *out=position;return out;
}
REIMPL_REPLACE(0x14034c7a0,leaf::Get_Cursor_Position_SP);

void Draw_Spline_Points_SP(void* object) {
 auto* self=static_cast<SplineDebug_SP*>(object);
 if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>())return;
 const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(const void*)>(0x14022fe40)(self->Spline));
 if(count<=0)return;
 std::uint64_t address;Add_Int_To_Indexed_Entry_And_Lock(count*6,&address);
 auto* vertices=reinterpret_cast<DebugVertex_SP*>(address);
 for(std::int32_t i=0;i<count;++i) {
  std::uint8_t point_buffer[0x10];auto* point=static_cast<Vec3_SP*>(Copy_Vec3_At_Index(self->Spline,point_buffer,static_cast<std::uint32_t>(i)));
  const float x=point->X,y=point->Y;float z=0;
  if(self->HeightMode==0)z=::tiny::Get_Float_Field<0x200>(self->Terrain)+1.0f;
  else if(self->HeightMode==1 || self->HeightMode==2) {float pos[4];Sample_Terrain_SK(self->Terrain,x,y,pos,nullptr);z=pos[2];if(self->HeightMode==2)z=z+self->Height;}
  const auto color=i==self->Selected?0xffffff00u:0xffff00ffu;
  vertices[0]={{x,y-4.0f,z},color,0};vertices[1]={{x,y+4.0f,z},color,0};
  vertices[2]={{x-4.0f,y,z},color,0};vertices[3]={{x+4.0f,y,z},color,0};
  vertices[4]={{x,y,z-4.0f},color,0};vertices[5]={{x,y,z+4.0f},color,0};vertices+=6;
 }
 reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,nullptr,0,0);
 Bump_Slot_B_Then_Tail_14017fc70(3,0,0,0);
}
REIMPL_REPLACE(0x1401581a0,leaf::Draw_Spline_Points_SP);

std::int32_t Collect_Retreatable_Units_SP(void* object,std::int32_t owner) {
 auto* self=static_cast<Retreat_SP*>(object);auto& units=self->Units;
 if(units.Data) {
  if(units.Capacity&0x80000000) {
   void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,units.Data);
  } else reimpl::call<void>(0x140769c94,units.Data,std::uint64_t{0});
  units.Capacity&=0x80000000;units.Data=nullptr;units.Count=0;
 }
 float point[3]={0,0,0};
 auto* mode=*engine::modes::Manager_Field<ModeRegistry_SP*,0x38>();
 auto* result=static_cast<DynamicUnits_SP*>(Filter_Objects_KX(mode->Registry,-1,owner,-1,point,0.0f,0x7fffffff,-1));
 for(std::int32_t i=0;i<result->Count;++i) {
  auto* unit=result->Data[i];if(!unit || (unit->Flags&0x40))continue;
  auto* type=unit->Type;
  if(unit->Mobile==-1 && type->Safe!=1)continue;
  Debug_Printf("LandRetreatCoordinator: Adding %s to %s retreatable units list\n",
               type->Name.c_str(),unit->Mobile==-1?"safe-unit":"mobile");
  const auto capacity=static_cast<std::int32_t>(units.Capacity<<1)>>1;
  if(units.Count>=capacity) {const auto grow=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(&units,static_cast<std::uint32_t>(capacity+grow),0,1);}
  units.Data[units.Count]=unit;++units.Count;
 }
 return units.Count;
}
REIMPL_REPLACE(0x140534d90,leaf::Collect_Retreatable_Units_SP);

void Apply_Render_Bindings_SP(void* object,void* context_a,void* context_b) {
    (void)engine::graphics::Apply_Effect_Bindings(object,context_a,context_b);
}
// Registered by render/effect_bindings.cpp.

void Detach_All_Behaviors_SP(void* object) {
 auto* self=static_cast<BehaviorOwner_SP*>(object);
 for(std::int32_t i=static_cast<std::int32_t>(self->Count)-1;i>=0;--i) {
  const auto slot=static_cast<std::int8_t>(i);auto* behavior=self->Behaviors[slot];if(!behavior)continue;
  // signature from call site 0x1403a5346: rcx=behavior, rdx=owner.
  reinterpret_cast<void(*)(void*,void*)>(behavior->Vtable[0x78/8])(behavior,object);
  behavior=self->Behaviors[slot];if(!behavior)continue;
  std::int8_t index=-1;
  if(self->Behaviors)for(std::int8_t j=0;j<self->Count;++j)if(self->Behaviors[j]==behavior){index=j;break;}
  if(index!=-1 && index<self->Count) {
   const auto move=static_cast<std::int8_t>(self->Count-index-1);
   if(move)std::memmove(self->Behaviors+index,self->Behaviors+static_cast<std::int8_t>(index+1),static_cast<std::size_t>(static_cast<std::int64_t>(move)<<3));
   --self->Count;
  }
  // signature from call site 0x1403a53dd: rcx=behavior; AL is tested.
  if(reinterpret_cast<bool(*)(void*)>(behavior->Vtable[4])(behavior)) {
   --self->Active;
   if(self->Active==0 && (!self->Parent || !Has_Range_Elements_RZ(self->Parent+8))) {Detach_Game_Object_MF(self->Registry,object);self->Flag=0;}
  }
  if(index!=-1) {
   std::int32_t match=-1;
   for(int j=0;j<106;++j) {auto& value=self->Indices[j];if(value!=255){if(value==index)match=j;else if(value>index)--value;}}
   if(match!=-1)self->Indices[match]=255;
  }
  reinterpret_cast<RefCountClass*>(behavior->Reference)->RefCountClass::Release();
 }
}
REIMPL_REPLACE(0x1403a52f0,leaf::Detach_All_Behaviors_SP);
} // namespace leaf

namespace {
struct Path52_SP {std::uint8_t Data[52];};static_assert(sizeof(Path52_SP)==52);
struct MovementPath_SP {
 std::uint8_t Pad00[0x18];Path52_SP* First;Path52_SP* Last;std::uint8_t Pad28[0x20];std::int32_t Kind;
 std::uint8_t Pad4C[0x14];std::int32_t Index;std::uint8_t Pad64[9];std::uint8_t Active;
};
static_assert(offsetof(MovementPath_SP,First)==0x18);static_assert(offsetof(MovementPath_SP,Last)==0x20);
static_assert(offsetof(MovementPath_SP,Kind)==0x48);static_assert(offsetof(MovementPath_SP,Index)==0x60);static_assert(offsetof(MovementPath_SP,Active)==0x6d);

#pragma pack(push, 1)
struct Locomotor_SP {std::uint8_t Pad00[0xec];std::uint64_t Timer;};static_assert(offsetof(Locomotor_SP,Timer)==0xec);
#pragma pack(pop)
struct MovingUnit_SP {
 std::uint8_t Pad00[0x78];Vec3_SP Position;Vec3_SP Orientation;Vec3_SP ReferenceOrientation;std::uint8_t Pad9C[12];Locomotor_SP* Locomotor;
 std::uint8_t PadB0[0x1e8];void* Type;
};
static_assert(offsetof(MovingUnit_SP,Position)==0x78);static_assert(offsetof(MovingUnit_SP,Orientation)==0x84);
static_assert(offsetof(MovingUnit_SP,ReferenceOrientation)==0x90);static_assert(offsetof(MovingUnit_SP,Locomotor)==0xa8);static_assert(offsetof(MovingUnit_SP,Type)==0x298);
struct MovingOwner_SP {std::uint8_t Pad00[0x28];MovingUnit_SP* Unit;};static_assert(offsetof(MovingOwner_SP,Unit)==0x28);
struct ObjectKey_SP {std::uint8_t Data[32];};static_assert(sizeof(ObjectKey_SP)==32);
struct KeyNode_SP {KeyNode_SP* Next;KeyNode_SP* Prev;float Weight;std::int32_t Expiry;std::uint32_t Hash;std::uint8_t Pad1C[4];ObjectKey_SP Key;};
static_assert(sizeof(KeyNode_SP)==64);static_assert(offsetof(KeyNode_SP,Next)==0);static_assert(offsetof(KeyNode_SP,Prev)==8);
static_assert(offsetof(KeyNode_SP,Weight)==16);static_assert(offsetof(KeyNode_SP,Expiry)==20);static_assert(offsetof(KeyNode_SP,Hash)==24);static_assert(offsetof(KeyNode_SP,Key)==32);
struct KeyListOwner_SP {std::uint8_t Pad00[0x270];KeyNode_SP* Head;std::uint64_t Count;};static_assert(offsetof(KeyListOwner_SP,Head)==0x270);static_assert(offsetof(KeyListOwner_SP,Count)==0x278);
struct EffectType_SP {std::uint8_t Pad[0x2c8];std::uint8_t Disabled;};static_assert(offsetof(EffectType_SP,Disabled)==0x2c8);
struct EffectUnit_SP {std::uint8_t Pad[0xb8];EffectType_SP* Type;};static_assert(offsetof(EffectUnit_SP,Type)==0xb8);
struct EffectOwner_SP {std::uint8_t Pad[0x178];float Weight;};static_assert(offsetof(EffectOwner_SP,Weight)==0x178);
struct LineRecord_SP {void* Line;void* Scene;void* Model;std::uint8_t Active;};
static_assert(offsetof(LineRecord_SP,Line)==0);static_assert(offsetof(LineRecord_SP,Scene)==8);static_assert(offsetof(LineRecord_SP,Model)==16);static_assert(offsetof(LineRecord_SP,Active)==24);
struct LineSlot_SP {LineRecord_SP* Record;std::uint64_t Other;};static_assert(sizeof(LineSlot_SP)==16);
struct LineTable_SP {std::uint8_t Pad[0x338];LineSlot_SP* Slots;};static_assert(offsetof(LineTable_SP,Slots)==0x338);
struct LineUnit_SP {std::uint8_t Pad00[0x78];Vec3_SP Position;std::uint8_t Pad84[0x34];LineTable_SP* Table;};
static_assert(offsetof(LineUnit_SP,Position)==0x78);static_assert(offsetof(LineUnit_SP,Table)==0xb8);
struct LineOwner_SP {std::uint8_t Pad[0x28];LineUnit_SP* Unit;};static_assert(offsetof(LineOwner_SP,Unit)==0x28);
}
namespace leaf {
bool Check_Path_Facing_SP(void* object,std::uint32_t* error) {
 auto* self=static_cast<MovingOwner_SP*>(object);auto* locomotor=self->Unit->Locomotor;
 if(!locomotor){*error=0x80650001;return true;}
 locomotor->Timer=0;
 auto path_for=[](Locomotor_SP* loc){return static_cast<MovementPath_SP*>(collision::Collision_Last_Ticket(loc));};
 auto* path=path_for(locomotor);
 if(path && path->Active) {
  if(path->Index+2==static_cast<std::int32_t>(path->Last-path->First)) {
   float bisector[4];behaviors::Locomotor_Path_Bisector(path,bisector,self->Unit);
   if(bisector[2]*(self->Unit->Position.X-bisector[0])+bisector[3]*(self->Unit->Position.Y-bisector[1])>-5.0f)Advance_Progress_SG(path);
  }
  if(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) {
   tiny::Set_Dword_Field<0x48>(locomotor,0);return true;
  }
  const float speed=Scaled_Field_38C_By_Mode(self->Unit->Type);
  Vec3_SP reference=self->Unit->ReferenceOrientation;
  auto* current=path_for(self->Unit->Locomotor);Vec3_SP orientation;
  if(current)Path_Facing_Orientation_CG(object,&orientation.X,current,static_cast<std::uint32_t>(current->Index),&self->Unit->Position,0);
  else orientation=self->Unit->Orientation;
  if(orientation.X!=0.0f || orientation.Y!=0.0f || orientation.Z!=0.0f) {
   float difference[4];Subtract_Euler_Once_CE(&orientation.X,difference,&reference.X);
   const float delta=::Wrap_Degrees_180(difference[2]);float limit=10.0f;
   current=path_for(self->Unit->Locomotor);
   if(current && (current->Kind==3 || static_cast<float*>(Gated_Pointer_Element_QF(current,static_cast<std::uint32_t>(current->Index)))[1]==0.0f)) {
    // Original JA allows unordered speed to select speed as well.
    if(!(speed>10.0f))limit=speed;
   }
   const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(delta)));
   if(absolute>limit){tiny::Set_Dword_Field<0x48>(locomotor,0x10);return false;}
  }
  reimpl::original<void(*)(void*,void*)>(0x140557b10)(locomotor,self->Unit);
 }
 tiny::Set_Dword_Field<0x48>(locomotor,0x16);return true;
}
REIMPL_REPLACE(0x1405adb50,leaf::Check_Path_Facing_SP);

bool Add_Weighted_Object_Key_SP(void* object,void* unit,void* list) {
 if(!unit || !list)return false;auto* source=static_cast<EffectUnit_SP*>(unit);
 if(!source->Type || source->Type->Disabled==1)return false;
 const float weight=-static_cast<EffectOwner_SP*>(object)->Weight;
 ObjectKey_SP key;void* initialized=Init_Object_Key_From_Name(object,&key,unit,0);
 const float lifetime=(-1.0f);std::int32_t expiry=0;
 if(lifetime>0.0f) {
  const auto now=Get_Registry_Value10();const float scale=Get_Global_Count_As_Float_RV();
  expiry=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(scale*lifetime+0.5f)))+now;
 } else if(lifetime==(-0x1p+0f))expiry=-1;
 auto* owner=static_cast<KeyListOwner_SP*>(list);auto* node=owner->Head->Next;
 for(;node!=owner->Head;node=node->Next) {
  if(!leaf_h::Record_Key_Not_Equal(reinterpret_cast<const leaf_h::RecordKey*>(&node->Key),static_cast<const leaf_h::RecordKey*>(initialized)))break;
 }
 if(node!=owner->Head) {
  node->Weight=weight;node->Expiry=expiry;node->Hash=crc32_bytes_Entry("",0,0);
 } else {
  ObjectKey_SP copy;Copy_Object_Key_Record_Entry(&copy,initialized);
  const auto hash=crc32_bytes_Entry("",0,0);
  auto* head=owner->Head;
  if(owner->Count==0x3ffffffffffffff)reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
  node=static_cast<KeyNode_SP*>(game_stl::Game_New(64));node->Weight=weight;node->Expiry=expiry;node->Hash=hash;
  Copy_Object_Key_Record_Entry(&node->Key,&copy);++owner->Count;auto* prev=head->Prev;
  node->Prev=prev;node->Next=head;head->Prev=node;prev->Next=node;
  Clear_Object_Key_Record(&copy);
 }
 Clear_Object_Key_Record(&key);Apply_Effect_To_Two_Objects_CG(object,unit,nullptr);return true;
}
REIMPL_REPLACE(0x14070be20,leaf::Add_Weighted_Object_Key_SP);

void Create_Object_Link_Line_SP(void* object,std::uint32_t id,std::uint32_t index) {
 auto* mode=*engine::modes::Manager_Field<ModeRegistry_SP*,0x38>();
 auto* target=static_cast<LineUnit_SP*>(collision::Find_Object_By_Id(mode->Registry,id));
 auto* unit=static_cast<LineOwner_SP*>(object)->Unit;if(!unit || !target)return;
 void* scene;
 {
  void* game=*engine::modes::Manager_Field<void*,0x38>();auto** table=*static_cast<void***>(game);
  // signature from call site 0x1403fce71: rcx=game freshly loaded; RAX becomes scene pointer.
  scene=reinterpret_cast<void*(*)(void*)>(table[0x100/8])(game);
 }
 auto* slots=unit->Table;
 float color[4];const float width=*engine::config::Game_Constants_Field<float,0x11f6c>();Copy_Float4(color,engine::config::Game_Constants_Field<float,0x11f5c>());
 const auto offset=*engine::config::Game_Constants_Field<Vec3_SP,0x11f70>();
 Vec3_SP start={unit->Position.X+offset.X,unit->Position.Y+offset.Y,unit->Position.Z+offset.Z};
 Vec3_SP end={target->Position.X+offset.X,target->Position.Y+offset.Y,target->Position.Z+offset.Z};
 void* allocation=reimpl::call<void*>(0x140769c58,std::uint64_t{32});
 auto* record=allocation?static_cast<LineRecord_SP*>(Construct_Line_Holder_OY(allocation,0)):nullptr;
 slots->Slots[index].Record=record;record=slots->Slots[index].Record;
 const char* texture=engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str();
 void* old_scene=record->Scene;
 if(old_scene && old_scene!=scene && record->Model) {
  auto** table=*static_cast<void***>(old_scene);
  // signature from call site 0x1403fcf96: rcx=old scene, rdx=existing model loaded at 0x1403fcf87.
  reinterpret_cast<void(*)(void*,void*)>(table[6])(old_scene,record->Model);
 }
 record->Scene=scene;
 if(Create_Line_SI(record->Line,&start.X,&end.X,texture,color,width,nullptr,1) && (!record->Active || old_scene!=record->Scene)) {
  record->Active=1;void* model=reimpl::call<void*>(0x140769c58,std::uint64_t{0x150});if(model)model=ModelClass_Construct_RO(model);
  void* current=record->Model;
  if(current!=model) {
   // signature from call sites 0x1403fd01d/0x1403fd02f: rcx=model; release/add-ref slots 1/0.
   if(current){auto** table=*static_cast<void***>(current);reinterpret_cast<void(*)(void*)>(table[1])(current);}
   record->Model=model;
   if(model){auto** table=*static_cast<void***>(model);reinterpret_cast<void(*)(void*)>(table[0])(model);}
  }
  engine::graphics::Set_Model_Renderable(record->Model,nullptr);
  engine::graphics::Set_Model_Renderable(record->Model,record->Line);
  auto** table=*static_cast<void***>(record->Scene);
  // signature from call site 0x1403fd053: rcx=scene, rdx=model.
  reinterpret_cast<void(*)(void*,void*)>(table[5])(record->Scene,record->Model);
 }

}
REIMPL_REPLACE(0x1403fce00,leaf::Create_Object_Link_Line_SP);
} // namespace leaf

namespace {
struct Packet_SP {
 std::uint8_t Pad00[0x60];Membership_SP Reference;std::uint8_t Pad68[0x10];std::int32_t Kind;
 std::uint8_t Pad7C[4];std::uint32_t Sequence;std::int32_t Attempts;std::uint8_t Pad88[4];std::uint32_t Timer;
 std::uint32_t Received;std::uint8_t Pad94[4];std::uint64_t Address;
};
static_assert(offsetof(Packet_SP,Reference)==0x60);static_assert(offsetof(Packet_SP,Kind)==0x78);
static_assert(offsetof(Packet_SP,Sequence)==0x80);static_assert(offsetof(Packet_SP,Attempts)==0x84);
static_assert(offsetof(Packet_SP,Timer)==0x8c);static_assert(offsetof(Packet_SP,Received)==0x90);static_assert(offsetof(Packet_SP,Address)==0x98);
struct PacketNode_SP {PacketNode_SP* Next;PacketNode_SP* Prev;Packet_SP* Packet;};
static_assert(sizeof(PacketNode_SP)==24);static_assert(offsetof(PacketNode_SP,Next)==0);static_assert(offsetof(PacketNode_SP,Prev)==8);static_assert(offsetof(PacketNode_SP,Packet)==16);
struct PacketReceiver_SP {
 std::uint64_t Address;void* Socket;PacketNode_SP* Outgoing;std::uint8_t Pad18[0x18];PacketNode_SP* Incoming;std::uint64_t IncomingCount;
 std::uint8_t Pad40[0x20];std::uint32_t State;std::uint32_t LastState;std::uint8_t Pad68[4];std::uint32_t Expected;
 std::uint32_t LastReceive;std::uint8_t Pad74[0x44];std::uint8_t OutgoingLock[40];std::uint8_t IncomingLock[40];
};
static_assert(offsetof(PacketReceiver_SP,Address)==0);static_assert(offsetof(PacketReceiver_SP,Socket)==8);
static_assert(offsetof(PacketReceiver_SP,Outgoing)==0x10);static_assert(offsetof(PacketReceiver_SP,Incoming)==0x30);
static_assert(offsetof(PacketReceiver_SP,IncomingCount)==0x38);static_assert(offsetof(PacketReceiver_SP,State)==0x60);static_assert(offsetof(PacketReceiver_SP,LastState)==0x64);
static_assert(offsetof(PacketReceiver_SP,Expected)==0x6c);static_assert(offsetof(PacketReceiver_SP,LastReceive)==0x70);
static_assert(offsetof(PacketReceiver_SP,OutgoingLock)==0xb8);static_assert(offsetof(PacketReceiver_SP,IncomingLock)==0xe0);
struct MarshalSource_SP {
 void** Vtable;std::uint8_t Pad08[0x41];std::uint8_t FlagA;std::uint8_t Flags;
 std::uint8_t Pad4B[0x45];std::uint8_t FlagB;
};
static_assert(offsetof(MarshalSource_SP,Vtable)==0);static_assert(offsetof(MarshalSource_SP,FlagA)==0x49);static_assert(offsetof(MarshalSource_SP,Flags)==0x4a);static_assert(offsetof(MarshalSource_SP,FlagB)==0x90);
struct MarshalRecord_SP {
 MarshalSource_SP* Source;void* Value;game_stl::Vector<std::uint32_t> Values;std::uint32_t Count;std::uint8_t Pad2C[4];
 void* Other;std::uint8_t FlagA,FlagB;std::uint8_t Pad3A[6];void* Context;std::uint64_t Tail;
};
static_assert(sizeof(MarshalRecord_SP)==80);
static_assert(offsetof(MarshalRecord_SP,Source)==0);static_assert(offsetof(MarshalRecord_SP,Value)==8);static_assert(offsetof(MarshalRecord_SP,Values)==16);
static_assert(offsetof(MarshalRecord_SP,Count)==40);static_assert(offsetof(MarshalRecord_SP,Other)==48);static_assert(offsetof(MarshalRecord_SP,FlagA)==56);static_assert(offsetof(MarshalRecord_SP,FlagB)==57);static_assert(offsetof(MarshalRecord_SP,Context)==64);static_assert(offsetof(MarshalRecord_SP,Tail)==72);
struct MarshalSources_SP {std::uint8_t Pad[0x28];MarshalSource_SP** First;MarshalSource_SP** Last;};
static_assert(offsetof(MarshalSources_SP,First)==0x28);static_assert(offsetof(MarshalSources_SP,Last)==0x30);
struct MarshalOwner_SP {
 std::uint8_t Pad00[0x50];MarshalSources_SP* Sources;std::uint8_t Pad58[0x90];game_stl::Vector<MarshalRecord_SP> Records;
 std::uint8_t Pad100[0xac];std::uint32_t Version;
};
static_assert(offsetof(MarshalOwner_SP,Sources)==0x50);static_assert(offsetof(MarshalOwner_SP,Records)==0xe8);static_assert(offsetof(MarshalOwner_SP,Version)==0x1ac);
struct MarshalState_SP {std::uint8_t Pad[8];std::uint32_t Version;};static_assert(offsetof(MarshalState_SP,Version)==8);
struct MarshalGlobal_SP {std::uint8_t Pad[0x20];game_stl::Vector<std::uint32_t> Values;std::uint8_t Tail[0x80];};
static_assert(sizeof(MarshalGlobal_SP)==184);static_assert(offsetof(MarshalGlobal_SP,Values)==32);
}
namespace leaf {


void Collect_Marshaller_Records_SP(void* object,void* owner) {
 auto* self=static_cast<MarshalState_SP*>(object);auto* source=static_cast<MarshalOwner_SP*>(owner);self->Version=source->Version;
 *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)=0;*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527)=0;*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)=0;
 auto& records=source->Records;auto* begin=records.First;auto* end=records.Last;
 if(end-begin!=0) {for(auto* item=begin;item!=end;++item)Destroy_Marshaller_Record_RD(item);records.Last=begin;}
 auto* global=engine::ai::Selection_Cache_Buffer<game_stl::Vector<MarshalGlobal_SP>>(engine::ai::Selection_Buffer::GoalRecords);
 for(std::int32_t i=0;i<static_cast<std::int32_t>(global->Last-global->First);++i) {
  auto& values=global->First[i].Values;if(values.Last-values.First!=0)values.Last=values.First;
 }
 for(std::int32_t i=0;i<static_cast<std::int32_t>(source->Sources->Last-source->Sources->First);++i) {
  auto* item=source->Sources->First[i];*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)|=item->Flags;
  auto count=[&](){return static_cast<std::int64_t>(foundation::Formation_Member_Count(item));};
  for(std::int32_t j=0;j<static_cast<std::int32_t>(count());++j) {
   void* value=foundation::Formation_Member_At(item,j);
   MarshalRecord_SP record;record.Source=item;
   // signature from call site 0x14072a560: rcx=item, rdx=item's vtable loaded after the direct call.
   reinterpret_cast<void(*)(void*,void*)>(item->Vtable[0])(item,item->Vtable);
   const auto flag_a=item->FlagA,flag_b=item->FlagB;
   record.Value=value;record.Values={nullptr,nullptr,nullptr};record.Count=0;record.Other=nullptr;record.Tail=0;
   void* context=(*engine::ai::Selection_Cache_Buffer<void**>(engine::ai::Selection_Buffer::Contexts))[i];record.Context=context;record.FlagA=flag_a;record.FlagB=flag_b;
   *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)=static_cast<std::uint8_t>(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)!=0 || flag_a!=0);
   *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527)=static_cast<std::uint8_t>(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag527)!=0 || flag_b!=0);
   if(records.Last==records.End) {
    Insert_Owned80_SM(&records,records.Last,&record);
    if(record.Values.First)game_stl::Deallocate_Bytes(record.Values.First,static_cast<std::uint64_t>(record.Values.End-record.Values.First)*4);
   } else {
    auto* dst=records.Last;dst->Source=item;
    // signature from call site 0x14072a5fb: rcx=item, no defined extra registers survive prior retain.
    reinterpret_cast<void(*)(void*)>(item->Vtable[0])(item);
    dst->Value=value;dst->Values={nullptr,nullptr,nullptr};dst->Count=0;dst->Other=nullptr;dst->FlagA=flag_a;dst->FlagB=flag_b;dst->Context=context;dst->Tail=0;++records.Last;
   }
   if(record.Source) {
    // signature from call site 0x14072a69a: rcx=temporary source, release slot 1.
    auto** table=record.Source->Vtable;reinterpret_cast<void(*)(void*)>(table[1])(record.Source);
   }
  }
 }
}
REIMPL_REPLACE(0x14072a3b0,leaf::Collect_Marshaller_Records_SP);
} // namespace leaf

namespace {
struct ParticleEntry_SP { std::int32_t Index; std::uint32_t Pad; };
struct Particle_SP { float Position[3]; std::uint8_t Pad0C[0x30]; std::uint8_t Prefetch; std::uint8_t Pad3D[0x1f]; std::int16_t PhaseLevel; std::uint16_t Pad5E; float Alternate[3]; std::uint32_t Pad6C; };
static_assert(sizeof(Particle_SP)==0x70);
static_assert(offsetof(Particle_SP,Prefetch)==0x3c);
static_assert(offsetof(Particle_SP,PhaseLevel)==0x5c);
static_assert(offsetof(Particle_SP,Alternate)==0x60);
struct ParticleConfig_SP { std::uint8_t P0[0x418]; std::int32_t Kind; std::uint8_t P41C[0x454]; std::int32_t Vertices; std::uint8_t P874[11]; std::uint8_t Alternate; std::uint8_t P880[0x858]; std::int32_t Frames; std::uint8_t P10DC[0x2a]; std::uint8_t Transform; };
static_assert(offsetof(ParticleConfig_SP,Kind)==0x418);
static_assert(offsetof(ParticleConfig_SP,Vertices)==0x870);
static_assert(offsetof(ParticleConfig_SP,Alternate)==0x87f);
static_assert(offsetof(ParticleConfig_SP,Frames)==0x10d8);
static_assert(offsetof(ParticleConfig_SP,Transform)==0x1106);
struct ParticleOwner_SP { std::uint8_t Pad[0x1f0]; void** TransformObject; };
static_assert(offsetof(ParticleOwner_SP,TransformObject)==0x1f0);
struct ParticleSystem_SP { std::uint8_t P0[0xc8]; Particle_SP* Particles; std::uint8_t PD0[0x30]; ParticleOwner_SP* Owner; std::uint8_t P108[0x10]; ParticleConfig_SP* Config; std::uint8_t P120[0x38]; float Matrix[12]; std::uint8_t P188[0x6c]; std::uint32_t Count; std::uint8_t P1F8[0xb0]; ParticleEntry_SP* First; ParticleEntry_SP* Last; };
static_assert(offsetof(ParticleSystem_SP,Particles)==0xc8);
static_assert(offsetof(ParticleSystem_SP,Owner)==0x100);
static_assert(offsetof(ParticleSystem_SP,Config)==0x118);
static_assert(offsetof(ParticleSystem_SP,Matrix)==0x158);
static_assert(offsetof(ParticleSystem_SP,Count)==0x1f4);
static_assert(offsetof(ParticleSystem_SP,First)==0x2a8);
static_assert(offsetof(ParticleSystem_SP,Last)==0x2b0);
struct ParticleRender_SP { std::uint32_t Color; std::int32_t Column,Row; float Corners[4][3]; };
static_assert(sizeof(ParticleRender_SP)==60);
struct ParticleVertex_SP { float Position[3]; std::uint32_t Color; float U,V; };
static_assert(sizeof(ParticleVertex_SP)==24);
struct ParticleStat_SP { float Count; std::uint8_t Pad[44]; };
}
namespace leaf {
void Emit_Particle_Vertices_SP(void* object,void* camera,void* output,std::uint8_t advance) {
 auto* self=static_cast<ParticleSystem_SP*>(object);auto* out=static_cast<ParticleVertex_SP*>(output);
 const auto count=static_cast<std::uint32_t>(self->Last-self->First);
 auto& stat=engine::graphics::Statistics_Field<ParticleStat_SP,40>()[*engine::graphics::Statistics_Field<std::int32_t,0>()].Count;
 stat=static_cast<float>(static_cast<std::int32_t>(count))+stat;
 auto budget=count*static_cast<std::uint32_t>(self->Config->Vertices);
 const auto columns=_mm_cvttss_si32(_mm_sqrt_ss(_mm_set_ss(static_cast<float>(self->Config->Frames))));
 const float scale=1.0f/static_cast<float>(columns);
 const bool encode_direction=self->Config->Kind==11 && Check_Global_Kind_SG(11);
 const bool quad=self->Config->Vertices==4;
 // Freeze a sorted run only in a tracked, unexposed 24-byte CPU mapping.
 // Other callers and unusual vertex formats retain their direct fill.
 namespace gfx=engine::graphics;
 const bool eligible=quad && gfx::effects::active && gfx::rigid::active;
 if (eligible && Stage_Billboards_NR(self,self->First,count,columns,advance!=0,encode_direction,output)) return;
 const bool stage=eligible &&
     gfx::frames::Stage_Quads(output,count,gfx::rigid::fraction,gfx::rigid::epoch);
 for(std::uint32_t i=1;i<=count;++i) {
  auto* array=self->Particles;const auto index=self->First[i-1].Index;auto* particle=array+index;
  if(i<self->Count)Prefetch_If_Enabled_RX(&array[i].Prefetch);
  ParticleRender_SP render;Prepare_Particle_Render_Data_NR(self,index,camera,columns,advance,&render);
  float position[3];
  if(self->Config->Transform) {
   float matrix[12];std::memcpy(matrix,self->Matrix,sizeof(matrix));auto* receiver=self->Owner->TransformObject;
   if(receiver) {
    const float* transform;
    if(quad) {
     // signature from call site 0x140162ebe: rcx receiver, xmm1 matrix[0], xmm2 matrix[11] are defined; rdx/r8 are volatile.
     transform=reinterpret_cast<const float*(*)(void*,float,float)>(reinterpret_cast<void**>(receiver[0])[12])(receiver,matrix[0],matrix[11]);
    } else {
     // signature from call site 0x140163246: rcx receiver and xmm3 matrix[1] are defined; rdx/r8 are unspecified.
     transform=reinterpret_cast<const float*(*)(void*,std::uintptr_t,std::uintptr_t,float)>(reinterpret_cast<void**>(receiver[0])[12])(receiver,0,0,matrix[1]);
    }
    std::memcpy(matrix,transform,sizeof(matrix));
   }
   const float x=particle->Position[0],y=particle->Position[1],z=particle->Position[2];
   position[0]=quad?((y*matrix[1]+x*matrix[0])+z*matrix[2])+matrix[3]:((matrix[0]*x+matrix[1]*y)+matrix[2]*z)+matrix[3];
   position[1]=((x*matrix[4]+y*matrix[5])+z*matrix[6])+matrix[7];
   position[2]=((x*matrix[8]+y*matrix[9])+z*matrix[10])+matrix[11];
  } else std::memcpy(position,self->Config->Alternate?particle->Alternate:particle->Position,sizeof(position));
  // Keep callbacks, sorting and phase updates authoritative. No emitter,
  // camera, particle or history address is sent to the consumer.
  gfx::effects::Quad frozen;
  if (stage) {
      frozen.identity=0;
      frozen.previous=frozen.current={{position[0],position[1],position[2]}};
  }
  if (engine::graphics::effects::active && engine::graphics::rigid::active &&
      !self->Config->Alternate && !self->Config->Transform)
      engine::graphics::rigid::active->Sample_Effect(self,particle,position,stage ? &frozen : nullptr);
  const float u=static_cast<float>(render.Column)*scale,v=static_cast<float>(render.Row)*scale;
  auto color=render.Color;
  if(encode_direction) {auto offset=static_cast<std::int32_t>(self->Particles[index].PhaseLevel)*3;auto* colors=engine::graphics::Particle_Color_Table<std::uint8_t>()+offset;color=(color&0xff000000u)|(static_cast<std::uint32_t>(colors[0])<<16)|(static_cast<std::uint32_t>(colors[1])<<8)|colors[2];}
  const auto vertices=quad?4u:3u;budget-=vertices;if(static_cast<std::int32_t>(budget)<0)return;
  if (stage) {
      frozen.color=color;
      frozen.u=u; frozen.v=v; frozen.scale=scale;
      std::memcpy(frozen.corners,render.Corners,sizeof frozen.corners);
      std::memcpy(out,&frozen,sizeof frozen);
      out+=4;
      continue;
  }
  for(std::uint32_t j=0;j<vertices;++j) {for(int k=0;k<3;++k)out[j].Position[k]=position[k]+render.Corners[j][k];out[j].Color=color;}
  if(quad) {out[0].U=u;out[1].U=u;out[2].U=u+scale;out[3].U=u+scale;out[0].V=v+scale;out[1].V=v;out[2].V=v;out[3].V=v+scale;}
  else {out[0].U=scale* engine::graphics::Particle_Triangle_UVs()[0]+u;out[0].V=v;out[1].U=u+scale;out[2].U=u;out[1].V=v+scale;out[2].V=v+scale;}
  out+=vertices;
 }
}
REIMPL_REPLACE(0x140162c60,leaf::Emit_Particle_Vertices_SP);
}

namespace {
struct CommandComponent_SP { void** Vtable; };
struct CommandRect_SP { std::uint8_t P0[8]; float X,Y; std::uint32_t P10; float Width,Height; };
static_assert(offsetof(CommandRect_SP,X)==8);static_assert(offsetof(CommandRect_SP,Y)==12);static_assert(offsetof(CommandRect_SP,Width)==20);static_assert(offsetof(CommandRect_SP,Height)==24);
struct CommandKind_SP { std::uint8_t P0[0xa8]; std::int32_t Kind; };
static_assert(offsetof(CommandKind_SP,Kind)==0xa8);
struct CommandFlags_SP { std::uint8_t P0[0xc0]; std::uint8_t Flags; };
static_assert(offsetof(CommandFlags_SP,Flags)==0xc0);
struct CommandLayout_SP {
 std::uint8_t P0[0x10];CommandComponent_SP** Items;std::int32_t Count;std::uint32_t P1C;std::uint8_t Grid;std::uint8_t P21[3];float Row,Column;std::uint32_t P2C;CommandComponent_SP* Back;CommandComponent_SP* Front;float MouseX,MouseY;
 std::uint8_t P48[0xf78];void* Camera;std::uint8_t PFC8[0x30];float Width,Height,CellX,CellY;std::uint8_t P1008[0x1130];CommandKind_SP* Kind;std::uint8_t P2140[0x20];CommandFlags_SP* Flags;std::uint8_t P2168[0x531];std::uint8_t RequiresObject;std::uint8_t P269A[6];std::int32_t Hidden;std::uint8_t P26A4[0x54];void* Object;
};
static_assert(offsetof(CommandLayout_SP,Items)==0x10);static_assert(offsetof(CommandLayout_SP,Count)==0x18);static_assert(offsetof(CommandLayout_SP,Grid)==0x20);static_assert(offsetof(CommandLayout_SP,Row)==0x24);static_assert(offsetof(CommandLayout_SP,Column)==0x28);static_assert(offsetof(CommandLayout_SP,Back)==0x30);static_assert(offsetof(CommandLayout_SP,Front)==0x38);static_assert(offsetof(CommandLayout_SP,MouseX)==0x40);static_assert(offsetof(CommandLayout_SP,MouseY)==0x44);static_assert(offsetof(CommandLayout_SP,Camera)==0xfc0);static_assert(offsetof(CommandLayout_SP,Width)==0xff8);static_assert(offsetof(CommandLayout_SP,Height)==0xffc);static_assert(offsetof(CommandLayout_SP,CellX)==0x1000);static_assert(offsetof(CommandLayout_SP,CellY)==0x1004);static_assert(offsetof(CommandLayout_SP,Kind)==0x2138);static_assert(offsetof(CommandLayout_SP,Flags)==0x2160);static_assert(offsetof(CommandLayout_SP,RequiresObject)==0x2699);static_assert(offsetof(CommandLayout_SP,Hidden)==0x26a0);static_assert(offsetof(CommandLayout_SP,Object)==0x26f8);
}
namespace leaf {
void Position_Command_Components_SP(void* object) {
 auto* self=static_cast<CommandLayout_SP*>(object);
 if(self->Count==0 || self->Hidden>0 || !self->Kind || (self->RequiresObject && !self->Object))return;
 if(self->Flags && (self->Flags->Flags&8) && self->Kind->Kind!=0x206 && self->Kind->Kind!=0x5f)return;
 float origin[4];float direction[32];Camera_Pixel_Ray_RY(self->Camera,_mm_cvttss_si32(_mm_set_ss(self->MouseX)),_mm_cvttss_si32(_mm_set_ss(self->MouseY)),origin,direction);
 float dx=8192.0f/static_cast<float>(Read_First_Of_Zeroed_Pair());float dy=6144.0f/static_cast<float>(Read_Second_Of_Zeroed_Pair());
 const float half_width=self->Width/2.0f,negative_half_height=-(self->Height/2.0f);
 // signature from call site 0x140301e57: only rcx is defined since the preceding call.
 auto* rect=reinterpret_cast<CommandRect_SP*(*)(void*)>(self->Front->Vtable[0x260/8])(self->Front);
 const float hw=rect->Width/2.0f,hh=rect->Height/2.0f;
 float position[3]={origin[0]+(hw+dx),origin[1]-(dy*3.0f+hh),0};
 if(position[0]+hw>=half_width)position[0]-=dx*2.0f+rect->Width;
 if(negative_half_height>=position[1]-hh)position[1]+=dy*3.0f+rect->Height;
 const float anchor=position[0];
 Snap_Position_To_Cell_CO(self,position,rect->Width,rect->Height);
 float screen[2]={0,0};
 auto project=[&](){Project_World_Point_BW(self->Camera,position,&screen[0],&screen[1],nullptr);screen[0]*=static_cast<float>(Read_First_Of_Zeroed_Pair());screen[1]*=static_cast<float>(Read_Second_Of_Zeroed_Pair());};
 project();Set_Component_Position_OQ(self->Front,screen,nullptr,1);Set_Component_Position_OQ(self->Back,screen,nullptr,1);
 // signature from call sites 0x140301fb9 and 0x140301fc3: rcx component; other registers are volatile.
 reinterpret_cast<void(*)(void*)>(self->Front->Vtable[13])(self->Front);reinterpret_cast<void(*)(void*)>(self->Back->Vtable[13])(self->Back);
 const float left=(rect->X-hw)+self->CellX*2.0f;float y=(hh+rect->Y)-self->CellY*2.0f;
 if(self->Grid) {
  const float half_column=self->Column/2.0f,half_row=self->Row/2.0f;
  for(std::int32_t i=0;i<self->Count-2;++i) {
   auto* item=self->Items[i];
   // signature from call site 0x14030204e: rcx item only.
   void* data=reinterpret_cast<void*(*)(void*)>(item->Vtable[0x260/8])(item);
   const auto slot=reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x14034c770)(item,1);
   if(slot!=-1) {
    const auto row=slot/6;position[0]=static_cast<float>(slot-row*6)*self->Column+(left+half_column);position[1]=(y-half_row)-static_cast<float>(row)*self->Row;position[2]=0;
    if(Value_At_Least_52_RV(self,data))position[0]+=half_column;
    if(Value_At_Least_52_SG(self,data))position[1]-=half_row;
    project();Set_Component_Position_OQ(item,screen,nullptr,1);
    // signature from call site 0x14030215e: rcx item only.
    reinterpret_cast<void(*)(void*)>(item->Vtable[13])(item);
   }
  }
 } else {
  for(std::int32_t i=0;i<self->Count-2;++i) {
   auto* item=self->Items[i];
   // signature from call site 0x1403021b0: rcx item and dl=1.
   void* data=reinterpret_cast<void*(*)(void*,std::uint8_t)>(item->Vtable[0x270/8])(item,1);
   const float half=Scaled_Command_Image_Height(self,data)/2.0f;y-=half;position[1]=y;
   // signature from call site 0x1403021de: rcx item, rdx freshly loaded vtable.
   const bool aligned=reinterpret_cast<bool(*)(void*,void*)>(item->Vtable[0x198/8])(item,item->Vtable);
   position[0]=aligned?(anchor-hw)+self->CellX*2.0f:anchor;
   const float height=Scaled_Command_Image_Height(self,data);const float width=leaf::Count_Times_Scale_Fraction(self,data);position[2]=0;
   const float xround=std::floor((position[0]-width/2.0f)/self->CellX+0.5f);
   position[0]=(xround-0.5f)*self->CellX+width/2.0f;
   const float yround=std::floor((height/2.0f+position[1])/self->CellY+0.5f);
   position[1]=(yround-0.5f)*self->CellY-height/2.0f;
   project();Set_Component_Position_OQ(item,screen,nullptr,1);y-=self->CellY*2.0f+half;
   // signature from call site 0x14030232c: rcx item, no extra defined argument positions.
   reinterpret_cast<void(*)(void*)>(item->Vtable[13])(item);
  }
 }
}
REIMPL_REPLACE(0x140301d00,leaf::Position_Command_Components_SP);
}

namespace {
struct CameraKey_SP { float Position[3]; std::uint32_t Zero[6]; std::int32_t Time,Type,IdA,IdB; std::uint32_t Reserved; float Weight; std::uint32_t Tail[4]; std::int32_t Duration; std::uint8_t Flags[3],Padding; };
static_assert(sizeof(CameraKey_SP)==84);static_assert(offsetof(CameraKey_SP,Position)==0);static_assert(offsetof(CameraKey_SP,Zero)==12);static_assert(offsetof(CameraKey_SP,Time)==0x24);static_assert(offsetof(CameraKey_SP,Type)==0x28);static_assert(offsetof(CameraKey_SP,IdA)==0x2c);static_assert(offsetof(CameraKey_SP,IdB)==0x30);static_assert(offsetof(CameraKey_SP,Reserved)==0x34);static_assert(offsetof(CameraKey_SP,Weight)==0x38);static_assert(offsetof(CameraKey_SP,Tail)==0x3c);static_assert(offsetof(CameraKey_SP,Duration)==0x4c);static_assert(offsetof(CameraKey_SP,Flags)==0x50);
struct CameraTrack_SP { void* Vtable;CameraKey_SP* Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(sizeof(CameraTrack_SP)==24);static_assert(offsetof(CameraTrack_SP,Data)==8);static_assert(offsetof(CameraTrack_SP,Count)==0x10);static_assert(offsetof(CameraTrack_SP,Capacity)==0x14);
struct CameraTransition_SP { CameraTrack_SP Position,Rotation;std::uint8_t P30[0x60];float ResolvedRotation[3],ResolvedPosition[3],CachedRotation[3],CachedPosition[3];std::uint8_t PC0[0x94];std::uint32_t State;std::uint8_t P158[8];void** Camera; };
static_assert(offsetof(CameraTransition_SP,Position)==0);static_assert(offsetof(CameraTransition_SP,Rotation)==0x18);static_assert(offsetof(CameraTransition_SP,ResolvedRotation)==0x90);static_assert(offsetof(CameraTransition_SP,ResolvedPosition)==0x9c);static_assert(offsetof(CameraTransition_SP,CachedRotation)==0xa8);static_assert(offsetof(CameraTransition_SP,CachedPosition)==0xb4);static_assert(offsetof(CameraTransition_SP,State)==0x154);static_assert(offsetof(CameraTransition_SP,Camera)==0x160);
struct TransitionType_SP { std::uint8_t Pad[0x4e4];float Scale; };static_assert(offsetof(TransitionType_SP,Scale)==0x4e4);
struct TransitionUnit_SP { std::uint8_t P0[0x28];void* BoundsVtable;std::uint8_t P30[0x48];float Position[3];std::uint8_t P84[0x214];TransitionType_SP* Type; };
static_assert(offsetof(TransitionUnit_SP,BoundsVtable)==0x28);static_assert(offsetof(TransitionUnit_SP,Position)==0x78);static_assert(offsetof(TransitionUnit_SP,Type)==0x298);
struct TransitionBounds_SP { std::uint8_t Pad[12];float Extents[3]; };static_assert(offsetof(TransitionBounds_SP,Extents)==12);
struct TransitionCamera_SP { std::uint8_t P0[0x18];float Position[3];std::uint8_t P24[0xb0];float X;std::uint8_t PD8[12];float Y;std::uint8_t PE8[12];float Z; };
static_assert(offsetof(TransitionCamera_SP,Position)==0x18);static_assert(offsetof(TransitionCamera_SP,X)==0xd4);static_assert(offsetof(TransitionCamera_SP,Y)==0xe4);static_assert(offsetof(TransitionCamera_SP,Z)==0xf4);
}
namespace leaf {
void Set_Camera_Transition_Keys_SP(void* object,void* unit,void* origin_unit,const float* destination,float* out_camera) {
 auto* self=static_cast<CameraTransition_SP*>(object);auto* target=static_cast<TransitionUnit_SP*>(unit);auto* origin=static_cast<TransitionUnit_SP*>(origin_unit);
 const float ox=origin->Position[0],oy=origin->Position[1],oz=origin->Position[2];
 // signature from call site 0x1404a0b98: rcx embedded bounds, incoming rdx unit/r8 origin/r9 destination remain defined.
 auto* bounds=reinterpret_cast<TransitionBounds_SP*(*)(void*,void*,void*,const float*)>(reinterpret_cast<void**>(target->BoundsVtable)[1])(&target->BoundsVtable,unit,origin_unit,destination);
 const float scale=target->Type->Scale;
 // signature from call site 0x1404a0bb7: rcx camera and rdx freshly loaded vtable.
 auto* camera=reinterpret_cast<TransitionCamera_SP*(*)(void*,void*)>(reinterpret_cast<void**>(self->Camera[0])[0x1e8/8])(self->Camera,self->Camera[0]);
 const float camera_position[3]={camera->Position[0],camera->Position[1],camera->Position[2]};out_camera[0]=camera->X;out_camera[1]=camera->Y;out_camera[2]=camera->Z;
 const float bx=bounds->Extents[0]*scale,by=bounds->Extents[1]*scale,bz=bounds->Extents[2]*scale;
 const float radius=foundation::Square_Root((by*by+bx*bx)+bz*bz);
 auto clear=[](CameraTrack_SP& track){if(track.Data){if(track.Capacity&0x80000000u){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,track.Data);}else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(track.Data,0);track.Capacity&=0x80000000u;track.Data=nullptr;track.Count=0;}};
 clear(self->Rotation);clear(self->Position);
 float x=destination[0]-ox,y=destination[1]-oy,z=destination[2]-oz;
 float length=foundation::Square_Root((y*y+x*x)+z*z);
 if(length>0){const float inv=1.0f/length;x*=inv;y*=inv;z*=inv;}
 const float angle=((3.1415927410125732f*2.0f)/360.0f)*22.5f;
 std::uint32_t bits;std::memcpy(&bits,&angle,4);const bool trig=(bits&0x7f800000u)>0x1d000000;
 const float cosine=trig?foundation::Cosine(angle):1.0f;
 const float sine=trig?foundation::Sine(angle):angle;
 const float twice=radius*2.0f;
 const float px=(x*cosine-y*sine)*twice+destination[0],py=(x*sine+y*cosine)*twice+destination[1],pz=(z*twice+destination[2])-radius*0.5f;
 CameraKey_SP position{};position.Position[0]=px;position.Position[1]=py;position.Position[2]=pz;position.Type=1;position.IdA=-1;position.IdB=-1;position.Weight=0.5f;position.Duration=300;
 CameraKey_SP rotation{};rotation.Position[0]=ox;rotation.Position[1]=oy;rotation.Position[2]=oz;rotation.Type=2;rotation.IdA=-1;rotation.IdB=-1;rotation.Weight=0.5f;rotation.Duration=300;
 auto insert=[&](CameraTrack_SP& track,const CameraKey_SP& key,bool is_position){
  if(track.Count==0){Append_State_Key_QL(&track,&key);float* resolved=is_position?self->ResolvedPosition:self->ResolvedRotation;resolved[0]=0;resolved[1]=0;resolved[2]=0;if(track.Count>0 && track.Data)Resolve_Object_Location_SK(self,track.Data,resolved,is_position);std::memcpy(is_position?self->CachedPosition:self->CachedRotation,resolved,12);if(!is_position && *engine::camera::Motion_Field<std::int32_t,0x37c>()!=4){float value[3]={resolved[0],resolved[1],resolved[2]};Reset_Rotation_Segments_KS(self,value);}}
  else {std::int32_t i=0;while(i<track.Count && track.Data[i].Time<=key.Time)++i;if(i<track.Count)Insert_State_Key_QL(&track,&key,i);else Append_State_Key_QL(&track,&key);if(is_position)Recompute_Position_Tangents_CG(self);else Recompute_Rotation_Tangents_CG(self);}
 };
 insert(self->Position,position,true);insert(self->Rotation,rotation,false);
 x=px-ox;y=py-oy;z=pz-oz;length=foundation::Square_Root((x*x+y*y)+z*z);
 const float norm=foundation::Square_Root((x*x+y*y)+z*z);if(norm>0){const float inv=1.0f/norm;x*=inv;y*=inv;z*=inv;}length+=100.0f;
 position=rotation;position.Position[0]=x*length+ox;position.Position[1]=y*length+oy;position.Position[2]=z*length+oz;position.Time=0x86;insert(self->Position,position,true);
 position=rotation;std::memcpy(position.Position,out_camera,12);position.Time=0x87;rotation.Time=0x87;insert(self->Position,position,true);
 std::memcpy(rotation.Position,camera_position,12);insert(self->Rotation,rotation,false);self->State=0;
}
REIMPL_REPLACE(0x1404a0b00,leaf::Set_Camera_Transition_Keys_SP);
}
