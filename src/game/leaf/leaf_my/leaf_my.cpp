#include "game/gameobject/behavior_queries.hpp"
#include <stdexcept>
#include "game/foundation/type_directory.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Recovery group my. Original names unknown except identified RTTI interfaces.
#include "leaf_api_my.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Serialized object state, evidence: micro-chunk destinations in 14041d5b0.
struct StateMY {
    std::uint8_t Pad[0x1c0];
    std::uint32_t Value1c0, Value1c4, Value1c8, Value1cc;
    std::uint8_t Pad1d0[0x30];
    std::uint32_t Position[3], Value20c;
    std::uint64_t Reference210;
    std::uint32_t Value218;
    std::uint8_t Pad21c[0xc];
    std::uint32_t Value228, Value22c;
    std::uint8_t Flag230, Pad231[3];
    std::uint32_t Value234, Value238, Value23c, Value240;
    std::uint8_t Pad244[4];
    std::uint64_t Reference248;
};
FIELD(StateMY,Value1c0,0x1c0); FIELD(StateMY,Value1c4,0x1c4);
FIELD(StateMY,Value1c8,0x1c8); FIELD(StateMY,Value1cc,0x1cc);
FIELD(StateMY,Position,0x200); FIELD(StateMY,Value20c,0x20c);
FIELD(StateMY,Reference210,0x210); FIELD(StateMY,Value218,0x218);
FIELD(StateMY,Value228,0x228); FIELD(StateMY,Value22c,0x22c);
FIELD(StateMY,Flag230,0x230); FIELD(StateMY,Value234,0x234);
FIELD(StateMY,Value238,0x238); FIELD(StateMY,Value23c,0x23c);
FIELD(StateMY,Value240,0x240); FIELD(StateMY,Reference248,0x248);
// Transform/shape serialization, 1404a86f0.
struct ShapeMY { std::uint32_t First[3], Second[3], Third[3];
    std::uint32_t Value24,Value28,Value2c,Unused30,Value34,Value38,Value3c,Value40,Value44,Value48,Value4c;
    std::uint8_t Flag50; };
FIELD(ShapeMY,First,0); FIELD(ShapeMY,Second,0xc); FIELD(ShapeMY,Third,0x18);
FIELD(ShapeMY,Value24,0x24); FIELD(ShapeMY,Value28,0x28); FIELD(ShapeMY,Value2c,0x2c);
FIELD(ShapeMY,Value34,0x34); FIELD(ShapeMY,Value38,0x38); FIELD(ShapeMY,Value3c,0x3c);
FIELD(ShapeMY,Value40,0x40); FIELD(ShapeMY,Value44,0x44); FIELD(ShapeMY,Value48,0x48);
FIELD(ShapeMY,Value4c,0x4c); FIELD(ShapeMY,Flag50,0x50);
// Saved identity object, 140695790.
struct IdentityMY { std::uint8_t Primary[0x10], Secondary[0x10]; void* Object;
    std::uint64_t Reference28,Reference30,Reference38; std::uint32_t Value40,Value44;
    std::uint8_t Flag48,Pad49[0xb]; std::uint32_t Value54; };
FIELD(IdentityMY,Primary,0); FIELD(IdentityMY,Secondary,0x10); FIELD(IdentityMY,Object,0x20);
FIELD(IdentityMY,Reference28,0x28); FIELD(IdentityMY,Reference30,0x30); FIELD(IdentityMY,Reference38,0x38);
FIELD(IdentityMY,Value40,0x40); FIELD(IdentityMY,Value44,0x44); FIELD(IdentityMY,Flag48,0x48); FIELD(IdentityMY,Value54,0x54);
// Ability-state owner: enum code +18 and serialized flags +8/+9.
struct AbilityDefinitionMY { std::uint8_t Pad[0x18]; std::int32_t Type; };
struct AbilityMY { AbilityDefinitionMY* Definition; std::uint8_t Enabled,Flag; };
FIELD(AbilityDefinitionMY,Type,0x18); FIELD(AbilityMY,Definition,0); FIELD(AbilityMY,Enabled,8); FIELD(AbilityMY,Flag,9);
void Release_String_Storage(game_stl::String* s) {
    if(s->Capacity>=16) game_stl::Deallocate_Bytes(s->Pointer,s->Capacity+1);
}
game_stl::String None_String() {
    game_stl::String s; s.Pointer=nullptr; s.Size=4;s.Capacity=15;
    std::memcpy(s.Buffer,"NONE",5);return s;
}
void Fix_Reference(std::uint64_t* destination) {
    if(*destination) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(destination),*destination,0,0);
}
}
namespace leaf {
std::uint32_t Load_Object_State_MY(void* self,void* input,void* extra) {
    auto* s=static_cast<StateMY*>(self);auto* r=static_cast<ChunkReaderClass*>(input);bool ok=true;
    while(r->Open_Micro_Chunk()) {
        void* field=nullptr;std::int32_t bytes=4;
        switch(r->Cur_Micro_Chunk_Id()) {
        case 0: field=&s->Value1c4;break;case 1:field=&s->Value1c0;break;
        case 3:ok &= r->Read(&s->Reference210,8,nullptr);Fix_Reference(&s->Reference210);break;
        case 6:r->Read(extra,4,nullptr);break;case 7:field=&s->Value228;break;
        case 8:field=&s->Flag230;bytes=1;break;
        case 9:field=&s->Value234;break;case 10:field=&s->Value238;break;
        case 11:field=&s->Value23c;break;case 12:field=&s->Value240;break;
        case 13:ok &= r->Read(&s->Reference248,8,nullptr);Fix_Reference(&s->Reference248);break;
        case 14:field=&s->Value1c8;break;case 15:field=&s->Value1cc;break;
        case 16:for(auto& v:s->Position) ok &= r->Read(&v,4,nullptr);break;
        case 17:field=&s->Value20c;break;case 18:field=&s->Value218;break;case 19:field=&s->Value22c;break;
        default:ok=0;break;
        }
        // Single-field read results are intentionally ignored in the original.
        if(field) r->Read(field,bytes,nullptr);
        r->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14041d5b0,leaf::Load_Object_State_MY);
bool Load_Shape_MY(void* self,void* input) {
    auto* s=static_cast<ShapeMY*>(self);auto* r=static_cast<ChunkReaderClass*>(input);bool ok=true;
    if(!r->Open_Chunk()) return false;
    bool found=false;
    if(r->Cur_Chunk_Id()==4) {
        while(r->Open_Micro_Chunk()) {
            void* field=nullptr;std::int32_t bytes=4;std::uint32_t* triple=nullptr;
            switch(r->Cur_Micro_Chunk_Id()) {
            case 0:field=&s->Value24;break;case 1:triple=s->First;break;case 2:triple=s->Second;break;
            case 3:field=&s->Value28;break;case 4:field=&s->Value2c;break;case 5:field=&s->Value34;break;
            case 6:field=&s->Value38;break;case 7:field=&s->Value3c;break;case 8:field=&s->Value40;break;
            case 10:triple=s->Third;break;case 11:field=&s->Value44;break;case 12:field=&s->Value48;break;
            case 22:field=&s->Value4c;break;case 23:field=&s->Flag50;bytes=1;break;default:break;
            }
            if(triple) for(int i=0;i<3;++i) ok &= r->Read(triple+i,4,nullptr);
            if(field) r->Read(field,bytes,nullptr);
            r->Close_Micro_Chunk();
        }
        found=true;
    }
    r->Close_Chunk();return ok && found;
}
REIMPL_REPLACE(0x1404a86f0,leaf::Load_Shape_MY);
std::uint32_t Load_Identity_State_MY(void* self,void* input) {
    auto* s=static_cast<IdentityMY*>(self);auto* r=static_cast<ChunkReaderClass*>(input);bool ok=true;
    while(r->Open_Chunk()) {
        if(r->Cur_Chunk_Id()==0) while(r->Open_Micro_Chunk()) {
            void* field=nullptr;std::int32_t bytes=4;const auto id=r->Cur_Micro_Chunk_Id();
            switch(id) {
            case 3:ok &= r->Read(&s->Reference28,8,nullptr);Fix_Reference(&s->Reference28);break;
            case 4:ok &= r->Read(&s->Reference30,8,nullptr);Fix_Reference(&s->Reference30);break;
            case 5:ok &= r->Read(&s->Reference38,8,nullptr);Fix_Reference(&s->Reference38);break;
            case 7:field=&s->Value40;break;case 9:field=&s->Value44;break;case 10:field=&s->Flag48;bytes=1;break;
            case 11:{std::int32_t objectId=-1;ok &= r->Read(&objectId,4,nullptr);s->Object=objectId ? Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(objectId)):nullptr;break;}
            case 12:case 13:{std::uint64_t saved=0;ok &= r->Read(&saved,8,nullptr);
                void* live=id==13 ? self : (self ? s->Secondary:nullptr);
                foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(live));break;}
            case 15:field=&s->Value54;break;default:break;
            }
            if(field) r->Read(field,bytes,nullptr);
            r->Close_Micro_Chunk();
        }
        r->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x140695790,leaf::Load_Identity_State_MY);
std::uint32_t Load_Ability_State_MY(void* self,void* input) {
    if(!input) return 0;
    auto* s=static_cast<AbilityMY*>(self);auto* r=static_cast<ChunkReaderClass*>(input);auto name=None_String();
    if(r->Open_Chunk()) {
        if(r->Cur_Chunk_Id()==0) while(r->Open_Micro_Chunk()) {
            switch(r->Cur_Micro_Chunk_Id()) {
            case 0:r->Read(&s->Enabled,1,nullptr);break;
            case 1:r->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
            case 2:r->Read(&s->Flag,1,nullptr);break;default:break;
            }
            r->Close_Micro_Chunk();
        }
        r->Close_Chunk();
    }
    bool ok=true;
    if(s->Definition) {
        game_stl::String actual;
        // EnumConversionClass<UnitAbilityType> slot 5, 1401dc0c0: constructs a string in result.
        game::Unit_Ability_Types()->Enum_To_String(&actual,s->Definition->Type);
        ok=actual.Size==name.Size && std::memcmp(actual.c_str(),name.c_str(),actual.Size)==0;
        if(!ok) s->Enabled=0;
        Release_String_Storage(&actual);
    }
    Release_String_Storage(&name);return ok ? 1U:0U;
}
REIMPL_REPLACE(0x14039ca90,leaf::Load_Ability_State_MY);
std::uint32_t Save_Ability_State_MY(void* self,void* output) {
    if(!output) return 0;
    auto* s=static_cast<AbilityMY*>(self);auto* w=static_cast<ChunkWriterClass*>(output);auto name=None_String();
    if(s->Definition) {
        game_stl::String temp;
        // EnumConversionClass<UnitAbilityType> slot 5, 1401dc0c0; returned pointer may alias name.
        auto* result=game::Unit_Ability_Types()->Enum_To_String(&temp,s->Definition->Type);
        if(result!=&name) {
            Release_String_Storage(&name);std::memcpy(&name,result,0x20);game_stl::Construct_Empty(result);
        }
        Release_String_Storage(&temp);
    }
    bool ok=w->Begin_Chunk(0);
    ok &= w->Begin_Micro_Chunk(1);ok &= w->Write_String(name.c_str(),nullptr);ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(0);ok &= w->Write(&s->Enabled,1,nullptr);ok &= w->End_Micro_Chunk();
    ok &= w->Begin_Micro_Chunk(2);ok &= w->Write(&s->Flag,1,nullptr);ok &= w->End_Micro_Chunk();
    ok &= w->End_Chunk();Release_String_Storage(&name);return ok;
}
REIMPL_REPLACE(0x1403a6900,leaf::Save_Ability_State_MY);
} // namespace leaf

namespace {
// alSimpleScene list entries hold alRenderable's MultiLinkedListMember (+10).
// The CullObjectClass subobject is another +10 past that member.
struct CullMY { void** VTable; };
struct RenderMemberMY { std::uint8_t Links[0x10]; CullMY Cull; };
struct SceneNodeMY { void* Link; SceneNodeMY* Next; void* Owner; RenderMemberMY* Member; };
struct SceneMY { std::uint8_t Pad[0x208];void* Terrain;std::uint8_t Pad210[0x18];SceneNodeMY Head; };
FIELD(CullMY,VTable,0);FIELD(RenderMemberMY,Cull,0x10);FIELD(SceneNodeMY,Next,8);FIELD(SceneNodeMY,Member,0x18);
FIELD(SceneMY,Terrain,0x208);FIELD(SceneMY,Head,0x228);
float Min_Second(float a,float b) {return a<b ? a:b;}
float Max_Second(float a,float b) {return a>b ? a:b;}
float Abs_Bits(float x) {return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x)&0x7fffffffU);}
float Neg_Bits(float x) {return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x)^0x80000000U);}
// Viewport texture coordinate state, 14026b350.
struct ViewMY {
    std::uint8_t Pad[0x60];float Left,Top,Right,Bottom;
    std::uint8_t Pad70[0x30];float Scale;
    std::uint8_t Pada4[0x44];std::int32_t Width,Height;
    float Coordinates[8];std::uint8_t Pad110[0x398];float OffsetX,OffsetY;
    std::uint8_t Pad4b0[0x10];std::uint8_t Flipped;
};
FIELD(ViewMY,Left,0x60);FIELD(ViewMY,Top,0x64);FIELD(ViewMY,Right,0x68);FIELD(ViewMY,Bottom,0x6c);
FIELD(ViewMY,Scale,0xa0);FIELD(ViewMY,Width,0xe8);FIELD(ViewMY,Height,0xec);FIELD(ViewMY,Coordinates,0xf0);
FIELD(ViewMY,OffsetX,0x4a8);FIELD(ViewMY,OffsetY,0x4ac);FIELD(ViewMY,Flipped,0x4c0);
// Behavior registry: all non-null predicates in the 116 entries compare ECX and set AL.
// Checked targets span 1404c2060..1404c32c0 (e.g. 1404c2080 compares type 1).
struct RegistrationMY { const char* Name; void* Factory;bool (*Accepts)(std::int32_t);void* Extra; };
struct NameVectorMY { void* VTable;game_stl::String* Data;std::int32_t Count,Capacity; };
struct BitsMY { std::uint64_t Size;std::uint8_t* Data; };
struct BehaviorNamesMY {std::uint8_t Pad[0x6d0];NameVectorMY Names[4];std::uint8_t Pad730[0x18];BitsMY Masks[5];};
FIELD(RegistrationMY,Name,0);FIELD(RegistrationMY,Accepts,0x10);static_assert(sizeof(RegistrationMY)==0x20);
FIELD(NameVectorMY,Data,8);FIELD(NameVectorMY,Count,0x10);static_assert(sizeof(NameVectorMY)==0x18);
FIELD(BitsMY,Data,8);FIELD(BehaviorNamesMY,Names,0x6d0);FIELD(BehaviorNamesMY,Masks,0x748);
void Copy_String_MY(game_stl::String* dst,const game_stl::String* src) {
    dst->Pointer=nullptr;dst->Size=0;dst->Capacity=0;
    const auto size=src->Size;
    if(size<16) {std::memcpy(dst->Buffer,src->c_str(),16);dst->Capacity=15;}
    else {
        dst->Capacity=std::min(size|15ULL,0x7fffffffffffffffULL);
        dst->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(dst->Capacity+1));
        std::memcpy(dst->Pointer,src->c_str(),size+1);
    }
    dst->Size=size;
}
// Constructor 14010ea10: strings, vectors, and four MSVC trees.
struct TreeMY {void* Head;std::uint64_t Size;};
struct TreeHeadMY {TreeHeadMY* Left;TreeHeadMY* Parent;TreeHeadMY* Right;std::uint16_t Flags;std::uint8_t Pad[0x1e];};
struct OwnerMY {
    std::uint64_t Value;game_stl::WString Wide;void* Reference;std::uint8_t Pad30[0x18];
    game_stl::String Text;std::uint8_t Pad68[8];game_stl::String SecondText;
    std::uint8_t Pad90[8];game_stl::String ThirdText;std::uint8_t Padb8[8];
    game_stl::Vector<void*> Items;game_stl::Vector<game_stl::String> FirstNames,SecondNames;
    TreeMY Trees[4];game_stl::Vector<void*> Vectors[4];
};
FIELD(TreeMY,Head,0);FIELD(TreeMY,Size,8);FIELD(TreeHeadMY,Left,0);FIELD(TreeHeadMY,Parent,8);
FIELD(TreeHeadMY,Right,0x10);FIELD(TreeHeadMY,Flags,0x18);static_assert(sizeof(TreeHeadMY)==0x38);
FIELD(OwnerMY,Value,0);FIELD(OwnerMY,Wide,8);FIELD(OwnerMY,Reference,0x28);FIELD(OwnerMY,Text,0x48);
FIELD(OwnerMY,SecondText,0x70);FIELD(OwnerMY,ThirdText,0x98);FIELD(OwnerMY,Items,0xc0);
FIELD(OwnerMY,FirstNames,0xd8);FIELD(OwnerMY,SecondNames,0xf0);FIELD(OwnerMY,Trees,0x108);FIELD(OwnerMY,Vectors,0x148);
}
namespace leaf {
std::uint32_t Scene_Bounds_MY(void* self,float* out) {
    auto* scene=static_cast<SceneMY*>(self);const bool terrain=scene->Terrain!=nullptr;
    std::uint32_t result=0;
    if(terrain) {Terrain_Height_Bounds_CE(scene->Terrain,out);result=std::bit_cast<std::uint32_t>(out[5]);}
    for(auto* node=scene->Head.Next;node!=&scene->Head;node=node->Next) {
        auto* receiver=node->Member ? &node->Member->Cull:reinterpret_cast<CullMY*>(0x20);
        // alRenderable's CullObjectClass slot 1, 14012ef30 in all renderable subclasses:
        // (CullObjectClass*) -> pointer to six floats; it refreshes the bounds then returns +78.
        using BoundsFn=const float* (*)(void*);
        const float* bounds=reinterpret_cast<BoundsFn>(receiver->VTable[1])(receiver);
        if(!terrain) {for(int i=0;i<6;++i) std::memcpy(out+i,bounds+i,4);}
        else {
            float lo[3],hi[3];
            for(int i=0;i<3;++i) {
                lo[i]=Min_Second(bounds[i]-bounds[i+3],out[i]-out[i+3]);
                hi[i]=Max_Second(bounds[i+3]+bounds[i],out[i+3]+out[i]);
            }
            for(int i=0;i<3;++i) out[i]=(hi[i]+lo[i])*0.5f;
            for(int i=0;i<3;++i) out[i+3]=Abs_Bits(hi[i]-lo[i])*0.5f;
            result=std::bit_cast<std::uint32_t>(Abs_Bits(hi[2]-lo[2]));
        }
    }
    // Original never changes the terrain-present flag after copying a renderable.
    if(!terrain) {out[0]=0;out[1]=0;out[2]=0;out[3]=100;out[4]=100;out[5]=100;result=0x43480000;}
    return result; // EAX retains the final absolute-span bits (before halving).
}
REIMPL_REPLACE(0x1401b3670,leaf::Scene_Bounds_MY);
std::uint32_t Update_Viewport_Coordinates_MY(void* self) {
    using ThreadIdFn=std::uint32_t (*)();
    const auto thread=(*reimpl::at<ThreadIdFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))(); // GetCurrentThreadId IAT.
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return thread;
    auto* v=static_cast<ViewMY*>(self);
    const float scale=v->Scale, left=v->Left,top=v->Top;
    const auto flipped=v->Flipped;
    const float dx=v->Right-left,dy=v->Bottom-top;
    const float cx=(v->OffsetX-scale*left)+left,cy=(v->OffsetY-scale*top)+top;
    const float hx=(dx*0.5f)*scale,hy=(dy*0.5f)*scale;
    float x0=((cx-hx)-left)/dx,y0=((cy-hy)-v->Top)/dy;
    float invertedY0=1.0f-y0;
    if(flipped) {x0=1.0f-x0;invertedY0=y0;}
    float x1=((cx+hx)-left)/dx,y1=((cy+hy)-v->Top)/dy;
    float invertedY1=1.0f-y1;
    const float width=static_cast<float>(v->Width),height=static_cast<float>(v->Height);
    const float scaledX0=width*x0,scaledY0=height*invertedY0;
    if(flipped) {x1=1.0f-x1;invertedY1=y1;}
    const float invWidth=1.0f/width,invHeight=1.0f/height;
    x0=invWidth*scaledX0;x1=(width*x1)*invWidth;
    y1=(height*invertedY1)*invHeight;y0=invHeight*scaledY0;
    float shiftX=0,shiftY=0;
    // COMISS/JAE treats unordered as below; preserve that for NaNs.
    if(!(x0>=0)) shiftX=Neg_Bits(x0);
    if(!(y1>=0)) shiftY=Neg_Bits(y1);
    if(x0>1) shiftX=1.0f-x0;
    if(y1>1) shiftY=1.0f-y1;
    if(!(x1>=0)) shiftX=Neg_Bits(x1);
    if(!(y0>=0)) shiftY=Neg_Bits(y0);
    if(x1>1) shiftX=1.0f-x1;
    if(y0>1) shiftY=1.0f-y0;
    v->Coordinates[4]=shiftX+x0;v->Coordinates[2]=shiftX+x0;
    v->Coordinates[5]=shiftY+y1;v->Coordinates[7]=shiftY+y1;
    v->Coordinates[6]=shiftX+x1;v->Coordinates[0]=shiftX+x1;
    v->Coordinates[1]=shiftY+y0;v->Coordinates[3]=shiftY+y0;
    return flipped; // MOVZX EAX of +4c0 survives the coordinate calculations.
}
REIMPL_REPLACE(0x14026b350,leaf::Update_Viewport_Coordinates_MY);
void Build_Behavior_Masks_MY(void* self) {
    auto* owner=static_cast<BehaviorNamesMY*>(self);
    constexpr int order[5]={1,3,2,-1,0};
    for(int group=0;group<5;++group) {
        Fill_Bit_Array_KK(&owner->Masks[group],0);
        if(group==3) continue;
        auto* names=&owner->Names[order[group]];
        for(std::int32_t i=0;i<names->Count;++i) {
            game_stl::String name;Copy_String_MY(&name,names->Data+i);bool matched=false;
            for(auto* entry=foundation::Behavior_Registrations().data();entry->Name && !matched;++entry) {
                if(foundation::Compare_Case_Insensitive(entry->Name,name.c_str())==0) {
                    for(std::int32_t type=0;type<106;++type) {
                        if(entry->Accepts && entry->Accepts(type)) {
                            const auto bit=static_cast<std::uint8_t>(1U<<(type&7));
                            owner->Masks[group].Data[type>>3] |= bit;
                            owner->Masks[3].Data[type>>3] |= bit;matched=true;break;
                        }
                    }
                }
            }
            Release_String_Storage(&name);
        }
    }
}
REIMPL_REPLACE(0x140374dc0,leaf::Build_Behavior_Masks_MY);
void* Construct_String_Tree_Owner_MY(void* self) {
    auto* s=static_cast<OwnerMY*>(self);
    s->Wide.Capacity=7;s->Wide.Pointer=nullptr;s->Wide.Size=0;s->Reference=nullptr;
    // Only the first qword of each SSO buffer is cleared.
    for(auto* text:{&s->Text,&s->SecondText,&s->ThirdText}) {text->Pointer=nullptr;text->Size=0;text->Capacity=15;}
    s->Items={nullptr,nullptr,nullptr};s->FirstNames={nullptr,nullptr,nullptr};s->SecondNames={nullptr,nullptr,nullptr};
    for(auto& tree:s->Trees) {
        tree.Head=nullptr;tree.Size=0;
        auto* head=static_cast<TreeHeadMY*>(game_stl::Game_New(0x38));
        head->Left=head;head->Parent=head;head->Right=head;head->Flags=0x101;tree.Head=head;
    }
    for(auto& vector:s->Vectors) vector={nullptr,nullptr,nullptr};
    // The source's Release branch is unreachable: Reference was set to null above.
    s->Items.Last=s->Items.First;s->Value=0;
    for(auto* names:{&s->FirstNames,&s->SecondNames}) {
        for(auto* item=names->First;item!=names->Last;++item) game_stl::Tidy(item);
        names->Last=names->First;
    }
    for(auto& tree:s->Trees) {
        // Recovered Clear_Tree<14010cb00,38>; use its patched entry, with exact signature.
        reimpl::original<void (*)(void**)>(0x14010f4e0)(reinterpret_cast<void**>(&tree));
    }
    for(auto& vector:s->Vectors) vector.Last=vector.First;
    return self;
}
REIMPL_REPLACE(0x14010ea10,leaf::Construct_String_Tree_Owner_MY);
} // namespace leaf

namespace {
// Path keys are 52 bytes; ticket embeds the path at +18 and consumed distance +68.
struct PathKeyMY {float Position[3];std::uint8_t Rest[0x28];};
struct PathMY {PathKeyMY* First;PathKeyMY* Last;PathKeyMY* End;};
struct TicketMY {std::uint8_t Pad[0x18];LocomotorSubObject Path;};
struct TicketDistanceMY {std::uint8_t Pad[0x68];float Consumed;};
struct ObjectPathMY {std::uint8_t Pad[0xa8];void* Tickets;};
struct OwnerIdMY {std::uint8_t Pad[0x50];std::uint32_t Id;};
static_assert(sizeof(PathKeyMY)==0x34);FIELD(PathKeyMY,Position,0);
FIELD(PathMY,First,0);FIELD(PathMY,Last,8);FIELD(TicketMY,Path,0x18);
FIELD(TicketDistanceMY,Consumed,0x68);FIELD(ObjectPathMY,Tickets,0xa8);FIELD(OwnerIdMY,Id,0x50);
// Slot 69: land 1403b8070, space 1404d77d0, base/galactic 14017d070.
// Slot 71: land 1403b8080, space 1403b8070, base/galactic 14017d070.
// All read only this and return pointer/null in RAX.
void* Mode_Slot_MY(std::size_t slot) {
    auto* mode=game::Active_Game_Mode();using Fn=void* (*)(void*);
    return (*reinterpret_cast<Fn* const*>(mode))[slot](mode);
}
struct WeightedValueMY {std::int32_t Key;std::uint32_t Pad;luascript::LuaVar* Value;};
struct WeightedNodeMY {WeightedNodeMY* Next;WeightedNodeMY* Prev;WeightedValueMY Value;};
struct WeightedBucketMY {WeightedNodeMY* First;WeightedNodeMY* Last;};
struct WeightedMapMY {std::uint32_t Policy;float MaxLoad;WeightedNodeMY* Head;std::uint64_t Size;
    game_stl::Vector<WeightedBucketMY> Buckets;std::uint64_t Mask,Count;};
struct InsertMY {WeightedNodeMY* Node;std::uint8_t Inserted;};
FIELD(WeightedValueMY,Key,0);FIELD(WeightedValueMY,Value,8);
FIELD(WeightedNodeMY,Next,0);FIELD(WeightedNodeMY,Prev,8);FIELD(WeightedNodeMY,Value,0x10);static_assert(sizeof(WeightedNodeMY)==0x20);
FIELD(WeightedBucketMY,First,0);FIELD(WeightedBucketMY,Last,8);
FIELD(WeightedMapMY,MaxLoad,4);FIELD(WeightedMapMY,Head,8);FIELD(WeightedMapMY,Size,0x10);
FIELD(WeightedMapMY,Buckets,0x18);FIELD(WeightedMapMY,Mask,0x30);FIELD(WeightedMapMY,Count,0x38);
FIELD(InsertMY,Node,0);FIELD(InsertMY,Inserted,8);
std::uint64_t Signed_Hash_MY(std::int32_t key) {
    const std::uint32_t n=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    const auto reduced=static_cast<std::int32_t>((n%127773U)*16807U-(n/127773U)*2836U);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0 ? reduced+0x7fffffff:reduced));
}
float Unsigned_Float_MY(std::uint64_t n) {
    if(n<(1ULL<<63)) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1)));return half+half;
}
WeightedNodeMY* Find_Weighted_MY(WeightedMapMY* map,std::int32_t key,std::uint64_t hash,WeightedNodeMY** found) {
    auto& bucket=map->Buckets.First[hash&map->Mask];auto* n=bucket.Last;*found=nullptr;
    if(n==map->Head) return map->Head;
    while(key<n->Value.Key) {if(n==bucket.First) return n;n=n->Prev;}
    if(n->Value.Key>=key) *found=n;
    return n->Next;
}
}
namespace leaf {
bool Get_Movement_Bounds_MY(void* self,void* output) {
    if(!self) return false;
    auto* out=static_cast<std::uint32_t*>(output);std::uint32_t scratch[8];
    auto* bounds=static_cast<std::uint32_t*>(Construct_Rotated_Bounds_KR(self,scratch));
    if(bounds!=out) for(int i=0;i<4;++i) out[i]=bounds[i];
    for(int i=4;i<8;++i) out[i]=bounds[i];
    auto* tickets=static_cast<ObjectPathMY*>(self)->Tickets;if(!tickets) return true;
    auto* ticket=static_cast<TicketMY*>(Keyed_Record_Find_From_Back(tickets,1));
    auto* floats=static_cast<float*>(output);
    if(ticket) {
        const float consumed=reinterpret_cast<TicketDistanceMY*>(ticket)->Consumed;
        const float remaining=Max_Second(0,Compute_Path_Length_BU(&ticket->Path)-consumed);
        float position[3]={0,0,0},direction[3]={0,0,0};
        if(!ticket->Path.Sample_Position_And_Direction(remaining,position,direction)) return true;
        floats[1]=direction[1];float y=Neg_Bits(direction[1]),x=direction[0];
        floats[0]=x;floats[2]=y;floats[3]=x;
        void* manager=Mode_Slot_MY(69);
        // Recovered statics::Field_Of_Field_Or_Null<a8,1f0>, exact original ABI.
        void* path=gameobject::Locomotor_Formation(manager,self);
        float px,py;
        if(path) {
            float sample[3];Sample_Combined_Path_KY(path,sample,self,remaining);
            x=x*sample[1];y=y*sample[1];px=position[1]+x;py=position[0]+y;
        } else {px=position[1];py=position[0];}
        floats[4]=py;floats[5]=px;
    } else {
        void* last=collision::Collision_Last_Ticket(tickets);if(!last) return true;
        auto* path=&static_cast<TicketMY*>(last)->Path;
        auto* keys=reinterpret_cast<PathMY*>(path);
        const auto count=static_cast<std::uint32_t>(keys->Last-keys->First);if(count==0) return true;
        auto* end=static_cast<float*>(Get_Entry_Clamped(path,count-1));floats[4]=end[0];floats[5]=end[1];
        auto* tail=static_cast<float*>(Vector52_Last_Tail_Or_Global(path));float direction[3]={tail[0],tail[1],tail[2]};
        if(direction[0]==0 && direction[1]==0 && direction[2]==0 && count>1) Get_Path_Segment_Delta(last,count-2,direction);
        if(!(direction[0]==0 && direction[1]==0 && direction[2]==0)) {
            floats[0]=direction[0];floats[1]=direction[1];floats[2]=Neg_Bits(direction[1]);floats[3]=direction[0];
        }
    }
    return true;
}
REIMPL_REPLACE(0x14043a7f0,leaf::Get_Movement_Bounds_MY);
bool Path_Avoids_Land_Entries_MY(void* self,void* object) {
    void* manager=Mode_Slot_MY(71);if(!manager) return true;
    auto* path=static_cast<PathMY*>(self);
    if(static_cast<std::uint32_t>(path->Last-path->First)==1) return true;
    std::uint32_t i=0;
    do {
        auto* a=static_cast<float*>(Get_Entry_Clamped(self,i));++i;
        const float ay=a[1],ax=a[0];auto* b=static_cast<float*>(Get_Entry_Clamped(self,i));
        const float by=b[1],bx=b[0];float dx=bx-ax,dy=by-ay;
        const float length=foundation::Square_Root(dy*dy+dx*dx);
        float center[2]={(ax+bx)*0.5f,(by+ay)*0.5f};
        const float norm=foundation::Square_Root(dy*dy+dx*dx);
        if(static_cast<double>(norm)>0.0) {const float inv=1.0f/norm;dx=dx*inv;dy=dy*inv;}
        float perpendicular[2]={Neg_Bits(dy),dx},extent[2]={length*0.5f,0};float box[8];float direction[2]={dx,dy};
        Construct_Four_Pairs_BS(box,center,extent,direction,perpendicular);
        const auto flags=Dispatch_Land_Entry_MC(manager,reinterpret_cast<std::uint64_t>(box),static_cast<OwnerIdMY*>(object)->Id,0x3fffff);
        if(flags&2) return false;
    } while(i<static_cast<std::uint32_t>(path->Last-path->First)-1);
    return true;
}
REIMPL_REPLACE(0x1405093c0,leaf::Path_Avoids_Land_Entries_MY);
void* Insert_Weighted_Lua_Value_MY(void* self,void* result,const void* input) {
    auto* map=static_cast<WeightedMapMY*>(self);auto* out=static_cast<InsertMY*>(result);auto* value=static_cast<const WeightedValueMY*>(input);
    const auto hash=Signed_Hash_MY(value->Key);WeightedNodeMY* found;
    auto* before=Find_Weighted_MY(map,value->Key,hash,&found);
    if(found) {out->Node=found;out->Inserted=0;return result;}
    if(map->Size==0x7ffffffffffffffULL) {
        throw std::length_error("unordered_map too long");
    }
    auto* node=static_cast<WeightedNodeMY*>(game_stl::Game_New(0x20));
    node->Value.Key=value->Key;node->Value.Value=value->Value;
    // LuaVar/RefCountClass slot 0, AddRef (1401f92b0); callers 1405f3aa0
    // construct LuaValue<string,6>, LuaValue<double,4>, LuaValue<void*,10> here.
    if(node->Value.Value) node->Value.Value->AddRef();
    struct Pending {WeightedNodeMY* Node;~Pending(){if(Node){if(Node->Value.Value)Node->Value.Value->Release();game_stl::Game_Delete(Node,0x20);}}} pending{node};
    const auto next=map->Size+1;
    if(Unsigned_Float_MY(next)/Unsigned_Float_MY(map->Count)>map->MaxLoad) {
        const auto count=Bucket_Count_For_Size_JL(map,next);Rehash_Integer_Table_KU(map,count);
        before=Find_Weighted_MY(map,node->Value.Key,hash,&found);
    }
    auto* prev=before->Prev;++map->Size;node->Next=before;node->Prev=prev;prev->Next=node;before->Prev=node;
    auto& bucket=map->Buckets.First[hash&map->Mask];
    if(bucket.First==map->Head) {bucket.First=node;bucket.Last=node;}
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==prev) bucket.Last=node;
    pending.Node=nullptr;out->Node=node;out->Inserted=1;return result;
}
REIMPL_REPLACE(0x1405f3430,leaf::Insert_Weighted_Lua_Value_MY);
} // namespace leaf
