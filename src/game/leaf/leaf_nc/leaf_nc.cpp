#include "game/modes/galactic_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/control_source_query.hpp"
#include <cmath>
#include <stdexcept>
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/direction_samples.hpp"
// Recovery group nc. Descriptive names are used where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/foundation/root_class.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/lua/lua_af/leaf_api_lua_af.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include <cstddef>
#include <cstdint>
#include <immintrin.h>

namespace {
// MSVC unordered map nodes. The int-key node has four untouched padding bytes.
template<class Key> struct Node { Node* Next; Node* Previous; Key Key_Value; RefCountClass* Value; };
using Int_Node = Node<std::int32_t>;
using Pointer_Node = Node<std::uint64_t>;
static_assert(offsetof(Int_Node, Key_Value)==0x10);
static_assert(offsetof(Int_Node, Value)==0x18);
static_assert(offsetof(Int_Node, Next)==0);
static_assert(offsetof(Int_Node, Previous)==8);
static_assert(sizeof(Int_Node)==0x20);
static_assert(sizeof(Pointer_Node)==0x20);
static_assert(offsetof(Pointer_Node,Next)==0);
static_assert(offsetof(Pointer_Node,Previous)==8);
static_assert(offsetof(Pointer_Node,Key_Value)==0x10);
static_assert(offsetof(Pointer_Node,Value)==0x18);
template<class N> struct Bucket { N* First; N* Last; };
template<class N> struct Table {
    std::uint32_t Unused; float Maximum_Load; N* Head; std::uint64_t Count;
    Bucket<N>* Buckets; Bucket<N>* End; Bucket<N>* Capacity;
    std::uint64_t Mask; std::uint64_t Bucket_Count;
};
static_assert(offsetof(Table<Int_Node>, Maximum_Load)==4);
static_assert(offsetof(Table<Int_Node>, Head)==8);
static_assert(offsetof(Table<Int_Node>, Count)==0x10);
static_assert(offsetof(Table<Int_Node>, Buckets)==0x18);
static_assert(offsetof(Table<Int_Node>, Mask)==0x30);
static_assert(offsetof(Table<Int_Node>, Bucket_Count)==0x38);
struct Insert_Result { void* Item; bool Inserted; };
static_assert(offsetof(Insert_Result, Item)==0);
static_assert(offsetof(Insert_Result, Inserted)==8);
struct Int_Value { std::int32_t Key; RefCountClass* Value; };
struct Pointer_Value { std::uint64_t Key; RefCountClass* Value; };
static_assert(offsetof(Int_Value, Key)==0);
static_assert(offsetof(Int_Value, Value)==8);
static_assert(offsetof(Pointer_Value, Key)==0);
static_assert(offsetof(Pointer_Value, Value)==8);
std::uint64_t Integer_Hash(std::uint32_t key) {
    const std::uint32_t seed=(key^0xdeadbeefU)&0x7fffffffU;
    const std::uint32_t bits=(seed%127773U)*16807U-(seed/127773U)*2836U;
    const std::int32_t value=static_cast<std::int32_t>(bits);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value<0?static_cast<std::int32_t>(bits+0x7fffffffU):value));
}
float Unsigned_Float(std::uint64_t value) {
    if (value<0x8000000000000000ULL) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
std::uint64_t Growth_Count(std::uint64_t count, float load, std::uint64_t buckets) {
    float rounded=std::ceil(Unsigned_Float(count)/load);
    std::uint64_t high=0;
    if (rounded>=9223372036854775808.0f) {
        rounded-=9223372036854775808.0f;
        if (rounded<9223372036854775808.0f) high=0x8000000000000000ULL;
    }
    const auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(rounded)))+high;
    const auto minimum=needed>8?needed:8;
    if (buckets<minimum) {
        if (buckets<512 && buckets*8>=minimum) return buckets*8;
        return minimum;
    }
    return buckets;
}
template<class N, class K> N* Find_Position(Table<N>* table, std::uint64_t hash, K key, N** found) {
    N* position=table->Head;
    const auto& bucket=table->Buckets[hash&table->Mask];
    N* node=bucket.Last;
    *found=nullptr;
    if (node==position) return position;
    while (key<node->Key_Value) {
        if (node==bucket.First) return node;
        node=node->Previous;
    }
    position=node->Next;
    if (node->Key_Value>=key) *found=node;
    return position;
}
template<class N> void Link_Node(Table<N>* table, N* node, N* position, std::uint64_t hash, std::uint64_t old_count) {
    N* previous=position->Previous;
    table->Count=old_count+1;
    node->Next=position; node->Previous=previous;
    previous->Next=node; position->Previous=node;
    auto& bucket=table->Buckets[hash&table->Mask];
    if (bucket.First==table->Head) { bucket.First=node; bucket.Last=node; }
    else if (bucket.First==position) bucket.First=node;
    else if (bucket.Last==previous) bucket.Last=node;
}
// GameObjectClass fields observed in 0x14038eb10 and 0x140693c30.
struct Object_Type { std::uint8_t Pad[0xdfc]; float Height_Adjustment; };
static_assert(offsetof(Object_Type, Height_Adjustment)==0xdfc);
struct Planet_Data { std::uint8_t Pad[0x6c]; std::int32_t Owner; };
static_assert(offsetof(Planet_Data, Owner)==0x6c);
struct Object {
    void* VTable; std::uint8_t Pad08[0x50]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; float Position[3];
    std::uint8_t Pad84[0x34]; Planet_Data* Planet;
    std::uint8_t Padc0[0x1d8]; Object_Type* Type;
    std::uint8_t Pad2a0[0x95]; std::uint8_t Planet_Index;
    std::uint8_t Pad336[0x5b]; std::uint8_t Land_Index;
    std::uint8_t Pad392[0xe]; std::uint8_t Flags;
};
static_assert(offsetof(Object,VTable)==0);
static_assert(offsetof(Object,Owner)==0x58);
static_assert(offsetof(Object,Position)==0x78);
static_assert(offsetof(Object,Planet)==0xb8);
static_assert(offsetof(Object,Type)==0x298);
static_assert(offsetof(Object,Planet_Index)==0x335);
static_assert(offsetof(Object,Land_Index)==0x391);
static_assert(offsetof(Object,Flags)==0x3a0);
struct Player { std::uint8_t Pad[0x62]; std::uint8_t Flag; std::uint8_t Pad63[0x425]; std::uint8_t Unopposed; };
static_assert(offsetof(Player,Flag)==0x62);
static_assert(offsetof(Player,Unopposed)==0x488);
struct Mode { std::uint8_t Pad[0x18]; void* Object_Manager; };
static_assert(offsetof(Mode,Object_Manager)==0x18);
struct Object_List { void* VTable; Object** Items; std::int32_t Count; };
static_assert(offsetof(Object_List,Items)==8);
static_assert(offsetof(Object_List,Count)==0x10);
struct Path_Node { Object* Item; std::int32_t Cost; std::uint32_t Pad; };
static_assert(sizeof(Path_Node)==0x10);
static_assert(offsetof(Path_Node,Item)==0);
static_assert(offsetof(Path_Node,Cost)==8);
struct Path_Finder {
    void* VTable; Path_Node* Nodes; std::uint8_t Pad10[0x10]; Player* Owner;
    std::uint8_t Pad28[0x80]; float Maximum_Distance;
};
static_assert(offsetof(Path_Finder,Nodes)==8);
static_assert(offsetof(Path_Finder,Owner)==0x20);
static_assert(offsetof(Path_Finder,Maximum_Distance)==0xa8);
struct Route { std::uint8_t Pad[0x50]; float Speed; };
static_assert(offsetof(Route,Speed)==0x50);
// Target save record: five AnimationBits members and five 24-byte point lists.
struct Target_State {
    std::uint8_t Pad00[0x10]; std::uint64_t Reference;
    std::uint8_t Pad18[0x168]; AnimationBits Bits[5];
    std::uint8_t Payload[0x2c]; std::uint8_t Pad1fc[0x94];
    game_stl::Vector<float> Points[5];
};
static_assert(offsetof(Target_State,Reference)==0x10);
static_assert(offsetof(Target_State,Bits)==0x180);
static_assert(offsetof(Target_State,Payload)==0x1d0);
static_assert(offsetof(Target_State,Points)==0x290);
}

namespace leaf {
void* Insert_Shadow_Blob_NC(void* self, void* result, const void* value) {
    auto* table=static_cast<Table<Int_Node>*>(self);
    auto* input=static_cast<const Int_Value*>(value);
    auto* out=static_cast<Insert_Result*>(result);
    const auto hash=Integer_Hash(static_cast<std::uint32_t>(input->Key));
    Int_Node* found;
    auto* position=Find_Position(table,hash,input->Key,&found);
    if (found) { out->Item=found; out->Inserted=false; return result; }
    if (table->Count==0x7ffffffffffffffULL) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    auto* node=static_cast<Int_Node*>(game_stl::Game_New(0x20));
    node->Key_Value=input->Key; node->Value=input->Value;
    // alTerrainShadowBlob slot 0, RefCountClass::AddRef 0x1401f92b0;
    // provenance: caller 0x140040640 constructs it with 0x14012f3e0.
    if (node->Value) node->Value->AddRef();
    auto count=table->Count;
    if (Unsigned_Float(count+1)/Unsigned_Float(table->Bucket_Count)>table->Maximum_Load) {
        Rehash_Integer_Table_KU(table,Growth_Count(count+1,table->Maximum_Load,table->Bucket_Count));
        position=Find_Position(table,hash,node->Key_Value,&found); count=table->Count;
    }
    Link_Node(table,node,position,hash,count);
    out->Item=node; out->Inserted=true; return result;
}
REIMPL_REPLACE(0x140045df0,leaf::Insert_Shadow_Blob_NC);
void* Insert_Lua_Value_NC(void* self, void* result, const void* value) {
    auto* table=static_cast<Table<Pointer_Node>*>(self);
    auto* input=static_cast<const Pointer_Value*>(value);
    auto* out=static_cast<Insert_Result*>(result);
    const auto hash=Integer_Hash(static_cast<std::uint32_t>(input->Key));
    Pointer_Node* found;
    auto* position=Find_Position(table,hash,input->Key,&found);
    if (found) { out->Item=found; out->Inserted=false; return result; }
    if (table->Count==0x7ffffffffffffffULL) throw std::length_error("Lua contrast map too large");
    auto* node=static_cast<Pointer_Node*>(game_stl::Game_New(0x20));
    node->Key_Value=input->Key; node->Value=input->Value;
    // LuaVar slot 0, RefCountClass::AddRef 0x1401f92b0;
    // caller 0x1405f2b80 passes LuaValue<void*,10>.
    if (node->Value) node->Value->AddRef();
    try {
    auto count=table->Count;
    if (Unsigned_Float(count+1)/Unsigned_Float(table->Bucket_Count)>table->Maximum_Load) {
        foundation::rebuild_identity_buckets(reinterpret_cast<foundation::IdentityMap*>(table),Growth_Count(count+1,table->Maximum_Load,table->Bucket_Count));
        position=Find_Position(table,hash,node->Key_Value,&found); count=table->Count;
    }
    Link_Node(table,node,position,hash,count);
    out->Item=node; out->Inserted=true; return result;
    }catch(...){if(node->Value)node->Value->Release();game_stl::Game_Delete(node,0x20);throw;}
}
REIMPL_REPLACE(0x1405f1610,leaf::Insert_Lua_Value_NC);
bool Mark_Unopposed_Players_NC(void* self) {
    if (!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) return false;
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 28: implementations 0x14017d070/0x14018ceb0/0x14018cec0.
    auto kind=mode?static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    auto* object=static_cast<Object*>(self);
    if (kind!=1 || object->Land_Index==0xff) return false;
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
    if (!owner) return false;
    float point[4]={0,0,0,0}; // 16-byte local slot in the original frame.
    auto* list=static_cast<Object_List*>(Filter_Objects_KX(reinterpret_cast<Mode*>(game::Active_Game_Mode())->Object_Manager,0x5f,-1,-1,point,0.0f,0x7fffffff,-1));
    if (!list) return false;
    std::int32_t count=list->Count;
    for (std::int32_t i=0;i<count;++i) {
        Object* other=list->Items[i];
        if (other && !(other->Flags&0xc2)) {
            auto index=other->Planet_Index==0xff?other->Owner:other->Planet->Owner;
            void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index);
            if (player && Flag_Table_Is_Clear_For_Entry(owner,player)==true) return false;
        }
        count=list->Count;
    }
    if (!count) return false;
    auto player_count=[] { return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); };
    for (std::int32_t i=0;i<player_count();++i) {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
        if (player && Flag_Table_Is_Clear_For_Entry(player,owner)) static_cast<Player*>(player)->Unopposed=1;
    }
    return true;
}
REIMPL_REPLACE(0x14038eb10,leaf::Mark_Unopposed_Players_NC);
std::uint32_t GalacticExecutionPathFinderClass_Edge_Cost_NC(void* self, std::int32_t from, std::int32_t to) {
    auto* finder=static_cast<Path_Finder*>(self);
    Object* first=finder->Nodes[from].Item;
    Object* second=finder->Nodes[to].Item;
    float z=second->Position[2];
    if (first->Type->Height_Adjustment!=0.0f) z+=first->Type->Height_Adjustment;
    const float dx=second->Position[0]-first->Position[0];
    const float dy=second->Position[1]-first->Position[1];
    const float dz=z-first->Position[2];
    float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    // GameObjectClass/IRootClass slot 2, 0x140395ac0, returns interface id 3.
    void* a=reinterpret_cast<IRootClass*>(first)->Get_Interface(3);
    void* b=reinterpret_cast<IRootClass*>(second)->Get_Interface(3);
    Player* owner=finder->Owner;
    if ( ::players::Control_Source_Present<bool, const void*>(owner)==true && owner->Flag==0 &&
        (!Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(a),first) ||
         !Global_Kind_Or_Owner_Flag_Entry(reinterpret_cast<std::uintptr_t>(b),second))) return (std::uint32_t{4294967295});
    auto* route=reinterpret_cast<Route*>(engine::modes::Galactic_Connection_Value(a,first,reinterpret_cast<std::uint64_t>(second)));
    if (route) distance/=route->Speed;
    else if (distance>finder->Maximum_Distance) return (std::uint32_t{4294967295});
    auto cost=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(distance*10.0f)))&0xffffU;
    const auto base=static_cast<std::uint32_t>(finder->Nodes[to].Cost);
    if (base) cost+=base<<16;
    else Child_Id_Lookup_Then_Flag_Clear(second,finder->Owner,0);
    return cost;
}
REIMPL_REPLACE(0x140693c30,leaf::GalacticExecutionPathFinderClass_Edge_Cost_NC);
std::uint32_t Load_Target_State_NC(void* self, ChunkReaderClass* reader) {
    auto* state=static_cast<Target_State*>(self);
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x14073efd0)),self);
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        switch(id) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 1: {
                    std::uint64_t saved=0;
                    success &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));
                    break;
                }
                case 2:
                    success &= static_cast<std::uint8_t>(reader->Read(&state->Reference,8,nullptr));
                    if (state->Reference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&state->Reference),state->Reference,0,0);
                    break;
                case 3: reader->Read(state->Payload,0x2c,nullptr); break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 4: case 5: case 6: case 7: case 8:
            Load_Point_Micro_Chunks_CY(self,reader,&state->Points[id-4]); break;
        case 9: case 10: case 11: case 12: case 13: {
            AnimationBits* bits=&state->Bits[id-9];
            while(reader->Open_Micro_Chunk()) {
                const auto micro=reader->Cur_Micro_Chunk_Id();
                if (micro==7) {
                    std::int32_t count=0;
                    success &= static_cast<std::uint8_t>(reader->Read(&count,4,nullptr));
                    resize_animation_bits(bits,count);
                } else if(micro==8) {
                    const auto bytes=animation_bits_bytes(bits);
                    void* data=animation_bits_data(bits);
                    success &= static_cast<std::uint8_t>(reader->Read(data,bytes,nullptr));
                } else success=0;
                reader->Close_Micro_Chunk();
            }
            break;
        }
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14073f950,leaf::Load_Target_State_NC);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/random_hash.hpp"
#include <bit>
#include <cstring>
namespace {
// TextureRectClass (0x90), constructed at gadget +0x98 by 0x140260490.
struct Texture_Rect { void* VTable; std::uint8_t Pad[0x88]; };
static_assert(sizeof(Texture_Rect)==0x90);
static_assert(offsetof(Texture_Rect,VTable)==0);
struct Custom_Image {
    std::uint8_t Pad[0x78]; std::uint8_t Dirty; std::uint8_t Visible;
    std::uint8_t Pad7a[0x1e]; Texture_Rect Rect; float Color[4];
    Texture_Rect* First; Texture_Rect* Last; Texture_Rect* Capacity;
    Texture_Rect Background; std::uint8_t Pad1e0[0xc8]; std::uint8_t Has_Background;
};
#define NC_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
NC_FIELD(Custom_Image,Dirty,0x78); NC_FIELD(Custom_Image,Visible,0x79);
NC_FIELD(Custom_Image,Rect,0x98); NC_FIELD(Custom_Image,Color,0x128);
NC_FIELD(Custom_Image,First,0x138); NC_FIELD(Custom_Image,Last,0x140);
NC_FIELD(Custom_Image,Background,0x150); NC_FIELD(Custom_Image,Has_Background,0x2a8);
// Record returned by 0x1401c3140: wide text, xyz, two colors, flags and size.
struct Text_Record {
    game_stl::WString Text; std::uint32_t Position[3]; float Primary[4]; float Secondary[4];
    std::uint8_t Flag0; std::uint8_t Flag1; std::uint8_t Pad4e[2]; float Size; std::uint32_t Mode;
};
NC_FIELD(Text_Record,Text,0); NC_FIELD(Text_Record,Position,0x20);
NC_FIELD(Text_Record,Primary,0x2c); NC_FIELD(Text_Record,Secondary,0x3c);
NC_FIELD(Text_Record,Flag0,0x4c); NC_FIELD(Text_Record,Flag1,0x4d);
NC_FIELD(Text_Record,Size,0x50); NC_FIELD(Text_Record,Mode,0x54);
struct Text_Gadget {
    std::uint8_t Pad[0x10]; game_stl::String Name; std::int32_t Index;
    std::uint8_t Pad34[0x44]; std::uint8_t Dirty; std::uint8_t Pad79[7];
    std::uint32_t* Type; std::uint8_t Pad88[0x18]; void** Lines; std::int32_t Count;
};
NC_FIELD(Text_Gadget,Name,0x10); NC_FIELD(Text_Gadget,Index,0x30);
NC_FIELD(Text_Gadget,Dirty,0x78); NC_FIELD(Text_Gadget,Type,0x80);
NC_FIELD(Text_Gadget,Lines,0xa0); NC_FIELD(Text_Gadget,Count,0xa8);
// alTerrain, fields evidenced by 0x1401341e0. Renderer is constructed by
// 0x14013eb30 -> 0x14018e060 with alD3dTerrainRender vtable 0x14081b610.
struct Terrain_Vertex { std::int16_t Height; std::uint8_t Paint; std::uint8_t Shadow; };
static_assert(sizeof(Terrain_Vertex)==4); NC_FIELD(Terrain_Vertex,Paint,2);
struct Terrain {
    std::uint8_t Pad[0x10]; std::int32_t Width; std::int32_t Height;
    std::uint8_t Pad18[8]; Terrain_Vertex* Vertices;
    std::uint8_t Pad28[0x28]; std::uint8_t* Materials;
    std::uint8_t Pad58[0x48]; float Scale; std::uint8_t Pada4[0x34]; void* Renderer;
};
NC_FIELD(Terrain,Width,0x10); NC_FIELD(Terrain,Height,0x14);
NC_FIELD(Terrain,Vertices,0x20); NC_FIELD(Terrain,Materials,0x50);
NC_FIELD(Terrain,Scale,0xa0); NC_FIELD(Terrain,Renderer,0xd8);
struct Material { std::uint8_t Pad[8]; float Opacity; };
NC_FIELD(Material,Opacity,8);
float Floor_For_Paint(float v) {
    const std::int32_t truncated=_mm_cvttss_si32(_mm_set_ss(v));
    if (truncated!=static_cast<std::int32_t>(0x80000000U) && static_cast<float>(truncated)!=v)
        return static_cast<float>(truncated-static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(v)>>31));
    return v;
}
std::int32_t Clamp_Terrain(std::int32_t v,std::int32_t limit) {
    if(v<0) return 0;
    return v>limit?limit:v;
}
}
namespace leaf {
std::uintptr_t GUIGadgetCustomImageClass_Set_Visible_NC(void* self, std::uint8_t visible) {
    engine::ui::Set_Custom_Image_Visible(self,visible); return 0;
}
REIMPL_REPLACE(0x1401eb8e0,leaf::GUIGadgetCustomImageClass_Set_Visible_NC);

std::uintptr_t Paint_Terrain_Rectangle_NC(void* self,const float* bounds,float angle,float start_x,float start_y,std::int32_t chance,float threshold,std::uint8_t paint,std::uint8_t enabled) {
    auto* terrain=static_cast<Terrain*>(self);
    const float x=bounds[0],y=bounds[1],width=bounds[3],height=bounds[4];
    const float cutoff=1.0f-threshold;
    std::int32_t minimum_x=terrain->Width,minimum_y=terrain->Height,maximum_x=0,maximum_y=0;
    if(width>=0.0f) {
        float row=0;
        do {
            float column=0;
            if(height>=0.0f) do {
                if(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),1,chance)>1) {
                    const float a=row+start_x,b=column+start_y;
                    const bool trig=(std::bit_cast<std::uint32_t>(angle)&0x7f800000U)>0x1d000000U;
                    const float cosine=trig?foundation::Cosine(angle):1.0f;
                    const float sine=trig?foundation::Sine(angle):angle;
                    const float rotated=a*cosine-b*sine;
                    if(enabled) {
                        float px=(rotated+x)*terrain->Scale;
                        float py=(b*cosine+a*sine+y)*terrain->Scale;
                        px=Floor_For_Paint(px); py=Floor_For_Paint(py);
                        const auto ix=Clamp_Terrain(_mm_cvttss_si32(_mm_set_ss(px)),terrain->Width-1);
                        const auto iy=Clamp_Terrain(_mm_cvttss_si32(_mm_set_ss(py)),terrain->Height-1);
                        const auto cx=Clamp_Terrain(ix,terrain->Width-1),cy=Clamp_Terrain(iy,terrain->Height-1);
                        const auto material=terrain->Materials[static_cast<std::int64_t>(cy*terrain->Width+cx)];
                        auto* data=static_cast<Material*>(engine::graphics::Decode_Cosine(static_cast<std::uint8_t>(material)));
                        if(data->Opacity>=cutoff) {
                            terrain->Vertices[static_cast<std::int64_t>(iy*terrain->Width+ix)].Paint=paint;
                            if(ix>maximum_x) maximum_x=ix;
                            if(ix<minimum_x) minimum_x=ix;
                            if(iy<minimum_y) minimum_y=iy;
                            if(iy>maximum_y) maximum_y=iy;
                        }
                    }
                }
                column+=10.0f;
            } while(column<=height);
            row+=10.0f;
        } while(row<=width);
    }
    if(terrain->Renderer) {
        // alD3dTerrainRender slot 4, 0x14018f960 (only concrete receiver
        // constructed by 0x14013eb30): four int32 bounds and three byte flags.
        using Update=std::uintptr_t(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t);
        return (*reinterpret_cast<Update*const*>(terrain->Renderer))[4](terrain->Renderer,minimum_x,minimum_y,maximum_x,maximum_y,0,1,0);
    }
    return 0; // Null-renderer path leaves an incidental incoming RAX.
}
REIMPL_REPLACE(0x1401341e0,leaf::Paint_Terrain_Rectangle_NC);
}

namespace {
struct Bombing_Mode { std::uint8_t Pad[0x338]; void* Terrain; };
NC_FIELD(Bombing_Mode,Terrain,0x338);
struct Bombing_Run { std::uint8_t Enabled; std::uint8_t Pad[7]; Bombing_Mode* Mode; };
NC_FIELD(Bombing_Run,Enabled,0); NC_FIELD(Bombing_Run,Mode,8);
struct Bounds_Result { float Center[3]; float Extent[3]; std::uint8_t Padding[8]; };
NC_FIELD(Bounds_Result,Center,0); NC_FIELD(Bounds_Result,Extent,0xc);
static_assert(sizeof(Bounds_Result)==0x20); // rsp+0x90..0xb0, before saved xmm15.
bool Intersect(const float* a,const float* b,const float* c,const float* d,float* out) {
    return reimpl::original<bool(*)(const float*,const float*,const float*,const float*,float*,float*,float*)>(0x140495c90)(a,b,c,d,out,nullptr,nullptr);
}
}
namespace leaf {
std::uint32_t Bombing_Run_End_Points_NC(void* self,const float* target,float* entry,float* exit) {
    auto* run=static_cast<Bombing_Run*>(self);
    if(!run->Enabled || !run->Mode) return 0;
    void* terrain=run->Mode->Terrain;
    Bounds_Result bounds;
    // GameModeClass slot 65, confirmed Land 0x1403b8150, Space
    // 0x1404d77e0 and Galactic 0x14035e390: six floats into out, return out.
    using Get_Bounds=void*(*)(void*,void*);
    (*reinterpret_cast<Get_Bounds*const*>(run->Mode))[65](run->Mode,&bounds);
    const float cx=bounds.Center[0],cy=bounds.Center[1],cz=bounds.Center[2];
    const float left=cx-bounds.Extent[0],right=bounds.Extent[0]+cx;
    const float bottom=cy-bounds.Extent[1],top=bounds.Extent[1]+cy;
    float dy=target[1]-cy,dx=target[0]-cx;
    float length=foundation::Square_Root((dy*dy+dx*dx)+0.0f);
    if(length>0.0f) { const float inv=1.0f/length; dx=dx*inv; dy=dy*inv; }
    length=foundation::Square_Root((cx*cx+cy*cy)+cz*cz);
    float forward[2]={cx+length*dx,length*dy+cy};
    float back_dx=cx-target[0],back_dy=cy-target[1];
    length=foundation::Square_Root((back_dy*back_dy+back_dx*back_dx)+0.0f);
    if(length>0.0f) { const float inv=1.0f/length; back_dy=back_dy*inv; back_dx=inv*back_dx; }
    length=foundation::Square_Root((cx*cx+cy*cy)+cz*cz);
    float back_x=cx+length*back_dx,back_y=length*back_dy+cy;
    float first[2]={0,0},second[2]={0,0};
    float delta_y=forward[1]-cy,delta_x=forward[0]-cx;
    const float edge_x=left-left,edge_y=top-bottom;
    float denom=edge_y*delta_x-delta_y*edge_x;
    if(denom!=0.0f) {
        const float inv=1.0f/denom;
        const float t=((cy-bottom)*edge_x-edge_y*(cx-left))*inv;
        const float u=((cy-bottom)*delta_x-delta_y*(cx-left))*inv;
        first[0]=cx+t*delta_x; first[1]=delta_y*t+cy;
        if(0.0f<=t && t<=1.0f && 0.0f<=u && u<=1.0f) {
            back_y=back_y-cy; back_x=back_x-cx;
            denom=(bottom-top)*back_x-back_y*(right-right);
            if(denom!=0.0f) {
                const float t2=((cy-top)*(right-right)-(bottom-top)*(cx-right))*(1.0f/denom);
                second[0]=cx+t2*back_x; second[1]=back_y*t2+cy;
            }
            goto finish;
        }
    }
    {
        delta_y=forward[1]-cy; delta_x=forward[0]-cx;
        denom=(top-top)*delta_x-delta_y*(right-left);
        bool fallback=true;
        if(denom!=0.0f) {
            const float inv=1.0f/denom;
            const float t=((cy-top)*(right-left)-(top-top)*(cx-left))*inv;
            const float u=((cy-top)*delta_x-delta_y*(cx-left))*inv;
            first[0]=cx+t*delta_x; first[1]=delta_y*t+cy;
            // COMISS/JB rejects unordered as well as negative/outside values.
            if(0.0f<=t && t<=1.0f && 0.0f<=u && u<=1.0f) fallback=false;
        }
        const float center[2]={cx,cy};
        float boundary_a[2]={right,bottom},boundary_b[2]={left,bottom};
        if(fallback) {
            const float a[2]={right,top},b[2]={right,bottom};
            if(Intersect(center,forward,a,b,first)) {
                forward[0]=left; forward[1]=top;
            } else {
                if(!Intersect(center,forward,b,boundary_b,first)) goto finish;
                forward[0]=left; forward[1]=top;
                boundary_a[0]=right; boundary_a[1]=top;
                boundary_b[0]=forward[0]; boundary_b[1]=forward[1];
                const float back[2]={back_x,back_y};
                Intersect(center,back,boundary_a,boundary_b,second);
                goto finish;
            }
        } else {
            forward[0]=right; forward[1]=bottom;
        }
        const float back[2]={back_x,back_y};
        Intersect(center,back,boundary_b,forward,second);
    }
finish:
    exit[0]=first[0]; exit[1]=first[1]; entry[0]=second[0]; entry[1]=second[1];
    entry[2]=Terrain_Bilinear_Height_CE(terrain,second[0],second[1]);
    exit[2]=Terrain_Bilinear_Height_CE(terrain,exit[0],exit[1]);
    const auto water=reimpl::original<std::uint32_t(*)()>(0x1401378c0)();
    if(water) {
        const float level=::tiny::Get_Float_Field<0x200>(terrain);
        if(level>entry[2]) entry[2]=level;
        if(level>exit[2]) exit[2]=level;
    }
    return water;
}
REIMPL_REPLACE(0x1404935e0,leaf::Bombing_Run_End_Points_NC);
}
