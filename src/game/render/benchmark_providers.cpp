#include "benchmark_providers.hpp"
#include "mesh_loading.hpp"
#include "game/foundation/allocator.hpp"
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>
namespace engine::graphics {
namespace {
template<class T>using Buffer=std::vector<T,foundation::Allocator<T>>;
void Bind_White(alD3dEffectInstance& effect,void* texture){for(int i=0;i<effect.Parameter_Count();++i)if(effect.Parameter_Type(i)==6)effect.Set_Texture(i,texture);}
Renderable_Mesh* Build(const void* vertices,int count,const void* indices,int index_count,int layers,alD3dEffectInstance& effect,void* texture){
 Bind_White(effect,texture);
 auto* raw=Create_General_Mesh(vertices,count,indices,index_count,&effect,0);if(!raw)return nullptr;raw->AddRef();
 auto release=+[](alD3dMesh* p){p->Release();};std::unique_ptr<alD3dMesh,decltype(release)> mesh(raw,release);
 std::unique_ptr<Renderable_Mesh> model(new Renderable_Mesh);model->Mesh_Name="FillRateTest";
 constexpr float identity[12]={1,0,0,0,0,1,0,0,0,0,1,0};model->Set_Transform(identity);
 for(int i=0;i<layers;++i)Append_Renderable_Submesh(*model,mesh.get(),&effect);
 model->Set_Transform(identity);
 return model.release();
}
}
std::array<Benchmark_Vertex,4> Fill_Benchmark_Vertices() noexcept {
 std::array<Benchmark_Vertex,4> v{};
 constexpr float points[4][2]={{.5f,.5f},{-.5f,.5f},{-.5f,-.5f},{.5f,-.5f}};
 for(unsigned i=0;i<4;++i){std::memcpy(v[i].Position,points[i],8);v[i].Normal[2]=1;v[i].Color[0]=1;v[i].Tangent[0]=1;}
 v[0].Coordinates[0]=1;v[2].Coordinates[5]=1;v[3].Coordinates[6]=v[3].Coordinates[7]=1;return v;
}
std::array<Benchmark_Vertex,3> Vertex_Benchmark_Vertices() noexcept {
 std::array<Benchmark_Vertex,3> v{};constexpr float points[3][2]={{0,1},{-1,0},{1,0}};
 for(unsigned i=0;i<3;++i){std::memcpy(v[i].Position,points[i],8);v[i].Normal[2]=1;v[i].Coordinates[0]=1;v[i].Color[0]=1;v[i].Tangent[0]=1;}return v;
}
Renderable_Mesh* Create_Fill_Benchmark(int quads,alD3dEffectInstance& effect,void* texture){
 if(quads<0||quads>std::numeric_limits<int>::max()/6)throw std::length_error("Invalid fill benchmark quad count");
 const auto vertices=Fill_Benchmark_Vertices();Buffer<std::uint16_t> indices(std::size_t(quads)*6);
 constexpr std::uint16_t quad[6]={0,1,2,0,2,3};for(int i=0;i<quads;++i)std::memcpy(indices.data()+std::size_t(i)*6,quad,sizeof quad);
 return Build(vertices.data(),4,indices.data(),int(indices.size()),1,effect,texture);
}
Renderable_Mesh* Create_Vertex_Benchmark(int triangles,int layers,alD3dEffectInstance& effect,void* texture){
 if(triangles<1||triangles>std::numeric_limits<int>::max()/3||layers<0)throw std::length_error("Invalid vertex benchmark dimensions");
 const auto first=Vertex_Benchmark_Vertices();Buffer<Benchmark_Vertex> vertices(std::size_t(triangles)*3);Buffer<std::uint16_t> indices(vertices.size());
 for(int i=0;i<triangles;++i)std::memcpy(vertices.data()+std::size_t(i)*3,first.data(),sizeof first);
 // The recovered format uses16-bit indices,including modulo wrap above65535.
 for(std::size_t i=0;i<indices.size();++i)indices[i]=static_cast<std::uint16_t>(i);
 return Build(vertices.data(),int(vertices.size()),indices.data(),int(indices.size()),layers,effect,texture);
}
}
