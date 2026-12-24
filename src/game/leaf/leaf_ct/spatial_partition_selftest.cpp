#include "game/render/cull_queries.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
namespace {
struct Values {void** Begin;void** End;void** Capacity;};
struct Node {float Center[3],Extents[3];Values Objects;Node* Left;Node* Right;};
struct Result {void* Unknown00;void* Payload;void* Unknown10;Result* Next;std::uint8_t Gap20[0xc];float Center[3],Extents[3];};
struct Owner {void* Unknown00;Result* Results;Node* Root;};
struct Ray {float Start[3],Unused[3],Direction[3];};
struct Frustum {float Unknown00[12];float Planes[6][4];};
static_assert(offsetof(Result,Center)==0x2c && offsetof(Node,Left)==0x30 && offsetof(Frustum,Planes)==0x30);
void Allocate(Values& values,unsigned capacity) {
    if(!capacity)return;
    values.Begin=reimpl::call<void**>(0x140769c58,std::size_t(capacity)*8);
    values.End=values.Begin;values.Capacity=values.Begin+capacity;
}
void Free(Values& values) {
    if(values.Begin)reimpl::call<void>(0x140769c94,values.Begin,std::size_t(values.Capacity-values.Begin)*8);
}
void Print_Nodes(FILE* out,const char* label,unsigned fixture,const Values& values,const std::array<Node,8>& nodes) {
    std::fprintf(out,"spatial_%s %u",label,fixture);
    for(auto** p=values.Begin;p!=values.End;++p) {
        unsigned id=99;for(unsigned i=0;i<nodes.size();++i)if(*p==&nodes[i])id=i;
        std::fprintf(out," %u",id);
    }
    std::fputc('\n',out);
}
}
namespace game {
void Run_Spatial_Partition_Selftest(FILE* out) {
    unsigned fixture=0;
    for(unsigned mode=0;mode<8;++mode)for(unsigned capacity:{0u,16u})for(unsigned wrapper:{0u,1u}) {
        std::array<Node,8> nodes{};void* marker=reinterpret_cast<void*>(std::uintptr_t{0x1234});
        for(auto& node:nodes) {node.Extents[0]=node.Extents[1]=node.Extents[2]=1;node.Objects={&marker,&marker+1,&marker+1};}
        if(mode==0)nodes[0].Objects={};
        if(mode==2)nodes[0].Center[0]=8;
        if(mode==3)nodes[0].Center[0]=20;
        if(mode>=4) {
            for(auto& extent:nodes[0].Extents)extent=40;
            nodes[0].Left=&nodes[1];nodes[0].Right=&nodes[2];nodes[2].Center[0]=8;
            if(mode==5) {nodes[1].Center[0]=20;nodes[2].Center[0]=-3;}
            if(mode==6) {nodes[1].Objects={};nodes[2].Objects={};}
            if(mode==7) {
                for(unsigned i=1;i<7;++i) {nodes[i].Center[0]=0;for(auto& e:nodes[i].Extents)e=40;nodes[i].Left=&nodes[i+1];}
                nodes[0].Right=nullptr;nodes[7].Center[0]=8;
            }
        }
        Frustum frustum{};
        for(unsigned i=0;i<6;++i) {frustum.Planes[i][i/2]=i%2?-1.0f:1.0f;frustum.Planes[i][3]=8;}
        Values full{},partial{};Allocate(full,capacity);Allocate(partial,capacity);
        if(wrapper) {Owner owner{};owner.Root=nodes.data();reimpl::call<void>(0x14020eb90,&owner,&frustum,&full,&partial);}
        else reimpl::call<void>(0x140210500,nodes.data(),&frustum,&full,&partial);
        Print_Nodes(out,"full",fixture,full,nodes);Print_Nodes(out,"partial",fixture++,partial,nodes);Free(full);Free(partial);
    }
    const auto counter=engine::graphics::Cull_Statistics().Ray_Queries;
    fixture=0;
    for(unsigned count:{0u,1u,3u,12u})for(float start:{-30.0f,0.0f,30.0f})for(float delta:{-60.0f,0.0f,60.0f})for(unsigned capacity:{0u,16u}) {
        std::array<Result,12> results{};std::array<void*,12> pointers{};
        for(unsigned i=0;i<results.size();++i) {
            auto& result=results[i];pointers[i]=&result;result.Payload=reinterpret_cast<void*>(std::uintptr_t(i+100));
            result.Center[0]=float(i)*3-15;result.Extents[0]=result.Extents[1]=result.Extents[2]=1;
        }
        Node root{};root.Extents[0]=root.Extents[1]=root.Extents[2]=40;
        root.Objects={pointers.data(),pointers.data()+count,pointers.data()+pointers.size()};
        Owner owner{};owner.Root=&root;Ray ray{};ray.Start[0]=start;ray.Direction[0]=delta;
        engine::graphics::Cull_Statistics().Ray_Queries=0xffffffffU;
        reimpl::call<void>(0x14020eac0,&owner,&ray);
        std::fprintf(out,"spatial_chain %u",fixture);
        unsigned guard=0;
        for(auto* item=owner.Results;item && guard<20;item=item->Next,++guard)std::fprintf(out," %llu",static_cast<unsigned long long>(std::uintptr_t(item->Payload)));
        std::fprintf(out," count=%u counter=%u\n",guard,engine::graphics::Cull_Statistics().Ray_Queries);
        Values output{};Allocate(output,capacity);
        reimpl::call<void>(0x14020ec90,&owner,&ray,&output);
        std::fprintf(out,"spatial_payload %u",fixture++);
        for(auto** p=output.Begin;p!=output.End;++p)std::fprintf(out," %llu",static_cast<unsigned long long>(std::uintptr_t(*p)));
        std::fprintf(out," counter=%u\n",engine::graphics::Cull_Statistics().Ray_Queries);Free(output);
    }
    engine::graphics::Cull_Statistics().Ray_Queries=counter;
}
}
