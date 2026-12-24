#include "game/modes/land_pathfinder.hpp"
#include "game/players/registry_access.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/property_lists.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/preview_lists.hpp"
#include "game/ui/cycle_log.hpp"
#include "game/modes/resources.hpp"
#include "game/players/player_colors.hpp"
#include "game/render/weather.hpp"
#include "game/render/lightning.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/audio/speech_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/foundation/database_byte.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/story/name_registry.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/signals/singleton.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Group adc: original names unknown; static cleanup and cable animation.
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_adc/leaf_api_adc.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include <intrin.h>
#include <windows.h>
#include <cstddef>
#include <cstdint>

namespace {
// Layouts from the cleanup loops: vector-bearing 40-byte records and 48-byte names.
struct Vector_Record_ADC { game_stl::Vector<void*> Values; std::uint8_t Unknown18[0x10]; };
static_assert(sizeof(Vector_Record_ADC)==0x28);
static_assert(offsetof(Vector_Record_ADC,Values)==0);
using Name_Record_ADC=engine::ui::Cycle_Log_Line;
static_assert(sizeof(Name_Record_ADC)==0x30);
static_assert(offsetof(Name_Record_ADC,Text)==0);
static_assert(offsetof(Name_Record_ADC,Color)==0x20);
struct Record16_ADC { std::uint64_t Words[2]; };
static_assert(sizeof(Record16_ADC)==0x10);
struct Record260_ADC { std::uint8_t Unknown[0x104]; };
static_assert(sizeof(Record260_ADC)==0x104);
struct Record80_ADC { std::uint8_t Unknown[0x50]; };
static_assert(sizeof(Record80_ADC)==0x50);
// MSVC tree links; nil byte +0x19 and optional payload +0x28.
struct Tree_Node_ADC { Tree_Node_ADC* Left; Tree_Node_ADC* Parent; Tree_Node_ADC* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Unknown1a[6]; std::uint64_t Key; void* Value; };
static_assert(offsetof(Tree_Node_ADC,Left)==0);
static_assert(offsetof(Tree_Node_ADC,Parent)==8);
static_assert(offsetof(Tree_Node_ADC,Right)==0x10);
static_assert(offsetof(Tree_Node_ADC,Nil)==0x19);
static_assert(offsetof(Tree_Node_ADC,Value)==0x28);
struct Tree_ADC { Tree_Node_ADC* Head; std::uint64_t Size; };
static_assert(offsetof(Tree_ADC,Head)==0);
static_assert(offsetof(Tree_ADC,Size)==8);
struct List_Node_ADC { List_Node_ADC* Next; List_Node_ADC* Prev; std::uint64_t Value; };
static_assert(sizeof(List_Node_ADC)==0x18);
static_assert(offsetof(List_Node_ADC,Next)==0);
static_assert(offsetof(List_Node_ADC,Prev)==8);
// Release interfaces are subobjects at the offsets explicitly formed by the callers.
struct Release18_ADC { std::uint8_t Unknown[0x18]; void** ReleaseTable; };
static_assert(offsetof(Release18_ADC,ReleaseTable)==0x18);
struct Release48_ADC { std::uint8_t Unknown[0x48]; void** ReleaseTable; };
static_assert(offsetof(Release48_ADC,ReleaseTable)==0x48);
// DynamicVector and additional allocation used by the RAM-file cache destructor.
struct Cache_ADC { void* Vtable; void** Entries; std::int32_t Count; std::uint32_t Flags; void* Allocation; };
static_assert(offsetof(Cache_ADC,Entries)==8);
static_assert(offsetof(Cache_ADC,Count)==0x10);
static_assert(offsetof(Cache_ADC,Flags)==0x14);
static_assert(offsetof(Cache_ADC,Allocation)==0x18);
// Cable owner: embedded cable +0xc8, its 60-byte node vector +0x100, speed +0x24c.
struct Cable_Owner_ADC {
    std::uint8_t Unknown00[0xc8];
    std::uint8_t Cable[0x38];
    std::uint8_t* NodesFirst;
    std::uint8_t* NodesLast;
    std::uint8_t Unknown110[0x108];
    float Minimum[3];
    float Maximum[3];
    float Width;
    float Height;
    std::uint8_t Unknown238[0x14];
    float RotationSpeed;
    std::uint8_t Unknown250[0x120];
    float Elapsed;
};
static_assert(offsetof(Cable_Owner_ADC,Cable)==0xc8);
static_assert(offsetof(Cable_Owner_ADC,NodesFirst)==0x100);
static_assert(offsetof(Cable_Owner_ADC,NodesLast)==0x108);
static_assert(offsetof(Cable_Owner_ADC,Minimum)==0x218);
static_assert(offsetof(Cable_Owner_ADC,Maximum)==0x224);
static_assert(offsetof(Cable_Owner_ADC,Width)==0x230);
static_assert(offsetof(Cable_Owner_ADC,Height)==0x234);
static_assert(offsetof(Cable_Owner_ADC,RotationSpeed)==0x24c);
static_assert(offsetof(Cable_Owner_ADC,Elapsed)==0x370);
struct Point_ADC { float X,Y,Z; };
static_assert(sizeof(Point_ADC)==12);
struct Matrix_ADC { float Row[3][4]; };
static_assert(sizeof(Matrix_ADC)==0x30);

// Each vector cleanup only resets pointers when storage was present.
template<class T> void Free_Vector_ADC(game_stl::Vector<T>* vector) {
    if(vector->First) game_stl::Free_Storage(vector);
}
void Erase_Trivial_Tree_ADC(Tree_ADC* tree, std::uint64_t bytes, std::uintptr_t erase) {
    auto* node=tree->Head->Parent;
    while(!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(erase)(tree,tree,node->Right);
        auto* next=node->Left;
        game_stl::Game_Delete(node,bytes);
        node=next;
    }
    game_stl::Game_Delete(tree->Head,bytes);
}
}

namespace leaf {
// Rule 15: these cleanup callbacks return only residual register values.
void Destroy_Nested_Vector_Table_ADC() {
    auto* end=reimpl::at<game_stl::Vector<Vector_Record_ADC>>(0x140b0a2e0);
    for(int i=0;i<14;++i) {
        auto* vector=--end;
        if(vector->First) {
            auto* last=vector->Last;
            for(auto* item=vector->First;item!=last;++item) Free_Vector_ADC(&item->Values);
            game_stl::Free_Storage(vector);
        }
    }
}
REIMPL_REPLACE(0x1407ee8d0,leaf::Destroy_Nested_Vector_Table_ADC);
void Destroy_Name_Color_Vector_ADC() {engine::ui::Shutdown_Cycle_Log();}
REIMPL_REPLACE(0x1407e84c0,leaf::Destroy_Name_Color_Vector_ADC);
void Destroy_Released_Pointer_Vector_ADC() {::players::Shutdown_Alternate_Registry();}
REIMPL_REPLACE(0x1407e9560,leaf::Destroy_Released_Pointer_Vector_ADC);
void Destroy_Qword_Pair_Vector_ADC() {
    auto* vector=reimpl::at<game_stl::Vector<Record16_ADC>>(0x140a62240);
    if(vector->First) {
        auto* last=vector->Last;
        for(auto* item=vector->First;item!=last;++item) Clear_Qword_Pair_RV(item);
        game_stl::Free_Storage(vector);
    }
}
REIMPL_REPLACE(0x1407ea440,leaf::Destroy_Qword_Pair_Vector_ADC);
void Destroy_Two_Pointer_Vectors_ADC() {
    auto* end=reimpl::at<game_stl::Vector<void*>>(0x140b39508);
    for(int i=0;i<2;++i) Free_Vector_ADC(--end);
}
REIMPL_REPLACE(0x1407f55d0,leaf::Destroy_Two_Pointer_Vectors_ADC);

void Destroy_Two_String_Record_Vector_ADC() {engine::lua::Destroy_Debug_Records();}
REIMPL_REPLACE(0x1407edfd0,leaf::Destroy_Two_String_Record_Vector_ADC);
void Destroy_Record260_Vector_ADC() { Free_Vector_ADC(reimpl::at<game_stl::Vector<Record260_ADC>>(0x140a784e8)); }
REIMPL_REPLACE(0x1407ec040,leaf::Destroy_Record260_Vector_ADC);
void Destroy_TLS_String_ADC() {
    auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    auto* text=reinterpret_cast<game_stl::String*>(blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)]+0xb0);
    game_stl::Tidy(text);
}
REIMPL_REPLACE(0x1407ece00,leaf::Destroy_TLS_String_ADC);
void Destroy_Wide_Global_Name_ADC() { game_stl::Tidy(reimpl::at<game_stl::WString>(0x140a11760)); }
REIMPL_REPLACE(0x1407e8fa0,leaf::Destroy_Wide_Global_Name_ADC);
// Entry implemented by game/net/firewall.cpp.

void Destroy_Parser_String_ADC() { game_stl::Tidy(reimpl::at<game_stl::String>(0x140a2aa50)); }
REIMPL_REPLACE(0x1407f3000,leaf::Destroy_Parser_String_ADC);
void Destroy_Parser_Tree_And_Name_ADC() {
    engine::graphics::Shutdown_Weather();
}
REIMPL_REPLACE(0x1407f2df0,leaf::Destroy_Parser_Tree_And_Name_ADC);
void Destroy_Tree28_ADC() { engine::story::Destroy_Name_Registry(); }
REIMPL_REPLACE(0x1407f19f0,leaf::Destroy_Tree28_ADC);
void Destroy_String_Tree_ADC() {
engine::modes::Destroy_Hero_Clash_Types();
}
REIMPL_REPLACE(0x1407f2aa0,leaf::Destroy_String_Tree_ADC);
void Destroy_Resource_Tree_ADC() {
    auto* tree=reimpl::at<Tree_ADC>(0x140a62270);
    Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(tree),reinterpret_cast<std::uintptr_t>(tree),tree->Head->Parent);
    game_stl::Game_Delete(tree->Head,0x40);
}
REIMPL_REPLACE(0x1407ea4e0,leaf::Destroy_Resource_Tree_ADC);
void Destroy_List24_ADC() {engine::ui::Shutdown_Previews(true);}
REIMPL_REPLACE(0x1407eeb40,leaf::Destroy_List24_ADC);
void Destroy_Hash_And_Buckets_ADC() {foundation::Destroy_Conversion_Names();}
REIMPL_REPLACE(0x1407edbe0,leaf::Destroy_Hash_And_Buckets_ADC);
void Destroy_Map_Buffer_Owner_ADC() {
    audio::Shutdown_Speech_Database();
}
REIMPL_REPLACE(0x1407ef5b0,leaf::Destroy_Map_Buffer_Owner_ADC);
void Destroy_Releasing_Tree_Owner_ADC() {engine::text::Shutdown_Text_Crawl_Database();}
REIMPL_REPLACE(0x1407f2eb0,leaf::Destroy_Releasing_Tree_Owner_ADC);
void Destroy_Tree_Strings_Owner_ADC() {engine::graphics::Shutdown_Lightning_Templates();}
REIMPL_REPLACE(0x1407f2b20,leaf::Destroy_Tree_Strings_Owner_ADC);
void Destroy_Buffer_Name_Vector_ADC() {
    engine::modes::Shutdown_Global_Dialog_Votes();
}
REIMPL_REPLACE(0x1407f31b0,leaf::Destroy_Buffer_Name_Vector_ADC);
void Destroy_RefCounted_Name_ADC() {
    game_stl::Tidy(reimpl::at<game_stl::String>(0x140b36ea8));
    ::engine::modes::Destroy_Indices(reimpl::at<void>(0x140b36e90));
    reimpl::use_original_vtable(reimpl::at<void>(0x140b36e60),0x1407ff8b8); // RefCountClass.
}
REIMPL_REPLACE(0x1407f4580,leaf::Destroy_RefCounted_Name_ADC);
void Destroy_Owned_Table_ADC() {
    reimpl::original<void(*)(void*)>(0x1406b5fb0)(reimpl::at<void>(0x140b3a450));
    auto** owner=reimpl::at<void*>(0x140b3a450);
    void* block=*owner;*owner=nullptr;game_stl::Game_Delete(block,0x10);
}
REIMPL_REPLACE(0x1407f8ad0,leaf::Destroy_Owned_Table_ADC);
void Destroy_Interpolator_Pair_ADC() {
    engine::camera::Destroy_Tactical_Settings(engine::camera::Tactical_Kind::Unlocked);
}
REIMPL_REPLACE(0x1407f2870,leaf::Destroy_Interpolator_Pair_ADC);
void Destroy_RAM_File_Cache_ADC() {
 engine::simulation::Shutdown_Synchronizer();
}
REIMPL_REPLACE(0x1407eeba0,leaf::Destroy_RAM_File_Cache_ADC);

void Release_Global_Interface_ADC(void* /*unused rcx*/,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* object=*reimpl::at<Release48_ADC*>(0x140b09d20);
    if(object) {
        // Signature from call site 0x1407edd04: rcx=member +0x48; rule 9 preserves all integer positions.
        reinterpret_cast<void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(object->ReleaseTable[1])(&object->ReleaseTable,pass_rdx,pass_r8,pass_r9);
    }
}
REIMPL_REPLACE(0x1407edcf0,leaf::Release_Global_Interface_ADC);
void Run_Decoded_Exit_Callbacks_ADC() {
    auto* index=reimpl::at<std::uint64_t>(0x140a44b50);
    while(*index<10) {
        void* encoded=reimpl::at<void*>(0x140b3b6c0)[*index];
        ++*index;
        auto callback=(*reimpl::at<void*(*)(void*)>(reimpl::Import::KERNEL32_DecodePointer))(encoded); // DecodePointer.
        // 0x1407fdcd8 holds CFG dispatch 0x1407e2330 (jmp rax).
        // Signature from call site 0x1407fc196: no defined argument registers after DecodePointer.
        if(callback) reinterpret_cast<void(*)()>(callback)();
    }
}
REIMPL_REPLACE(0x1407fc170,leaf::Run_Decoded_Exit_Callbacks_ADC);

void Destroy_Player_Queue_Global_ADC() {
    events::Shutdown_Scheduled_Queue();
}
// Registration lives in events/scheduled_queue.cpp.
void Destroy_RGBA_Vector_Global_ADC() {
    ::players::Shutdown_Colors();
}
REIMPL_REPLACE(0x1407eeea0,leaf::Destroy_RGBA_Vector_Global_ADC);
// Rule 15: lea rax is consumed by the vtable store, not a deliberate return value.
void Reset_Steam_Lobby_Singleton_ADC() { reimpl::use_original_vtable(reimpl::at<void>(0x1409cf0a8),0x1407ffcb0); }
REIMPL_REPLACE(0x1407e6590,leaf::Reset_Steam_Lobby_Singleton_ADC);
void Reset_Database_Conversion_Singleton_ADC() { foundation::Restore_Database_Byte_Table(); }
REIMPL_REPLACE(0x1407e6b90,leaf::Reset_Database_Conversion_Singleton_ADC);
void Reset_Signal_Dispatcher_Singleton_ADC() { engine::signals::Restore_Dispatcher_Holder_Table(); }
REIMPL_REPLACE(0x1407e7140,leaf::Reset_Signal_Dispatcher_Singleton_ADC);
void Reset_Fighter_Occupation_Singleton_ADC() {engine::modes::fighter_cells::Reset_Holder();}
REIMPL_REPLACE(0x1407eef70,leaf::Reset_Fighter_Occupation_Singleton_ADC);
void Reset_Land_Pathfinder_Singleton_ADC() { engine::modes::Restore_Dynamic_Land_Holder(); }
REIMPL_REPLACE(0x1407f4080,leaf::Reset_Land_Pathfinder_Singleton_ADC);
void Reset_Instantiation_Marshaller_A_ADC() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::Hero); }
REIMPL_REPLACE(0x1407f9350,leaf::Reset_Instantiation_Marshaller_A_ADC);
void Reset_Instantiation_Marshaller_B_ADC() { engine::ai::Restore_Property_Marshaller(engine::ai::Property_Marshaller::TacticalBuild); }
REIMPL_REPLACE(0x1407f93a0,leaf::Reset_Instantiation_Marshaller_B_ADC);

void Get_Cable_Bounds_ADC(const void* self,float* output) {
    const auto* owner=static_cast<const Cable_Owner_ADC*>(self);
    // Constant at 0x1408007c0 is 0.5. Preserve reads before output stores (aliasing).
    float x=(owner->Maximum[0]+owner->Minimum[0])*0.5f;
    float y=(owner->Maximum[1]+owner->Minimum[1])*0.5f;
    float z=owner->Maximum[2]+owner->Minimum[2];
    output[0]=x; z=z*0.5f;output[1]=y;output[2]=z;
    // MAXSS takes the source (Width) on unordered/equal comparisons.
    float size=(owner->Height>owner->Width?owner->Height:owner->Width)*0.5f;
    output[3]=size;output[4]=size;output[5]=size;
}
REIMPL_REPLACE(0x1407e0f00,leaf::Get_Cable_Bounds_ADC);
void Rotate_Cable_Nodes_ADC(void* self,float elapsed) {
    auto* owner=static_cast<Cable_Owner_ADC*>(self);
    if((*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    float speed=owner->RotationSpeed;
    owner->Elapsed=elapsed+owner->Elapsed;
    // COMISS/JAE and JA: NaN enters the rotation path just as JAE does.
    if(!(speed<0.0001f && speed>-0.0001f)) {
        const auto count=static_cast<std::uint32_t>((owner->NodesLast-owner->NodesFirst)/60);
        if(count>2) {
            // The original reserves 0xb0 bytes after its first point; only XYZ is written by the getter.
            alignas(16) std::uint8_t firstStorage[0xb0];
            Point_ADC last;
            Get_Cable_Point_Position_ACH(owner->Cable,0,firstStorage,0);
            Get_Cable_Point_Position_ACH(owner->Cable,count-1,&last,0);
            Matrix_ADC rotation={{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; // 0x140800820..0x140800840.
            Matrix_ADC basis,inverse;
            Look_At_Matrix_CH(&basis.Row[0][0],reinterpret_cast<const float*>(firstStorage),&last.X,0.0f);
            Invert_Affine_Matrix_RC(&basis,&inverse);
            Rotate_Matrix_Z_BP(&rotation,(owner->RotationSpeed*6.2831855f)*elapsed); // 0x140819b3c.
            // The original snapshots rows 1[2..3] and 2 before any subsequent getter calls.
            const float r12=rotation.Row[1][2],r13=rotation.Row[1][3];
            const float r20=rotation.Row[2][0],r21=rotation.Row[2][1],r22=rotation.Row[2][2],r23=rotation.Row[2][3];
            for(std::uint32_t i=0;i<count;++i) {
                Point_ADC point;
                Get_Cable_Point_Position_ACH(owner->Cable,i,&point,0);
                const float x=((inverse.Row[0][0]*point.X+inverse.Row[0][1]*point.Y)+inverse.Row[0][2]*point.Z)+inverse.Row[0][3];
                const float y=((inverse.Row[1][0]*point.X+inverse.Row[1][1]*point.Y)+inverse.Row[1][2]*point.Z)+inverse.Row[1][3];
                const float z=((inverse.Row[2][0]*point.X+inverse.Row[2][1]*point.Y)+inverse.Row[2][2]*point.Z)+inverse.Row[2][3];
                const float a=((y*rotation.Row[0][1]+x*rotation.Row[0][0])+z*rotation.Row[0][2])+rotation.Row[0][3];
                const float b=((y*rotation.Row[1][1]+x*rotation.Row[1][0])+z*r12)+r13;
                const float c=((y*r21+x*r20)+z*r22)+r23;
                Point_ADC result;
                result.X=((b*basis.Row[0][1]+a*basis.Row[0][0])+c*basis.Row[0][2])+basis.Row[0][3];
                result.Y=((basis.Row[1][1]*b+basis.Row[1][0]*a)+basis.Row[1][2]*c)+basis.Row[1][3];
                result.Z=((basis.Row[2][1]*b+basis.Row[2][0]*a)+basis.Row[2][2]*c)+basis.Row[2][3];
                Set_Cable_Node_ACI(owner->Cable,i,&result.X,0);
            }
        }
    }
    Cable_Material_Update_ACL(owner->Cable,owner->Elapsed);
}
REIMPL_REPLACE(0x1407e07a0,leaf::Rotate_Cable_Nodes_ADC);
}
