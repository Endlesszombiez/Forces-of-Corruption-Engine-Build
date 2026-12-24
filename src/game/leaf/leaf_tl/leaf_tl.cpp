#include "game/behaviors/indigenous_registry.hpp"
#include "game/render/blob.hpp"
#include "game/ai/group_scratch.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/console/commands.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/camera_geometry.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/particle_curves.hpp"
#include "game/render/particle_registry.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>

namespace {
// Original name unknown. 0x14019a810: six 0x30-byte faces, two
// triple vectors per face; the second vector is cleared but stays empty.
struct Triple_TL { float X,Y,Z; };
static_assert(sizeof(Triple_TL)==12);
struct Face_TL { game_stl::Vector<Triple_TL> Points,Auxiliary; };
static_assert(sizeof(Face_TL)==0x30);
static_assert(offsetof(Face_TL,Points)==0);
static_assert(offsetof(Face_TL,Auxiliary)==0x18);
struct Faces_TL { Face_TL* First; Face_TL* Last; Face_TL* End; };
static_assert(offsetof(Faces_TL,First)==0);
static_assert(offsetof(Faces_TL,Last)==8);
}
namespace leaf {
// Pure direct thunk; signature is the recovered target's declaration.
void Lock_Vertex_Ring_TL(std::int32_t count,std::int32_t* index) {
    Lock_Vertex_Ring_TH(count,index);
}
REIMPL_REPLACE(0x14013d6c0,leaf::Lock_Vertex_Ring_TL);

void Build_Box_Faces_TL(void* self,const float* box) {
    auto* faces=static_cast<Faces_TL*>(self);
    const auto bytes=reinterpret_cast<std::uintptr_t>(faces->Last)-reinterpret_cast<std::uintptr_t>(faces->First);
    if (bytes-0x120>=0x30) Resize_Record_Pairs_TE(self,6);
    const float x0=box[0]-box[3],y0=box[1]-box[4],z0=box[2]-box[5];
    const float x1=box[3]+box[0],y1=box[4]+box[1],z1=box[5]+box[2];
    const Triple_TL corners[6][4]={
        {{x0,y0,z1},{x1,y0,z1},{x1,y1,z1},{x0,y1,z1}},
        {{x1,y0,z0},{x1,y1,z0},{x1,y1,z1},{x1,y0,z1}},
        {{x1,y1,z0},{x0,y1,z0},{x0,y1,z1},{x1,y1,z1}},
        {{x0,y1,z0},{x0,y0,z0},{x0,y0,z1},{x0,y1,z1}},
        {{x0,y0,z0},{x1,y0,z0},{x1,y0,z1},{x0,y0,z1}},
        {{x0,y0,z0},{x0,y1,z0},{x1,y1,z0},{x1,y0,z0}}
    };
    for (std::size_t face=0;face<6;++face) {
        Face_TL* current=faces->First+face;
        Resize_Uninitialized_Triples_SV(&current->Points,0);
        Resize_Uninitialized_Triples_SV(&current->Auxiliary,0);
        for (std::size_t vertex=0;vertex<4;++vertex) {
            auto* points=&faces->First[face].Points;
            Triple_TL* end=points->Last;
            if (end==points->End) Insert_Triple_Vector_TB(points,end,&corners[face][vertex]);
            else {
                end->X=corners[face][vertex].X;
                points->Last=end+1;
                end->Y=corners[face][vertex].Y;
                end->Z=corners[face][vertex].Z;
            }
        }
    }
}
REIMPL_REPLACE(0x14019a810,leaf::Build_Box_Faces_TL);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/collision/collision_common.hpp"
#include <cstring>
namespace {
// Original names unknown. Field evidence: 14001faa0 and 1406e0490.
struct Diagnostic_TL { std::uint8_t Pad[0x28]; std::int32_t Mode; std::uint8_t Gap[4]; game_stl::Vector<void*> Items; void* Window; };
static_assert(offsetof(Diagnostic_TL,Mode)==0x28);
static_assert(offsetof(Diagnostic_TL,Items)==0x30);
static_assert(offsetof(Diagnostic_TL,Window)==0x48);
struct Target_Context_TL { std::uint8_t Pad[0x360]; void* Owner; };
static_assert(offsetof(Target_Context_TL,Owner)==0x360);
struct Target_Query_TL { std::uint8_t Pad[0x98]; Target_Context_TL* Context; };
static_assert(offsetof(Target_Query_TL,Context)==0x98);
struct Target_Child_TL { std::uint8_t Pad[0x40]; void* Values; };
static_assert(offsetof(Target_Child_TL,Values)==0x40);
struct Target_Values_TL { std::uint8_t Pad[0x38]; std::uint8_t Map; };
static_assert(offsetof(Target_Values_TL,Map)==0x38);
// alD3dEffectInstance, RTTI at 14081b370/14081b438. Base is 0x30.
struct Effect_TL { std::uint8_t Base[0x30]; void* Effect; game_stl::Vector<std::uint64_t> Values; std::uint64_t Extra; std::uint32_t A,B; };
static_assert(offsetof(Effect_TL,Effect)==0x30);
static_assert(offsetof(Effect_TL,Values)==0x38);
static_assert(offsetof(Effect_TL,Extra)==0x50);
static_assert(offsetof(Effect_TL,A)==0x58);
static_assert(offsetof(Effect_TL,B)==0x5c);
struct Player_Object_TL { std::uint8_t Pad[0x58]; std::int32_t Owner; };
static_assert(offsetof(Player_Object_TL,Owner)==0x58);
struct Player_Wrapper_TL { std::uint8_t Pad[0x60]; Player_Object_TL* Object; };
static_assert(offsetof(Player_Wrapper_TL,Object)==0x60);
struct Owner_Value_TL { std::uint32_t Unused; std::int32_t Owner; };
static_assert(offsetof(Owner_Value_TL,Owner)==4);
struct Cached_Result_TL { std::uint8_t Pad[0x45]; bool Default; std::uint8_t Gap[2]; luascript::LuaVar* Result; };
static_assert(offsetof(Cached_Result_TL,Default)==0x45);
static_assert(offsetof(Cached_Result_TL,Result)==0x48);
struct Selectable_TL { std::uint8_t Pad[0x2b0]; Selectable_TL* Parent; std::uint8_t Gap[0x7b]; std::uint8_t Flag333,Flag334; };
static_assert(offsetof(Selectable_TL,Parent)==0x2b0);
static_assert(offsetof(Selectable_TL,Flag333)==0x333);
static_assert(offsetof(Selectable_TL,Flag334)==0x334);
struct Selection_Source_TL { std::uint8_t Pad[8]; Selectable_TL** Items; std::int32_t Count; };
static_assert(offsetof(Selection_Source_TL,Items)==8);
static_assert(offsetof(Selection_Source_TL,Count)==0x10);
// Reference slots: signatures from call sites 140579372/387/394,
// 1406a1aa8/abd/aca/1b10/1b1e/1b3a/1b4f/1b6c/1b75: only RCX defined;
// RDX is the vtable scratch where present. No result is consumed.
void Add_Reference_TL(void* object) { (*static_cast<void(***)(void*)>(object))[0](object); }
void Release_Reference_TL(void* object) { (*static_cast<void(***)(void*)>(object))[1](object); }
void* Result_Table_TL(luascript::LuaVar* value) {
    auto* table=luascript::Alloc_Lua_Table();
    Add_Reference_TL(value);
    if (table->Value.Last!=table->Value.End) {
        *table->Value.Last=value;
        Add_Reference_TL(value);
        ++table->Value.Last;
    } else leaf::Insert_Ref_Vector_TB(&table->Value,table->Value.Last,&value);
    Release_Reference_TL(value);
    return table;
}
}
namespace leaf {

void Set_Diagnostic_Mode_TL(void* self,const char* text) {
 engine::console::Set_Players_Mode(self,text);
}
REIMPL_REPLACE(0x14001faa0,leaf::Set_Diagnostic_Mode_TL);
bool Query_Target_Key_Count_TL(void* self,void* value,double* result) {
    auto* object=static_cast<Target_Query_TL*>(self); auto* context=object->Context;
    if (!context) return false;
    auto id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    if (manager) {
        // signature from call site 1406e04cf: RCX manager, slot 28; EAX read.
        id=(*static_cast<std::int32_t(***)(void*)>(manager))[28](manager);
        context=object->Context;
    }
    auto* child=static_cast<Target_Child_TL*>(Find_Current_Global_Child_ST(context->Owner,id));
    auto* values=static_cast<Target_Values_TL*>(child->Values);
    if (!values) return false;
    std::uint64_t key=~std::uint64_t{0};
    if (!Lookup_Lua_Pointer_Bits_NL(value,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&key)) return false;
    *result=static_cast<double>(static_cast<std::uint32_t>(Find_Key_Vector_Size_KN(&values->Map,static_cast<std::int32_t>(key))));
    return true;
}
REIMPL_REPLACE(0x1406e0490,leaf::Query_Target_Key_Count_TL);
void* Get_Object_Player_TL(void* self,void* script) {
    auto* wrapper=static_cast<Player_Wrapper_TL*>(self); auto* object=wrapper->Object;
    if (!object) return nullptr;
    std::int32_t owner=object->Owner;
    // signature from call site 14057930d: RCX object, EDX=3, RAX tested; slot 2.
    if ((*reinterpret_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,3))
        owner=static_cast<Owner_Value_TL*>(Get_Cached_Owner_Value_KR(wrapper->Object))->Owner;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner);
    if (!player) return nullptr;
    auto* value=static_cast<luascript::LuaVar*>(Get_Player_Result_QQ(player,script));
    if (!value) return nullptr;
    return Result_Table_TL(value);
}
REIMPL_REPLACE(0x1405792e0,leaf::Get_Object_Player_TL);
void* Consume_Cached_Result_TL(void* self) {
    auto* object=static_cast<Cached_Result_TL*>(self);
    auto* value=object->Result;
    if (!value) {
        auto* result=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
        if (!result) return nullptr;
        result->RefCount=0; engine::lua::Initialize_Bool_Header(result);
        result->Value=object->Default;
        return Result_Table_TL(result);
    }
    Add_Reference_TL(value);
    if (object->Result) { Release_Reference_TL(object->Result); object->Result=nullptr; }
    void* table=Result_Table_TL(value);
    Release_Reference_TL(value);
    return table;
}
REIMPL_REPLACE(0x1406a1a50,leaf::Consume_Cached_Result_TL);
void Collect_Selectable_Objects_TL(void*,void* source,void* output) {
    auto* input=static_cast<Selection_Source_TL*>(source);
    auto* result=static_cast<game_stl::Vector<std::uint64_t>*>(output);
    if (result->Last!=result->First) result->Last=result->First;
    for (std::int32_t i=0;i<input->Count;++i) {
        auto* object=input->Items[i];
        if (!object || object->Flag334==0xff || object->Flag333==0xff) continue;
        // signature from call sites 1400417fb/82a: RCX object, EDX=1, slot 2 returns pointer.
        auto query=[](void* p) { return (*static_cast<void*(***)(void*,std::uint32_t)>(p))[2](p,1); };
        void* type=query(object); if (!type) continue;
        // signature from call site 140041809: RCX type only (RDX vtable scratch), slot 69 reads AL.
        if ((*static_cast<bool(***)(void*)>(type))[69](type)) {
            object=object->Parent; if (!object) continue;
            type=query(object); if (!type) continue;
            // signature from call site 140041838: RCX type only, slot 70 reads AL.
            if (!(*static_cast<bool(***)(void*)>(type))[70](type)) continue;
        }
        const auto value=reinterpret_cast<std::uint64_t>(object);
        bool found=false;
        for (auto* it=result->First;it!=result->Last;++it) if (*it==value) { found=true; break; }
        if (found) continue;
        if (result->Last==result->End) Insert_Qword_Vector_TB(result,result->Last,&value);
        else *result->Last++=value;
    }
}
REIMPL_REPLACE(0x140041780,leaf::Collect_Selectable_Objects_TL);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <algorithm>
namespace {
struct Reference_Collection_TL { std::uint8_t Pad[0x30]; std::uint64_t Identity; std::uint8_t Gap[8]; game_stl::Vector<std::uint64_t> Values; };
static_assert(offsetof(Reference_Collection_TL,Identity)==0x30);
static_assert(offsetof(Reference_Collection_TL,Values)==0x40);
struct Nested_Collection_TL { std::uint8_t Pad[0x30]; std::uint64_t Identity; std::uint8_t Gap[8]; std::uint32_t Value; std::uint8_t Gap44[4]; game_stl::Vector<std::uint64_t> Values; };
static_assert(offsetof(Nested_Collection_TL,Identity)==0x30);
static_assert(offsetof(Nested_Collection_TL,Value)==0x40);
static_assert(offsetof(Nested_Collection_TL,Values)==0x48);
void Append_Saved_TL(game_stl::Vector<std::uint64_t>* vector,std::uint64_t value) {
    if (vector->Last==vector->End) leaf::Insert_Qword_SV(vector,vector->Last,&value);
    else *vector->Last++=value;
}
// The 0x20-byte member is managed by the recovered NameRef routines.
struct Owned_Record_TL { std::uint64_t Key; std::uint8_t NameRef[0x20]; };
static_assert(sizeof(Owned_Record_TL)==0x28);
static_assert(offsetof(Owned_Record_TL,Key)==0);
static_assert(offsetof(Owned_Record_TL,NameRef)==8);
struct Connection_Type_TL { std::uint8_t Pad[0xc4]; std::int8_t Limit; };
static_assert(offsetof(Connection_Type_TL,Limit)==0xc4);
struct Connection_TL { Connection_Type_TL* Type; std::uint32_t State; std::uint8_t Gap[4]; GameObjectClass* Object; float Position[3]; std::uint8_t Gap24[0x18]; std::int32_t Id; };
static_assert(offsetof(Connection_TL,Type)==0);
static_assert(offsetof(Connection_TL,State)==8);
static_assert(offsetof(Connection_TL,Object)==0x10);
static_assert(offsetof(Connection_TL,Position)==0x18);
static_assert(offsetof(Connection_TL,Id)==0x3c);
struct Connection_Owner_TL { std::uint8_t Pad[0x70]; Connection_TL** Items; std::int32_t Count; };
static_assert(offsetof(Connection_Owner_TL,Items)==0x70);
static_assert(offsetof(Connection_Owner_TL,Count)==0x78);
}
namespace leaf {
std::uint32_t Load_Reference_Collection_TL(void* self,void* context,void* input) {
    auto* object=static_cast<Reference_Collection_TL*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t ok=1;
    while (reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: ok &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self,context,reader)); break;
        case 1:
            while(reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id()==3) {
                    std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(&object->Identity):0);
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 2: {
            auto* values=&object->Values; values->Last=values->First;
            std::uint8_t good=1; std::uint64_t saved;
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id()==3) {
                    good &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    if (good) Append_Saved_TL(values,saved);
                }
                reader->Close_Micro_Chunk();
            }
            if (good) for (std::uint32_t i=0;i<values->size();++i)
                Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(values->First+i),0x40,values->First[i],0,0);
            ok &= good;
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1406c68e0,leaf::Load_Reference_Collection_TL);
std::uint32_t Load_Nested_Reference_Collection_TL(void* self,void* context,void* input) {
    auto* object=static_cast<Nested_Collection_TL*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: ok &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self,context,reader)); break;
        case 1:
            while(reader->Open_Chunk()) {
                switch(reader->Cur_Chunk_Id()) {
                case 2: {
                    auto* values=&object->Values; values->Last=values->First;
                    std::uint8_t good=1; std::uint64_t saved;
                    while(reader->Open_Micro_Chunk()) {
                        if(reader->Cur_Micro_Chunk_Id()==3) {
                            good &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                            if(good) Append_Saved_TL(values,saved);
                        }
                        reader->Close_Micro_Chunk();
                    }
                    if(good) for(std::uint32_t i=0;i<values->size();++i)
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(values->First+i),values->First[i],0,0);
                    ok &= good;
                    break;
                }
                case 3:
                    while(reader->Open_Micro_Chunk()) {
                        switch(reader->Cur_Micro_Chunk_Id()) {
                        case 4: reader->Read(&object->Value,4,nullptr); break; // Result deliberately ignored.
                        case 5: {
                            std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                            foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(&object->Identity):0);
                            break;
                        }
                        default: ok=0; break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    break;
                default: ok=0; break;
                }
                reader->Close_Chunk();
            }
            break;
        default: ok=0; break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14069d630,leaf::Load_Nested_Reference_Collection_TL);
void Assign_Owned_Records_TL(void* self,void* first,void* last) {
    auto* vector=static_cast<game_stl::Vector<Owned_Record_TL>*>(self);
    auto* source=static_cast<Owned_Record_TL*>(first); auto* end=static_cast<Owned_Record_TL*>(last);
    auto* destination=vector->First;
    const auto count=static_cast<std::uint64_t>(end-source);
    auto existing=vector->size();
    if(count>existing) {
        if(count>vector->capacity()) { Discard_And_Grow_Owned40_ST(self,count); destination=vector->First; existing=0; }
        auto* middle=source+existing;
        for(;source!=middle;++source,++destination) {
            destination->Key=source->Key; Assign_And_Set_Flag_LS_Entry(destination->NameRef,source->NameRef);
        }
        destination=vector->Last;
        for(;source!=end;++source,++destination) {
            destination->Key=source->Key; Construct_NameRef_Vector_Compare_Then_Register(destination->NameRef,source->NameRef);
            vector->Last=destination+1; // Publish each successfully registered suffix.
        }
        vector->Last=destination;
    } else {
        auto* newEnd=destination+count;
        for(;source!=end;++source,++destination) {
            destination->Key=source->Key; Assign_And_Set_Flag_LS_Entry(destination->NameRef,source->NameRef);
        }
        for(auto* it=newEnd;it!=vector->Last;++it) Remove_From_Global_Vector_Then_Destroy(it->NameRef);
        vector->Last=newEnd;
    }
}
REIMPL_REPLACE(0x140366050,leaf::Assign_Owned_Records_TL);
bool Limit_Concurrent_Connections_TL(void* self,void* candidate,const float* position) {
    auto* owner=static_cast<Connection_Owner_TL*>(self); auto* current=static_cast<Connection_TL*>(candidate);
    if(!current || !current->Type || !current->Type->Limit) return false;
    auto* type=current->Type;
    const std::int64_t count=owner->Count;
    std::int32_t matched=0,index=-1; float farthest=0;
    const float x=*audio::Primary_Audio_Field<float,0x1000>(),y=*audio::Primary_Audio_Field<float,0x1004>(),z=*audio::Primary_Audio_Field<float,0x1008>();
    for(std::int64_t i=0;i<count;++i) {
        auto* item=owner->Items[i];
        if(!item || item==current || item->Type!=type || item->State-2>1 || item->Id==-1) continue;
        ++matched;
        float out[3]; const float* p=item->Position;
        if(item->Object) p=gameobject::Get_Position_With_Type_Offset(item->Object,out);
        const float dx=p[0]-x,dy=p[1]-y,dz=p[2]-z;
        const float distance=(dx*dx+dy*dy)+dz*dz;
        if(index==-1 || distance>farthest) { index=static_cast<std::int32_t>(i); farthest=distance; }
    }
    if(!matched || matched<type->Limit) return true;
    const float dx=position[0]-x,dy=position[1]-y,dz=position[2]-z;
    if((dx*dx+dy*dy)+dz*dz>farthest) return false;
    Reset_Connection_SZ(audio::Primary_Audio_Field<void,0x490>(),owner->Items[index]->Id);
    return true;
}
REIMPL_REPLACE(0x1402d3f80,leaf::Limit_Concurrent_Connections_TL);
}

#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/foundation/random_hash.hpp"
#include <immintrin.h>
namespace {
// Original names unknown; all fields are observed in 1405310b0.
struct Enable_State_TL { std::uint8_t Pad[0x38]; std::int32_t Enabled; };
static_assert(offsetof(Enable_State_TL,Enabled)==0x38);
struct Enable_Type_TL { std::uint8_t Pad[0x11c]; std::int32_t Id; std::uint8_t Gap[0xafc]; float Fraction; };
static_assert(offsetof(Enable_Type_TL,Id)==0x11c);
static_assert(offsetof(Enable_Type_TL,Fraction)==0xc1c);
struct Enable_Object_TL { std::uint8_t Pad[0x120]; Enable_State_TL* State; std::uint8_t Gap[0x170]; Enable_Type_TL* Type; };
static_assert(offsetof(Enable_Object_TL,State)==0x120);
static_assert(offsetof(Enable_Object_TL,Type)==0x298);
struct Named_Record_TL { std::int32_t Kind; std::uint8_t Pad[4]; game_stl::String First,Second; };
static_assert(sizeof(Named_Record_TL)==0x48);
static_assert(offsetof(Named_Record_TL,Kind)==0);
static_assert(offsetof(Named_Record_TL,First)==8);
static_assert(offsetof(Named_Record_TL,Second)==0x28);
struct Dynamic_Pointers_TL { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Dynamic_Pointers_TL)==0x18);
static_assert(offsetof(Dynamic_Pointers_TL,Data)==8);
static_assert(offsetof(Dynamic_Pointers_TL,Count)==0x10);
static_assert(offsetof(Dynamic_Pointers_TL,Capacity)==0x14);
struct Named_Records_TL { std::uint8_t Pad[0x10]; Dynamic_Pointers_TL Pending,Active; std::uint8_t Enabled; };
static_assert(offsetof(Named_Records_TL,Pending)==0x10);
static_assert(offsetof(Named_Records_TL,Active)==0x28);
static_assert(offsetof(Named_Records_TL,Enabled)==0x40);
struct Story_Record_TL {
    std::uint8_t Pad[0x3c]; std::uint32_t Value;
    std::uint8_t Gap40[0xc]; std::uint8_t Flag4c,Flag4d,Gap4e,Flag4f;
    game_stl::String Names[15];
    game_stl::String Text;
    std::uint8_t Gap250[0x70]; game_stl::Vector<game_stl::WString> Lines;
    std::uint8_t Gap2d8[0x2c]; std::uint32_t Value304;
    std::uint8_t Gap308[0x58]; std::uint32_t Value360,Value364;
    std::uint8_t Gap368[4]; std::uint8_t Flag36c;
};
static_assert(offsetof(Story_Record_TL,Value)==0x3c);
static_assert(offsetof(Story_Record_TL,Flag4c)==0x4c);
static_assert(offsetof(Story_Record_TL,Flag4d)==0x4d);
static_assert(offsetof(Story_Record_TL,Flag4f)==0x4f);
static_assert(offsetof(Story_Record_TL,Names)==0x50);
static_assert(offsetof(Story_Record_TL,Text)==0x230);
static_assert(offsetof(Story_Record_TL,Lines)==0x2c0);
static_assert(offsetof(Story_Record_TL,Value304)==0x304);
static_assert(offsetof(Story_Record_TL,Value360)==0x360);
static_assert(offsetof(Story_Record_TL,Value364)==0x364);
static_assert(offsetof(Story_Record_TL,Flag36c)==0x36c);
struct Triangle_TL { std::int32_t Index[3]; };
static_assert(sizeof(Triangle_TL)==12);
struct Split_TL {
    std::int32_t Axis; float Plane,Cost;
    float LowMin[3],LowMax[3],HighMin[3],HighMax[3];
    std::uint8_t Gap[4]; game_stl::Vector<std::uint32_t> Low,High;
};
static_assert(offsetof(Split_TL,Axis)==0);
static_assert(offsetof(Split_TL,Plane)==4);
static_assert(offsetof(Split_TL,Cost)==8);
static_assert(offsetof(Split_TL,LowMin)==0xc);
static_assert(offsetof(Split_TL,LowMax)==0x18);
static_assert(offsetof(Split_TL,HighMin)==0x24);
static_assert(offsetof(Split_TL,HighMax)==0x30);
static_assert(offsetof(Split_TL,Low)==0x40);
static_assert(offsetof(Split_TL,High)==0x58);
float Min_TL(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_TL(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
}
namespace leaf {
std::uint32_t Set_Type_Enabled_Fraction_TL(std::int32_t type,float fraction) {
    game_stl::Vector<std::uint64_t> enabled{},disabled{};
    auto push=[](auto* vector,std::uint64_t value) {
        if(vector->Last==vector->End) Insert_Qword_Vector_TB(vector,vector->Last,&value);
        else *vector->Last++=value;
    };
    const std::int64_t count=behaviors::Indigenous_Spawners().Objects.ActiveCount;
    for(std::int64_t i=0;i<count;++i) {
        auto* object=(reinterpret_cast<Enable_Object_TL**>(behaviors::Indigenous_Spawners().Objects.Vector))[i];
        if(object->Type->Id!=type) continue;
        auto state=object->State->Enabled;
        if(state==-1) object->State->Enabled=0;
        push(state==1?&enabled:&disabled,reinterpret_cast<std::uint64_t>(object));
    }
    const auto total=static_cast<std::int32_t>(enabled.size()+disabled.size());
    std::uint32_t result=0;
    if(total) {
        if(fraction<0) {
            auto* object=reinterpret_cast<Enable_Object_TL*>(disabled.size()?disabled.First[0]:enabled.First[0]);
            fraction=object->Type->Fraction;
        }
        float normalized=Max_TL(0,fraction);
        if(normalized>1) {
            const float percent=normalized*0.01f;
            normalized=0.0f>percent?0.0f:Min_TL(1.0f,percent);
        }
        const auto desired=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(total)*normalized));
        const auto existing=static_cast<std::int32_t>(enabled.size());
        const auto delta=static_cast<std::int32_t>(static_cast<std::uint32_t>(desired)-static_cast<std::uint32_t>(existing));
        // Preserved original quirk: the removal branch also requires a positive delta.
        if(delta>0) {
            auto* vector=desired>existing?&disabled:&enabled;
            for(std::int32_t i=0;i<delta;++i) {
                const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(vector->size())-1);
                auto* object=reinterpret_cast<Enable_Object_TL*>(vector->First[index]);
                object->State->Enabled=desired>existing?1:0;
                std::memmove(vector->First+index,vector->First+index+1,static_cast<std::size_t>(vector->Last-vector->First-index-1)*8);
                --vector->Last;
            }
        }
        result=1; if(enabled.size()) enabled.Last=enabled.First;
    }
    if(disabled.First) game_stl::Free_Storage(&disabled);
    if(enabled.First) game_stl::Free_Storage(&enabled);
    return result;
}
REIMPL_REPLACE(0x1405310b0,leaf::Set_Type_Enabled_Fraction_TL);
void Update_Named_Record_TL(void* self,std::int32_t kind,const void* first,const void* second) {
    auto* object=static_cast<Named_Records_TL*>(self);
    auto* a=static_cast<const game_stl::String*>(first); auto* b=static_cast<const game_stl::String*>(second);
    if(!kind) return;
    if(kind==5) { object->Enabled=1; Destroy_Two_String_Record_Array_OV(self); Destroy_Named_Records_OU(self); return; }
    if(object->Enabled) {
        const auto count=object->Active.Count;
        for(std::int32_t i=0;i<count;++i) {
            auto* record=static_cast<Named_Record_TL*>(object->Active.Data[i]);
            if(record->Kind!=kind || record->First.Size!=a->Size || std::memcmp(record->First.c_str(),a->c_str(),record->First.Size) ||
               record->Second.Size!=b->Size || std::memcmp(record->Second.c_str(),b->c_str(),record->Second.Size)) continue;
            const auto remaining=count-i-1;
            if(remaining) {
                if(object->Active.Capacity&0x80000000u) std::memmove(object->Active.Data+i,object->Active.Data+i+1,static_cast<std::size_t>(remaining)*8);
                else for(std::int32_t j=0;j<remaining;++j) object->Active.Data[i+j]=object->Active.Data[i+j+1];
            }
            --object->Active.Count; return;
        }
        return;
    }
    auto* record=static_cast<Named_Record_TL*>(game_stl::Game_New(0x48));
    if(record) { record->First.Pointer=nullptr; record->First.Size=0; record->First.Capacity=15; record->Second.Pointer=nullptr; record->Second.Size=0; record->Second.Capacity=15; }
    record->Kind=kind;
    if(&record->First!=a) Assign_String_TA(&record->First,a->c_str(),a->Size);
    if(&record->Second!=b) Assign_String_TA(&record->Second,b->c_str(),b->Size);
    const auto capacity=static_cast<std::int32_t>(object->Pending.Capacity<<1)>>1;
    if(object->Pending.Count>=capacity) Resize_Pointer_Vector_BV(&object->Pending,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
    object->Pending.Data[object->Pending.Count++]=record;
}
REIMPL_REPLACE(0x140446c90,leaf::Update_Named_Record_TL);
std::uint32_t Load_Story_Record_TL(void* self,void* input) {
    auto* object=static_cast<Story_Record_TL*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t ok=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0x19) {
            auto* lines=&object->Lines;
            for(auto* it=lines->First;it!=lines->Last;++it) game_stl::Tidy(it);
            lines->Last=lines->First;
            game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
            std::uint64_t saved=0; std::int32_t name=0; std::uint8_t good=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x13: reader->Read(&object->Flag4c,1,nullptr); break;
                case 0x14: reader->Read(&object->Flag4d,1,nullptr); break;
                case 0x1b: { std::uint64_t identity=0; good &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,reinterpret_cast<std::uint64_t>(self)); break; }
                case 0x20:
                    good &= static_cast<std::uint8_t>(reader->Read_WString(reinterpret_cast<std::wstring*>(&text),nullptr));
                    if(lines->Last==lines->End) Insert_Wide_String_TC(lines,lines->Last,&text);
                    else {
                        auto* dest=lines->Last; dest->Pointer=nullptr; dest->Size=0; dest->Capacity=0;
                        const auto* chars=text.c_str(); const auto size=text.Size;
                        std::uint64_t cap=7;
                        if(size<8) std::memcpy(dest->Buffer,chars,16);
                        else {
                            cap=std::min(size|7ull,0x7ffffffffffffffeull);
                            dest->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(dest,cap+1));
                            std::memcpy(dest->Pointer,chars,static_cast<std::size_t>(size*2+2));
                        }
                        dest->Size=size; dest->Capacity=cap; ++lines->Last;
                    }
                    break;
                case 0x21: reader->Read(&saved,8,nullptr); break;
                case 0x22: good &= static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&object->Names[name]),nullptr)); ++name; break;
                case 0x23: reader->Read(&object->Value,4,nullptr); break;
                case 0x24: reader->Read_String(reinterpret_cast<std::string*>(&object->Text),nullptr); break;
                case 0x2d: reader->Read(&object->Value304,4,nullptr); break;
                case 0x38: reader->Read(&object->Flag4f,1,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            if(saved) foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(lines));
            if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
            ok &= good;
        } else if(id==0x1a) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x17: reader->Read(&object->Value360,4,nullptr); break;
                case 0x18: reader->Read(&object->Flag36c,1,nullptr); break;
                case 0x2a: reader->Read(&object->Value364,4,nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14045b670,leaf::Load_Story_Record_TL);
void Partition_Triangle_Indices_TL(void*,void* vertices,void* triangles,void* indices,void* split) {
    auto* positions=static_cast<game_stl::Vector<Triple_TL>*>(vertices);
    auto* mesh=static_cast<game_stl::Vector<Triangle_TL>*>(triangles);
    auto* input=static_cast<game_stl::Vector<std::int32_t>*>(indices);
    auto* result=static_cast<Split_TL*>(split);
    Reset_Split_Bounds_CT(result);
    for(std::uint32_t i=0;i<input->size();++i) {
        const auto id=input->First[i]; const auto triangle=mesh->First[id];
        const auto* a=reinterpret_cast<const float*>(positions->First+triangle.Index[0]);
        const auto* b=reinterpret_cast<const float*>(positions->First+triangle.Index[1]);
        const auto* c=reinterpret_cast<const float*>(positions->First+triangle.Index[2]);
        const float centroid[3]={((a[0]+b[0])+c[0])*0.33333334f,((a[1]+b[1])+c[1])*0.33333334f,((a[2]+b[2])+c[2])*0.33333334f};
        const bool low=result->Plane>centroid[result->Axis];
        float* minimum=low?result->LowMin:result->HighMin;
        float* maximum=low?result->LowMax:result->HighMax;
        // Operand order matches MINSS/MAXSS, including unordered operands.
        minimum[0]=low?Min_TL(a[0],minimum[0]):Min_TL(minimum[0],a[0]);
        minimum[1]=Min_TL(a[1],minimum[1]); minimum[2]=Min_TL(a[2],minimum[2]);
        minimum[0]=Min_TL(minimum[0],b[0]); minimum[1]=Min_TL(b[1],minimum[1]); minimum[2]=Min_TL(minimum[2],b[2]);
        minimum[0]=low?Min_TL(c[0],minimum[0]):Min_TL(minimum[0],c[0]);
        minimum[1]=Min_TL(minimum[1],c[1]); minimum[2]=low?Min_TL(c[2],minimum[2]):Min_TL(minimum[2],c[2]);
        maximum[0]=Max_TL(maximum[0],a[0]); maximum[1]=Max_TL(a[1],maximum[1]); maximum[2]=Max_TL(maximum[2],a[2]);
        maximum[0]=Max_TL(maximum[0],b[0]); maximum[1]=Max_TL(maximum[1],b[1]); maximum[2]=low?Max_TL(b[2],maximum[2]):Max_TL(maximum[2],b[2]);
        maximum[0]=Max_TL(maximum[0],c[0]); maximum[1]=Max_TL(maximum[1],c[1]); maximum[2]=Max_TL(c[2],maximum[2]);
        auto* vector=low?&result->Low:&result->High;
        const auto value=static_cast<std::uint32_t>(id);
        if(vector->Last==vector->End) Insert_Dword_Reallocate_TA(vector,vector->Last,&value);
        else *vector->Last++=value;
    }
    const auto left=result->Low.size(),right=result->High.size();
    if(left && right) {
        float cost=(result->LowMax[2]-result->LowMin[2])*(result->LowMax[0]-result->LowMin[0]);
        cost=cost*((result->LowMax[1]-result->LowMin[1])*static_cast<float>(left));
        cost=cost+1.0f;
        float other=(result->HighMax[2]-result->HighMin[2])*(result->HighMax[0]-result->HighMin[0]);
        other=other*((result->HighMax[1]-result->HighMin[1])*static_cast<float>(right));
        result->Cost=cost+other;
    } else result->Cost=(0x1.bc16d6p+59f);
}
REIMPL_REPLACE(0x1401a3cd0,leaf::Partition_Triangle_Indices_TL);
}

#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include <intrin.h>
namespace {
struct View_State_TL { std::uint8_t Pad[0x30]; float Near,Far; std::uint8_t Tail[0x2d8]; };
static_assert(sizeof(View_State_TL)==0x310);
static_assert(offsetof(View_State_TL,Near)==0x30);
static_assert(offsetof(View_State_TL,Far)==0x34);
struct View_Descriptor_TL { View_State_TL* View; std::uint8_t Pad[0x14]; std::uint32_t Flags; };
static_assert(offsetof(View_Descriptor_TL,View)==0);
static_assert(offsetof(View_Descriptor_TL,Flags)==0x1c);
struct Render_Node_TL { void* Unknown; Render_Node_TL* Next; void* Unknown10; void* Value; };
static_assert(offsetof(Render_Node_TL,Next)==8);
static_assert(offsetof(Render_Node_TL,Value)==0x18);
struct Render_List_TL { Render_Node_TL* Head; std::uint8_t Pad[0x18]; std::uint32_t Count; std::uint8_t Gap[4]; std::int32_t Index; std::uint8_t Gap2[4]; Render_Node_TL* Current; };
static_assert(offsetof(Render_List_TL,Head)==0);
static_assert(offsetof(Render_List_TL,Count)==0x20);
static_assert(offsetof(Render_List_TL,Index)==0x28);
static_assert(offsetof(Render_List_TL,Current)==0x30);
struct Render_Manager_TL { std::uint8_t Pad[0x180]; Render_List_TL Objects; };
static_assert(offsetof(Render_Manager_TL,Objects)==0x180);
struct Render_Owner_TL { void* Unknown; Render_Manager_TL* Manager; };
static_assert(offsetof(Render_Owner_TL,Manager)==8);
void* Render_At_TL(Render_List_TL* list,std::int32_t index) {
    if(index==static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Index)+1)) { list->Index=index; list->Current=list->Current->Next; }
    else if(index!=list->Index) {
        list->Current=list->Head; list->Index=0;
        for(std::int32_t i=0;i<index;++i) { list->Current=list->Current->Next; list->Index=i+1; }
    }
    auto* value=static_cast<std::uint8_t*>(list->Current->Value);
    return value?value-0x10:nullptr;
}
struct Key_Group_TL { void* Key; std::uint8_t Pad[8]; game_stl::Vector<std::int32_t> Indices; std::uint8_t Tail[0x28]; };
static_assert(sizeof(Key_Group_TL)==0x50);
static_assert(offsetof(Key_Group_TL,Key)==0);
static_assert(offsetof(Key_Group_TL,Indices)==0x10);
struct Group_Source_TL { std::uint8_t Pad[0x58]; void** Objects; std::uint8_t Gap[0x88]; game_stl::Vector<Key_Group_TL> Groups; std::uint8_t Gap100[0x20]; std::int32_t* States; std::uint8_t Gap128[0x70]; std::int32_t Enabled; };
static_assert(offsetof(Group_Source_TL,Objects)==0x58);
static_assert(offsetof(Group_Source_TL,Groups)==0xe8);
static_assert(offsetof(Group_Source_TL,States)==0x120);
static_assert(offsetof(Group_Source_TL,Enabled)==0x198);
using Group_Result_TL=engine::ai::Group_Object_Record;
static_assert(sizeof(Group_Result_TL)==16);
static_assert(offsetof(Group_Result_TL,Object)==0);
static_assert(offsetof(Group_Result_TL,Group)==8);
}
namespace leaf {
// Original name unknown; temporarily offsets the camera while drawing ribbons.
void Draw_Offset_Ribbons_TL(void* self,void* descriptor,void*) {
    engine::graphics::Terrain_Spline_Task task{};task.Renderer=self;task.Mode=3;task.Surface_Only=engine::graphics::Terrain_Spline_Surface_Only()!=0;engine::graphics::Draw_Terrain_Spline_Task(&task,descriptor);
}
REIMPL_REPLACE(0x1401924a0,leaf::Draw_Offset_Ribbons_TL);
void* Collect_Key_Groups_TL(void* self,void* key) {
    auto* object=static_cast<Group_Source_TL*>(self);
    auto* result=&engine::ai::Key_Groups_Scratch();
    if(result->size()) result->Last=result->First;
    if(!object->Enabled) return result;
    std::int32_t group=0;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(object->Groups.size());++i) {
        auto* record=object->Groups.First+i;
        if(record->Key!=key) continue;
        for(std::int32_t j=0;j<static_cast<std::int32_t>(record->Indices.size());++j) {
            auto index=record->Indices.First[j];
            if(object->States[index]==-1) continue;
            Group_Result_TL value{object->Objects[index],static_cast<std::uint32_t>(group),0};
            if(result->Last==result->End) Insert_Quad_Vector_TB(result,result->Last,&value);
            else *result->Last++=value;
        }
        ++group;
    }
    return result;
}
REIMPL_REPLACE(0x1406c0750,leaf::Collect_Key_Groups_TL);
}

#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include <Windows.h>
namespace {
struct Render_Model_TL { std::uint8_t Pad[0x10]; std::uint8_t Membership[0x98]; float Box[6]; std::uint8_t Gap[0x20]; std::int32_t Bucket; };
static_assert(offsetof(Render_Model_TL,Membership)==0x10);
static_assert(offsetof(Render_Model_TL,Box)==0xa8);
static_assert(offsetof(Render_Model_TL,Bucket)==0xe0);
struct Render_Extra_TL { std::int32_t Bucket; std::uint32_t Padding; Render_Model_TL* Object; };
static_assert(sizeof(Render_Extra_TL)==16);
static_assert(offsetof(Render_Extra_TL,Bucket)==0);
static_assert(offsetof(Render_Extra_TL,Object)==8);
struct Bucket_Manager_TL { std::uint8_t Pad[0x148]; Render_Model_TL** Models; std::int32_t Count; std::uint8_t Gap[4]; game_stl::Vector<Render_Extra_TL> Extras; };
static_assert(offsetof(Bucket_Manager_TL,Models)==0x148);
static_assert(offsetof(Bucket_Manager_TL,Count)==0x150);
static_assert(offsetof(Bucket_Manager_TL,Extras)==0x158);
struct Bucket_Owner_TL { void* Unknown; Bucket_Manager_TL* Manager; };
static_assert(offsetof(Bucket_Owner_TL,Manager)==8);
struct Render_Bucket_TL { std::uint32_t Unknown; std::int32_t FirstCount,SecondCount; std::uint8_t Pad[0x14]; std::uint8_t Membership[0x10]; Render_List_TL Objects; game_stl::Vector<void*> Extras; };
static_assert(sizeof(Render_Bucket_TL)==0x80);
static_assert(offsetof(Render_Bucket_TL,FirstCount)==4);
static_assert(offsetof(Render_Bucket_TL,SecondCount)==8);
static_assert(offsetof(Render_Bucket_TL,Membership)==0x20);
static_assert(offsetof(Render_Bucket_TL,Objects)==0x30);
static_assert(offsetof(Render_Bucket_TL,Extras)==0x68);
struct Plane_View_TL { std::uint8_t Pad[0xf4]; float Planes[66]; };
static_assert(offsetof(Plane_View_TL,Planes)==0xf4);
Render_Bucket_TL* Bucket_TL(std::int32_t index) {
    if(index>=*engine::graphics::Shadow_Batch_Count_Field()) index=0;
    return *engine::graphics::Shadow_Batch_Data<Render_Bucket_TL*>()+index;
}
struct Weather_Record_TL { game_stl::String Name; std::uint32_t Value; std::uint32_t Padding; game_stl::String Text; };
static_assert(sizeof(Weather_Record_TL)==72);
static_assert(offsetof(Weather_Record_TL,Name)==0);
static_assert(offsetof(Weather_Record_TL,Value)==0x20);
static_assert(offsetof(Weather_Record_TL,Text)==0x28);
struct Weather_Array_TL { void* Vtable; Weather_Record_TL* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Weather_Array_TL,Data)==8);
static_assert(offsetof(Weather_Array_TL,Count)==0x10);
static_assert(offsetof(Weather_Array_TL,Capacity)==0x14);
Weather_Record_TL* Allocate_Weather_TL(std::uint64_t count) {
    auto bytes=count>(UINT64_MAX-8)/72?UINT64_MAX:count*72+8;
    auto* allocation=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,bytes));
    if(!allocation) return nullptr;
    *allocation=count; auto* records=reinterpret_cast<Weather_Record_TL*>(allocation+1);
    for(std::uint64_t i=0;i<count;++i) {
        auto* r=records+i; r->Name.Pointer=nullptr; r->Name.Size=0; r->Name.Capacity=15;
        r->Value=0; r->Text.Pointer=nullptr; r->Text.Size=0; r->Text.Capacity=15;
    }
    return records;
}
}
namespace leaf {
void Populate_Render_Buckets_TL(void* self,void* descriptor,std::int32_t* output) {
    const auto quality=engine::graphics::Shadow_Source_Requires_Quality(self)?static_cast<std::int32_t>(engine::graphics::Shader_Quality()):1;
    engine::graphics::Collect_Terrain_Shadow_Batches(self,**static_cast<engine::graphics::Camera_Geometry**>(descriptor),output,quality);
}
REIMPL_REPLACE(0x140190f00,leaf::Populate_Render_Buckets_TL);
void Resize_Weather_Records_TL(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve) {
    audio::Resize_Weather_Audio_Vector(self,0x23,static_cast<std::uint32_t>(count),activate,preserve);
}
REIMPL_REPLACE(0x140324bc0,leaf::Resize_Weather_Records_TL);
}

#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace {
struct Hint_Factor_TL { game_stl::String Name; float Factor; std::uint32_t Padding; };
static_assert(sizeof(Hint_Factor_TL)==40);
static_assert(offsetof(Hint_Factor_TL,Name)==0);
static_assert(offsetof(Hint_Factor_TL,Factor)==0x20);
struct Passability_Factor_TL { std::uint32_t Id; float Factor; };
static_assert(sizeof(Passability_Factor_TL)==8);
static_assert(offsetof(Passability_Factor_TL,Id)==0);
static_assert(offsetof(Passability_Factor_TL,Factor)==4);
struct Threat_Parameters_TL { void* Context; std::uint64_t Unknown8,Unknown10; game_stl::Vector<Hint_Factor_TL> Hints; game_stl::Vector<Passability_Factor_TL> Passability; float Threshold,Weight; std::int32_t Index; };
static_assert(offsetof(Threat_Parameters_TL,Context)==0);
static_assert(offsetof(Threat_Parameters_TL,Unknown8)==8);
static_assert(offsetof(Threat_Parameters_TL,Unknown10)==0x10);
static_assert(offsetof(Threat_Parameters_TL,Hints)==0x18);
static_assert(offsetof(Threat_Parameters_TL,Passability)==0x30);
static_assert(offsetof(Threat_Parameters_TL,Threshold)==0x48);
static_assert(offsetof(Threat_Parameters_TL,Weight)==0x4c);
static_assert(offsetof(Threat_Parameters_TL,Index)==0x50);
bool Lua_Kind_TL(luascript::LuaVar* value,std::uintptr_t address) {
    if(!value) return false;
    // LuaVar slot 4, Get_Type_Info; implementations return LuaVarTypeInfo*.
    for(auto* type=value->Get_Type_Info();type;type=type->Parent) if(engine::lua::Type_Matches(type,address)) return true;
    return false;
}
struct Quad_Object_TL { std::uint8_t Pad[0xcc]; std::uint8_t Enabled; std::uint8_t Gap[0x5f]; std::int32_t Bucket; std::uint32_t Color; std::uint8_t Gap134[8]; Triple_TL Positions[4]; };
static_assert(offsetof(Quad_Object_TL,Enabled)==0xcc);
static_assert(offsetof(Quad_Object_TL,Bucket)==0x12c);
static_assert(offsetof(Quad_Object_TL,Color)==0x130);
static_assert(offsetof(Quad_Object_TL,Positions)==0x13c);
struct Quad_Vertex_TL { Triple_TL Position; std::uint32_t Color; float U,V; };
static_assert(sizeof(Quad_Vertex_TL)==24);
static_assert(offsetof(Quad_Vertex_TL,Position)==0);
static_assert(offsetof(Quad_Vertex_TL,Color)==12);
static_assert(offsetof(Quad_Vertex_TL,U)==16);
static_assert(offsetof(Quad_Vertex_TL,V)==20);
}
namespace leaf {
void* Construct_Threat_Parameters_TL(void* self,void* context,void* parameters) {
    auto* object=static_cast<Threat_Parameters_TL*>(self); auto* params=static_cast<luascript::LuaTable*>(parameters);
    object->Hints={}; object->Passability={}; object->Threshold=0; object->Weight=0.1f;
    object->Context=context; object->Unknown8=0; object->Unknown10=0; object->Index=-1;
    if(!params || params->Value.size()<=1) return self;
    for(std::int32_t i=1;i<static_cast<std::int32_t>(params->Value.size());) {
        auto* key=params->Value.First[i++];
        if(!Lua_Kind_TL(key,0x140a157d0)) continue;
        if(i==static_cast<std::int32_t>(params->Value.size())) return self;
        auto* name=&static_cast<luascript::LuaString*>(key)->Value;
        auto compare=[name](std::uintptr_t a) { return foundation::Compare_Case_Insensitive(name->c_str(),reimpl::at<const char>(a))==0; };
        if(compare(0x1408a35a0)) {
            auto* value=params->Value.First[i++]; if(Lua_Kind_TL(value,0x140a157c0)) object->Threshold=static_cast<float>(static_cast<luascript::LuaNumber*>(value)->Value);
        } else if(compare(0x1408a35b0)) {
            auto* value=params->Value.First[i++]; if(Lua_Kind_TL(value,0x140a157c0)) object->Weight=static_cast<float>(static_cast<luascript::LuaNumber*>(value)->Value);
        } else {
            bool hints=compare(0x1408a35c0);
            if(!hints && !compare(0x1408a35d0)) continue;
            auto* value=params->Value.First[i++]; if(!Lua_Kind_TL(value,0x140a15790)) continue;
            auto* table=static_cast<luascript::LuaTable*>(value);
            for(std::int32_t j=0,next=1;next<static_cast<std::int32_t>(table->Value.size());j+=2,next+=2) {
                auto* factorKey=table->Value.First[j];
                if(!Lua_Kind_TL(factorKey,0x140a157d0)) factorKey=nullptr;
                auto* factorValue=table->Value.First[j+1];
                if(!Lua_Kind_TL(factorValue,0x140a157c0)) factorValue=nullptr;
                if(!factorKey || !factorValue) continue;
                auto* factorName=&static_cast<luascript::LuaString*>(factorKey)->Value;
                if(hints) {
                    const float factor=static_cast<float>(static_cast<luascript::LuaNumber*>(factorValue)->Value);
                    Hint_Factor_TL record; Copy_String_Construct(&record.Name,factorName); record.Factor=factor;
                    auto* vector=&object->Hints;
                    if(vector->Last==vector->End) Insert_String_Key_Reallocate_SN(vector,vector->Last,&record);
                    else {
                        auto* dest=vector->Last; std::memcpy(&dest->Name,&record.Name,32); ++vector->Last;
                        record.Name.Size=0; record.Name.Capacity=15; record.Name.Buffer[0]=0; dest->Factor=record.Factor;
                    }
                    if(record.Name.Capacity>=16) game_stl::Deallocate_Bytes(record.Name.Pointer,record.Name.Capacity+1);
                } else {
                    auto* registry=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Cell_Passability); std::uint32_t id=0;
                    // signature from call site 1405a662f: RCX registry, RDX String*, R8 uint32_t*, AL result; slot 4.
                    if(!(*static_cast<bool(***)(void*,const void*,std::uint32_t*)>(registry))[4](registry,factorName,&id)) continue;
                    Passability_Factor_TL record{id,static_cast<float>(static_cast<luascript::LuaNumber*>(factorValue)->Value)};
                    auto* vector=&object->Passability;
                    if(vector->Last==vector->End) Insert_Qword_TE(vector,vector->Last,&record); else *vector->Last++=record;
                }
            }
        }
    }
    return self;
}
REIMPL_REPLACE(0x1405a6110,leaf::Construct_Threat_Parameters_TL);
void Batch_Quad_Vertices_TL() {
    auto* input=engine::graphics::Blob_Queue<game_stl::Vector<Quad_Object_TL*>>();
    const auto count=static_cast<std::int32_t>(input->size()); if(!count) return;
    auto& state=engine::graphics::Blob_State();
    const auto materials=static_cast<std::int32_t>(static_cast<game_stl::Vector<engine::graphics::Shadow_Resource>*>(engine::graphics::Shadow_Resources())->size());
    engine::graphics::Resize_Blob_Buckets(materials);
    auto** buckets=reinterpret_cast<game_stl::Vector<std::uint64_t>**>(&state.Buckets);
    auto* bucketCount=&state.Bucket_Count;
    void* buffer;
    reimpl::original<std::uint32_t(*)(std::int32_t,void**,std::int32_t*)>(0x14013d6d0)(static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*4),&buffer,&state.First_Vertex);
    for(std::int64_t i=0;i<count;++i) {
        auto* object=input->First[i]; auto* vector=*buckets+object->Bucket;
        auto* source=reinterpret_cast<const std::uint64_t*>(input->First+i);
        if(vector->Last==vector->End) Insert_Qword_Vector_TB(vector,vector->Last,source); else *vector->Last++=*source;
    }
    auto* vertex=static_cast<Quad_Vertex_TL*>(buffer);
    for(std::int32_t i=0;i<*bucketCount;++i) {
        for(std::uint32_t j=0;j<(*buckets)[i].size();++j) {
            auto* object=reinterpret_cast<Quad_Object_TL*>((*buckets)[i].First[j]); if(!object->Enabled) continue;
            for(std::size_t k=0;k<4;++k) {
                vertex->Position=object->Positions[k]; vertex->Color=object->Color;
                vertex->U=engine::graphics::Blob_Quad_UV[k*2]; vertex->V=engine::graphics::Blob_Quad_UV[k*2+1]; ++vertex;
            }
        }
    }
}
REIMPL_REPLACE(0x14013ad10,leaf::Batch_Quad_Vertices_TL);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
namespace {
struct Mode_Registry_TL { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Mode_Registry_TL,Registry)==0x18);
struct Story_Payload_TL { std::uint32_t Index; std::uint32_t Pad; std::uint8_t Payload[1]; };
static_assert(offsetof(Story_Payload_TL,Index)==0);
static_assert(offsetof(Story_Payload_TL,Payload)==8);
struct Story_Payload_List_TL { std::uint8_t Pad[0x20]; game_stl::Vector<Story_Payload_TL*> Entries; };
static_assert(offsetof(Story_Payload_List_TL,Entries)==0x20);
struct Named_Type_TL { std::uint8_t Pad[0x120]; game_stl::String Name; game_stl::WString DisplayName; };
static_assert(offsetof(Named_Type_TL,Name)==0x120);
static_assert(offsetof(Named_Type_TL,DisplayName)==0x140);
struct Named_Object_TL { std::uint8_t Pad[0x58]; std::uint32_t Owner; std::uint8_t Gap[0x23c]; Named_Type_TL* Type; };
static_assert(offsetof(Named_Object_TL,Owner)==0x58);
static_assert(offsetof(Named_Object_TL,Type)==0x298);
struct Control_Group_TL { void* Vtable; std::uint32_t* Ids; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Control_Group_TL)==24);
static_assert(offsetof(Control_Group_TL,Ids)==8);
static_assert(offsetof(Control_Group_TL,Count)==0x10);
struct Control_Player_TL { Control_Group_TL Groups[1]; };
static_assert(offsetof(Control_Player_TL,Groups)==0);
struct Control_Object_TL { std::uint8_t Pad[0x3a7]; std::uint8_t Excluded; };
static_assert(offsetof(Control_Object_TL,Excluded)==0x3a7);
struct Selection_Owner_TL { std::uint8_t Pad[0x40]; Dynamic_Pointers_TL Selection; };
static_assert(offsetof(Selection_Owner_TL,Selection)==0x40);
struct Key_Entry_TL { std::uint8_t Bytes[32]; };
static_assert(sizeof(Key_Entry_TL)==32);
struct Effect_Record_TL { float Value; std::int32_t Expiry; std::uint32_t Hash,Padding; Key_Entry_TL Key; };
static_assert(sizeof(Effect_Record_TL)==48);
static_assert(offsetof(Effect_Record_TL,Value)==0);
static_assert(offsetof(Effect_Record_TL,Expiry)==4);
static_assert(offsetof(Effect_Record_TL,Hash)==8);
static_assert(offsetof(Effect_Record_TL,Key)==16);
struct Recording_Effect_TL { std::uint8_t Pad[0x178]; float Value; std::int32_t Key; };
static_assert(offsetof(Recording_Effect_TL,Value)==0x178);
static_assert(offsetof(Recording_Effect_TL,Key)==0x17c);
struct Effect_Player_TL { std::uint8_t Pad[0x160]; std::uint8_t Map; };
static_assert(offsetof(Effect_Player_TL,Map)==0x160);
}
namespace leaf {
void Dispatch_Story_Payload_TL(const char* name,std::uint32_t index,const void* objectName,const void* tag,std::uint8_t flag,void* value) {
    if(reimpl::original<bool(*)(void*)>(0x14030a6a0)(engine::ui::Command_Bar_At<void,0x140b27f60>())) return;
    auto crc=crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);
    auto* record=*static_cast<Story_Payload_List_TL**>(Tree_Qword_Value_TB(engine::story::Dialog_Cache_As<void>(),&crc));
    if(!record || !static_cast<std::int32_t>(record->Entries.size())) return;
    void* payload=nullptr;
    if(index<static_cast<std::uint32_t>(record->Entries.size())) {
        if(index>=record->Entries.size()) Throw_Invalid_Vector_Subscript_RY();
        auto* entry=record->Entries.First[index]; if(entry->Index==index) payload=entry->Payload;
    }
    if(!payload) for(auto* it=record->Entries.First;it!=record->Entries.Last;++it) if((*it)->Index==index) payload=(*it)->Payload;
    if(!payload) return;
    game_stl::WString display; display.Pointer=nullptr; display.Size=0; display.Capacity=7;
    auto* objectText=static_cast<const game_stl::String*>(objectName);
    if(objectText && objectText->Size) {
        void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),objectText->c_str());
        auto* mode=*engine::modes::Manager_Field<Mode_Registry_TL*,0x38>();
        auto* objects=static_cast<Dynamic_Pointers_TL*>(Collect_Objects_Of_Type_BQ(mode->Registry,type,nullptr));
        if(!objects->Count) { if(display.Capacity>=8) game_stl::Deallocate_Bytes(display.Pointer,display.Capacity*2+2); return; }
        auto* object=static_cast<Named_Object_TL*>(objects->Data[0]);
        if(object && &display!=&object->Type->DisplayName) Assign_Wide_Text_TC(&display,object->Type->DisplayName.c_str(),object->Type->DisplayName.Size);
    }
    using Callback=void(*)(void*,game_stl::WString*,std::uint8_t,void*);
    // signature from call site 14047e237: RCX payload, RDX WString*, R8D flag, R9 value; no return read.
    if(auto callback=*engine::ui::Game_Callback_Field<Callback>(0x140b311c8)) callback(payload,&display,flag,value);
    auto* tagText=static_cast<const game_stl::String*>(tag);
    if(tagText && tagText->Size) Prepend_Story_Summary_TH(name,index,objectName,tag,value,0,0);
    if(display.Capacity>=8) game_stl::Deallocate_Bytes(display.Pointer,display.Capacity*2+2);
}
REIMPL_REPLACE(0x14047e030,leaf::Dispatch_Story_Payload_TL);
// The only caller 140063f00 ignores RAX, as does the void notify target.
void Select_Control_Group_TL(void* self,std::int32_t group,std::uint8_t action,std::uint8_t append) {
    auto* owner=static_cast<Selection_Owner_TL*>(self);
    void* allocation=game_stl::Game_New(0x50);
    void* event=allocation?reimpl::original<void*(*)(void*)>(0x140436060)(allocation):nullptr;
    Set_Options_RW(event,static_cast<std::uint32_t>(group),action,append); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(!action) {
        auto* player=static_cast<Control_Player_TL*>(Current_Pointer(::players::Primary_Field<void>()));
        if(player) {
            if(!append) owner->Selection.Count=0;
            auto* ids=player->Groups+static_cast<std::int64_t>(group)+6;
            for(std::int32_t i=0;i<ids->Count;++i) {
                auto* mode=*engine::modes::Manager_Field<Mode_Registry_TL*,0x38>();
                auto* object=static_cast<Control_Object_TL*>(::collision::Find_Object_By_Id(mode->Registry,ids->Ids[i]));
                if(!object || object->Excluded) continue;
                bool found=false;
                if(owner->Selection.Data) for(std::int32_t j=0;j<owner->Selection.Count;++j) if(owner->Selection.Data[j]==object) { found=true; break; }
                if(found) continue;
                auto capacity=static_cast<std::int32_t>(owner->Selection.Capacity<<1)>>1;
                if(owner->Selection.Count>=capacity) Resize_Pointer_Vector_BV(&owner->Selection,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
                owner->Selection.Data[owner->Selection.Count++]=object;
            }
        }
    }
    if(append) {
        allocation=game_stl::Game_New(0x248); event=allocation?Construct_Select_Event_TA(allocation):nullptr;
        Collect_Unique_Object_Ids(event,&owner->Selection); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    }
    if(owner->Selection.Count>0 && ((!action && append<2) || action==1)) reimpl::original<void(*)(void*)>(0x140044280)(self);
}
REIMPL_REPLACE(0x140033900,leaf::Select_Control_Group_TL);
bool Record_And_Apply_Effect_TL(void* self,void* target,void* second) {
    // signature from call site 14070d642: RCX self, RDX target and R8 second are untouched entry arguments; slot 5, AL read.
    if(!(*static_cast<bool(***)(void*,void*,void*)>(self))[5](self,target,second)) return false;
    void* manager=*engine::modes::Manager_Field<void*,0x38>(); if(!manager) return false;
    // signature from call site 14070d663: RCX manager; slot 30, AL read.
    if(!(*static_cast<bool(***)(void*)>(manager))[30](manager)) return false;
    auto* object=static_cast<Named_Object_TL*>(target);
    // signature from call site 14070d67b: RCX manager, EDX owner; slot 68, RAX read.
    auto* player=(*static_cast<Effect_Player_TL*(***)(void*,std::uint32_t)>(manager))[68](manager,object->Owner);
    if(!player) return false;
    game_stl::String name; auto* source=&object->Type->Name;
    name.Size=source->Size; name.Capacity=15;
    if(source->Size<16) std::memcpy(name.Buffer,source->c_str(),16);
    else { name.Capacity=std::min(source->Size|15ull,0x7fffffffffffffffull); name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(name.Capacity+1)); std::memcpy(name.Pointer,source->c_str(),source->Size+1); }
    Key_Entry_TL key;
    auto* effect=static_cast<Recording_Effect_TL*>(self);
    const float duration=(-1.0f);
    void* keySource=Init_Object_Key_From_Name(self,&key,target,0);
    auto* vector=static_cast<game_stl::Vector<Effect_Record_TL>*>(Tree_Vector_Value_TA(&player->Map,&effect->Key));
    if(vector->capacity()<16) Rebuild_Key_Vector_KQ(vector,16);
    std::int32_t expiry=0;
    if(duration>0) {
        auto start=Get_Registry_Value10(); float time=Get_Global_Count_As_Float_RV()*duration;
        time+=(0x1p-1f);
        auto ticks=_mm_cvttss_si64(_mm_set_ss(time)); expiry=static_cast<std::int32_t>(static_cast<std::uint32_t>(ticks)+static_cast<std::uint32_t>(start));
    } else if(duration==(-0x1p+0f)) expiry=-1;
    Effect_Record_TL record; record.Value=effect->Value; record.Expiry=expiry; Copy_Object_Key_Record_Entry(&record.Key,keySource);
    const char* text=name.c_str(); record.Hash=text?crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0):0;
    if(vector->Last==vector->End) Insert_Key_Triple_TE(vector,vector->Last,&record);
    else { auto* dest=vector->Last; dest->Value=record.Value; dest->Expiry=record.Expiry; dest->Hash=record.Hash; Copy_Object_Key_Record_Entry(&dest->Key,&record.Key); ++vector->Last; }
    Clear_Object_Key_Record(&record.Key); Clear_Object_Key_Record(&key);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    Apply_Effect_To_Two_Objects_CG(self,target,second); return true;
}
REIMPL_REPLACE(0x14070d620,leaf::Record_And_Apply_Effect_TL);
}

#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
namespace {
struct Movement_Record_TL {
    float Position[3],Direction[3],Bounds[3]; std::uint32_t Kind;
    std::uint32_t Reserved28[4],Value; std::uint32_t Reserved3c[2]; float Speed;
    std::uint32_t Flags,Mask,Reserved50; float Radius; std::uint32_t Reserved58;
    std::uint8_t Flag5c,Flag5d,Flag5e,Flag5f,Flag60,Flag61,Flag62,Flag63; std::uint8_t Padding[4];
};
static_assert(sizeof(Movement_Record_TL)==104);
static_assert(offsetof(Movement_Record_TL,Position)==0);
static_assert(offsetof(Movement_Record_TL,Direction)==0xc);
static_assert(offsetof(Movement_Record_TL,Bounds)==0x18);
static_assert(offsetof(Movement_Record_TL,Kind)==0x24);
static_assert(offsetof(Movement_Record_TL,Reserved28)==0x28);
static_assert(offsetof(Movement_Record_TL,Value)==0x38);
static_assert(offsetof(Movement_Record_TL,Reserved3c)==0x3c);
static_assert(offsetof(Movement_Record_TL,Speed)==0x44);
static_assert(offsetof(Movement_Record_TL,Flags)==0x48);
static_assert(offsetof(Movement_Record_TL,Mask)==0x4c);
static_assert(offsetof(Movement_Record_TL,Reserved50)==0x50);
static_assert(offsetof(Movement_Record_TL,Radius)==0x54);
static_assert(offsetof(Movement_Record_TL,Reserved58)==0x58);
static_assert(offsetof(Movement_Record_TL,Flag5c)==0x5c);
static_assert(offsetof(Movement_Record_TL,Flag5d)==0x5d);
static_assert(offsetof(Movement_Record_TL,Flag5e)==0x5e);
static_assert(offsetof(Movement_Record_TL,Flag5f)==0x5f);
static_assert(offsetof(Movement_Record_TL,Flag60)==0x60);
static_assert(offsetof(Movement_Record_TL,Flag61)==0x61);
static_assert(offsetof(Movement_Record_TL,Flag62)==0x62);
static_assert(offsetof(Movement_Record_TL,Flag63)==0x63);
struct Movement_Behavior_TL { std::uint8_t Pad[0x2ac]; std::uint32_t Setting; };
static_assert(offsetof(Movement_Behavior_TL,Setting)==0x2ac);
struct Movement_Object_TL { std::uint8_t Pad[0xa8]; Movement_Behavior_TL* Behavior; };
static_assert(offsetof(Movement_Object_TL,Behavior)==0xa8);
struct Movement_Owner_TL { std::uint8_t Pad[0x10]; game_stl::Vector<Movement_Object_TL*> Objects; std::uint8_t Gap[0xd0]; game_stl::Vector<Movement_Record_TL> Records; std::uint8_t Gap110[0xc0]; std::uint32_t State; std::uint8_t Gap1d4[0x48]; std::uint32_t Time; };
static_assert(offsetof(Movement_Owner_TL,Objects)==0x10);
static_assert(offsetof(Movement_Owner_TL,Records)==0xf8);
static_assert(offsetof(Movement_Owner_TL,State)==0x1d0);
static_assert(offsetof(Movement_Owner_TL,Time)==0x21c);
}
namespace leaf {
bool Add_Projected_Movement_TL(void* self,std::uint32_t value,std::uint32_t setting,const float* position,const float* direction,float speed,std::uint8_t preview) {
    auto* owner=static_cast<Movement_Owner_TL*>(self);
    if(!static_cast<std::int32_t>(owner->Objects.size())) return false;
    auto* first=owner->Objects.size()?owner->Objects.First[0]:nullptr;
    float point[3]={position[0],position[1],position[2]}; const float dx=direction[0],dy=direction[1];
    if(!first->Behavior) return false;
    first->Behavior->Setting=setting;
    const float distance=Movement_Path_Distance_NJ(&owner->Objects,speed);
    point[0]+=dx*distance; point[1]+=dy*distance; point[2]+=distance*0.0f;
    // .rdata 14086996c = 300.0f; unordered distance takes the failure path.
    if(!Point_Inside_Mode_Bounds_NF(point,300.0f) || !(distance>0)) { if(!preview) owner->State=4; return false; }
    Movement_Record_TL record;
    std::memcpy(record.Position,point,12); std::memset(record.Direction,0,12);
    record.Bounds[0]=1.0e18f; record.Bounds[1]=1.0e18f; record.Bounds[2]=1.0e18f; record.Kind=1;
    std::memset(record.Reserved28,0,16); record.Value=value; std::memset(record.Reserved3c,0,8);
    record.Mask=0x3f; record.Reserved50=0; record.Reserved58=0;
    record.Flag5d=0; record.Flag5e=0; record.Flag5f=0; record.Flag61=0; record.Flag63=1;
    auto at=[owner]() { return static_cast<Movement_Record_TL*>(foundation::Movement_Order_At(&owner->Objects,0)); };
    auto* source=at();
    record.Speed=source->Speed; record.Flags=(preview?0:source->Flags)|0x10; record.Radius=source->Radius;
    record.Flag5c=source->Flag5c; record.Flag60=source->Flag60; record.Flag62=preview^1;
    if(!preview && owner->Records.size()>1) {
        auto* it=owner->Records.First+1;
        while(it!=owner->Records.Last) {
            if(!Has_Mask_Bits_SD(it,0x10)) { ++it; continue; }
            for(auto* next=it+1;next!=owner->Records.Last;++next) {
                // Original copies 0x64 bytes; the record's final padding is untouched.
                std::memcpy(next-1,next,0x64);
            }
            --owner->Records.Last;
        }
    }
    if(at()->Kind==1 && !preview) Copy_Record_64_JR(at(),&record);
    else {
        auto* vector=&owner->Records;
        if(vector->Last==vector->End) Insert_Record104_SW(vector,vector->Last,&record);
        else { auto* dest=vector->Last; std::memcpy(dest,&record,0x64); ++vector->Last; }
        if(preview) return true;
    }
    owner->State=0; owner->Time=*engine::config::Game_Constants_Field<std::uint32_t,0x1554>(); return true;
}
REIMPL_REPLACE(0x140420a40,leaf::Add_Projected_Movement_TL);
}

#include "game/io/file_class.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct License_Control_TL { std::uint8_t Pad[0x20]; void* Font; std::uint8_t Gap[0x24]; float Width; std::uint8_t Extra; };
static_assert(offsetof(License_Control_TL,Font)==0x20);
static_assert(offsetof(License_Control_TL,Width)==0x4c);
static_assert(offsetof(License_Control_TL,Extra)==0x50);
// The secondary control's format byte overlaps the last byte of Width.
struct License_Format_TL { std::uint8_t Pad[0x4d]; std::uint8_t Format; };
static_assert(offsetof(License_Format_TL,Format)==0x4d);
struct Dynamic_Lines_TL { void* Vtable; game_stl::WString* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Dynamic_Lines_TL)==24);
static_assert(offsetof(Dynamic_Lines_TL,Vtable)==0);
static_assert(offsetof(Dynamic_Lines_TL,Data)==8);
static_assert(offsetof(Dynamic_Lines_TL,Count)==0x10);
static_assert(offsetof(Dynamic_Lines_TL,Capacity)==0x14);
void Copy_Wide_Inline_TL(game_stl::WString* dest,const game_stl::WString* source) {
    dest->Pointer=nullptr; dest->Size=0; dest->Capacity=0;
    const wchar_t* text=source->c_str(); const auto size=source->Size; std::uint64_t capacity=7;
    if(size<8) std::memcpy(dest->Buffer,text,16);
    else {
        capacity=std::min(size|7ull,0x7ffffffffffffffeull);
        dest->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(dest,capacity+1));
        std::memcpy(dest->Pointer,text,size*2+2);
    }
    dest->Size=size;dest->Capacity=capacity;
}
void Free_Wide_Only_TL(game_stl::WString* text) { if(text->Capacity>=8) game_stl::Deallocate_Bytes(text->Pointer,text->Capacity*2+2); }
void Free_Narrow_Only_TL(game_stl::String* text) { if(text->Capacity>=16) game_stl::Deallocate_Bytes(text->Pointer,text->Capacity+1); }
}
namespace leaf {
// Original name unknown. Populate the license dialog from the selected language's EULA.
void Load_License_Dialog_TL() {
    game_stl::String path; path.Pointer=static_cast<char*>(game_stl::Game_New(32));path.Size=16;path.Capacity=31;
    std::memcpy(path.Pointer,reimpl::at<void>(0x140815370),16);path.Pointer[16]=0;
    auto* language=localization::Names_As<game_stl::String>()+localization::Current_As<std::int32_t>();
    if(0x7fffffffffffffffull-language->Size<9) leaf::Throw_Vector_Too_Long_RW();
    game_stl::String suffix; suffix.Pointer=nullptr;suffix.Size=language->Size+9;suffix.Capacity=15;
    char* text=suffix.Buffer;
    if(suffix.Size>15) {
        suffix.Capacity=std::min(suffix.Size|15ull,0x7fffffffffffffffull);
        if(suffix.Capacity<22) suffix.Capacity=22;
        suffix.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(suffix.Capacity+1)); text=suffix.Pointer;
    }
    std::memcpy(text,language->c_str(),language->Size);std::memcpy(text+language->Size,reimpl::at<void>(0x140815388),9);text[suffix.Size]=0;
    if(path.Capacity-path.Size<suffix.Size) Grow_String_Append_SW(&path,suffix.Size,0,suffix.c_str(),suffix.Size);
    else { const auto old=path.Size;path.Size+=suffix.Size;std::memcpy(path.Pointer+old,suffix.c_str(),suffix.Size);path.Pointer[path.Size]=0; }
    Free_Narrow_Only_TL(&suffix);
    alignas(FileClass) std::uint8_t storage[0xa0];
    auto* file=new(storage) FileClass(*reinterpret_cast<const std::string*>(&path));
    float color[6]; // Original stack reserves 0x18 bytes for the color temporary.
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,234,197,144,255);
    if(file->FileClass::Open(0,false)) {
        auto makeName=[](game_stl::String* out) {
            out->Pointer=static_cast<char*>(game_stl::Game_New(32));out->Size=22;out->Capacity=31;
            std::memcpy(out->Pointer,reimpl::at<void>(0x140815398),23);
        };
        game_stl::String controlName; makeName(&controlName);
        auto* control=engine::ui::Borrow_Named_Control_As<License_Control_TL>(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a117f8),&controlName);
        Free_Narrow_Only_TL(&controlName); controlName.Size=0;controlName.Capacity=15;controlName.Buffer[0]=0;
        if(control) {
            const float width=control->Width*0.95f; makeName(&controlName);
            // signature from call site 1400bb2ad: RCX control, slot 5, EAX consumed as index.
            auto index=(*reinterpret_cast<std::int32_t(***)(void*)>(control))[5](control);
            auto* format=static_cast<License_Control_TL*>(Find_Override_Record_KW(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::uint32_t>(0x140a117f8),&controlName,index));
            Free_Narrow_Only_TL(&controlName);controlName.Size=0;controlName.Capacity=15;controlName.Buffer[0]=0;
            if(format->Font) {
                void* font=format->Font;
                game_stl::Vector<game_stl::WString> lines{};
                game_stl::WString line;line.Pointer=nullptr;line.Size=0;line.Capacity=7;
                bool unicode=false;
                if(file->FileClass::Size()>2) {
                    std::uint16_t marker=0;file->FileClass::Read(&marker,2);file->FileClass::Seek(0,0);
                    if(marker==0xfeff) { file->Set_Unicode(true);unicode=true; }
                }
                auto readLine=[file,&line,unicode]() {
                    if(unicode) return file->Read_Line(*reinterpret_cast<std::wstring*>(&line));
                    game_stl::String narrow;narrow.Pointer=nullptr;narrow.Size=0;narrow.Capacity=15;
                    const bool ok=file->Read_Line(*reinterpret_cast<std::string*>(&narrow));
                    game_stl::WString wide;
                    auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow)));
                    if(&line!=converted) { Free_Wide_Only_TL(&line);std::memcpy(&line,converted,32);converted->Size=0;converted->Capacity=7;converted->Buffer[0]=0; }
                    Free_Wide_Only_TL(&wide);Free_Narrow_Only_TL(&narrow);return ok;
                };
                for(bool good=readLine();good;good=readLine()) {
                    if(lines.Last==lines.End) Insert_Wide_String_TC(&lines,lines.Last,&line);
                    else { Copy_Wide_Inline_TL(lines.Last,&line);++lines.Last; }
                }
                std::uint32_t outputIndex=0;
                for(std::int32_t i=0;i<static_cast<std::int32_t>(lines.size());++i) {
                    Dynamic_Lines_TL wrapped;wrapped.Vtable=reimpl::at<void>(0x1407ff8e0);wrapped.Data=nullptr;wrapped.Count=0;wrapped.Capacity=0;
                    Fit_Text_To_Current_Width(lines.First+i,width,font,reinterpret_cast<License_Format_TL*>(format)->Format,&wrapped);
                    for(std::int32_t j=0;j<wrapped.Count;++j) {
                        game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
                        Assign_String_TA(&name,"IDC_LICENSE_AGREE_TEXT",22);
                        Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a117f8),reinterpret_cast<const std::string*>(&name),wrapped.Data+j,outputIndex,color,color,0,0,1,0);
                        ++outputIndex;Free_Narrow_Only_TL(&name);
                    }
                    wrapped.Vtable=reimpl::at<void>(0x1407ff8e0);
                    if(wrapped.Data) {
                        if(wrapped.Capacity&0x80000000u) {
                            auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,wrapped.Data);
                        } else Delete_WStrings_KO(wrapped.Data,3);
                    }
                }
                game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
                Assign_String_TA(&name,"IDC_LICENSE_AGREE_TEXT",22);
                engine::ui::Select_Named_Listbox_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a117f8),&name,0);
                Free_Narrow_Only_TL(&name);name.Pointer=nullptr;name.Size=0;name.Capacity=15;
                Assign_String_TA(&name,"IDC_LICENSE_AGREE_TEXT",22);
                engine::ui::Set_Named_Control_Active_By_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a117f8),&name,false);
                Free_Narrow_Only_TL(&name);Free_Wide_Only_TL(&line);line.Size=0;line.Capacity=7;line.Buffer[0]=0;
                if(lines.First) { for(auto* it=lines.First;it!=lines.Last;++it) Tidy_WString_Member_Entry(it);game_stl::Free_Storage(&lines); }
            }
        }
    }

    file->FileClass::~FileClass();Free_Narrow_Only_TL(&path);
}
REIMPL_REPLACE(0x1400baf40,leaf::Load_License_Dialog_TL);
}
