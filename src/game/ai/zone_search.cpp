#include "zone_search.hpp"
#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/config/game_constants.hpp"
#include "game/crc32.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstring>
#include <stdexcept>

namespace engine::ai {
namespace {
struct Region;
struct Link {Link* Next; Link* Prev; Region* Value; std::uint32_t Mask;};
struct Region {
    char Reserved[0x30];
    float Position[3];
    char Gap[0x54];
    char Cells[0x88];
    Link* Neighbors;
    char Tail[0x30];
    unsigned Index;
};
static_assert(offsetof(Region,Cells)==0x90 && offsetof(Region,Neighbors)==0x118 && offsetof(Region,Index)==0x150);
static_assert(offsetof(Link,Value)==0x10 && offsetof(Link,Mask)==0x18);
struct Cache {
    char Base[0x10];
    void* Owner;
    game_stl::Vector<Region*> Lists[11];
    AnimationBits Bits[11];
    std::uint32_t Updated[11];
};
static_assert(offsetof(Cache,Lists)==0x18 && offsetof(Cache,Bits)==0x120 && offsetof(Cache,Updated)==0x1d0);
template<class T> T Read(const void* p,unsigned offset) {
    T value;
    std::memcpy(&value,static_cast<const char*>(p)+offset,sizeof(value));
    return value;
}
template<class Fn> Fn Slot(void* p,unsigned i) {return (*static_cast<Fn**>(p))[i];}
bool Earlier(const void* a,const void* b) {
    return game::crc32_words(static_cast<const Region*>(a)->Position,12,0)<
           game::crc32_words(static_cast<const Region*>(b)->Position,12,0);
}
float Tolerance(int category) {
    switch(category) {
        case 6:return 0.0f;
        case 7:return *config::Game_Constants_Field<float,0x157c>();
        case 8:return *config::Game_Constants_Field<float,0x1580>();
        case 9:return *config::Game_Constants_Field<float,0x1584>();
        default:return 1.0e18f;
    }
}
Zone_Edges Connections(const std::vector<Region*>& regions) {
    Zone_Edges edges(regions.size());
    std::vector<void*> sorted;
    for(unsigned i=0;i<regions.size();++i) {
        sorted.clear();
        auto* head=regions[i]->Neighbors;
        for(auto* link=head->Next;link!=head;link=link->Next)
            if(link->Mask)sorted.push_back(link->Value);
        if(sorted.size()>1)leaf::Sort_Pointers_By_Callback_VP(sorted.data(),sorted.data()+sorted.size(),sorted.size(),Earlier);
        for(auto* raw:sorted) {
            auto* next=static_cast<Region*>(raw);
            if(next->Index<=i)continue;
            if(next->Index>=regions.size()||regions[next->Index]!=next)
                throw std::runtime_error("Invalid land region edge");
            edges[i].push_back(next->Index);
            edges[next->Index].push_back(i);
        }
    }
    return edges;
}
void Refresh_Zone_Cache(void* value,int category) {
    if(static_cast<unsigned>(category)-6u>=5u)return;
    auto& cache=*static_cast<Cache*>(value);
    auto& previous=cache.Updated[category];
    const auto frame=*simulation::Synchronizer_Field<std::uint32_t,0>();
    const auto rate=*simulation::Synchronizer_Field<std::uint32_t,0x20>();
    if(!Zone_Cache_Due(frame,previous,rate))return;
    auto* context=Read<void*>(cache.Owner,0x10);
    auto* controller=Read<void*>(context,0x28);
    if(Read<int>(controller,0x34)!=1)return;
    auto* player=Read<void*>(Read<void*>(controller,0x28),0x28);
    auto* source=Slot<Region*(*)(void*)>(cache.Owner,8)(cache.Owner);
    if(!player||!source)return;
    auto* mode=leaf::Find_Child_By_Id(modes::Manager_Field<void,0>(),1);
    if(!mode)return;
    const int count=Slot<int(*)(void*)>(mode,49)(mode);
    if(count<=0)return;
    std::vector<Region*> regions(count);
    for(int i=0;i<count;++i) {
        regions[i]=Slot<Region*(*)(void*,int)>(mode,50)(mode,i);
        if(!regions[i]||regions[i]->Index!=static_cast<unsigned>(i))
            throw std::runtime_error("Land region index mismatch");
    }
    if(source->Index>=regions.size()||regions[source->Index]!=source)return;
    auto* grid=*modes::Tactical_Perception_Grid_Field<void*>();
    const float limit=Tolerance(category);
    auto reachable=Reachable_Zones(Connections(regions),source->Index,[&](unsigned i){
        if(!grid)return false;
        const float threat=leaf::Sum_Threat_Cells_PF(grid,regions[i]->Cells,player);
        return threat!=0.0f && threat>limit;
    });
    auto& list=cache.Lists[category];
    auto& bits=cache.Bits[category];
    if(bits.BitCount!=count)resize_animation_bits(&bits,count);
    std::memset(bits.Data,0,animation_bits_byte_count(count));
    list.Last=list.First;
    for(unsigned i:reachable) {
        auto* region=regions[i];
        if(list.Last==list.End) {
            const auto key=reinterpret_cast<std::uint64_t>(region);
            leaf::Insert_Qword_Vector_TB(&list,list.Last,&key);
        } else *list.Last++=region;
        bits.Data[i>>3]|=static_cast<std::uint8_t>(1u<<(i&7));
    }
    previous=frame;
}
REIMPL_REPLACE(0x140740430,Refresh_Zone_Cache);
}
}
