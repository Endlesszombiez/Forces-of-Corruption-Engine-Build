#include "game/modes/land_pathfinder.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/property_lists.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/camera/ranking_storage.hpp"
#include "game/net/broadcaster.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ai/the_ai.hpp"
#include "game/render/trade_routes.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/io/story_log.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/audio/sound_manager_storage.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/transform_state.hpp"
#include "game/net/upnp_discovery.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/net/packet_sender.hpp"
// Original names unknown except the RTTI classes named below.
#include "core/hook.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/statics/msvc_stl.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// MSVC tree links, as used by 0x14006c2e0 and 0x140476ae0.
struct Tree_Node_ADD {
    Tree_Node_ADD* Left;
    Tree_Node_ADD* Parent;
    Tree_Node_ADD* Right;
    std::uint8_t Color;
    std::uint8_t Nil;
};
static_assert(offsetof(Tree_Node_ADD, Left)==0);
static_assert(offsetof(Tree_Node_ADD, Parent)==8);
static_assert(offsetof(Tree_Node_ADD, Right)==0x10);
static_assert(offsetof(Tree_Node_ADD, Color)==0x18);
static_assert(offsetof(Tree_Node_ADD, Nil)==0x19);
struct Tree_ADD { Tree_Node_ADD* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_ADD, Head)==0);
static_assert(offsetof(Tree_ADD, Size)==8);
// Destructors explicitly walk right subtrees, then the left spine.
void Destroy_Tree_ADD(Tree_ADD* tree) {
    auto* node=tree->Head->Parent;
    while(!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(tree,tree,node->Right);
        auto* old=node; node=node->Left;
        game_stl::Game_Delete(old,0x30);
    }
    game_stl::Game_Delete(tree->Head,0x30);
}
// Signature from call site 0x1407f3d52 / 0x1407eb943: only rcx is
// defined; slot 1 releases a smart-pointer reference and its result is unused.
void Release_ADD(void* object) {
    if(object) (*reinterpret_cast<void(***)(void*)>(object))[1](object);
}
// Records are only passed to recovered destructors; their exact strides
// come from the pointer increments in the original static destructors.
struct Record64_ADD { std::uint8_t Storage[0x40]; };
struct Record72_ADD { std::uint8_t Storage[0x48]; };
struct Record184_ADD { std::uint8_t Storage[0xb8]; };
static_assert(sizeof(Record64_ADD)==0x40);
static_assert(sizeof(Record72_ADD)==0x48);
static_assert(sizeof(Record184_ADD)==0xb8);
// DynamicVectorClass<WeatherSFXEventClass>, RTTI 0x14085dbf0.
struct Weather_Vector_ADD {
    void* Vtable; void* Data; std::uint32_t Count; std::uint32_t Capacity_Flags;
};
static_assert(sizeof(Weather_Vector_ADD)==0x18);
static_assert(offsetof(Weather_Vector_ADD,Vtable)==0);
static_assert(offsetof(Weather_Vector_ADD,Data)==8);
static_assert(offsetof(Weather_Vector_ADD,Count)==0x10);
static_assert(offsetof(Weather_Vector_ADD,Capacity_Flags)==0x14);
void Destroy_Weather_Array_ADD(Weather_Vector_ADD* end) {
    for(unsigned i=0;i<5;++i) {
        auto* v=--end;
        reimpl::use_original_vtable(v,0x14085dbf0);
        if(v->Data) {
            if(v->Capacity_Flags & 0x80000000u) {
                auto* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); // GetProcessHeap
                (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v->Data); // HeapFree
            } else game_stl::Game_Delete(v->Data,0); // size ignored by delete
            v->Capacity_Flags &= 0x80000000u;
            v->Data=nullptr; v->Count=0;
        }
    }
}
struct Vec3_ADD { float X,Y,Z; };
static_assert(sizeof(Vec3_ADD)==12);
struct Cable_Point_ADD { std::uint8_t Storage[60]; };
static_assert(sizeof(Cable_Point_ADD)==60);
struct Cable_Settings_ADD {
    std::uint8_t Pad[0x38];
    game_stl::Vector<Cable_Point_ADD> Points;
};
static_assert(offsetof(Cable_Settings_ADD,Points)==0x38);
struct Cable_ADD {
    std::uint8_t Pad[0xc8]; Cable_Settings_ADD Settings;
    std::uint8_t Pad118[0x254-0x118]; std::uint8_t Move_Intermediate;
};
static_assert(offsetof(Cable_ADD,Settings)==0xc8);
static_assert(offsetof(Cable_ADD,Move_Intermediate)==0x254);
// Global state records: offsets are the original RIP targets relative to
// each record's first field.
struct Vtable_ADD { void* Vtable; };
static_assert(offsetof(Vtable_ADD,Vtable)==0);
struct Log_Item_ADD {
    void* Vtable; std::uint32_t Count; std::uint8_t Pad0c[0x5c];
    game_stl::Vector<game_stl::String> Strings; game_stl::String Text;
};
static_assert(offsetof(Log_Item_ADD,Vtable)==0);
static_assert(offsetof(Log_Item_ADD,Count)==8);
static_assert(offsetof(Log_Item_ADD,Strings)==0x68);
static_assert(offsetof(Log_Item_ADD,Text)==0x80);
struct Wide_Record_Tree_ADD {
    std::uint8_t Active; std::uint8_t Pad1[3]; std::uint32_t Count;
    std::uint64_t Values[3]; Tree_ADD Tree;
};
static_assert(offsetof(Wide_Record_Tree_ADD,Active)==0);
static_assert(offsetof(Wide_Record_Tree_ADD,Count)==4);
static_assert(offsetof(Wide_Record_Tree_ADD,Values)==8);
static_assert(offsetof(Wide_Record_Tree_ADD,Tree)==0x20);
struct Module_ADD { void* Handle; void* Procedure; };
static_assert(offsetof(Module_ADD,Handle)==0);
static_assert(offsetof(Module_ADD,Procedure)==8);
struct Text_Array_ADD { void* Data; std::uint32_t Count; };
static_assert(offsetof(Text_Array_ADD,Data)==0);
static_assert(offsetof(Text_Array_ADD,Count)==8);
struct Reset_State_ADD {
    std::uint32_t Count; std::uint8_t Pad4[4]; std::uint64_t Value; std::uint16_t Flags;
};
static_assert(offsetof(Reset_State_ADD,Count)==0);
static_assert(offsetof(Reset_State_ADD,Value)==8);
static_assert(offsetof(Reset_State_ADD,Flags)==0x10);
struct TLS_ADD { std::uint8_t Pad[0x38]; game_stl::String Text; };
static_assert(offsetof(TLS_ADD,Text)==0x38);
} // namespace

namespace leaf {
// Rule 15: static destructors below return only residual rax, never a
// deliberate return value. This includes the tiny vtable reset destructors.
void Move_Cable_Endpoints_ADD(void* self,const float* first,const float* last) {
    if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>()
       && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    auto* c=static_cast<Cable_ADD*>(self);
    const auto count=static_cast<std::uint32_t>(c->Settings.Points.Last-c->Settings.Points.First);
    if(count<2) return;
    const auto end=count-1;
    if(!c->Move_Intermediate) {
        Vec3_ADD value{first[0],first[1],first[2]};
        Set_Cable_Node_ACI(&c->Settings,0,&value.X,0);
        value={last[0],last[1],last[2]};
        Set_Cable_Node_ACI(&c->Settings,end,&value.X,0);
        return;
    }
    Vec3_ADD old_first,old_last;
    Get_Cable_Point_Position_ACH(&c->Settings,0,&old_first,0);
    Get_Cable_Point_Position_ACH(&c->Settings,end,&old_last,0);
    const float step=1.0f/static_cast<float>(static_cast<std::uint64_t>(end)); // 0x1407ffaf8 = 1.0
    for(std::uint32_t i=0;i<count;++i) {
        // Capture these before the getter, as in 0x1407e1120..0x1407e11a5.
        const Vec3_ADD delta{old_last.X-old_first.X,old_last.Y-old_first.Y,old_last.Z-old_first.Z};
        const Vec3_ADD a{first[0],first[1],first[2]}, b{last[0],last[1],last[2]};
        const float t=static_cast<float>(static_cast<std::uint64_t>(i))*step;
        Vec3_ADD value;
        Get_Cable_Point_Position_ACH(&c->Settings,i,&value,0);
        value.X=value.X+(((b.X-a.X)*t+a.X)-(delta.X*t+old_first.X));
        value.Y=value.Y+(((b.Y-a.Y)*t+a.Y)-(delta.Y*t+old_first.Y));
        value.Z=value.Z+(((b.Z-a.Z)*t+a.Z)-(delta.Z*t+old_first.Z));
        const Vec3_ADD output=value;
        Set_Cable_Node_ACI(&c->Settings,i,&output.X,0);
    }
}
REIMPL_REPLACE(0x1407e0f80,leaf::Move_Cable_Endpoints_ADD);

void Destroy_Weather_Globals_ADD() {
    audio::Shutdown_Weather_Audio();
}
REIMPL_REPLACE(0x1407ef6d0,leaf::Destroy_Weather_Globals_ADD);

void Destroy_TLS_String_ADD() {
    auto** blocks=reinterpret_cast<TLS_ADD**>(__readgsqword(0x58));
    game_stl::Tidy(&blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Text);
}
REIMPL_REPLACE(0x1407ed000,leaf::Destroy_TLS_String_ADD);

void Destroy_Global_Strings11_ADD() {
    auto* end=reimpl::at<game_stl::String>(0x140a14450);
    for(unsigned i=0;i<11;++i) game_stl::Tidy(--end);
}
REIMPL_REPLACE(0x1407ecc50,leaf::Destroy_Global_Strings11_ADD);



void Destroy_Global_Four_Vector_Records_ADD() {
    auto* v=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Record184_ADD>>(engine::ai::Selection_Buffer::GoalRecords);
    if(!v->First) return;
    auto* last=v->Last;
    for(auto* it=v->First;it!=last;++it) { Destroy_Four_Vectors_KT(it); }
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x1407f8fb0,leaf::Destroy_Global_Four_Vector_Records_ADD);

void Destroy_Global_Name_Map_Records_ADD() { engine::ai::Shutdown_Player_Hint_Maps(); }
REIMPL_REPLACE(0x1407f3980,leaf::Destroy_Global_Name_Map_Records_ADD);

void Destroy_Global_Reference_Vector_ADD() {
    auto* v=reimpl::at<game_stl::Vector<void*>>(0x140b31b40);
    if(!v->First) return;
    auto* last=v->Last;
    for(auto* it=v->First;it!=last;++it) { Release_ADD(*it); }
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x1407f3d20,leaf::Destroy_Global_Reference_Vector_ADD);

void Destroy_Global_Three_Vector_Records_ADD() {
    auto* v=reimpl::at<game_stl::Vector<Record72_ADD>>(0x140a705c8);
    if(!v->First) return;
    Destroy_Three_Vector_Range_KO(v->First,v->Last);
    game_stl::Free_Storage(v);
}
REIMPL_REPLACE(0x1407ebeb0,leaf::Destroy_Global_Three_Vector_Records_ADD);

void Destroy_Global_String_Vector_ADD() {
    engine::lua::Destroy_Search_Directories();
}
REIMPL_REPLACE(0x1407edd90,leaf::Destroy_Global_String_Vector_ADD);

void Destroy_Global_Word_Vector_ADD() {
    engine::graphics::Clear_Terrain_Water_Index_Scratch();
}

void Destroy_Global_Tree_A61cc0_ADD() {
    Destroy_Tree_ADD(reimpl::at<Tree_ADD>(0x140a61cc0));
}
REIMPL_REPLACE(0x1407e8030,leaf::Destroy_Global_Tree_A61cc0_ADD);

void Destroy_Global_Tree_B311f8_ADD() {
    engine::story::Destroy_Dialog_Cache();
}
REIMPL_REPLACE(0x1407f2740,leaf::Destroy_Global_Tree_B311f8_ADD);

void Destroy_Global_Named_Tree_A29f50_ADD() {
    engine::graphics::Shutdown_Trade_Line_Database();
}
REIMPL_REPLACE(0x1407f1b40,leaf::Destroy_Global_Named_Tree_A29f50_ADD);

void Destroy_Global_Wide_String_ADD() {
    game_stl::Tidy(&engine::saves::Pending_Title());
}
REIMPL_REPLACE(0x1407e9ba0,leaf::Destroy_Global_Wide_String_ADD);

void Destroy_Display_Globals_ADD() {
    audio::Destroy_Primary_Audio_Constants();
}
REIMPL_REPLACE(0x1407f14b0,leaf::Destroy_Display_Globals_ADD);

void Destroy_Broadcaster_Globals_ADD() {engine::net::Release_Broadcaster();}

REIMPL_REPLACE(0x1407efab0,leaf::Destroy_Broadcaster_Globals_ADD);

// Native implementation in game/net/nat_utility.cpp.


// Native primary ownership is implemented in audio/sfx_manager.cpp.

void Destroy_Global_List_And_Buckets_ADD() {
    // The original frees Last-First bytes, then clears all three pointers.
    auto* v=reimpl::at<game_stl::Vector<void*>>(0x140b0a038);
    game_stl::Deallocate_Bytes(v->First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(v->Last)-reinterpret_cast<std::uintptr_t>(v->First)) & ~std::uint64_t{7});
    auto* list=reimpl::at<game_stl::List>(0x140b0a028);
    auto* head=list->Head;
    v->First=nullptr; v->Last=nullptr; v->End=nullptr;
    foundation::Free_String_List38(list,head);
    game_stl::Game_Delete(list->Head,0x38);
}
REIMPL_REPLACE(0x1407ee240,leaf::Destroy_Global_List_And_Buckets_ADD);

void Destroy_Global_Hash_And_Buckets_ADD() {
    engine::camera::Shutdown_Camera_Ranking();
}
REIMPL_REPLACE(0x1407f4d60,leaf::Destroy_Global_Hash_And_Buckets_ADD);

void Destroy_Global_Reference_List_And_Buckets_ADD() {engine::ai::Shutdown_Global_Contrast();}
REIMPL_REPLACE(0x1407f5bc0,leaf::Destroy_Global_Reference_List_And_Buckets_ADD);

void Destroy_Clearable_Named_Tree_ADD() {engine::resources::Shutdown_Movies();}
REIMPL_REPLACE(0x1407f2940,leaf::Destroy_Clearable_Named_Tree_ADD);

void Destroy_Clearable_Record_Tree_ADD() {
    audio::Shutdown_Animation_Database();
}
REIMPL_REPLACE(0x1407f2340,leaf::Destroy_Clearable_Record_Tree_ADD);

void Destroy_Log_Window_Globals_ADD() {engine::story_log::Shutdown();}
REIMPL_REPLACE(0x1407f50d0,leaf::Destroy_Log_Window_Globals_ADD);

void Destroy_Interpolator_Pair_ADD() {
    engine::camera::Destroy_Tactical_Settings(engine::camera::Tactical_Kind::Land);
}
REIMPL_REPLACE(0x1407f27b0,leaf::Destroy_Interpolator_Pair_ADD);



void Destroy_Global_Text_Record_Array_ADD() {
    engine::maps::Shutdown();
}
REIMPL_REPLACE(0x1407f2540,leaf::Destroy_Global_Text_Record_Array_ADD);

void Unload_Library_And_Destroy_Vector_ADD() {
    auto* library=reimpl::at<Module_ADD>(0x140a61a70);
    if(library->Handle) {
        (*reimpl::at<std::int32_t(*)(void*)>(reimpl::Import::KERNEL32_FreeLibrary))(library->Handle); // FreeLibrary
        library->Handle=nullptr; library->Procedure=nullptr;
    }
    engine::saves::Finalize_Metadata_After_Module_Release();
}
REIMPL_REPLACE(0x1407e7150,leaf::Unload_Library_And_Destroy_Vector_ADD);

void Destroy_Global_Pointer_Table_ADD() {
    auto** object=reimpl::at<void*>(0x140b3a480);
    reimpl::original<void(*)(void*)>(0x1406b5fb0)(object);
    void* head=*object;
    *object=nullptr;
    game_stl::Game_Delete(head,0x10);
}
REIMPL_REPLACE(0x1407f8b30,leaf::Destroy_Global_Pointer_Table_ADD);

void Reset_Global_State_ADD() {
    auto* state=audio::SFX_Conversation_Field<Reset_State_ADD,0x0>();
    state->Flags=0; state->Count=0; state->Value=0;
    *reinterpret_cast<std::int32_t*>(&audio::SFX_Conversation_Phase())=-1;
}
REIMPL_REPLACE(0x1407ef580,leaf::Reset_Global_State_ADD);


void Destroy_Land_Position_Finder_Singleton_ADD() {
    engine::modes::Restore_Land_Position_Holder();
}
REIMPL_REPLACE(0x1407e6930,leaf::Destroy_Land_Position_Finder_Singleton_ADD);

void Destroy_Debug_Window_Manager_Singleton_ADD() {
    engine::application::Reset_Debug_Window_Holder();
}
REIMPL_REPLACE(0x1407e6bb0,leaf::Destroy_Debug_Window_Manager_Singleton_ADD);

void Destroy_AI_Singleton_ADD() {
    engine::ai::Reset_The_AI_Holder();
}
REIMPL_REPLACE(0x1407eed80,leaf::Destroy_AI_Singleton_ADD);

void Destroy_Space_Path_Finder_Singleton_ADD() {
    engine::pathfinding::Restore_Space_Pathfinder_Holder_Table();
}
REIMPL_REPLACE(0x1407f0780,leaf::Destroy_Space_Path_Finder_Singleton_ADD);

void Destroy_Global_Ref_Count_Base_ADD() {
    reimpl::use_original_vtable(reimpl::at<Vtable_ADD>(0x140b38b38),0x1407ff8b8);
}
REIMPL_REPLACE(0x1407f4d10,leaf::Destroy_Global_Ref_Count_Base_ADD);

void Destroy_Instantiation_Marshaller_A_ADD() {
    engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Production);
}
REIMPL_REPLACE(0x1407f9370,leaf::Destroy_Instantiation_Marshaller_A_ADD);

void Destroy_Instantiation_Marshaller_B_ADD() {
    engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::TerrainType);
}
REIMPL_REPLACE(0x1407f93c0,leaf::Destroy_Instantiation_Marshaller_B_ADD);

} // namespace leaf
