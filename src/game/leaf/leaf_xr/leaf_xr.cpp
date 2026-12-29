#include "game/modes/collision_scratch.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/plan_manager.hpp"
#include <memory>
#include <string>
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/particle_state.hpp"
#include "game/gameobject/attachment_transform.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/render/window_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown; layouts and calls recovered from the assigned disassembly.
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

// Unwritten values that are only copied or forwarded intentionally remain
// uninitialized, as required by CODEX_READY's 2026-10-29 ruling.
#pragma warning(disable: 4700 4701)
// Existing native angle owner in leaf_b/misc_helpers.cpp.
float Wrap_Degrees_180(float angle);

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
struct Cursor_XR { std::uint8_t Pad00[0x84]; std::uint8_t Enabled; std::uint8_t Pad85[3]; std::uint32_t Unwritten; std::int32_t Started; std::int32_t Duration; };
FIELD(Cursor_XR,Enabled,0x84); FIELD(Cursor_XR,Unwritten,0x88); FIELD(Cursor_XR,Started,0x8c); FIELD(Cursor_XR,Duration,0x90);
struct Item_Data_XR { std::uint8_t Pad00[0x410]; std::int32_t Order; };
FIELD(Item_Data_XR,Order,0x410);
struct Item_XR { std::uint8_t Pad00[0x118]; Item_Data_XR* Data; };
FIELD(Item_XR,Data,0x118);
struct Item_Owner_XR { std::uint8_t Pad00[0xd0]; Item_XR** First; Item_XR** Last; std::uint8_t PadE0[8]; std::int32_t Selected; };
FIELD(Item_Owner_XR,First,0xd0); FIELD(Item_Owner_XR,Last,0xd8); FIELD(Item_Owner_XR,Selected,0xe8);
struct Tree_Node_XR { Tree_Node_XR* Left; Tree_Node_XR* Parent; Tree_Node_XR* Right; std::uint8_t Color; std::uint8_t Nil; };
FIELD(Tree_Node_XR,Left,0); FIELD(Tree_Node_XR,Parent,8); FIELD(Tree_Node_XR,Right,0x10); FIELD(Tree_Node_XR,Color,0x18); FIELD(Tree_Node_XR,Nil,0x19);
struct Tree_XR { Tree_Node_XR* Head; std::uint64_t Size; };
FIELD(Tree_XR,Head,0); FIELD(Tree_XR,Size,8);
struct Key_Owner_XR { std::uint32_t Values[4]; Tree_XR Tree; std::uint32_t Tail[2]; std::uint8_t Flags[2]; };
FIELD(Key_Owner_XR,Values,0); FIELD(Key_Owner_XR,Tree,0x10); FIELD(Key_Owner_XR,Tail,0x20); FIELD(Key_Owner_XR,Flags,0x28);
struct Key_Processor_XR { void** Vtable; std::uint8_t Pad08[0x1b8]; void** First; void** Last; };
FIELD(Key_Processor_XR,Vtable,0); FIELD(Key_Processor_XR,First,0x1c0); FIELD(Key_Processor_XR,Last,0x1c8);
struct Pair_Key_XR { std::uint64_t First; std::uint64_t Second; float Value; std::uint8_t Flag; std::uint8_t Padding[3]; };
FIELD(Pair_Key_XR,First,0); FIELD(Pair_Key_XR,Second,8); FIELD(Pair_Key_XR,Value,0x10); FIELD(Pair_Key_XR,Flag,0x14); static_assert(sizeof(Pair_Key_XR)==0x18);
struct Pair_Record_XR { Pair_Key_XR Key; Pair_Record_XR* Next; };
FIELD(Pair_Record_XR,Key,0); FIELD(Pair_Record_XR,Next,0x18); static_assert(sizeof(Pair_Record_XR)==0x20);
struct Pair_Bucket_XR { std::uint32_t Epoch; std::uint32_t Pad04; Pair_Record_XR* Head; };
FIELD(Pair_Bucket_XR,Epoch,0); FIELD(Pair_Bucket_XR,Head,8); static_assert(sizeof(Pair_Bucket_XR)==0x10);
struct Pair_Table_XR { std::uint8_t Pad00[0xa0]; Pair_Bucket_XR* Buckets; std::uint8_t PadA8[0x10]; Pair_Record_XR* First; Pair_Record_XR* Last; std::uint8_t PadC8[8]; std::uint32_t (*Hash)(Pair_Key_XR*,const std::uint64_t*,const std::uint64_t*,float); std::uint32_t Epoch; std::uint32_t Used; std::uint32_t BucketCount; std::uint8_t PadE4[4]; std::uint32_t Count; };
FIELD(Pair_Table_XR,Buckets,0xa0); FIELD(Pair_Table_XR,First,0xb8); FIELD(Pair_Table_XR,Last,0xc0); FIELD(Pair_Table_XR,Hash,0xd0); FIELD(Pair_Table_XR,Epoch,0xd8); FIELD(Pair_Table_XR,Used,0xdc); FIELD(Pair_Table_XR,BucketCount,0xe0); FIELD(Pair_Table_XR,Count,0xe8);
void Set_Tree_Extrema_XR(Tree_XR* tree) {
    auto* root=tree->Head->Parent;
    if(!root->Nil) {
        auto* node=root; while(!node->Left->Nil) node=node->Left;
        tree->Head->Left=node;
        node=tree->Head->Parent; while(!node->Right->Nil) node=node->Right;
        tree->Head->Right=node;
    } else { tree->Head->Left=tree->Head; tree->Head->Right=tree->Head; }
}
}
namespace leaf {
void Update_Text_Cursor_XR(void* self) {
    auto* p=static_cast<Cursor_XR*>(self);
    std::int32_t remaining;
    if(p->Started==-1) remaining=p->Duration;
    else {
        const auto now=Ticks_Since_Start_KI();
        const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(now)-static_cast<std::uint32_t>(p->Started));
        if(elapsed>=p->Duration) goto toggle;
        remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(p->Duration)-static_cast<std::uint32_t>(elapsed));
    }
    if(remaining!=0) return;
toggle:
    Set_Text_Cursor_UP(p,static_cast<std::uint8_t>(p->Enabled==0));
    std::uint32_t unwritten;
    const auto now=Ticks_Since_Start_KI();
    std::memcpy(&p->Unwritten,&unwritten,sizeof unwritten);
    p->Started=now; p->Duration=500;
}
REIMPL_REPLACE(0x14007ee00,leaf::Update_Text_Cursor_XR);
void Read_Texture_Pixel_XR(void* self,std::uint32_t x,std::uint32_t y,std::uint32_t* output) {
    if(!self) return;
    // Signature from call site 0x14013e517: RCX=self, EDX=x,
    // R8D=y and R9=output remain defined entry arguments; EAX is tested.
    using Query=std::uint32_t(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t*);
    auto fn=(*reinterpret_cast<Query* const*>(self))[6];
    if(fn(self,x,y,output)==0) {
        std::uint32_t pixel;
        Read_Locked_Pixel(self,x,y,&pixel);
        std::memcpy(output,&pixel,sizeof pixel);
    }
}
REIMPL_REPLACE(0x14013e4f0,leaf::Read_Texture_Pixel_XR);
void Swap_Selected_Item_Order_XR(void* self,std::int32_t id) {
    auto* p=static_cast<Item_Owner_XR*>(self);
    if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    const auto selected=p->Selected;
    if(selected<0) return;
    auto** first=p->First;
    const auto count=static_cast<std::uint64_t>(p->Last-first);
    for(std::uint32_t i=0;i<count;++i) {
        if(first[i]->Data->Order!=id) continue;
        leaf::Set_Inner_410_And_Refresh(first[i],static_cast<std::uint32_t>(first[selected]->Data->Order));
        leaf::Set_Inner_410_And_Refresh(p->First[p->Selected],static_cast<std::uint32_t>(id));
        std::uint8_t predicate;
        Sort_Particle_Pointers_VP(reinterpret_cast<void**>(p->First),reinterpret_cast<void**>(p->Last),p->Last-p->First,predicate);
        Select_Item_NT(p,id);
        return;
    }
}
REIMPL_REPLACE(0x140173000,leaf::Swap_Selected_Item_Order_XR);
void* Copy_Object_Key_Owner_XR(void* self,const void* source) {
    auto* p=static_cast<Key_Owner_XR*>(self); auto* s=static_cast<const Key_Owner_XR*>(source);
    for(unsigned i=0;i<4;++i) p->Values[i]=s->Values[i];
    p->Tree.Head=nullptr; p->Tree.Size=0;
    auto* head=static_cast<Tree_Node_XR*>(game_stl::Game_New(0x40));
    head->Left=head; head->Parent=head; head->Right=head; head->Color=1; head->Nil=1;
    p->Tree.Head=head;
    std::uint8_t mode;
    p->Tree.Head->Parent=static_cast<Tree_Node_XR*>(Copy_Object_Key_Tree_VN(&p->Tree,s->Tree.Head->Parent,head,mode));
    p->Tree.Size=s->Tree.Size; Set_Tree_Extrema_XR(&p->Tree);
    p->Tail[0]=s->Tail[0]; p->Tail[1]=s->Tail[1]; p->Flags[0]=s->Flags[0]; p->Flags[1]=s->Flags[1];
    return p;
}
REIMPL_REPLACE(0x140084e60,leaf::Copy_Object_Key_Owner_XR);
bool Insert_Position_Pair_XR(void* self,const std::uint64_t* first,const std::uint64_t* second,float value) {
    auto* p=static_cast<Pair_Table_XR*>(self);
    Pair_Key_XR key; key.First=*first; key.Second=*second; key.Value=value; key.Flag=0;
    // Signature from call site 0x1405a3f99: RCX=&key, RDX=first,
    // R8=second, XMM3=value are defined; EAX supplies the hash.
    auto* bucket=p->Buckets+(p->Hash(&key,first,second,value)%p->BucketCount);
    if(bucket->Epoch!=p->Epoch) { bucket->Epoch=p->Epoch; bucket->Head=nullptr; }
    const auto used=p->Used; const auto next=used+1u;
    if(next>=static_cast<std::uint64_t>(p->Last-p->First)) return false;
    p->Used=next;
    auto* record=p->First+used;
    if(!record) return false;
    std::memcpy(&record->Key,&key,sizeof key);
    record->Next=bucket->Head; bucket->Head=record; ++p->Count;
    return true;
}
REIMPL_REPLACE(0x1405a3f70,leaf::Insert_Position_Pair_XR);
}

#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace {
struct Reference_Node_XR { Tree_Node_XR Link; std::uint8_t Pad20[0x38]; void* Reference; };
FIELD(Reference_Node_XR,Reference,0x58);
struct Sort_Camera_XR { std::uint8_t Pad00[0xc]; float X; std::uint8_t Pad10[0xc]; float Y; std::uint8_t Pad20[0xc]; float Z; std::uint8_t Pad30[0x14]; std::int32_t Projection; std::uint8_t Pad48[0x5c]; float Plane[4]; };
FIELD(Sort_Camera_XR,X,0xc); FIELD(Sort_Camera_XR,Y,0x1c); FIELD(Sort_Camera_XR,Z,0x2c); FIELD(Sort_Camera_XR,Projection,0x44); FIELD(Sort_Camera_XR,Plane,0xa4);
struct Sort_Entry_XR { void** Vtable; std::uint8_t Pad08[0x18]; const float* Position; float Distance; };
FIELD(Sort_Entry_XR,Vtable,0); FIELD(Sort_Entry_XR,Position,0x20); FIELD(Sort_Entry_XR,Distance,0x28);
struct Sort_List_Node_XR { void* Unused; Sort_List_Node_XR* Next; void* Previous; Sort_Entry_XR* Value; };
FIELD(Sort_List_Node_XR,Next,8); FIELD(Sort_List_Node_XR,Value,0x18);
struct Sort_List_XR { void* Unused; Sort_List_Node_XR Sentinel; };
FIELD(Sort_List_XR,Sentinel,8);
struct Saved_Record_XR { void* Object; std::uint32_t Values[2]; std::uint32_t Id; std::uint32_t Padding; };
FIELD(Saved_Record_XR,Object,0); FIELD(Saved_Record_XR,Values,8); FIELD(Saved_Record_XR,Id,0x10); static_assert(sizeof(Saved_Record_XR)==0x18);
struct Saved_Owner_XR { void* Vtable; game_stl::Vector<Saved_Record_XR> Records; game_stl::Vector<std::uint64_t> References; game_stl::Vector<std::uint32_t> Values; };
FIELD(Saved_Owner_XR,Records,8); FIELD(Saved_Owner_XR,References,0x20); FIELD(Saved_Owner_XR,Values,0x38);
}
namespace leaf {

std::uint32_t Load_Saved_Records_XR(void* self,void* reader) {
    auto* p=static_cast<Saved_Owner_XR*>(self); auto* r=static_cast<ChunkReaderClass*>(reader);
    std::uint8_t okay=1;
    while(r->Open_Chunk()) {
        const auto chunk=r->Cur_Chunk_Id();
        if(chunk==3) {
            Saved_Record_XR record; record.Object=nullptr; record.Values[0]=0; record.Values[1]=0; record.Id=0xffffffff;
            if(p->Records.Last==p->Records.End) Insert_Record24_TC(&p->Records,p->Records.Last,&record);
            else { std::memcpy(p->Records.Last,&record,sizeof record); ++p->Records.Last; }
            auto* saved=p->Records.Last-1;
            while(r->Open_Micro_Chunk()) {
                switch(r->Cur_Micro_Chunk_Id()) {
                case 4: {
                    std::uint32_t id=0xffffffff; okay &= static_cast<std::uint8_t>(r->Read(&id,4,nullptr));
                    saved->Object=id?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),id):nullptr;
                    break;
                }
                case 5: r->Read(&saved->Values[0],4,nullptr); break;
                case 6: r->Read(&saved->Values[1],4,nullptr); break;
                case 7: r->Read(&saved->Id,4,nullptr); break;
                default: okay=0; break;
                }
                r->Close_Micro_Chunk();
            }
        } else if(chunk==11) {
            p->References.Last=p->References.First; std::uint8_t loaded=1;
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==3) {
                    std::uint64_t value; loaded &= static_cast<std::uint8_t>(r->Read(&value,8,nullptr));
                    if(loaded) {
                        if(p->References.Last==p->References.End) Insert_Qword_SV(&p->References,p->References.Last,&value);
                        else *p->References.Last++=value;
                    }
                }
                r->Close_Micro_Chunk();
            }
            if(loaded) for(std::uint32_t i=0;i<static_cast<std::uint64_t>(p->References.Last-p->References.First);++i)
                foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(p->References.First+i),p->References.First[i],0,0);
            okay &= loaded;
        } else if(chunk==12) {
            p->Values.Last=p->Values.First; std::uint8_t loaded=1;
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==3) {
                    std::uint32_t value; loaded &= static_cast<std::uint8_t>(r->Read(&value,4,nullptr));
                    if(loaded) {
                        if(p->Values.Last==p->Values.End) Insert_Dword_Reallocate_TA(&p->Values,p->Values.Last,&value);
                        else *p->Values.Last++=value;
                    }
                }
                r->Close_Micro_Chunk();
            }
            okay &= loaded;
        } else okay=0;
        r->Close_Chunk();
    }
    return okay;
}
REIMPL_REPLACE(0x14055c790,leaf::Load_Saved_Records_XR);
}

namespace {
struct Bounds_XR { std::uint32_t Kind; std::uint32_t Min[3]; std::uint32_t Max[3]; std::uint32_t Radius; std::uint32_t ExtendedRadius; std::uint8_t Pad24[4]; std::uint32_t RadialExtent; std::uint8_t Pad2C[4]; std::uint32_t Height; };
FIELD(Bounds_XR,Kind,0); FIELD(Bounds_XR,Min,4); FIELD(Bounds_XR,Max,0x10); FIELD(Bounds_XR,Radius,0x1c); FIELD(Bounds_XR,ExtendedRadius,0x20); FIELD(Bounds_XR,RadialExtent,0x28); FIELD(Bounds_XR,Height,0x30);
struct Debug_Vertex_XR { std::uint32_t X,Y,Z; std::uint32_t Color; std::uint32_t U,V; };
FIELD(Debug_Vertex_XR,X,0); FIELD(Debug_Vertex_XR,Y,4); FIELD(Debug_Vertex_XR,Z,8); FIELD(Debug_Vertex_XR,Color,0xc); FIELD(Debug_Vertex_XR,U,0x10); FIELD(Debug_Vertex_XR,V,0x14); static_assert(sizeof(Debug_Vertex_XR)==0x18);
}
namespace leaf {
void Write_Bounds_Edges_XR(const void* self,void* output) {
    const auto* p=static_cast<const Bounds_XR*>(self); auto* vertices=static_cast<Debug_Vertex_XR*>(output);
    if(p->Kind==0) return;
    std::uint32_t minX,minY,maxZ,maxX,maxY,minZ;
    std::uint32_t local_d8,local_d4,local_d0,local_cc,local_f8,local_f4,local_f0,local_ec,local_e8,local_e4,local_res18,local_res20,uVar1,uVar2,uVar3,uVar4;
    switch(p->Kind) {
    case 1:
        minX=p->Max[0]; minY=p->Max[1]; maxZ=p->Max[2]; maxX=p->Min[0]; maxY=p->Min[1]; minZ=p->Min[2];
        break;
    case 2: case 3: case 4: case 5: {
        const auto radius=p->Kind==2?p->Radius:p->Kind==3?p->ExtendedRadius:p->RadialExtent;
        minX=radius^0x80000000u; minY=minX; maxX=radius; maxY=radius;
        maxZ=p->Kind>=4?p->Height:radius; minZ=p->Kind>=4?0u:(radius^0x80000000u);
        break;
    }
    default: {
        std::uint32_t corners[12];
        local_d8=corners[0]; local_d4=corners[1]; local_d0=corners[2]; local_cc=corners[3];
        local_res18=corners[4]; local_res20=corners[5]; local_f8=corners[6]; local_f4=corners[7]; local_f0=corners[8];
        local_ec=corners[9]; local_e8=corners[10]; local_e4=corners[11];
        uVar1=local_d0; uVar2=local_res20; uVar3=local_f0; uVar4=local_e4;
        goto unwritten;
    }
    }
    local_d8=minX; local_d4=minY; local_d0=maxZ; local_cc=maxX;
    local_res18=minY; local_res20=minZ;
    local_f8=maxX; local_f4=maxY; local_f0=minZ;
    local_ec=minX; local_e8=maxY; local_e4=minZ;
    uVar1=minZ; uVar2=maxZ; uVar3=maxZ; uVar4=maxZ;
unwritten:
    // Default bounds kinds copy unwritten corner values without using them
    // in arithmetic or conditions. Preserve that original behavior.
    vertices[0]={local_d8,local_d4,local_d0,0xff00ff00,0,0};
    vertices[1]={local_cc,local_res18,uVar2,0xff00ff00,0,0};
    vertices[2]={local_cc,local_res18,uVar2,0xff00ff00,0,0};
    vertices[3]={local_f8,local_f4,uVar3,0xff00ff00,0,0};
    vertices[4]={local_f8,local_f4,uVar3,0xff00ff00,0,0};
    vertices[5]={local_ec,local_e8,uVar4,0xff00ff00,0,0};
    vertices[6]={local_ec,local_e8,uVar4,0xff00ff00,0,0};
    vertices[7]={local_d8,local_d4,local_d0,0xff00ff00,0,0};
    vertices[8]={local_d8,local_d4,uVar1,0xff00ff00,0,0};
    vertices[9]={local_cc,local_res18,local_res20,0xff00ff00,0,0};
    vertices[10]={local_cc,local_res18,local_res20,0xff00ff00,0,0};
    vertices[11]={local_f8,local_f4,local_f0,0xff00ff00,0,0};
    vertices[12]={local_f8,local_f4,local_f0,0xff00ff00,0,0};
    vertices[13]={local_ec,local_e8,local_e4,0xff00ff00,0,0};
    vertices[14]={local_ec,local_e8,local_e4,0xff00ff00,0,0};
    vertices[15]={local_d8,local_d4,uVar1,0xff00ff00,0,0};
    vertices[16]={local_d8,local_d4,local_d0,0xff00ff00,0,0};
    vertices[17]={local_d8,local_d4,uVar1,0xff00ff00,0,0};
    vertices[18]={local_cc,local_res18,uVar2,0xff00ff00,0,0};
    vertices[19]={local_cc,local_res18,local_res20,0xff00ff00,0,0};
    vertices[20]={local_f8,local_f4,uVar3,0xff00ff00,0,0};
    vertices[21]={local_f8,local_f4,local_f0,0xff00ff00,0,0};
    vertices[22]={local_ec,local_e8,uVar4,0xff00ff00,0,0};
    vertices[23]={local_ec,local_e8,local_e4,0xff00ff00,0,0};
}
REIMPL_REPLACE(0x1401a6390,leaf::Write_Bounds_Edges_XR);
}

#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
namespace {
// DebugContextStruct, RTTI 0x140856858: intrusive reference slots 0/1
// are 0x1401f92b0 / 0x1401f92c0 and read only RCX.
struct Debug_Context_XR { void** Vtable; std::uint32_t References; std::uint32_t Padding; game_stl::String Text; };
FIELD(Debug_Context_XR,Vtable,0); FIELD(Debug_Context_XR,References,8); FIELD(Debug_Context_XR,Text,0x10); static_assert(sizeof(Debug_Context_XR)==0x30);
struct Lua_Debug_XR { std::uint64_t Event; const char* Name; const char* NameKind; const char* Kind; const char* Source; std::int32_t CurrentLine; std::int32_t Upvalues; std::int32_t DefinedLine; char ShortSource[60]; std::int32_t CallIndex; };
FIELD(Lua_Debug_XR,Name,8); FIELD(Lua_Debug_XR,NameKind,0x10); FIELD(Lua_Debug_XR,Kind,0x18); FIELD(Lua_Debug_XR,Source,0x20); FIELD(Lua_Debug_XR,CurrentLine,0x28); FIELD(Lua_Debug_XR,DefinedLine,0x30); FIELD(Lua_Debug_XR,CallIndex,0x70); static_assert(sizeof(Lua_Debug_XR)==0x78);
void Add_Debug_Reference_XR(Debug_Context_XR* p) { if(p) reinterpret_cast<void(*)(void*)>(p->Vtable[0])(p); }
void Release_Debug_Reference_XR(Debug_Context_XR* p) { if(p) reinterpret_cast<void(*)(void*)>(p->Vtable[1])(p); }
}
namespace leaf {
void Capture_Lua_Callstack_XR(void* state,void* output,std::uint8_t useCurrentLine) {
    auto* result=static_cast<game_stl::Vector<Debug_Context_XR*>*>(output);
    Resize_Reference_Vector_TX(result,0,useCurrentLine,0);
    Lua_Debug_XR info;
    for(std::int32_t level=0;;++level) {
        const auto found=Lua_Get_Stack_CU(state,level,&info);
        lua_getinfo(static_cast<lua50::lua_State*>(state),reimpl::at<const char>(0x1408567ec),&info);
        auto* context=static_cast<Debug_Context_XR*>(game_stl::Game_New(0x30));
        if(context) {
            context->References=0; reimpl::use_original_vtable(context,0x140856858);
            context->Text.Pointer=nullptr; context->Text.Size=0; context->Text.Capacity=15;
        }
        if(info.Source && *info.Source=='@') ++info.Source;
        const auto* empty=reimpl::at<const char>(0x1407ff8a8);
        Format_String_UA(&context->Text,"%s:%d:%s:%s:%s",info.Source?info.Source:empty,
            useCurrentLine?info.CurrentLine:info.DefinedLine,info.Kind?info.Kind:empty,info.NameKind?info.NameKind:empty,info.Name?info.Name:empty);
        Add_Debug_Reference_XR(context);
        auto** last=result->Last; auto** first=result->First;
        if(last==result->End) Insert_Reference_SV(result,first,&context);
        else if(first==last) { *last=context; Add_Debug_Reference_XR(context); ++result->Last; }
        else {
            Add_Debug_Reference_XR(context);
            *last=last[-1]; Add_Debug_Reference_XR(*last); ++result->Last;
            auto** slot=last-1;
            while(slot!=first) {
                auto* destination=*slot; --slot;
                if(destination!=*slot) { Release_Debug_Reference_XR(destination); slot[1]=*slot; Add_Debug_Reference_XR(*slot); }
            }
            if(*first!=context) { Release_Debug_Reference_XR(*first); *first=context; Add_Debug_Reference_XR(context); }
            Release_Debug_Reference_XR(context);
        }
        Release_Debug_Reference_XR(context);
        if(found!=1) return;
    }
}
REIMPL_REPLACE(0x140253700,leaf::Capture_Lua_Callstack_XR);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/core/debug.hpp"
#include <intrin.h>
#include <cmath>
namespace {
struct Collision_Node_XR { Collision_Node_XR* Next; std::uint8_t Pad08[0x10]; void* Object; };
FIELD(Collision_Node_XR,Next,0); FIELD(Collision_Node_XR,Object,0x18);
struct Collision_Owner_XR { std::uint8_t Pad00[0x40]; Collision_Node_XR* Head; std::uint8_t Pad48[0x98]; std::uint8_t Initialized; };
FIELD(Collision_Owner_XR,Head,0x40); FIELD(Collision_Owner_XR,Initialized,0xe0);
struct Firepower_XR { std::uint8_t Pad00[0x3c]; float Forward,Left,Right,Backward,Angle; std::uint8_t Pad50[0x18]; std::uint8_t UnwrittenTransform[0x30]; };
FIELD(Firepower_XR,Forward,0x3c); FIELD(Firepower_XR,Left,0x40); FIELD(Firepower_XR,Right,0x44); FIELD(Firepower_XR,Backward,0x48); FIELD(Firepower_XR,Angle,0x4c); FIELD(Firepower_XR,UnwrittenTransform,0x68);
struct Hardpoint_Ability_XR { std::uint8_t Pad00[0x47]; std::uint8_t Enabled; };
FIELD(Hardpoint_Ability_XR,Enabled,0x47);
struct Hardpoint_Type_XR { game_stl::String Name; std::uint8_t Pad20[0x28]; std::uint32_t Kind; std::uint8_t Pad4C; std::uint8_t State; std::uint8_t Pad4E[0x1b2]; float Arc; std::uint8_t Pad204[0xc]; Hardpoint_Ability_XR* Ability; };
FIELD(Hardpoint_Type_XR,Name,0); FIELD(Hardpoint_Type_XR,Kind,0x48); FIELD(Hardpoint_Type_XR,State,0x4d); FIELD(Hardpoint_Type_XR,Arc,0x200); FIELD(Hardpoint_Type_XR,Ability,0x210);
struct Hardpoint_XR { std::uint8_t Pad00[0x20]; Hardpoint_Type_XR* Type; float Health; std::uint8_t Pad2C[0x42]; std::uint8_t Disabled; std::uint8_t Pad6F[0x19]; float Firepower; };
FIELD(Hardpoint_XR,Type,0x20); FIELD(Hardpoint_XR,Health,0x28); FIELD(Hardpoint_XR,Disabled,0x6e); FIELD(Hardpoint_XR,Firepower,0x88);
struct Hardpoint_List_XR { std::uint8_t Pad00[0x10]; std::int32_t Count; };
FIELD(Hardpoint_List_XR,Count,0x10);
struct Fire_Type_XR { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
FIELD(Fire_Type_XR,Name,0xf8);
struct Fire_Object_XR { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x38]; float Heading; std::uint8_t Pad90[0x78]; Firepower_XR* Summary; std::uint8_t Pad110[0x188]; Fire_Type_XR* Type; std::uint8_t Pad2A0[0x30]; Hardpoint_List_XR* Hardpoints; };
FIELD(Fire_Object_XR,Id,0x50); FIELD(Fire_Object_XR,Heading,0x8c); FIELD(Fire_Object_XR,Summary,0x108); FIELD(Fire_Object_XR,Type,0x298); FIELD(Fire_Object_XR,Hardpoints,0x2d0);
struct Fire_Owner_XR { std::uint8_t Pad00[0x28]; Fire_Object_XR* Object; };
FIELD(Fire_Owner_XR,Object,0x28);
float Small_Sine_XR(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return (bits&0x7f800000u)<=0x1d000000u?value:foundation::Sine(value); }
float Small_Cosine_XR(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return (bits&0x7f800000u)<=0x1d000000u?1.0f:foundation::Cosine(value); }
}
namespace leaf {
void Update_Collision_Object_List_XR(void* self) {
    engine::simulation::Work_Profile::Span service_time(engine::simulation::Work_Profile::Collision);
    auto* p=static_cast<Collision_Owner_XR*>(self);
    if(!p->Initialized) Initialize_Path_Object_List_RR(p);
    engine::modes::Collision_Scratch<void*> removals,candidates;
    auto* pending=&removals.Values;
    auto& active=candidates.Values;
    auto* planner=engine::modes::Dynamic_Land_Pathfinder();
    reimpl::original<void(*)(void*)>(0x14067cef0)(planner);
    void* item;
    std::uintptr_t lastKey=0;
    for(auto* node=p->Head->Next;node!=p->Head;node=node->Next) {
        item=node->Object; lastKey=reinterpret_cast<std::uintptr_t>(item);
        if(!item) continue;
        // Signatures from call sites 0x14050a844/882: only RCX
        // is defined, slot 10 returns AL; slot 4's result is unused.
        if((*reinterpret_cast<bool(** const*)(void*)>(item))[10](item)) {
            if(active.Last==active.End) Insert_Qword_Vector_TB(&active,active.Last,reinterpret_cast<const std::uint64_t*>(&item));
            else *active.Last++=item;
        } else (*reinterpret_cast<void(** const*)(void*)>(item))[4](item);
    }
    std::uint8_t predicate; std::memcpy(&predicate,&lastKey,1);
    const auto count=active.Last-active.First;
    Sort_Collision_Keys_VL(active.First,active.Last,count,predicate);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(count);++i) {
        item=active.First[i];
        const bool before=Is_Before_Global_Generation_RY(planner);
        // Signatures from call sites 0x14050a94d/952: RCX=item;
        // RDX holds the vtable used to address the call, not an argument.
        (*reinterpret_cast<void(** const*)(void*)>(item))[before?4:3](item);
    }
    for(auto* node=p->Head->Next;node!=p->Head;node=node->Next) {
        item=node->Object;
        // Signature from call site 0x14050a994: RCX=item, AL tested.
        if(item && (*reinterpret_cast<bool(** const*)(void*)>(item))[5](item)) {
            if(pending->Last==pending->End) Insert_Qword_Vector_TB(pending,pending->Last,reinterpret_cast<const std::uint64_t*>(&item));
            else *pending->Last++=item;
        }
    }
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(pending->Last-pending->First);++i) {
        item=pending->First[i]; Remove_Region_References_QL(p,item);
        // Signature from 0x14050aa1f: deleting destructor, RCX=item,EDX=1.
        if(item) (*reinterpret_cast<void*(** const*)(void*,std::uint32_t)>(item))[0](item,1);
    }
    Update_Object_Collisions_UZ(p);
}
REIMPL_REPLACE(0x14050a780,leaf::Update_Collision_Object_List_XR);
void Recompute_Directional_Firepower_XR(void* self) {
    auto* p=static_cast<Fire_Owner_XR*>(self); auto* summary=p->Object->Summary; auto* destination=summary;
    reinterpret_cast<AIDataPackClass*>(summary)->Invalidate_Firepower_Cache();
    summary->Forward=0; summary->Left=0; summary->Right=0; summary->Backward=0;
    auto* object=p->Object;
    if(!object->Hardpoints || !object->Hardpoints->Count) {
        summary->Forward=Get_Type_Scaled_Value_MC(GameObject_Get_Effective_Type_OV(object));
        return;
    }
    // (pi * 2) / 360; constants checked at 0x1408007dc/7d4/7f4.
    const float radians=((3.1415927410125732f*2.0f)/360.0f)*object->Heading;
    const float sine=Small_Sine_XR(radians),cosine=Small_Cosine_XR(radians);
    for(std::int32_t i=0;;++i) {
        object=p->Object;
        if(i>=(object->Hardpoints?object->Hardpoints->Count:0)) break;
        auto* point=static_cast<Hardpoint_XR*>(Vector_Element_Or_Null(object,i));
        if(!point) continue;
        auto* type=point->Type;
        if(!((type->State==0 || !type || type->State!=1 || point->Health>0.0f) &&
             !point->Disabled && type->Kind-5u<6u && type->Kind!=10 && type->Ability && type->Ability->Enabled)) continue;
        float angles[3];
        const auto* heading=static_cast<const float*>(engine::gameobject::Attachment_Rotation(point,angles));
        const float angle=((3.1415927410125732f*2.0f)/360.0f)*heading[2];
        const float pointSine=Small_Sine_XR(angle),pointCosine=Small_Cosine_XR(angle);
        const float forward=pointCosine*cosine+pointSine*sine;
        const float arc=type->Arc;
        const float clamped=arc>=0.0f?(arc<=180.0f?arc:180.0f):0.0f;
        const float limit=Small_Cosine_XR(((clamped/2.0f)*((3.1415927410125732f*2.0f)/360.0f)));
        auto trace=[&](const char* format,float& total) {
            auto* current=p->Object;
            Debug_Printf(format,current->Type->Name.c_str(),current->Id,point->Type->Name.c_str());
            total=point->Firepower+total;
        };
        if(limit<=forward) trace("*** Type %s ID %d hard point %s can fire FORWARD***\n",summary->Forward);
        if(limit<=-forward) trace("*** Type %s ID %d hard point %s can fire BACKWARD***\n",summary->Backward);
        const float right=pointSine*-cosine+pointCosine*sine;
        if(limit<=right) trace("*** Type %s ID %d hard point %s can fire RIGHT***\n",summary->Right);
        if(limit<=-right) trace("*** Type %s ID %d hard point %s can fire LEFT***\n",summary->Left);
    }
    auto report=[&](const char* format,float value) { auto* current=p->Object; Debug_Printf(format,current->Type->Name.c_str(),current->Id,static_cast<double>(value)); };
    report("*** Type %s ID %d FORWARD firepower %.2f ***\n",summary->Forward); report("*** Type %s ID %d RIGHT firepower %.2f ***\n",summary->Right); report("*** Type %s ID %d LEFT firepower %.2f ***\n",summary->Left); report("*** Type %s ID %d BACKWARD firepower %.2f ***\n",summary->Backward);
    object=p->Object; float angle=0;
    if(object->Hardpoints && object->Hardpoints->Count) {
        summary=object->Summary;
        const float wrapped=::Wrap_Degrees_180(0.0f);
        float best=summary->Forward;
        if(summary->Right>best) { best=summary->Right; angle=90.0f; }
        if(summary->Left>best || (summary->Left==best && angle!=0 && std::fabs(::Wrap_Degrees_180(90.0f-wrapped))<std::fabs(wrapped))) angle=-90.0f;
    }
    destination->Angle=angle;
}
REIMPL_REPLACE(0x1404f4c60,leaf::Recompute_Directional_Firepower_XR);
}

#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct Options_Message_XR { std::uint32_t Kind; std::uint32_t Padding; game_stl::String Name; };
FIELD(Options_Message_XR,Kind,0); FIELD(Options_Message_XR,Name,8);
}

#include "game/ui/gameplay_options.hpp"
#include "game/events/ev_c/game_options_event.hpp"
#include "game/leaf/leaf_mh/leaf_api_mh.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/players/registry_access.hpp"
#include <bit>
#include <string_view>

namespace {
void Apply_Gameplay_Options_XR() {
    auto& profile = player_profile::Global();
    const bool prior_autofire = profile.AbilitiesDefaultToAutofire;
    const bool playing = *engine::modes::Manager_Field<void*,0x38>() &&
        !*engine::modes::Manager_Field<std::uint8_t,0x1e4>();
    auto* gui = engine::ui::Primary_GUI_Field<void,0>();
    const auto id = engine::ui::Gameplay_Options().Id;
    auto has = [&](const std::string& key) { return engine::ui::Find_Named_Control(gui, id, &key) != nullptr; };

    engine::ui::Read_Gameplay_Checkboxes();
    engine::ui::Set_Input_Mode(engine::ui::HUD_Field<void,0>(), profile.AlternateMouseControl);
    if (playing && prior_autofire != profile.AbilitiesDefaultToAutofire)
        leaf::Set_Local_Ability_Autofire_SN(profile.AbilitiesDefaultToAutofire);
    if (has("IDC_SCROLL_SPEED_SLIDER")) profile.ScrollSpeed = std::bit_cast<std::uint32_t>(leaf::Read_Scroll_Speed_Slider_KI());

    // The front end has no local player to own a scheduled event. Apply the
    // saved speed pair directly there. Real battles use the normal queue.
    auto* sync = engine::simulation::Synchronizer_Field<void,0>();
    const auto current_tactical = *engine::simulation::Synchronizer_Field<std::uint32_t,0xb094>();
    const auto current_strategic = *engine::simulation::Synchronizer_Field<std::uint32_t,0xb098>();
    if (leaf::Expired_Event_Gate_MH()) {
        auto tactical = playing ? current_tactical : profile.TacticalGameSpeed;
        auto strategic = playing ? current_strategic : profile.StrategicGameSpeed;
        if (has("IDC_GAME_SPEED_SLIDER")) tactical = leaf::Read_Game_Speed_Slider_KI();
        if (has("IDC_STRATEGIC_GAME_SPEED_SLIDER")) strategic = leaf::Read_Strategic_Speed_Slider_KI();
        if (tactical <= 4 && strategic <= 4) {
            profile.TacticalGameSpeed = tactical;
            profile.StrategicGameSpeed = strategic;
            if (!playing) {
                leaf::Set_Mode_Difficulty_NS(sync, tactical, strategic);
            } else if ((tactical != current_tactical || strategic != current_strategic) &&
                       leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()) >= 0) {
                auto* speed = events::Create_Game_Options_Event();
                leaf::Set_Dword_Pair_SA(speed, tactical, strategic);
                if (leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), speed))
                    engine::ui::Gameplay_Options().Speed.Record(engine::timing::Clock_Ticks() - engine::timing::Clock_Origin());
            }
        }
    }
    profile.PlayerProfileClass::Save();
    const int difficulty = engine::ui::Selected_Gameplay_Difficulty();
    if (playing && difficulty >= 0)
        leaf::GameMode_Set_Difficulty(engine::modes::Manager_Field<void,0>(), difficulty);
    // Registered native leaf_fh::Select_Global_Dword_Into_59C refreshes the tooltip delay.
    reimpl::original<void(*)(void*)>(0x140305fb0)(engine::ui::Command_Bar());
}
}
namespace leaf {
void Handle_Game_Options_XR(void* message) {
    const auto& state = engine::ui::Gameplay_Options();
    if (!message || !state.Active || !Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), state.Id)) return;
    const auto* event = static_cast<const Options_Message_XR*>(message);
    if (event->Kind == 12) {
        Update_Speed_Sliders_RJ();
        return;
    }
    if (event->Kind == 1) {
        const std::string_view name(event->Name.c_str(), event->Name.Size);
        if (name == "IDC_DEFAULTS_BUTTON") {
            engine::ui::Set_Gameplay_Defaults();
            return;
        }
        if (name == "IDC_BUTTON_ACCEPT") Apply_Gameplay_Options_XR();
        else if (name != "IDC_CANCEL_BUTTON") return;
    } else if (event->Kind != 0) return;
    engine::ui::Close_Gameplay_Options();
    Initialize_Options_Dialog_VB();
}
REIMPL_REPLACE(0x1400a0f30,leaf::Handle_Game_Options_XR);
}

#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include <emmintrin.h>
namespace {
struct Spline_Position_XR { float Coordinate[3]; };
static_assert(sizeof(Spline_Position_XR)==12);
struct Spline_Sample_XR { float Position[3]; float Tangent[3]; float Distance; };
FIELD(Spline_Sample_XR,Position,0); FIELD(Spline_Sample_XR,Tangent,12); FIELD(Spline_Sample_XR,Distance,24); static_assert(sizeof(Spline_Sample_XR)==28);
// Spline owner: coefficient vectors are generated by 0x140230950.
struct Spline_XR { std::uint8_t Pad00[0x10]; game_stl::Vector<Spline_Position_XR> Positions; game_stl::Vector<float> X,Y,Z,Lengths; float Length; std::uint8_t Pad8C[4]; game_stl::Vector<Spline_Sample_XR> Samples; std::uint8_t PadA8[8]; game_stl::Vector<std::uint32_t> Counts; };
FIELD(Spline_XR,Positions,0x10); FIELD(Spline_XR,X,0x28); FIELD(Spline_XR,Y,0x40); FIELD(Spline_XR,Z,0x58); FIELD(Spline_XR,Lengths,0x70); FIELD(Spline_XR,Length,0x88); FIELD(Spline_XR,Samples,0x90); FIELD(Spline_XR,Counts,0xb0);
void Push_Float_XR(game_stl::Vector<float>* vector,const float* value) {
    if(vector->Last==vector->End) leaf::Insert_Dword_Reallocate_TA(vector,vector->Last,reinterpret_cast<const std::uint32_t*>(value));
    else *vector->Last++=*value;
}
void Push_Sample_XR(game_stl::Vector<Spline_Sample_XR>* vector,const Spline_Sample_XR* value) {
    if(vector->Last==vector->End) leaf::Insert_Record28_SR(vector,vector->Last,value);
    else { std::memcpy(vector->Last,value,sizeof *value); ++vector->Last; }
}
void Evaluate_Spline_XR(Spline_XR* spline,std::int64_t segment,float t,std::uint8_t tangent,Spline_Sample_XR* sample) {
    const float* coefficients[3]={spline->X.First+segment*4,spline->Y.First+segment*4,spline->Z.First+segment*4};
    for(int axis=2;axis>=0;--axis) {
        const auto* c=coefficients[axis];
        sample->Position[axis]=((c[3]*t+c[2])*t+c[1])*t+c[0];
    }
    if(tangent) for(int axis=2;axis>=0;--axis) {
        const auto* c=coefficients[axis]; sample->Tangent[axis]=(c[3]*3.0f*t+c[2]*2.0f)*t+c[1];
    }
}
}
namespace leaf {
bool Sample_Cubic_Spline_XR(void* self,std::int32_t spacing,std::uint8_t tangents) {return engine::graphics::Sample_Cubic_Spline(*static_cast<engine::graphics::Cubic_Spline*>(self),spacing,tangents!=0);}
REIMPL_REPLACE(0x14022ffc0,leaf::Sample_Cubic_Spline_XR);
}

#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
// RTTI 0x1408b4aa8: TaskForceDefinitionClass::TeamDef.
struct Team_Def_XR { void** Vtable; std::int32_t References; std::uint8_t Pad0C[4]; std::int32_t Requested,Minimum,Percent; std::uint8_t Pad1C[4]; game_stl::Vector<void*> Types; std::uint64_t Category; };
FIELD(Team_Def_XR,Vtable,0); FIELD(Team_Def_XR,References,8); FIELD(Team_Def_XR,Requested,0x10); FIELD(Team_Def_XR,Minimum,0x14); FIELD(Team_Def_XR,Percent,0x18); FIELD(Team_Def_XR,Types,0x20); FIELD(Team_Def_XR,Category,0x38); static_assert(sizeof(Team_Def_XR)==0x40);
struct Task_Force_XR { std::uint8_t Pad00[0x10]; game_stl::Vector<Team_Def_XR*> Teams; std::uint8_t Pad28[0x20]; std::uint8_t Percentage,HeroAttach,Escort,Required; std::uint8_t Pad4C[0x44]; std::uint8_t SpecialWeaponAttach; std::uint8_t Pad91[3]; std::uint32_t MovementMask; std::uint16_t StageFlags; std::uint8_t Pad9A[2]; std::int32_t MinimumSize; float MinimumForce; std::uint8_t PadA4[4]; game_stl::Vector<void*> Exclusions; };
FIELD(Task_Force_XR,Teams,0x10); FIELD(Task_Force_XR,Percentage,0x48); FIELD(Task_Force_XR,HeroAttach,0x49); FIELD(Task_Force_XR,Escort,0x4a); FIELD(Task_Force_XR,Required,0x4b); FIELD(Task_Force_XR,SpecialWeaponAttach,0x90); FIELD(Task_Force_XR,MovementMask,0x94); FIELD(Task_Force_XR,StageFlags,0x98); FIELD(Task_Force_XR,MinimumSize,0x9c); FIELD(Task_Force_XR,MinimumForce,0xa0); FIELD(Task_Force_XR,Exclusions,0xa8);
struct Force_Type_XR { std::uint8_t Pad00[0x21]; std::uint8_t Disabled21; std::uint8_t Pad22[7]; std::uint8_t Disabled29; std::uint8_t Pad2A[0x3d]; std::uint8_t Disabled67; std::uint8_t Pad68[0x8f0]; Force_Type_XR** Subtypes; std::int32_t SubtypeCount; std::uint8_t Pad964[0xce4]; std::uint64_t Categories; std::uint8_t Pad1650[0x38]; std::uint32_t MovementKey; };
FIELD(Force_Type_XR,Disabled21,0x21); FIELD(Force_Type_XR,Disabled29,0x29); FIELD(Force_Type_XR,Disabled67,0x67); FIELD(Force_Type_XR,Subtypes,0x958); FIELD(Force_Type_XR,SubtypeCount,0x960); FIELD(Force_Type_XR,Categories,0x1648); FIELD(Force_Type_XR,MovementKey,0x1688);
bool Force_Bit_XR(void* type,std::int32_t bit) { return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1); }
void Push_Force_Type_XR(game_stl::Vector<void*>* vector,void* type) {
    if(vector->Last==vector->End) leaf::Insert_Qword_Vector_TB(vector,vector->Last,reinterpret_cast<const std::uint64_t*>(&type)); else *vector->Last++=type;
}
void Add_Team_XR(Task_Force_XR* owner,std::int32_t minimum,std::int32_t requested,std::int32_t percent,const std::uint64_t* category) {
    auto* team=static_cast<Team_Def_XR*>(game_stl::Game_New(0x40));
    if(team) {
        engine::ai::Construct_Team_Record(team);
        // TeamDef slots 0/1: reference add/release, implementations
        // 0x1401f92b0/0x1401f92c0; only RCX is read.
        reinterpret_cast<void(*)(void*)>(team->Vtable[0])(team);
    }
    std::unique_ptr<Team_Def_XR,void(*)(Team_Def_XR*)> pending(team,[](Team_Def_XR* p){if(p)reinterpret_cast<void(*)(void*)>(p->Vtable[1])(p);});
    if(owner->Teams.Last==owner->Teams.End) leaf::Insert_Reference_SV(&owner->Teams,owner->Teams.Last,&team);
    else {
        *owner->Teams.Last=team;
        if(team) reinterpret_cast<void(*)(void*)>(team->Vtable[0])(team);
        ++owner->Teams.Last;
    }
    pending.reset();
    owner->Teams.Last[-1]->Minimum=minimum;
    owner->Teams.Last[-1]->Requested=requested;
    owner->Teams.Last[-1]->Percent=percent;
    std::memcpy(&owner->Teams.Last[-1]->Category,category,8);
}
}
namespace leaf {
std::uint32_t Parse_Task_Force_Entry_XR(void* self,const void* input) {
    auto* p=static_cast<Task_Force_XR*>(self); const auto* text=static_cast<const game_stl::String*>(input);
    std::string bufferStorage(text->c_str(),static_cast<std::size_t>(text->Size));
    char* buffer=bufferStorage.data();
    struct TextOwner {game_stl::String Value;TextOwner(){game_stl::Construct_Empty(&Value);}~TextOwner(){game_stl::Tidy(&Value);}} keyOwner;
    auto& key=keyOwner.Value;
    std::int32_t minimum=0,maximum=0,percent=0;
    auto* split=std::strchr(buffer,'=');
    if(split) {
        *split++=0;
        auto* comma=std::strchr(split,',');
        if(comma) { *comma=0; minimum=foundation::Parse_Integer(split); maximum=foundation::Parse_Integer(comma+1); }
        else {
            auto* percentage=std::strchr(split,'%');
            if(percentage) { *percentage=0; percent=foundation::Parse_Integer(split); p->Percentage=1; }
            else { minimum=foundation::Parse_Integer(split); maximum=minimum; }
        }
    }
    auto* trimmed=static_cast<game_stl::String*>(Trim_Text_TLS_UT(buffer));
    if(trimmed!=&key) Assign_String_TA(&key,trimmed->c_str(),trimmed->Size);
    auto finish=[](std::uint32_t result) { return result; };
    auto equals=[&](const char* value) { return foundation::Compare_Case_Insensitive(value,key.c_str())==0; };
    if(equals("DenyHeroAttach")) { p->HeroAttach=0; return finish(0); }
    if(equals("EscortForce")) { p->Escort=1; return finish(0); }
    if(equals("TaskForceRequired")) { p->Required=1; return finish(0); }
    if(equals("DenySpecialWeaponAttach")) { p->SpecialWeaponAttach=0; return finish(0); }
    if(equals("RequireUniqueStage")) { p->StageFlags=1; return finish(0); }
    if(equals("RequireMatchingStage")) { p->StageFlags=0x100; return finish(0); }
    void* conversion=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Cell_Passability);
    // Signature from call site 0x14066ff30, slot 4: RCX converter,
    // RDX=&key, R8=&MovementMask, AL success; other registers volatile.
    if((*reinterpret_cast<bool(** const*)(void*,game_stl::String*,std::uint32_t*)>(conversion))[4](conversion,&key,&p->MovementMask)) return finish(0);
    if(equals("MinimumTotalSize")) { p->MinimumSize=minimum; return finish(0); }
    if(equals("MinimumTotalForce")) { p->MinimumForce=static_cast<float>(minimum); return finish(0); }
    if(key.c_str()[0]=='-') {
        TextOwner excludedOwner;auto& excluded=excludedOwner.Value;
        if(key.Size!=1) Assign_String_TA(&excluded,key.c_str()+1,key.Size-1);
        trimmed=static_cast<game_stl::String*>(Trim_Text_TLS_UT(excluded.c_str()));
        void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),trimmed->c_str());
        if(type) Push_Force_Type_XR(&p->Exclusions,type);
        return finish(0);
    }
    const auto requested=maximum?maximum:minimum;
    std::uint64_t category=0;
    conversion=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
    if(!conversion)return finish(0);
    // Signature from call site 0x1406700b1, slot 4: RCX converter,
    // RDX=&key, R8=&category, AL success. Failed conversion carries no
    // category mask; named-type expansion below still resolves authored names.
    const bool converted=(*reinterpret_cast<bool(** const*)(void*,game_stl::String*,std::uint64_t*)>(conversion))[4](conversion,&key,&category);
    if(converted && category) {
        Add_Team_XR(p,minimum,requested,percent,&category);
        for(std::int32_t index=0;index<foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());++index) {
            auto* type=static_cast<Force_Type_XR*>(foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),index));
            if(type->Disabled67 || type->Disabled29 || Force_Bit_XR(type,0x5c) || Force_Bit_XR(type,0x5b) || type->Disabled21 || !(category&type->Categories)) continue;
            auto movement=type->MovementKey;
            if(type->SubtypeCount>0) movement=type->Subtypes[1]->MovementKey;
            void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
            const auto mask=Find_I32_Value_By_Key_JL(*manager,movement);
            if(p->MovementMask==0xffffffffu || (p->MovementMask&mask)==p->MovementMask) Push_Force_Type_XR(&p->Teams.Last[-1]->Types,type);
        }
    } else {
        std::string namesStorage(key.c_str(),static_cast<std::size_t>(key.Size));
        char* names=namesStorage.data();
        Add_Team_XR(p,minimum,requested,percent,&category);
        for(char* token=foundation::Tokenize(names,"|");token;token=foundation::Tokenize(static_cast<char*>(nullptr),"|")) {
            trimmed=static_cast<game_stl::String*>(Trim_Text_TLS_UT(token));
            auto* type=static_cast<Force_Type_XR*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),trimmed->c_str()));
            if(!type) continue;
            auto expand=[&](std::uintptr_t maximumLevel,std::int32_t bit) {
                for(std::int32_t faction=0;faction<engine::factions::Primary().Objects.ActiveCount;++faction)
                    for(std::int32_t level=0;level<=*engine::config::Game_Constants_Offset<std::int32_t>(maximumLevel);++level) {
                        void* building=Find_Building_Type_CI(foundation::Type_Directory_Field<void,0x0>(),level,engine::factions::Primary().Objects.Vector[faction],bit);
                        if(building) Push_Force_Type_XR(&p->Teams.Last[-1]->Types,building);
                    }
            };
            if(Force_Bit_XR(type,0x5c)) expand(0xf4,0x5c);
            else if(Force_Bit_XR(type,0x5b)) expand(0xf8,0x5b);
            else if(!type->Disabled67 && !type->Disabled29 && !type->Disabled21) Push_Force_Type_XR(&p->Teams.Last[-1]->Types,type);
        }
    }
    auto* team=p->Teams.Last[-1];
    if((reinterpret_cast<std::uintptr_t>(team->Types.Last)-reinterpret_cast<std::uintptr_t>(team->Types.First))&~std::uintptr_t{7}) return finish(1);
    if(team) reinterpret_cast<void(*)(void*)>(team->Vtable[1])(team);
    --p->Teams.Last; return finish(0);
}
REIMPL_REPLACE(0x14066fcc0,leaf::Parse_Task_Force_Entry_XR);
}
