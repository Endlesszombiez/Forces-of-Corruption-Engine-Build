#include "game/ai/budget_category.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/statics/tiny_templates.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/terrain_baking.hpp"
#include "game/anim/clip_loading.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/mesh_render.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/window_state.hpp"
#include "game/render/render_target_state.hpp"
#include "game/render/texture.hpp"
#include "game/render/device_state.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_tw.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown. Fields follow the loads in the assigned routines.
struct Environment_Owner_TW { unsigned char Pad[0x328]; void* Environment; };
static_assert(offsetof(Environment_Owner_TW, Environment)==0x328);
struct Mesh_Owner_TW { unsigned char Pad[0x108]; void* Renderer; unsigned char Gap[0x10]; void** First; void** Last; };
static_assert(offsetof(Mesh_Owner_TW, Renderer)==0x108);
static_assert(offsetof(Mesh_Owner_TW, First)==0x120);
static_assert(offsetof(Mesh_Owner_TW, Last)==0x128);
struct Bool_Owner_TW { unsigned char Pad[0x40]; bool Value; };
static_assert(offsetof(Bool_Owner_TW, Value)==0x40);
struct AI_Name_TW { unsigned char Pad[0x30]; game_stl::String* Name; };
static_assert(offsetof(AI_Name_TW, Name)==0x30);
struct AI_Owner_TW { unsigned char Pad[8]; AI_Name_TW* AI; };
static_assert(offsetof(AI_Owner_TW, AI)==8);
struct Texture_Rect_TW { unsigned char Storage[0x90]; };
static_assert(sizeof(Texture_Rect_TW)==0x90);
struct Texture_Owner_TW {
    unsigned char Pad[0xb0]; game_stl::Vector<Texture_Rect_TW> Rects;
    Texture_Rect_TW Fixed[3]; unsigned char Gap[0x338-0x278];
    void* References[6]; unsigned char Active; unsigned char Gap369[3]; std::int32_t Index;
};
static_assert(offsetof(Texture_Owner_TW, Rects)==0xb0);
static_assert(offsetof(Texture_Owner_TW, Fixed)==0xc8);
static_assert(offsetof(Texture_Owner_TW, References)==0x338);
static_assert(offsetof(Texture_Owner_TW, Active)==0x368);
static_assert(offsetof(Texture_Owner_TW, Index)==0x36c);
struct Settings_Node_TW { Settings_Node_TW* Next; Settings_Node_TW* Prev; std::int32_t Key; unsigned char Pad[4]; void* Value; };
static_assert(offsetof(Settings_Node_TW, Key)==0x10);
static_assert(offsetof(Settings_Node_TW, Value)==0x18);
struct Settings_Bucket_TW { Settings_Node_TW* First; Settings_Node_TW* Last; };
struct Settings_Map_TW { unsigned char Pad[8]; Settings_Node_TW* Head; unsigned char Gap[8]; Settings_Bucket_TW* Buckets; unsigned char Gap20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Settings_Map_TW, Head)==8);
static_assert(offsetof(Settings_Map_TW, Buckets)==0x18);
static_assert(offsetof(Settings_Map_TW, Mask)==0x30);
struct Settings_Owner_TW { unsigned char Pad[0x348]; Settings_Map_TW Map; };
static_assert(offsetof(Settings_Owner_TW, Map)==0x348);
}
namespace leaf {
void Select_Owned_Environment_TW(void* self,std::uint32_t kind) {
    Select_Environment_Kind_TN(static_cast<Environment_Owner_TW*>(self)->Environment,kind);
}
REIMPL_REPLACE(0x1404d9760,leaf::Select_Owned_Environment_TW);
std::uintptr_t Draw_Owned_Meshes_TW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* p=static_cast<Mesh_Owner_TW*>(self);
    // Signature from call site 140190ad7: entry RDX/R8/R9 survive to renderer slot 8.
    using Begin=void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    (*static_cast<Begin**>(p->Renderer))[8](p->Renderer,pass_rdx,pass_r8,pass_r9);
    // Signature from call site 140190ae6: RCX receiver, EDX zero, no result.
    using Setup=void(*)(void*,std::uint32_t);
    (*static_cast<Setup**>(p->Renderer))[9](p->Renderer,0);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(p->Last-p->First);++i) Draw_Index_Mesh_SX(p->First[i]);
    // Signature from call site 140190b4b: RCX only; preceding volatile arguments are dead.
    (*static_cast<void(***)(void*)>(p->Renderer))[10](p->Renderer);
    // Signature from tail call 140190b62: integer RAX forwarded; RDX/R8/R9 are don't-care after slot 10.
    using End=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    return (*static_cast<End**>(p->Renderer))[11](p->Renderer,0,0,0);
}
REIMPL_REPLACE(0x140190ac0,leaf::Draw_Owned_Meshes_TW);
void* Return_Bool_Table_TW(void* self) {
    // LuaValue<bool,5>, RTTI at 140855a60; slots 0/1 are AddRef/Release (1401f92b0/c0).
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    const bool flag=static_cast<Bool_Owner_TW*>(self)->Value;
    value->RefCount=0; engine::lua::Initialize_Bool_Header(value); value->Value=flag;
    auto* table=luascript::Alloc_Lua_Table(); luascript::Push(table,value); return table;
}
REIMPL_REPLACE(0x1406adbb0,leaf::Return_Bool_Table_TW);
void* Format_AI_Name_TW(void* self,void* output) {
    game_stl::String suffix{}; suffix.Capacity=15; suffix.Size=4;
    const std::uint32_t characters=0x29494128; std::memcpy(suffix.Buffer,&characters,4);
    game_stl::String name; Copy_String_Construct(&name,static_cast<AI_Owner_TW*>(self)->AI->Name);
    // The home-area byte loaded at 1404b0463 is unused by the recovered concatenation.
    Concatenate_Moved_Strings_SV(output,0,&name,&suffix);
    game_stl::Tidy(&name); game_stl::Tidy(&suffix); return output;
}
REIMPL_REPLACE(0x1404b0420,leaf::Format_AI_Name_TW);
void* Reset_Texture_Entries_TW(void* self) {return engine::ui::Reset_Vertical_Scrollbar(self);}
REIMPL_REPLACE(0x1401ed4e0,leaf::Reset_Texture_Entries_TW);
}

#include <windows.h>
#include "game/mega/mega_file.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Render_State_TW { unsigned char Pad[0x18]; void* Renderer; unsigned char Gap20[0x30]; const float* Irradiance; unsigned char Gap58[0x10]; const std::uint32_t* Matrix; void* Mesh; void* Context; };
static_assert(offsetof(Render_State_TW, Renderer)==0x18);
static_assert(offsetof(Render_State_TW, Irradiance)==0x50);
static_assert(offsetof(Render_State_TW, Matrix)==0x68);
static_assert(offsetof(Render_State_TW, Mesh)==0x70);
static_assert(offsetof(Render_State_TW, Context)==0x78);
struct Steam_Context_TW { unsigned char Pad[0x20]; void* Friends; };
static_assert(offsetof(Steam_Context_TW, Friends)==0x20);
struct Mutex_TW { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Mutex_TW,Handle)==0);
static_assert(offsetof(Mutex_TW,Owner)==8);
struct Archive_Manager_TW { unsigned char Pad[0x28]; Mutex_TW Mutex; };
static_assert(offsetof(Archive_Manager_TW,Mutex)==0x28);
struct Mounted_Archive_TW { unsigned char Pad[0x28]; MegaFileClass Archive; };
static_assert(offsetof(Mounted_Archive_TW,Archive)==0x28);
struct Blob_TW { unsigned char Pad[0xcc]; unsigned char Dirty; };
static_assert(offsetof(Blob_TW,Dirty)==0xcc);
struct Shadow_Owner_TW { unsigned char Pad[0x850]; void* Terrain; Blob_TW* Blob; unsigned char Gap[0x929-0x860]; unsigned char Enabled; unsigned char Gap92a[0x954-0x92a]; float Radius; };
static_assert(offsetof(Shadow_Owner_TW,Terrain)==0x850);
static_assert(offsetof(Shadow_Owner_TW,Blob)==0x858);
static_assert(offsetof(Shadow_Owner_TW,Enabled)==0x929);
static_assert(offsetof(Shadow_Owner_TW,Radius)==0x954);
struct Shadow_Settings_TW { unsigned char Pad[0x2d30]; float Scale; };
static_assert(offsetof(Shadow_Settings_TW,Scale)==0x2d30);
struct Player_TW { unsigned char Pad[0x68]; Shadow_Settings_TW* Settings; };
static_assert(offsetof(Player_TW,Settings)==0x68);
struct Object_Id_TW { unsigned char Pad[0x50]; std::int32_t Id; };
static_assert(offsetof(Object_Id_TW,Id)==0x50);
struct Hash_Owner_TW { unsigned char Pad[0x38]; Settings_Map_TW Map; };
static_assert(offsetof(Hash_Owner_TW,Map)==0x38);
// Settings container blocks are opaque here: each is passed whole to its recovered loader.
struct Settings_Block24_TW { unsigned char Storage[0x18]; };
struct Settings_Block32_TW { unsigned char Storage[0x20]; };
struct Load_Settings_TW {
    unsigned char Base[0x160]; Settings_Block32_TW Tree160;
    Settings_Block24_TW Lists180[5]; Settings_Block32_TW Tree1f8;
    Settings_Block24_TW List218; Settings_Block32_TW List230;
    Settings_Block24_TW List250; Settings_Block32_TW Trees268[3];
    Settings_Block24_TW List2c8; unsigned char Gap[0x10]; unsigned char Enabled;
};
static_assert(offsetof(Load_Settings_TW,Tree160)==0x160);
static_assert(offsetof(Load_Settings_TW,Lists180)==0x180);
static_assert(offsetof(Load_Settings_TW,Tree1f8)==0x1f8);
static_assert(offsetof(Load_Settings_TW,List218)==0x218);
static_assert(offsetof(Load_Settings_TW,List230)==0x230);
static_assert(offsetof(Load_Settings_TW,List250)==0x250);
static_assert(offsetof(Load_Settings_TW,Trees268)==0x268);
static_assert(offsetof(Load_Settings_TW,List2c8)==0x2c8);
static_assert(offsetof(Load_Settings_TW,Enabled)==0x2f0);
std::uint64_t Hash_Id_TW(std::int32_t key) {
    const auto seed=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    auto hash=(seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14;
    if(static_cast<std::int32_t>(hash)<0) hash+=0x7fffffff;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(hash)));
}
}
namespace leaf {
std::uintptr_t Draw_Render_State_TW(void* self,void* argument,std::uintptr_t r8,std::uintptr_t r9) {return engine::graphics::Draw_Mesh_Render_Task(self,argument,r8,r9);}
// Registered by render/mesh_render.cpp.
std::uint32_t Get_Steam_Friend_Text_TW(void*,std::uint64_t user,const void* key,void* output) {
    game_stl::String text{}; text.Capacity=15;
    // IAT 1407fdc70 is SteamInternal_ContextInit (RVA 9cc092 names the import).
    auto* context=static_cast<Steam_Context_TW*>(engine::steam::Context_Call<void*(*)(void*)>());
    // Signature from call site 14006db66: RCX friends, RDX user, R8 narrow key, RAX text.
    using Query=const char*(*)(void*,std::uint64_t,const char*);
    const char* value=(*static_cast<Query**>(context->Friends))[19](context->Friends,user,static_cast<const game_stl::String*>(key)->c_str());
    std::uint32_t success=0;
    if(value) {
        Assign_String_TA(&text,value,std::strlen(value));
        if(text.Size) {
            game_stl::WString wide;
            auto* source=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&text)));
            if(output!=source) { game_stl::Tidy(static_cast<game_stl::WString*>(output)); std::memcpy(output,source,32); source->Size=0; source->Capacity=7; source->Buffer[0]=0; }
            game_stl::Tidy(&wide); success=1;
        }
    }
    game_stl::Tidy(&text); return success;
}
REIMPL_REPLACE(0x14006db10,leaf::Get_Steam_Friend_Text_TW);
void* Load_Locked_Archive_Member_TW(void* self,std::int32_t id,std::int32_t member,std::uint32_t* bytes) {
    *bytes=0; auto* mounted=static_cast<Mounted_Archive_TW*>(Find_Locked_Id_SZ(self,id)); if(!mounted) return nullptr;
    auto* mutex=&static_cast<Archive_Manager_TW*>(self)->Mutex;
    // Imports checked at 140217d9b/140217e2e/140217e38: WaitForSingleObject, ReleaseMutex, GetLastError.
    if((*reimpl::at<decltype(&WaitForSingleObject)>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=nullptr;
    else Debug_Printf_RZ("ThreadLockMutexClass -- Failed to obtain mutex within 10 seconds (current owner is %s)\012",mutex->Owner?mutex->Owner:"Unknown");
    void* result=nullptr;
    if(mounted->Archive.Mode==1) result=mounted->Archive.Map_Member(member);
    else if(mounted->Archive.Mode==0) result=mounted->Archive.Load_Member(member);
    if(result) *bytes=mounted->Archive.Member_Size(member);
    const char* owner=mutex->Owner; mutex->Owner=nullptr;
    if(!(*reimpl::at<decltype(&ReleaseMutex)>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) {
        const auto error=(*reimpl::at<decltype(&GetLastError)>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf_RZ("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
    return result;
}
REIMPL_REPLACE(0x140217d50,leaf::Load_Locked_Archive_Member_TW);
void Update_Object_Shadow_TW(void* self,const float* position,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* p=static_cast<Shadow_Owner_TW*>(self);
    if(!p->Enabled || (!p->Terrain && !p->Blob) || 0.0f>p->Radius) return;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from call site 140035c93: RCX mode, RDX position, untouched entry R8/R9; EAX mode id.
    using Mode=std::int32_t(*)(void*,const float*,std::uintptr_t,std::uintptr_t);
    if(mode) kind=(*static_cast<Mode**>(mode))[28](mode,position,pass_r8,pass_r9);
    mode=*engine::modes::Manager_Field<void*,0x38>();
    bool terrain=kind==1;
    if(!terrain) {
        const auto previous_kind=kind;
        kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        // Signature from call site 140035d68: RCX mode and EDX first mode result (140035ca0).
        if(mode) kind=(*static_cast<std::int32_t(***)(void*,std::int32_t)>(mode))[28](mode,previous_kind);
        mode=*engine::modes::Manager_Field<void*,0x38>();
        if(kind!=2) return;
    }
    if(!mode || (terrain?!p->Terrain:!p->Blob)) return;
    float scale=p->Radius*2.0f; // 1408007d4 = 2.0f.
    auto* player=static_cast<Player_TW*>(Current_Pointer(::players::Primary_Field<void>()));
    if(player->Settings) scale*=player->Settings->Scale;
    float local_position[3]={position[0],position[1],position[2]}; float size[2]={scale,scale};
    if(terrain) { Update_Terrain_Shadow_Transform_TM(p->Terrain,local_position,0.0f,size,1.0f); Set_Byte_2c_Unless_Owner_Thread(p->Terrain,1); }
    else { alBlob_Set_Transform_PK(p->Blob,local_position,0.0f,size,1.0f); p->Blob->Dirty=1; }
}
REIMPL_REPLACE(0x140035c30,leaf::Update_Object_Shadow_TW);
void Remove_Object_Name_Entry_TW(void* self,const void* object) {
    game_stl::String text;leaf::Construct_Object_Key_TZ(&text,const_cast<void*>(object));
    std::int32_t key;
    auto* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // Signature from call site 1404dfc4d: RCX registry, RDX string, R8 dword out; AL success.
    using Resolve=bool(*)(void*,void*,std::int32_t*);
    bool found=(*static_cast<Resolve**>(registry))[4](registry,&text,&key); game_stl::Tidy(&text); if(!found) return;
    auto* map=&static_cast<Hash_Owner_TW*>(self)->Map;
    auto& bucket=map->Buckets[Hash_Id_TW(key)&map->Mask]; auto* node=bucket.Last;
    if(node==map->Head) return;
    while(key<node->Key) { if(node==bucket.First) return; node=node->Prev; }
    if(node->Key<key) return;
    if(bucket.Last==node) { if(bucket.First==node) bucket.First=bucket.Last=map->Head; else bucket.Last=node->Prev; }
    else if(bucket.First==node) bucket.First=node->Next;
    // Size is the qword immediately after Head in this hash header.
    struct Counted_Map { unsigned char Pad[0x10]; std::uint64_t Size; };
    static_assert(offsetof(Counted_Map,Size)==0x10);
    --reinterpret_cast<Counted_Map*>(map)->Size;
    node->Prev->Next=node->Next; node->Next->Prev=node->Prev; game_stl::Game_Delete(node,0x20);
}
REIMPL_REPLACE(0x1404dfbe0,leaf::Remove_Object_Name_Entry_TW);
std::uint32_t Load_Action_Settings_TW(void* self,void* input) {
    if(!input) return 0;
    auto* p=static_cast<Load_Settings_TW*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t result=1;
    // Jump table at 140527858 decoded as 16 image-relative dwords, cases 0..15.
    while(reader->Open_Chunk()) {
        std::uint8_t loaded=1;
        switch(reader->Cur_Chunk_Id()) {
        case 0: loaded=Load_Eleven_Parameter_Groups_CS(self,reader); break;
        case 1: loaded=Load_Keyed_Records_TK(&p->Tree160,reader); break;
        case 2: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->Lists180[0],reader)); break;
        case 3: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->Lists180[1],reader)); break;
        case 4: loaded=Load_Keyed_Records_TK(&p->Tree1f8,reader); break;
        case 5: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->List218,reader)); break;
        case 6: loaded=static_cast<std::uint8_t>(Load_Record_List_KZ(&p->List230,reader)); break;
        case 7: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->Lists180[2],reader)); break;
        case 8: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->Lists180[3],reader)); break;
        case 9: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->Lists180[4],reader)); break;
        case 10: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->List250,reader)); break;
        case 11: loaded=Load_Keyed_Records_TK(&p->Trees268[0],reader); break;
        case 12: loaded=Load_Keyed_Records_TK(&p->Trees268[1],reader); break;
        case 13: loaded=Load_Keyed_Records_TK(&p->Trees268[2],reader); break;
        case 14: loaded=static_cast<std::uint8_t>(Load_Flag_Key_List_KX(&p->List2c8,reader)); break;
        case 15:
            while(reader->Open_Micro_Chunk()) { if(reader->Cur_Micro_Chunk_Id()==0) reader->Read(&p->Enabled,1,nullptr); result&=static_cast<std::uint8_t>(reader->Close_Micro_Chunk()); } break;
        default: break;
        }
        result&=loaded; reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1405276a0,leaf::Load_Action_Settings_TW);
}

namespace {
struct Geometry_Record_TW { unsigned char Data[10]; };
struct Geometry_TW { std::uint32_t Origin[3]; std::uint32_t Extents[3]; game_stl::Vector<Geometry_Record_TW> Records; game_stl::Vector<std::uint16_t> Words; };
static_assert(offsetof(Geometry_TW,Origin)==0);
static_assert(offsetof(Geometry_TW,Extents)==0xc);
static_assert(offsetof(Geometry_TW,Records)==0x18);
static_assert(offsetof(Geometry_TW,Words)==0x30);
}
namespace leaf {
bool Load_Geometry_TW(void* self,void* input) { return engine::graphics::Load_Mesh_Collision_Chunks(self,input); }
}

namespace {
struct Integer_Text_TW { unsigned char Pad[0x1e8]; game_stl::String Text; };
static_assert(offsetof(Integer_Text_TW,Text)==0x1e8);
struct Key_Table_TW { unsigned char Pad[0x30]; std::uint32_t Mode; unsigned char Gap[4]; unsigned char First[0x40]; unsigned char Second[0x40]; };
static_assert(offsetof(Key_Table_TW,Mode)==0x30);
static_assert(offsetof(Key_Table_TW,First)==0x38);
static_assert(offsetof(Key_Table_TW,Second)==0x78);
struct Key_Tree_Node_TW { unsigned char Links[0x18]; unsigned char Value[1]; };
static_assert(offsetof(Key_Tree_Node_TW,Value)==0x18);
}
namespace leaf {
bool Contains_Integer_Text_TW(void* self,std::int32_t value) {
    auto* owner=static_cast<Integer_Text_TW*>(self); const char* cursor=owner->Text.c_str();
    auto* separator=std::strchr(cursor,',');
    while(cursor) {
        game_stl::String token{}; token.Capacity=15;
        if(separator) Assign_String_TA(&token,cursor,static_cast<std::uint64_t>(separator-cursor));
        else {
            const auto length=static_cast<std::uint64_t>(owner->Text.c_str()+owner->Text.Size-cursor);
            if(length<=15) { token.Size=length; std::memcpy(token.Buffer,cursor,length); token.Buffer[length]=0; }
            else {
                if(length>0x7fffffffffffffffULL) leaf::Throw_Vector_Too_Long_RW();
                auto capacity=length|15ULL;
                if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
                if(capacity<22) capacity=22;
                token.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); token.Size=length; token.Capacity=capacity;
                std::memcpy(token.Pointer,cursor,length); token.Pointer[length]=0;
            }
        }
        const auto parsed=foundation::Parse_Integer(token.c_str());
        if(parsed==value) { game_stl::Tidy(&token); return true; }
        if(!separator) { game_stl::Tidy(&token); return false; }
        cursor=separator+1; separator=std::strchr(cursor,','); game_stl::Tidy(&token);
    }
    return false;
}
REIMPL_REPLACE(0x140203c40,leaf::Contains_Integer_Text_TW);
std::uint32_t Load_Key_Tables_TW(void* self,void* input) {
    auto* p=static_cast<Key_Table_TW*>(self); auto* reader=static_cast<ChunkReaderClass*>(input); std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id(); std::uint8_t loaded=1;
        if(id==0) {
            while(reader->Open_Micro_Chunk()) { if(reader->Cur_Micro_Chunk_Id()==1) reader->Read(&p->Mode,4,nullptr); else loaded=0; reader->Close_Micro_Chunk(); }
        } else if(id==2) result&=static_cast<std::uint8_t>(Load_Construction_Lists_TP(self,reader));
        else if(id==13 || id==17) {
            void* key=nullptr; const auto metadata=id+1; const auto payload=id+3;
            while(reader->Open_Chunk()) {
                const auto nested=reader->Cur_Chunk_Id();
                if(nested==metadata) {
                    while(reader->Open_Micro_Chunk()) {
                        if(reader->Cur_Micro_Chunk_Id()==id+2) {
                            std::int32_t identifier=-1; loaded&=static_cast<std::uint8_t>(reader->Read(&identifier,4,nullptr));
                            key=identifier?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(identifier)):nullptr;
                        } else loaded=0;
                        reader->Close_Micro_Chunk();
                    }
                } else if(nested==payload) {
                    if(!key) loaded=0;
                    else {
                        void* iterator[2]; auto** node=static_cast<Key_Tree_Node_TW**>(Insert_Qword_Tree_QC(id==13?p->First:p->Second,iterator,&key));
                        Load_Keyed_Records_TK((*node)->Value,reader);
                    }
                } else loaded=0;
                reader->Close_Chunk();
            }
        } else loaded=0;
        result&=loaded; reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140497620,leaf::Load_Key_Tables_TW);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
namespace {
struct Cache24_TW { std::uint64_t First,Second; std::uint32_t Value; unsigned char Padding[4]; };
#pragma pack(push,1)
struct Cache40_TW { std::uint64_t First,Second; std::int32_t Index; std::uint64_t Third; unsigned char Padding[4]; std::uint64_t Fourth; };
#pragma pack(pop)
static_assert(sizeof(Cache24_TW)==24);
static_assert(offsetof(Cache24_TW,First)==0);
static_assert(offsetof(Cache24_TW,Second)==8);
static_assert(offsetof(Cache24_TW,Value)==16);
static_assert(sizeof(Cache40_TW)==40);
static_assert(offsetof(Cache40_TW,First)==0);
static_assert(offsetof(Cache40_TW,Second)==8);
static_assert(offsetof(Cache40_TW,Index)==16);
static_assert(offsetof(Cache40_TW,Third)==20);
static_assert(offsetof(Cache40_TW,Fourth)==32);
struct Cache_TW { unsigned char Pad[8]; game_stl::Vector<Cache24_TW> Entries; std::uint32_t Count; unsigned char Gap[4]; game_stl::Vector<std::uint64_t> Ids; std::uint32_t OtherCount; unsigned char Gap44[4]; game_stl::Vector<Cache40_TW> Records; unsigned char Gap60[8]; unsigned char Tables[0x114]; unsigned char Initialized; unsigned char Gap17d[0x5b]; std::uint32_t Used; };
static_assert(offsetof(Cache_TW,Entries)==8);
static_assert(offsetof(Cache_TW,Count)==0x20);
static_assert(offsetof(Cache_TW,Ids)==0x28);
static_assert(offsetof(Cache_TW,OtherCount)==0x40);
static_assert(offsetof(Cache_TW,Records)==0x48);
static_assert(offsetof(Cache_TW,Tables)==0x68);
static_assert(offsetof(Cache_TW,Initialized)==0x17c);
static_assert(offsetof(Cache_TW,Used)==0x1d8);
struct Hint_Map_TW { std::uint64_t Flags; Settings_Node_TW* Head; std::uint64_t Size; unsigned char Tail[0x28]; };
static_assert(offsetof(Hint_Map_TW,Flags)==0);
static_assert(offsetof(Hint_Map_TW,Head)==8);
static_assert(offsetof(Hint_Map_TW,Size)==0x10);
struct Hint_TW { unsigned char Pad[0x88]; game_stl::String Name; Hint_Map_TW Map; };
static_assert(offsetof(Hint_TW,Name)==0x88);
static_assert(offsetof(Hint_TW,Map)==0xa8);
// Source has scalar counters at 110/120/130/140 and vectors at 148/160/178/190.
struct Work_Count_TW { std::uint64_t Count; unsigned char Pad[8]; };
struct Work_Input_Layout_TW { unsigned char Pad[0x110]; std::uint64_t Count; unsigned char Gap[8]; Work_Count_TW Others[2]; std::uint64_t LastCount; game_stl::Vector<unsigned char[16]> Vectors[4]; };
static_assert(sizeof(Work_Input_Layout_TW)==0x1a8);
static_assert(offsetof(Work_Input_Layout_TW,Count)==0x110);
static_assert(offsetof(Work_Input_Layout_TW,Others)==0x120);
static_assert(offsetof(Work_Input_Layout_TW,LastCount)==0x140);
static_assert(offsetof(Work_Input_Layout_TW,Vectors)==0x148);
struct Work_Record_TW { Work_Input_Layout_TW* Source; std::uint8_t First; unsigned char Padding[3]; std::int32_t Index; };
static_assert(sizeof(Work_Record_TW)==16);
static_assert(offsetof(Work_Record_TW,Source)==0);
static_assert(offsetof(Work_Record_TW,First)==8);
static_assert(offsetof(Work_Record_TW,Index)==12);
}
namespace leaf {
void Initialize_Cache_Buffers_TW(void* self) {
    auto* p=static_cast<Cache_TW*>(self); if(p->Initialized) return;
    Resize_Cache_Tables_SW(p->Tables,25000,50000); p->Count=0; p->OtherCount=0;
    if(p->Entries.size()>50000) p->Entries.Last=p->Entries.First+50000;
    else if(p->Entries.size()<50000) {
        if(p->Entries.capacity()<50000) Grow_Zero_Record24_Vector_TD(&p->Entries,50000);
        else { for(auto* e=p->Entries.Last;e!=p->Entries.First+50000;++e) { e->First=0; e->Second=0; e->Value=0; } p->Entries.Last=p->Entries.First+50000; }
    }
    if(p->Ids.size()>50001) p->Ids.Last=p->Ids.First+50001;
    else if(p->Ids.size()<50001) {
        if(p->Ids.capacity()<50001) Grow_Zero_Qwords_SW(&p->Ids,50001);
        else { std::memset(p->Ids.Last,0,(50001-p->Ids.size())*8); p->Ids.Last=p->Ids.First+50001; }
    }
    if(p->Records.size()>50000) p->Records.Last=p->Records.First+50000;
    else if(p->Records.size()<50000) {
        if(p->Records.capacity()<50000) Grow_Record40_Vector_ST(&p->Records,50000);
        else { for(auto* e=p->Records.Last;e!=p->Records.First+50000;++e) { e->First=0; e->Second=0; e->Index=-1; e->Third=0; e->Fourth=0; } p->Records.Last=p->Records.First+50000; }
    }
    p->Used=0; p->Initialized=1;
}
REIMPL_REPLACE(0x14059d270,leaf::Initialize_Cache_Buffers_TW);
void* Create_Hint_Evaluator_TW(const void* name,const void* source) {
    auto* memory=game_stl::Game_New(0xe8); if(!memory) return nullptr;
    auto* result=static_cast<Hint_TW*>(Construct_HintPerceptualEvaluatorClass_QG(memory)); if(!result) return nullptr;
    auto* text=static_cast<const game_stl::String*>(name);
    if(&result->Name!=text) Assign_String_TA(&result->Name,text->c_str(),text->Size);
    auto* src=static_cast<const Hint_Map_TW*>(source); auto* dst=&result->Map;
    if(dst!=src) {
        dst->Flags=src->Flags; auto* current=dst->Head->Next; auto* node=src->Head->Next;
        while(current!=dst->Head && node!=src->Head) { current->Key=node->Key; current->Value=node->Value; current=current->Next; node=node->Next; }
        if(node==src->Head && current!=dst->Head) {
            current->Prev->Next=dst->Head; dst->Head->Prev=current->Prev;
            do { auto* next=current->Next; game_stl::Game_Delete(current,32); --dst->Size; current=next; } while(current!=dst->Head);
        } else {
            Settings_Node_TW* first=nullptr; Settings_Node_TW* last=nullptr; std::uint64_t count=0;
            while(node!=src->Head) {
                auto* added=static_cast<Settings_Node_TW*>(game_stl::Game_New(32)); std::memcpy(&added->Key,&node->Key,16);
                if(last) { last->Next=added; added->Prev=last; } else first=added;
                last=added; ++count; node=node->Next;
            }
            if(count) { first->Prev=dst->Head->Prev; dst->Head->Prev->Next=first; last->Next=dst->Head; dst->Head->Prev=last; dst->Size+=count; }
        }
        Rehash_Integer_Table_KU(dst,Bucket_Count_For_Size_JL(dst,dst->Size));
    }
    return result;
}
REIMPL_REPLACE(0x1406deca0,leaf::Create_Hint_Evaluator_TW);
void Build_Render_Work_List_TW() {
    auto* output=reimpl::at<game_stl::Vector<Work_Record_TW>>(0x140a62578); output->Last=output->First;
    auto* inputs=reimpl::at<game_stl::Vector<Work_Input_Layout_TW>>(0x140a62538);
    if(inputs->Last==inputs->First) return;
    std::uint32_t index=0;
    do {
        auto* source=inputs->First+index; Work_Record_TW record; record.Source=source; record.First=1; record.Index=-1;
        auto append=[&]() { if(output->Last!=output->End) { std::memcpy(output->Last,&record,16); ++output->Last; } else Insert_Words16_SW(output,output->Last,&record); };
        if(source->Count+source->Vectors[0].size()) { record.Index=0; append(); record.First=0; }
        for(std::int32_t k=1;k<=3;++k) {
            const auto count=k==3?source->LastCount:source->Others[k-1].Count;
            if(count+source->Vectors[k].size()) { record.Index=k; append(); record.First=0; }
        }
        if(record.Index==-1) append();
        ++index;
    } while(static_cast<std::uint64_t>(index)<inputs->size());
}
REIMPL_REPLACE(0x140116fb0,leaf::Build_Render_Work_List_TW);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include <algorithm>
namespace {
struct Object_Record_TW { void* Object; std::int32_t Id; unsigned char Padding[4]; };
static_assert(sizeof(Object_Record_TW)==16);
static_assert(offsetof(Object_Record_TW,Object)==0);
static_assert(offsetof(Object_Record_TW,Id)==8);
struct Object_Records_TW { game_stl::Vector<Object_Record_TW> Items; unsigned char Pad[8]; };
struct Record_Owner_TW { unsigned char Pad[0x1f0]; std::int32_t Index; unsigned char Gap[12]; Object_Records_TW Lists[1]; };
static_assert(offsetof(Record_Owner_TW,Index)==0x1f0);
static_assert(offsetof(Record_Owner_TW,Lists)==0x200);
struct Object_Inner_TW { unsigned char Pad[0x140]; void* Pointer; };
static_assert(offsetof(Object_Inner_TW,Pointer)==0x140);
struct Object_Source_TW { unsigned char Pad[0x58]; std::int32_t Id; unsigned char Gap[0x5c]; Object_Inner_TW* Inner; };
static_assert(offsetof(Object_Source_TW,Id)==0x58);
static_assert(offsetof(Object_Source_TW,Inner)==0xb8);
struct Object_Group_TW { unsigned char Pad[0x28]; void* Owner; };
static_assert(offsetof(Object_Group_TW,Owner)==0x28);
struct Dynamic_Strings_TW { void* VTable; game_stl::WString* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(Dynamic_Strings_TW,Data)==8);
static_assert(offsetof(Dynamic_Strings_TW,Count)==0x10);
static_assert(offsetof(Dynamic_Strings_TW,Flags)==0x14);
struct Goal_Label_Owner_TW { unsigned char Pad[0x38]; unsigned char Map[0x40]; };
static_assert(offsetof(Goal_Label_Owner_TW,Map)==0x38);
struct Goal_Label_TW { unsigned char Pad[8]; Goal_Label_Owner_TW* Owner; std::int32_t Index; };
static_assert(offsetof(Goal_Label_TW,Owner)==8);
static_assert(offsetof(Goal_Label_TW,Index)==0x10);
struct Goal_Name_TW { unsigned char Pad[0x48]; game_stl::String** Name; unsigned char Gap[8]; void* Qualifier; };
static_assert(offsetof(Goal_Name_TW,Name)==0x48);
static_assert(offsetof(Goal_Name_TW,Qualifier)==0x58);
struct Goal_Description_TW { unsigned char Pad[8]; Goal_Name_TW* Goal; };
static_assert(offsetof(Goal_Description_TW,Goal)==8);
void Move_String_TW(game_stl::String* dest,game_stl::String* src) { std::memcpy(dest,src,32); src->Size=0; src->Capacity=15; src->Buffer[0]=0; }
void Prepend_Local_String_TW(game_stl::String* suffix,const game_stl::String& text) {
    if(text.Size<=suffix->Capacity-suffix->Size) {
        std::memmove(suffix->Buffer+text.Size,suffix->Buffer,suffix->Size+1); std::memcpy(suffix->Buffer,text.c_str(),text.Size); suffix->Size+=text.Size;
    } else leaf::Grow_Insert_String_ST(suffix,text.Size,0,0,text.c_str(),text.Size);
}
}
namespace leaf {
void Append_Object_Records_TW(void* self,void* object) {
    auto* owner=static_cast<Record_Owner_TW*>(self); auto* src=static_cast<Object_Source_TW*>(object);
    auto append=[&](void* pointer,std::int32_t id) { Object_Record_TW record; record.Object=pointer; record.Id=id; auto* v=&owner->Lists[owner->Index].Items; if(v->Last!=v->End) { std::memcpy(v->Last,&record,16); ++v->Last; } else Insert_Words16_SW(v,v->Last,&record); };
    // Signature from call sites 14060da69/14060db16/14060db27: RCX object, EDX kind, RAX pointer. R8 in the last call is vtable scratch.
    using Query=void*(*)(void*,std::uint32_t);
    if((*static_cast<Query**>(object))[2](object,3)) { if(src->Inner && src->Inner->Pointer) append(src->Inner->Pointer,src->Id); return; }
    auto* first=static_cast<Object_Group_TW*>((*static_cast<Query**>(object))[2](object,5));
    auto* second=static_cast<Object_Group_TW*>((*static_cast<Query**>(object))[2](object,4));
    if(first) {
        for(std::int32_t i=0;i<reimpl::original<std::int32_t(*)(void*,void*)>(0x1404f3ba0)(first,first->Owner);++i) {
            auto* item=static_cast<Object_Source_TW*>(reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x1404f3b80)(first,object,i));
            auto id=item->Id; auto* pointer=GameObject_Get_Effective_Type_OV(item); append(pointer,id);
        }
    } else if(second) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xc0,0x18>(second,second->Owner));++i) {
            auto* item=static_cast<Object_Source_TW*>(leaf_h::Holder_Pointer_At_Or_Null(second,static_cast<leaf_h::PointerHolderOwner*>(object),static_cast<std::uint32_t>(i)));
            auto id=item->Id; auto* pointer=GameObject_Get_Effective_Type_OV(item); append(pointer,id);
        }
    } else { const auto id=src->Id; auto* pointer=GameObject_Get_Effective_Type_OV(object); append(pointer,id); }
}
REIMPL_REPLACE(0x14060da50,leaf::Append_Object_Records_TW);

void* Format_Goal_Count_TW(void* self,void* output) {
    auto* p=static_cast<Goal_Label_TW*>(self); char number[32];
    const auto count=Find_Key_Vector_Size_KN(p->Owner->Map,p->Index);
    Format_Narrow_Unbounded_Flagged_IY(number,"(%d)",static_cast<std::int32_t>(count));
    game_stl::String name;
    auto* registry=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
    // Signature from call site 1406c9b2c: RCX registry, RDX output string, R8D index; result ignored.
    (*static_cast<void(***)(void*,void*,std::int32_t)>(registry))[5](registry,&name,p->Index);
    game_stl::String count_text{}; count_text.Capacity=15; Assign_String_TA(&count_text,number,std::strlen(number));
    game_stl::String suffix{}; suffix.Capacity=15; suffix.Size=6; std::memcpy(suffix.Buffer," Goals",6);
    Prepend_Local_String_TW(&suffix,name); game_stl::String combined; Move_String_TW(&combined,&suffix);
    Concatenate_Moved_Strings_SV(output,0,&combined,&count_text);
    game_stl::Tidy(&combined); game_stl::Tidy(&suffix); game_stl::Tidy(&count_text); game_stl::Tidy(&name); return output;
}
REIMPL_REPLACE(0x1406c9ad0,leaf::Format_Goal_Count_TW);
void* Format_Goal_Description_TW(void* self,void* output) {
    auto* p=static_cast<Goal_Description_TW*>(self); game_stl::String name; Copy_String_Construct(&name,*p->Goal->Name);
    game_stl::String qualifier{}; qualifier.Capacity=15;
    if(p->Goal->Qualifier) {
        game_stl::String temporary;
        // Signature from call site 140692948: RCX qualifier, RDX string output, RAX string pointer.
        auto* src=(*static_cast<game_stl::String*(***)(void*,void*)>(p->Goal->Qualifier))[10](p->Goal->Qualifier,&temporary);
        if(src!=&qualifier) Move_String_TW(&qualifier,src); game_stl::Tidy(&temporary);
    } else { std::memcpy(qualifier.Buffer,"(GLOBAL)",9); qualifier.Size=8; }
    game_stl::String suffix{}; suffix.Capacity=15; suffix.Size=1; suffix.Buffer[0]=' ';
    Prepend_Local_String_TW(&suffix,name); game_stl::String combined; Move_String_TW(&combined,&suffix);
    if(qualifier.Size<=combined.Capacity-combined.Size) {
        auto* buffer=const_cast<char*>(combined.c_str()); std::memcpy(buffer+combined.Size,qualifier.c_str(),qualifier.Size); combined.Size+=qualifier.Size; buffer[combined.Size]=0;
    } else Grow_String_Append_SW(&combined,qualifier.Size,0,qualifier.c_str(),qualifier.Size);
    auto* dest=static_cast<game_stl::String*>(output); dest->Pointer=nullptr; dest->Size=0; dest->Capacity=0; Move_String_TW(dest,&combined);
    game_stl::Tidy(&combined); game_stl::Tidy(&suffix); game_stl::Tidy(&qualifier); game_stl::Tidy(&name); return output;
}
REIMPL_REPLACE(0x1406928e0,leaf::Format_Goal_Description_TW);
}

#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
namespace {
struct Samples_TW { unsigned char Pad[0x40]; game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Samples_TW,Names)==0x40);
game_stl::String Samples_List_Name_TW() { game_stl::String s; s.Pointer=static_cast<char*>(game_stl::Game_New(32)); s.Size=16; s.Capacity=31; std::memcpy(s.Pointer,"IDC_SAMPLES_LIST",16); s.Pointer[16]=0; return s; }
struct Lobby_Record_TW {
    game_stl::WString Name,Description,Map; std::uint64_t First,Second; std::uint32_t Mode; unsigned char Pad74[4];
    game_stl::WString Version,Mod; std::uint32_t Values[7]; unsigned char PadD4[4]; game_stl::WString Extra;
    std::uint32_t EndValues[2]; std::uint8_t Flags[2]; unsigned char Pad102[6];
};
static_assert(sizeof(Lobby_Record_TW)==0x108);
static_assert(offsetof(Lobby_Record_TW,Name)==0);
static_assert(offsetof(Lobby_Record_TW,Description)==0x20);
static_assert(offsetof(Lobby_Record_TW,Map)==0x40);
static_assert(offsetof(Lobby_Record_TW,First)==0x60);
static_assert(offsetof(Lobby_Record_TW,Second)==0x68);
static_assert(offsetof(Lobby_Record_TW,Mode)==0x70);
static_assert(offsetof(Lobby_Record_TW,Version)==0x78);
static_assert(offsetof(Lobby_Record_TW,Mod)==0x98);
static_assert(offsetof(Lobby_Record_TW,Values)==0xb8);
static_assert(offsetof(Lobby_Record_TW,Extra)==0xd8);
static_assert(offsetof(Lobby_Record_TW,EndValues)==0xf8);
static_assert(offsetof(Lobby_Record_TW,Flags)==0x100);
void Assign_Lobby_Record_TW(Lobby_Record_TW* dest,const Lobby_Record_TW* src) {
    auto assign=[](game_stl::WString& d,const game_stl::WString& v) { if(&d!=&v) leaf::Assign_Wide_Text_TC(&d,v.c_str(),v.Size); };
    assign(dest->Name,src->Name); assign(dest->Description,src->Description); assign(dest->Map,src->Map);
    dest->First=src->First; dest->Second=src->Second; dest->Mode=src->Mode;
    assign(dest->Version,src->Version); assign(dest->Mod,src->Mod);
    for(unsigned i=0;i<7;++i) dest->Values[i]=src->Values[i];
    assign(dest->Extra,src->Extra); for(unsigned i=0;i<2;++i) dest->EndValues[i]=src->EndValues[i]; for(unsigned i=0;i<2;++i) dest->Flags[i]=src->Flags[i];
}
}
namespace leaf {
void Populate_Sample_List_TW() {
    auto name=Samples_List_Name_TW();
    engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),&name,0); game_stl::Tidy(&name);
    const auto id=*reimpl::at<std::int32_t>(0x140a11f2c);
    if(id>=0) {
        auto* samples=static_cast<Samples_TW*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),id));
        if(samples) {
            const auto count=static_cast<std::int32_t>(samples->Names.size());
            for(std::int32_t i=0;i<count;++i) {
                const char* text=samples->Names.First[i].c_str(); if(!text) continue;
                game_stl::String narrow{}; narrow.Capacity=15; Assign_String_TA(&narrow,text,std::strlen(text));
                game_stl::WString wide; Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)); game_stl::Tidy(&narrow);
                name=Samples_List_Name_TW(); auto* first=engine::graphics::Palette_Color(1); auto* second=engine::graphics::Palette_Color(1);
                Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&name),&wide,static_cast<std::uint32_t>(i),second,first,0,0,0,0);
                game_stl::Tidy(&name); game_stl::Tidy(&wide);
            }
        }
    }
    name=Samples_List_Name_TW(); engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),&name); game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400f9080,leaf::Populate_Sample_List_TW);
void Sort_Lobby_Records_TW() {
    const auto count=*reimpl::at<std::int32_t>(0x140a11858); if(count<=0) return;
    auto** base=reimpl::at<Lobby_Record_TW*>(0x140a11850);
    for(std::int32_t pass=0;pass<count;++pass) for(std::int32_t i=0;i<count-1;++i) {
        if(Compare_Lobby_Records_MH(*base+i,*base+i+1)<=0) continue;
        auto* src=*base+i; Lobby_Record_TW temp;
        Copy_Construct_WString(&temp.Name,&src->Name); Copy_Construct_WString(&temp.Description,&src->Description); Copy_Construct_WString(&temp.Map,&src->Map);
        temp.First=src->First; temp.Second=src->Second; temp.Mode=src->Mode;
        Copy_Construct_WString(&temp.Version,&src->Version); Copy_Construct_WString(&temp.Mod,&src->Mod);
        for(unsigned k=0;k<7;++k) temp.Values[k]=src->Values[k];
        Copy_Construct_WString(&temp.Extra,&src->Extra); for(unsigned k=0;k<2;++k) temp.EndValues[k]=src->EndValues[k]; for(unsigned k=0;k<2;++k) temp.Flags[k]=src->Flags[k];
        auto* left=*base+i; auto* right=*base+i+1; Assign_Lobby_Record_TW(left,right);
        right=*base+i+1; Assign_Lobby_Record_TW(right,&temp);
        Tidy_WString_Member_Entry(&temp.Extra); Tidy_WString_Member_Entry(&temp.Mod); Tidy_WString_Member_Entry(&temp.Version);
        Tidy_WString_Member_Entry(&temp.Map); Tidy_WString_Member_Entry(&temp.Description); Tidy_WString_Member_Entry(&temp.Name);
    }
}
REIMPL_REPLACE(0x1400c2d10,leaf::Sort_Lobby_Records_TW);
}

#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include <xmmintrin.h>
namespace {
struct Qword_Node_TW { Qword_Node_TW* Next; Qword_Node_TW* Prev; std::uint64_t Key; void* Value; };
static_assert(offsetof(Qword_Node_TW,Key)==0x10);
static_assert(offsetof(Qword_Node_TW,Value)==0x18);
struct Qword_Bucket_TW { Qword_Node_TW* First; Qword_Node_TW* Last; };
struct Qword_Map_TW { std::uint8_t Flag; unsigned char Pad[3]; float MaxLoad; Qword_Node_TW* Head; std::uint64_t Size; game_stl::Vector<Qword_Node_TW*> Buckets; std::uint64_t Mask,Count; };
static_assert(sizeof(Qword_Map_TW)==0x40);
static_assert(offsetof(Qword_Map_TW,Flag)==0);
static_assert(offsetof(Qword_Map_TW,MaxLoad)==4);
static_assert(offsetof(Qword_Map_TW,Head)==8);
static_assert(offsetof(Qword_Map_TW,Size)==0x10);
static_assert(offsetof(Qword_Map_TW,Buckets)==0x18);
static_assert(offsetof(Qword_Map_TW,Mask)==0x30);
static_assert(offsetof(Qword_Map_TW,Count)==0x38);
Qword_Node_TW* Find_Qword_TW(Qword_Map_TW* map,std::uint64_t key) {
    auto* buckets=reinterpret_cast<Qword_Bucket_TW*>(map->Buckets.First); auto& bucket=buckets[Hash_Id_TW(static_cast<std::int32_t>(key))&map->Mask]; auto* node=bucket.Last;
    if(node==map->Head) return nullptr;
    while(node->Key>key) { if(node==bucket.First) return nullptr; node=node->Prev; }
    return node->Key<key || node==map->Head?nullptr:node;
}
Settings_Node_TW* Find_Integer_TW(Settings_Map_TW* map,std::int32_t key) {
    auto& bucket=map->Buckets[Hash_Id_TW(key)&map->Mask]; auto* node=bucket.Last; if(node==map->Head) return nullptr;
    while(node->Key>key) { if(node==bucket.First) return nullptr; node=node->Prev; }
    return !node || node==map->Head || node->Key<key?nullptr:node;
}
struct Goal_Type_TW { std::uint64_t Key; unsigned char Pad[0x20]; std::int32_t Id; unsigned char Gap[4]; float Limit; };
static_assert(offsetof(Goal_Type_TW,Key)==0);
static_assert(offsetof(Goal_Type_TW,Id)==0x28);
static_assert(offsetof(Goal_Type_TW,Limit)==0x30);
struct Budget_Goal_TW { unsigned char Pad[0x48]; Goal_Type_TW** Type; float Priority; unsigned char Gap[4]; std::uint64_t OuterKey; unsigned char Gap60[0x1c]; float Maximum; };
static_assert(offsetof(Budget_Goal_TW,Type)==0x48);
static_assert(offsetof(Budget_Goal_TW,Priority)==0x50);
static_assert(offsetof(Budget_Goal_TW,OuterKey)==0x58);
static_assert(offsetof(Budget_Goal_TW,Maximum)==0x7c);
struct Goal_Registry_TW { Qword_Map_TW Outer; Settings_Map_TW ById; };
static_assert(offsetof(Goal_Registry_TW,Outer)==0);
static_assert(offsetof(Goal_Registry_TW,ById)==0x40);
struct Budget_Record_TW { unsigned char Base[0x28]; float BaseAmount,Extra,Limit,Fraction,Used,Allocated; std::uint32_t State; std::uint8_t Active; unsigned char Gap[3]; Budget_Goal_TW* Goal; };
static_assert(offsetof(Budget_Record_TW,BaseAmount)==0x28);
static_assert(offsetof(Budget_Record_TW,Extra)==0x2c);
static_assert(offsetof(Budget_Record_TW,Limit)==0x30);
static_assert(offsetof(Budget_Record_TW,Fraction)==0x34);
static_assert(offsetof(Budget_Record_TW,Used)==0x38);
static_assert(offsetof(Budget_Record_TW,Allocated)==0x3c);
static_assert(offsetof(Budget_Record_TW,State)==0x40);
static_assert(offsetof(Budget_Record_TW,Active)==0x44);
static_assert(offsetof(Budget_Record_TW,Goal)==0x48);
struct Budget_Category_TW { unsigned char Pad[0x44]; float Available,Proportion; unsigned char Gap[8]; float Mean; std::int32_t Count; unsigned char Gap5c[12]; game_stl::Vector<Budget_Record_TW*> Goals; };
static_assert(offsetof(Budget_Category_TW,Available)==0x44);
static_assert(offsetof(Budget_Category_TW,Proportion)==0x48);
static_assert(offsetof(Budget_Category_TW,Mean)==0x54);
static_assert(offsetof(Budget_Category_TW,Count)==0x58);
static_assert(offsetof(Budget_Category_TW,Goals)==0x68);
struct Budget_Controller_TW { unsigned char Pad[0x34]; std::int32_t Disabled; };
static_assert(offsetof(Budget_Controller_TW,Disabled)==0x34);
struct Budget_TW { unsigned char Pad[0x28]; Settings_Map_TW Categories; unsigned char Gap60[0x10]; float DefaultLimit; unsigned char Gap74[4]; Budget_Controller_TW* Controller; };
static_assert(offsetof(Budget_TW,Categories)==0x28);
static_assert(offsetof(Budget_TW,DefaultLimit)==0x70);
static_assert(offsetof(Budget_TW,Controller)==0x78);
float Min_SSE_TW(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_SSE_TW(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
}
namespace leaf {
std::uintptr_t Register_Goal_TW(void* self,void* value) {
    auto* p=static_cast<Goal_Registry_TW*>(self); auto** incoming=static_cast<Budget_Goal_TW**>(value);
    const auto outer_key=(*incoming)->OuterKey; const auto type_key=reinterpret_cast<std::uint64_t>(*(*incoming)->Type); // the type pointer itself (0x1407214bb)
    auto* found=Find_Qword_TW(&p->Outer,outer_key); Qword_Map_TW* inner;
    if(found) inner=static_cast<Qword_Map_TW*>(found->Value);
    else {
        inner=static_cast<Qword_Map_TW*>(game_stl::Game_New(64));
        if(inner) {
            inner->Flag=0; inner->MaxLoad=0; inner->Head=nullptr; inner->Size=0;
            auto* head=static_cast<Qword_Node_TW*>(game_stl::Game_New(32)); head->Next=head; head->Prev=head; inner->Head=head;
            inner->Buckets={}; inner->Mask=7; inner->Count=8; inner->MaxLoad=1;
            Assign_Qword_Storage_KO(&inner->Buckets,16,reinterpret_cast<std::uint64_t>(head));
        }
        struct Pair { std::uint64_t Key; void* Value; } pair{outer_key,inner}; void* iter[2]; Insert_Identity_Pair_NZ(self,iter,&pair);
    }
    auto* existing=Find_Qword_TW(inner,type_key); Budget_Goal_TW* goal=nullptr;
    // Signatures from call sites 140721669/6ab/6cd/7ca (AddRef slot 0), 1407217ed (Release slot 1): RCX only, result ignored.
    using Ref=void(*)(void*);
    if(existing) {
        if(existing->Value) { goal=static_cast<Budget_Goal_TW*>(existing->Value); (*static_cast<Ref**>(static_cast<void*>(goal)))[0](goal); }
        const float priority=(*incoming)->Priority;
        if(priority>goal->Priority) { Clamp_Store_Value_50(goal,priority); goal->Type=(*incoming)->Type; }
    } else {
        goal=*incoming; if(goal) (*static_cast<Ref**>(static_cast<void*>(goal)))[0](goal);
        tiny::Set_Qword_Field<0x88>(goal,reinterpret_cast<std::uint64_t>(self));
        struct Pair { std::uint64_t Key; void* Value; } pair{type_key,goal}; if(goal) (*static_cast<Ref**>(static_cast<void*>(goal)))[0](goal);
        void* iter[2]; Insert_Lua_Value_NC(inner,iter,&pair);
        const auto id=(*goal->Type)->Id; auto* node=Find_Integer_TW(&p->ById,id); game_stl::Vector<Budget_Goal_TW*>* vector;
        if(node) vector=static_cast<game_stl::Vector<Budget_Goal_TW*>*>(node->Value);
        else {
            vector=static_cast<game_stl::Vector<Budget_Goal_TW*>*>(game_stl::Game_New(24)); if(vector) *vector={};
            struct PairInt { std::int32_t Key; unsigned char Pad[4]; void* Value; } id_pair; id_pair.Key=id; id_pair.Value=vector;
            void* output[2]; Insert_Integer_Pointer_QJ(&p->ById,output,&id_pair);
        }
        if(vector->Last!=vector->End) { *vector->Last=goal; (*static_cast<Ref**>(static_cast<void*>(goal)))[0](goal); ++vector->Last; }
        else Insert_Reference_SV(vector,vector->Last,&goal);
        if(pair.Value) (*static_cast<Ref**>(pair.Value))[1](pair.Value);
    }
    // Signature from tail 14072180f: RAX forwarded, other positions don't-care after preceding calls.
    using Release=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    return (*static_cast<Release**>(static_cast<void*>(goal)))[1](goal,0,0,0);
}
REIMPL_REPLACE(0x140721480,leaf::Register_Goal_TW);
void Allocate_Goal_Budget_TW(void* self,void* object) {
    auto* p=static_cast<Budget_TW*>(self); auto* goal=static_cast<Budget_Goal_TW*>(object); if(p->Controller->Disabled) return;
    const auto key=(*goal->Type)->Id; auto* node=Find_Integer_TW(&p->Categories,key); if(!node) return;
    auto* record=static_cast<Budget_Record_TW*>(Find_Entry_For_Object_KM(self,goal));
    if(record) { record->Active=0; goal=record->Goal; }
    else {
        record=static_cast<Budget_Record_TW*>(game_stl::Game_New(0x50));
        if(record) {
            Construct_AIDiagnostics_Object21(record); engine::ai::Install_Budget_Goal_Table(record); // AIBudgetClass::BudgetedGoalStruct.
            record->BaseAmount=Get_Mode_Gated_Float_MS(goal); record->Extra=0; record->Used=0; record->Allocated=0; record->State=0; record->Active=0; record->Goal=goal;
            // Signature from call site 140610e83: RCX goal only; AddRef slot 0, result ignored.
            (*static_cast<void(***)(void*)>(static_cast<void*>(goal)))[0](goal);
            const auto limit=(*goal->Type)->Limit; record->Limit=limit==-1.0f?goal->Maximum:Min_SSE_TW(goal->Maximum,limit);
        }
        auto* category=static_cast<Budget_Category_TW*>(node->Value); void* iterator[2];
        auto** inserted=static_cast<Settings_Node_TW**>(Insert_Integer_Pointer_QL(&p->Categories,iterator,reinterpret_cast<const std::uint32_t*>(&key)));
        category->Mean*=static_cast<float>(static_cast<Budget_Category_TW*>((*inserted)->Value)->Count);
        category=static_cast<Budget_Category_TW*>(node->Value); auto* vector=&category->Goals;
        if(vector->Last!=vector->End) *vector->Last++=record; else Insert_Qword_Vector_TB(vector,vector->Last,reinterpret_cast<const std::uint64_t*>(&record));
        category=static_cast<Budget_Category_TW*>(node->Value); category->Mean+=record->Limit;
        category=static_cast<Budget_Category_TW*>(node->Value);
        inserted=static_cast<Settings_Node_TW**>(Insert_Integer_Pointer_QL(&p->Categories,iterator,reinterpret_cast<const std::uint32_t*>(&key)));
        auto* counted=static_cast<Budget_Category_TW*>((*inserted)->Value); counted->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(counted->Count)+1); category->Mean/=static_cast<float>(counted->Count);
    }
    reimpl::original<void(*)(void*,void*)>(0x140693720)(goal,self);
    float requested=(Max_SSE_TW(0,record->BaseAmount)+record->Extra)-record->Used;
    auto* category=static_cast<Budget_Category_TW*>(node->Value);
    if(0>requested) { category->Available-=requested; record->Used=requested+record->Used; requested=0; }
    category=static_cast<Budget_Category_TW*>(node->Value); category->Available-=requested; record->Allocated=requested;
    category=static_cast<Budget_Category_TW*>(node->Value); float refund=0;
    if(0>category->Available) { const float deficit=-category->Available; refund=deficit>requested?requested:deficit; category->Available+=refund; record->Allocated-=refund; }
    // COMISS jb includes unordered at 140610ffc / 140611058.
    if(!(0>=record->Limit)) record->Fraction=refund/record->Limit;
    else if(p->DefaultLimit>0) record->Fraction=refund/p->DefaultLimit; else record->Fraction=0;
    category=static_cast<Budget_Category_TW*>(node->Value); category->Proportion-=record->Fraction;
    category=static_cast<Budget_Category_TW*>(node->Value);
    if(0>category->Proportion && 0>=category->Available) {
        record->Fraction=Max_SSE_TW(category->Proportion+record->Fraction,0);
        category=static_cast<Budget_Category_TW*>(node->Value); const float adjustment=category->Proportion*(!(0>=record->Limit)?record->Limit:p->DefaultLimit);
        category->Available+=adjustment; record->Allocated-=adjustment; static_cast<Budget_Category_TW*>(node->Value)->Proportion=0;
    }
}
REIMPL_REPLACE(0x140610d30,leaf::Allocate_Goal_Budget_TW);
}

#include <d3d9.h>
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
namespace {
struct Window_Node_TW { Window_Node_TW* Left; Window_Node_TW* Parent; Window_Node_TW* Right; std::uint8_t Color,Nil; unsigned char Pad[6]; HWND Window; };
static_assert(offsetof(Window_Node_TW,Left)==0);
static_assert(offsetof(Window_Node_TW,Parent)==8);
static_assert(offsetof(Window_Node_TW,Right)==16);
static_assert(offsetof(Window_Node_TW,Nil)==0x19);
static_assert(offsetof(Window_Node_TW,Window)==0x20);
struct Window_Record_TW { HWND Key; HWND Window; RECT WindowRect,ClientRect; IDirect3DSwapChain9* Chain; };
static_assert(sizeof(Window_Record_TW)==56);
static_assert(offsetof(Window_Record_TW,Key)==0);
static_assert(offsetof(Window_Record_TW,Window)==8);
static_assert(offsetof(Window_Record_TW,WindowRect)==0x10);
static_assert(offsetof(Window_Record_TW,ClientRect)==0x20);
static_assert(offsetof(Window_Record_TW,Chain)==0x30);
struct Triple_TW { float X,Y,Z; };
static_assert(sizeof(Triple_TW)==12);
static_assert(offsetof(Triple_TW,X)==0);
static_assert(offsetof(Triple_TW,Y)==4);
static_assert(offsetof(Triple_TW,Z)==8);
struct Path_Point_TW { Triple_TW Position; std::int32_t Count; Triple_TW Offset; unsigned char Pad[12]; std::int32_t Kind; };
static_assert(sizeof(Path_Point_TW)==44);
static_assert(offsetof(Path_Point_TW,Position)==0);
static_assert(offsetof(Path_Point_TW,Count)==12);
static_assert(offsetof(Path_Point_TW,Offset)==16);
static_assert(offsetof(Path_Point_TW,Kind)==40);
struct Path_TW { unsigned char Pad[0x50]; void* Terrain; unsigned char Gap58[0x40]; Path_Point_TW* Points; unsigned char Gapa0[0x40]; std::uint8_t* Flags; unsigned char Gape8[0x10]; game_stl::Vector<Triple_TW> Positions; game_stl::Vector<Triple_TW> Normals; };
static_assert(offsetof(Path_TW,Terrain)==0x50);
static_assert(offsetof(Path_TW,Points)==0x98);
static_assert(offsetof(Path_TW,Flags)==0xe0);
static_assert(offsetof(Path_TW,Positions)==0xf8);
static_assert(offsetof(Path_TW,Normals)==0x110);
void Append_Triple_TW(game_stl::Vector<Triple_TW>* vector,const Triple_TW& v) { if(vector->Last!=vector->End) *vector->Last++=v; else leaf::Insert_Triple_Vector_TB(vector,vector->Last,&v); }
}
namespace leaf {

void Emit_Path_Corner_TW(void* self,std::int32_t index,float* simple,float* corner) {engine::graphics::Emit_Spline_Path_Join(self,index,simple,corner);}
REIMPL_REPLACE(0x14015a8f0,leaf::Emit_Path_Corner_TW);
}

#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
namespace {
struct Modifier_Record_TW { float Value; std::uint32_t Expiry,Hash; unsigned char Padding[4]; leaf_h::RecordKey Key; };
static_assert(sizeof(Modifier_Record_TW)==48);
static_assert(offsetof(Modifier_Record_TW,Value)==0);
static_assert(offsetof(Modifier_Record_TW,Expiry)==4);
static_assert(offsetof(Modifier_Record_TW,Hash)==8);
static_assert(offsetof(Modifier_Record_TW,Key)==16);
struct Modifier_Target_TW { unsigned char Pad[12]; std::int32_t Id; unsigned char Gap[8]; unsigned char FirstTree[32],SecondTree[32]; unsigned char Gap58[8]; unsigned char ThirdTree[32]; };
static_assert(offsetof(Modifier_Target_TW,Id)==12);
static_assert(offsetof(Modifier_Target_TW,FirstTree)==0x18);
static_assert(offsetof(Modifier_Target_TW,SecondTree)==0x38);
static_assert(offsetof(Modifier_Target_TW,ThirdTree)==0x60);
struct Modifier_Owner_TW { unsigned char Pad[0x178]; float First,Second,Third; std::int32_t Key; unsigned char Gap[8]; void* Owner; std::uint8_t All; };
static_assert(offsetof(Modifier_Owner_TW,First)==0x178);
static_assert(offsetof(Modifier_Owner_TW,Second)==0x17c);
static_assert(offsetof(Modifier_Owner_TW,Third)==0x180);
static_assert(offsetof(Modifier_Owner_TW,Key)==0x184);
static_assert(offsetof(Modifier_Owner_TW,Owner)==0x190);
static_assert(offsetof(Modifier_Owner_TW,All)==0x198);
bool Add_Modifier_TW(void* tree,const std::int32_t* key,const leaf_h::RecordKey& object,float value) {
    auto* vector=static_cast<game_stl::Vector<Modifier_Record_TW>*>(leaf::Tree_Vector_Value_TA(tree,key));
    for(auto* record=vector->First;record!=vector->Last;++record) if(leaf_h::Record_Key_Equal(&record->Key,&object)) return false;
    const auto duration=(-1.0f);
    vector=static_cast<game_stl::Vector<Modifier_Record_TW>*>(leaf::Tree_Vector_Value_TA(tree,key)); if(vector->capacity()<16) leaf::Rebuild_Key_Vector_KQ(vector,16);
    std::uint32_t expiry=0;
    if(duration>0) {
        const auto tick=reimpl::original<std::uint32_t(*)()>(0x1404c2030)(); const float frequency=reimpl::original<float(*)()>(0x1404c2050)();
        expiry=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(frequency*duration+0.5f)))+tick;
    } else if(duration==(-0x1p+0f)) expiry=0xffffffffU;
    Modifier_Record_TW record; record.Value=value; record.Expiry=expiry; leaf::Copy_Object_Key_Record_Entry(&record.Key,&object);
    record.Hash=leaf::crc32_bytes_Entry("",0,0);
    if(vector->Last==vector->End) leaf::Insert_Key_Triple_TE(vector,vector->Last,&record);
    else { vector->Last->Value=record.Value; vector->Last->Expiry=record.Expiry; vector->Last->Hash=record.Hash; leaf::Copy_Object_Key_Record_Entry(&vector->Last->Key,&record.Key); ++vector->Last; }
    leaf::Clear_Object_Key_Record(&record.Key); return true;
}
}
namespace leaf {
std::uint8_t Apply_Object_Modifiers_TW(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return 0;
    // Signature from call site 14070400b: RCX mode, untouched entry RDX/R8/R9; full RAX used.
    using Query=void*(*)(void*,void*,std::uintptr_t,std::uintptr_t);
    auto* controller=(*static_cast<Query**>(mode))[40](mode,object,pass_r8,pass_r9); if(!controller) return 0;
    auto* p=static_cast<Modifier_Owner_TW*>(self); leaf_h::RecordKey key; Init_Object_Key_From_Name(self,&key,object,0);
    const auto id=static_cast<Object_Source_TW*>(object)->Id; game_stl::Vector<Modifier_Target_TW*> targets;
    Collect_List_Entries_By_Owner_CS(controller,&targets,p->Owner,static_cast<std::uint32_t>(id)); std::uint8_t changed=0;
    for(auto** it=targets.First;it!=targets.Last;++it) {
        auto* target=*it; if(!target || (!p->All && target->Id!=id)) continue;
        // Capture the first delta before the equality scan, as XMM7 at 140704106.
        const auto first=p->First;
        if(first!=1.0f) changed|=static_cast<std::uint8_t>(Add_Modifier_TW(target->FirstTree,&p->Key,key,first-1.0f));
        if(p->Second!=0) {
            // The second value is reloaded after the reserve/duration work, unlike the first and third.
            auto* vector=static_cast<game_stl::Vector<Modifier_Record_TW>*>(Tree_Vector_Value_TA(target->SecondTree,&p->Key)); bool exists=false;
            for(auto* r=vector->First;r!=vector->Last;++r) if(leaf_h::Record_Key_Equal(&r->Key,&key)) { exists=true; break; }
            if(!exists) {
                const auto duration=(-1.0f); vector=static_cast<game_stl::Vector<Modifier_Record_TW>*>(Tree_Vector_Value_TA(target->SecondTree,&p->Key)); if(vector->capacity()<16) Rebuild_Key_Vector_KQ(vector,16);
                std::uint32_t expiry=0; if(duration>0) { const auto tick=reimpl::original<std::uint32_t(*)()>(0x1404c2030)(); const auto frequency=reimpl::original<float(*)()>(0x1404c2050)(); expiry=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(frequency*duration+0.5f)))+tick; } else if(duration==(-0x1p+0f)) expiry=0xffffffffU;
                Modifier_Record_TW record; record.Value=p->Second; record.Expiry=expiry; Copy_Object_Key_Record_Entry(&record.Key,&key); record.Hash=crc32_bytes_Entry("",0,0);
                if(vector->Last==vector->End) Insert_Key_Triple_TE(vector,vector->Last,&record); else { vector->Last->Value=record.Value; vector->Last->Expiry=record.Expiry; vector->Last->Hash=record.Hash; Copy_Object_Key_Record_Entry(&vector->Last->Key,&record.Key); ++vector->Last; }
                Clear_Object_Key_Record(&record.Key); changed=1;
            }
        }
        const auto third=p->Third; if(third!=1.0f) changed|=static_cast<std::uint8_t>(Add_Modifier_TW(target->ThirdTree,&p->Key,key,third-1.0f));
    }
    if(targets.First) game_stl::Free_Storage(&targets); Clear_Object_Key_Record(&key); return changed;
}
REIMPL_REPLACE(0x140703fe0,leaf::Apply_Object_Modifiers_TW);
}

#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
namespace {
struct Blend_Renderer_TW { unsigned char Pad[0xc0]; void* Renderer; };
static_assert(offsetof(Blend_Renderer_TW,Renderer)==0xc0);
struct Blend_TW { unsigned char Pad[8]; Blend_Renderer_TW* Owner; unsigned char Gap10[4]; std::uint32_t Stride,Format; unsigned char Gap1c[4]; void* Buffer; unsigned char Gap28[0x28]; float Offset[2],Scale[2]; unsigned char Gap60[0x10]; void** Batches; std::int32_t Count; unsigned char Gap7c[0x1c]; void* Texture; unsigned char Gapa0[8]; Triple_TW Position; float Width,Height; };
static_assert(offsetof(Blend_TW,Owner)==8);
static_assert(offsetof(Blend_TW,Stride)==0x14);
static_assert(offsetof(Blend_TW,Format)==0x18);
static_assert(offsetof(Blend_TW,Buffer)==0x20);
static_assert(offsetof(Blend_TW,Offset)==0x50);
static_assert(offsetof(Blend_TW,Scale)==0x58);
static_assert(offsetof(Blend_TW,Batches)==0x70);
static_assert(offsetof(Blend_TW,Count)==0x78);
static_assert(offsetof(Blend_TW,Texture)==0x98);
static_assert(offsetof(Blend_TW,Position)==0xa8);
static_assert(offsetof(Blend_TW,Width)==0xb4);
static_assert(offsetof(Blend_TW,Height)==0xb8);
struct Render_Target_TW { unsigned char Pad[0x38]; void* Surface; unsigned char Gap40[0x10]; std::uint32_t Width,Height; };
static_assert(offsetof(Render_Target_TW,Surface)==0x38);
static_assert(offsetof(Render_Target_TW,Width)==0x50);
static_assert(offsetof(Render_Target_TW,Height)==0x54);
struct Camera_TW { float Matrix[12]; float Near,Far; unsigned char Gap38[12]; std::int32_t Kind; unsigned char Gap48[8]; float Bounds[4]; unsigned char Gap60[0x24]; float Inverse[12]; unsigned char Tail[0x340-0xb4]; };
static_assert(sizeof(Camera_TW)==0x340);
static_assert(offsetof(Camera_TW,Matrix)==0);
static_assert(offsetof(Camera_TW,Near)==0x30);
static_assert(offsetof(Camera_TW,Far)==0x34);
static_assert(offsetof(Camera_TW,Kind)==0x44);
static_assert(offsetof(Camera_TW,Bounds)==0x50);
static_assert(offsetof(Camera_TW,Inverse)==0x84);
struct Light_Context_TW { void* VTable; std::int32_t RefCount; unsigned char Pad[4]; float Ambient[3]; float Power; float Weights[2]; float Colors[6][3]; float Directions[3][3]; float SH[27]; };
static_assert(sizeof(Light_Context_TW)==0x100);
static_assert(offsetof(Light_Context_TW,Ambient)==0x10);
static_assert(offsetof(Light_Context_TW,Power)==0x1c);
static_assert(offsetof(Light_Context_TW,Weights)==0x20);
static_assert(offsetof(Light_Context_TW,Colors)==0x28);
static_assert(offsetof(Light_Context_TW,Directions)==0x70);
static_assert(offsetof(Light_Context_TW,SH)==0x94);
struct Render_Statistic_TW { float Count; unsigned char Padding[44]; };
static_assert(sizeof(Render_Statistic_TW)==48);
static_assert(offsetof(Render_Statistic_TW,Count)==0);
}
namespace leaf {
bool Render_Blend_Texture_TW(void* self){return engine::graphics::Bake_Terrain_Patch_Texture(self);}
REIMPL_REPLACE(0x1401b7690,leaf::Render_Blend_Texture_TW);
}

#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ja/leaf_api_ja.hpp"
namespace leaf {
bool Load_Animation_TW(void* self,void* input,const void* name) {return engine::animation::Load_Raw_Clip_Entry(self,input,name);}
}
