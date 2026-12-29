#include "game/render/collision_walk.hpp"
// Standalone x64 test. Link with mesh_queries.cpp and animation_math.cpp.
// No GPU, game installation, dispatch startup or runtime data required.
#include "game/render/segment_box.hpp"
#include "game/render/mesh_collision.hpp"
#include "game/render/mesh_queries.hpp"
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

// Supply only the lifetime and registration hooks for an in-memory mesh
// whose vectors borrow storage from this test.
namespace reimpl {
Registrar::Registrar(Replacement&) noexcept {}
}
std::uint32_t RefCountClass::AddRef(){return ++RefCount;}
std::uint32_t RefCountClass::Release(){return --RefCount;}
RefCountClass::~RefCountClass()=default;
void RefCountClass::Destroy(){std::terminate();}
MultiLinkedListMember::~MultiLinkedListMember()=default;
namespace engine::graphics {
bool collision_walk::Enabled() { return true; }
Mesh_Bone_Indices::Mesh_Bone_Indices() noexcept : Values(nullptr), Count(0), Capacity(0) {}
Mesh_Bone_Indices::~Mesh_Bone_Indices()=default;
}
alD3dMesh::alD3dMesh() noexcept =default;
alD3dMesh::~alD3dMesh()=default;
std::uint32_t alD3dMesh::AddRef(){return ++RefCount;}
std::uint32_t alD3dMesh::Release(){return --RefCount;}
void alD3dMesh::Destroy(){std::terminate();}
void alD3dMesh::operator delete(void*) noexcept {std::terminate();}

namespace {
using namespace engine::graphics;
using Box = std::array<float,6>;
using Ray = std::array<float,9>;
unsigned box_tests, mesh_tests, mesh_hits, mesh_errors;
std::mt19937 rng(140188630);

void Compare(const Ray& ray, const Box& box) {
    Query_Hit hit;
    const auto expected = Query_Ray_Box(ray.data(),box.data(),&hit);
    const auto actual = Segment_Box_Test(ray.data()).Intersects(box.data());
    if (actual!=expected) {
        std::fprintf(stderr,"Mismatch %u expected %d actual %d, MXCSR %x\n",box_tests,expected,actual,_mm_getcsr());
        for (float f : ray) std::fprintf(stderr,"%08x ",std::bit_cast<unsigned>(f));
        for (float f : box) std::fprintf(stderr,"%08x ",std::bit_cast<unsigned>(f));
        throw std::runtime_error("Segment-box differential failed");
    }
    ++box_tests;
}

float Sample() {
    return float(int(rng()%4001)-2000)/13.f;
}
void Boxes() {
    constexpr float tiny=std::numeric_limits<float>::denorm_min();
    constexpr float inf=std::numeric_limits<float>::infinity();
    constexpr float nan=std::numeric_limits<float>::quiet_NaN();
    const float edge[]{-inf,-2.f,-1.f,-tiny,-0.f,0.f,tiny,1.f,2.f,inf,nan};
    for (float x : edge) for (float y : edge) for (float z : edge) {
        for (float a : edge) for (float b : edge) {
            Compare({x,y,z,0,0,0,a,b,b},{0,0,0,1,1,1});
            Compare({x,y,z,0,0,0,a,a,a},{0,0,0,b,b,b});
        }
    }
    for (unsigned i=0;i<500000;++i) {
        auto value=[&] {
            switch (i%4) {
            case 0: return std::bit_cast<float>(std::uint32_t(rng()));
            case 1: return edge[rng()%std::size(edge)];
            default: return Sample();
            }
        };
        Ray ray{};
        Box box{};
        for (unsigned j=0;j<3;++j) {
            ray[j]=value();
            ray[j+6]=value();
            box[j]=value();
            box[j+3]=std::fabs(value());
            if (i%19==0) ray[j+6]=box[j]-box[j+3]-ray[j];
            if (i%23==0) ray[j]=box[j]+box[j+3];
        }
        Compare(ray,box);
    }
}

// Original stack traversal using the registered scalar box and triangle
// routines. Preserve failures at the instant the visited node is evaluated.
bool Reference(const alD3dMesh& mesh, Mesh_Query& query) {
    const auto& tree=*mesh.Collision;
    struct Work {std::size_t index; float low[3],high[3];};
    std::vector<Work> stack(1);
    std::memcpy(stack[0].low,tree.Origin,12);
    std::memcpy(stack[0].high,tree.Extents,12);
    unsigned visited=0;
    bool found=false;
    while(!stack.empty()) {
        auto work=stack.back();
        stack.pop_back();
        if (work.index>=tree.Records.size() || ++visited>tree.Records.size())
            throw std::out_of_range("Mesh collision tree topology");
        Quantized_Mesh_Node node;
        std::memcpy(&node,tree.Records.First+work.index,sizeof node);
        Work child{};
        Box bounds{};
        for (unsigned a=0;a<3;++a) {
            child.low[a]=float(node.Minimum[a])*0.003921568859368563f*(work.high[a]-work.low[a])+work.low[a];
            child.high[a]=float(node.Maximum[a])*0.003921568859368563f*(work.high[a]-work.low[a])+work.low[a];
            bounds[a]=(child.high[a]+child.low[a])*.5f;
            bounds[a+3]=std::fabs(child.high[a]-child.low[a])*.5f;
        }
        Query_Hit box;
        if (!Query_Ray_Box(reinterpret_cast<const float*>(&query.Ray),bounds.data(),&box)) continue;
        if (!node.Count) {
            child.index=static_cast<std::uint16_t>(node.Index+1);
            stack.push_back(child);
            child.index=node.Index;
            stack.push_back(child);
            continue;
        }
        if (std::size_t(node.Index)+node.Count>tree.Words.size())
            throw std::out_of_range("Mesh collision leaf range");
        for (unsigned i=0;i<node.Count;++i) {
            const auto index=tree.Words.First[node.Index+i];
            if (index>=mesh.Primitives) throw std::out_of_range("Mesh collision triangle index");
            struct Triangle {const Mesh_Point* v[3];float e1[3],e2[3];} t{};
            for(unsigned k=0;k<3;++k) {
                auto vertex=mesh.CPU.Indices.First[3*index+k];
                if (vertex>=mesh.CPU.Positions.size()) throw std::out_of_range("Mesh collision vertex index");
                t.v[k]=mesh.CPU.Positions.First+vertex;
            }
            for(unsigned k=0;k<3;++k) {
                t.e1[k]=reinterpret_cast<const float*>(t.v[1])[k]-reinterpret_cast<const float*>(t.v[0])[k];
                t.e2[k]=reinterpret_cast<const float*>(t.v[2])[k]-reinterpret_cast<const float*>(t.v[0])[k];
            }
            found|=Query_Ray_Triangle(&query.Ray,&t,query.Hit);
        }
    }
    return found;
}

void Meshes() {
    // Triangle pairs at identical distances with opposite normals expose
    // changes to traversal and equal-fraction ordering.
    Mesh_Point points[]{{-2,-2,0},{2,-2,0},{0,2,0},{0,2,1}};
    std::uint16_t indices[]{0,1,2,0,2,1,0,1,3,0,3,1};
    std::uint16_t words[]{0,1,2,3};
    Mesh_Collision_Data tree{};
    alD3dMesh mesh;
    mesh.Primitives=4;
    mesh.CPU.Positions={points,points+4,points+4};
    mesh.CPU.Indices={indices,indices+12,indices+12};
    mesh.Collision=&tree;
    tree.Words={words,words+4,words+4};
    for (int k=0;k<3;++k) {
        tree.Origin[k]=-4.f;
        tree.Extents[k]=4.f;
    }
    for (unsigned n=0;n<500;++n) {
        const unsigned depth=n%5==0 ? 100u : 1u+rng()%40;
        std::vector<Mesh_Geometry_Record> records(1+2*depth);
        collision_walk::Invalidate(&tree);
        tree.Records={records.data(),records.data()+records.size(),records.data()+records.size()};
        for (unsigned i=0;i<records.size();++i) {
            Quantized_Mesh_Node node{{0,0,0},{255,255,255},1,std::uint16_t(rng()%4)};
            if (i==0 || (i%2 && i+2<records.size())) {
                node.Count=0;
                node.Index=std::uint16_t(i==0 ? 1 : i+2);
            }
            if (n%2 && i) for(unsigned k=0;k<3;++k) {
                node.Minimum[k]=std::uint8_t(rng()%60);
                node.Maximum[k]=std::uint8_t(255-rng()%60);
            }
            if (n%13==0 && !i) node.Index=0; // cycle
            if (n%17==0 && !i) node.Index=65535;
            if (n%19==0 && i==2) node.Count=9;
            std::memcpy(&records[i],&node,sizeof node);
        }
        if (n == 1) {
            for (unsigned i = 0; i < 8; ++i) (void)collision_walk::Find(tree);
            if (!collision_walk::Find(tree).nodes) throw std::runtime_error("Missing decoded walk");
            collision_walk::Invalidate(&tree);
            if (collision_walk::Find(tree).nodes) throw std::runtime_error("Stale decoded walk");
        }
        words[3]=n%23==0 ? 10 : 3;
        indices[8]=n%29==0 ? 7 : 3;
        for (unsigned i=0;i<64;++i) {
            float a[]{Sample()*.02f,Sample()*.02f,-3.f}, b[]{Sample()*.02f,Sample()*.02f,3.f};
            if (!i) a[0]=a[1]=b[0]=b[1]=0.f;
            Query_Hit left,right;
            left.Want_Normal=std::uint8_t(i%2);
            if (i%4==1) left.Fraction=.5f;
            right=left;
            Mesh_Query r{},s{};
            Set_Query_Segment(&r.Ray,a,b);
            s=r;
            r.Hit=&left;
            s.Hit=&right;
            bool expected=false,actual=false;
            std::string e1,e2;
            try {expected=Reference(mesh,r);} catch(const std::out_of_range& error){e1=error.what();}
            try {actual=Query_Mesh_Triangles(&mesh,&s)!=0;} catch(const std::out_of_range& error){e2=error.what();}
            if (expected!=actual || e1!=e2 || std::memcmp(&left,&right,sizeof left))
                throw std::runtime_error("Mesh traversal regression at "+std::to_string(n)+"/"+std::to_string(i));
            ++mesh_tests;
            mesh_hits+=actual;
            mesh_errors+=!e1.empty();
        }
    }
}
}

int main() {
    const auto old=_mm_getcsr();
    for (unsigned mode : {0u,0x8040u}) {
        _mm_setcsr((old & ~0x8040u) | mode);
        Boxes();
        Meshes();
    }
    _mm_setcsr(old);
    std::printf("Passed %u box comparisons, %u mesh comparisons, %u mesh hits, %u matching exceptions\n",
                box_tests,mesh_tests,mesh_hits,mesh_errors);
}
