#include "subplot_runtime.hpp"
#include "game/signals/generator.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstring>
#include <windows.h>
namespace engine::story {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Vector {const Delete* Table;void* Data;std::int32_t Count;std::uint32_t Capacity;};
struct Subplot {
    engine::signals::Generator_Layout Signal;
    foundation::IdentityMap Events;
    Vector Categories[61];void* Script;Vector Pending;
    std::uint8_t Padding630[0x10];game_stl::String Name;
    std::uint8_t Enabled,Padding661[7];
};
static_assert(sizeof(Vector)==0x18 && sizeof(Subplot)==0x668);
static_assert(offsetof(Subplot,Events)==0x18 && offsetof(Subplot,Categories)==0x58 && offsetof(Subplot,Script)==0x610 && offsetof(Subplot,Pending)==0x618 && offsetof(Subplot,Name)==0x640 && offsetof(Subplot,Enabled)==0x660);
const Delete owner_table[]{Delete_Subplot};
const Delete vector_table[]{Delete_Event_Vector};
}
void Install_Subplot_Table(void* p) noexcept {*static_cast<const Delete**>(p)=owner_table;}
void Install_Event_Vector(void* p) noexcept {static_cast<Vector*>(p)->Table=vector_table;}
void Destroy_Event_Vector(void* raw) noexcept {
    auto* p=static_cast<Vector*>(raw);Install_Event_Vector(p);if(!p->Data)return;
    if(p->Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,p->Data);else game_stl::Game_Delete(p->Data,0);
    p->Capacity&=0x80000000u;p->Data=nullptr;p->Count=0;
}
void* Delete_Event_Vector(void* raw,std::uint32_t flags){
    if(flags&2){auto* cookie=static_cast<std::uint64_t*>(raw)-1;const auto count=*cookie;auto* vectors=static_cast<Vector*>(raw);
        for(auto i=count;i;--i)Destroy_Event_Vector(vectors+i-1);if(flags&1)game_stl::Game_Delete(cookie,count*sizeof(Vector)+8);return cookie;}
    Destroy_Event_Vector(raw);if(flags&1)game_stl::Game_Delete(raw,0x18);return raw;
}
void* Initialize_Subplot(void* raw){
    auto* p=static_cast<Subplot*>(raw);engine::signals::Construct_Generator(raw);Install_Subplot_Table(raw);bool map=false;
    try {
        foundation::Initialize_Identity_Map(&p->Events);map=true;
        for(auto& v:p->Categories){Install_Event_Vector(&v);v.Data=nullptr;v.Count=0;v.Capacity=0;}
        p->Script=nullptr;Install_Event_Vector(&p->Pending);p->Pending.Data=nullptr;p->Pending.Count=0;p->Pending.Capacity=0;
        game_stl::Construct_Empty(&p->Name);p->Enabled=1;
        return raw;
    }catch(...){if(map)leaf::Destroy_Story_Subplot_ZA(raw);else engine::signals::Destroy_Generator(raw);throw;}
}
void* Construct_Unloaded_Subplot(void* raw,const char* filename){
 Initialize_Subplot(raw);try{Debug_Printf("Creating story %s\r\n",filename);auto* p=static_cast<Subplot*>(raw);leaf::Assign_String_TA(&p->Name,filename,std::strlen(filename));return raw;}catch(...){leaf::Destroy_Story_Subplot_ZA(raw);throw;}
}
void* Delete_Subplot(void* p,std::uint32_t flags){leaf::Destroy_Story_Subplot_ZA(p);if(flags&1)game_stl::Game_Delete(p,0x668);return p;}
}
