#include "mesh_readback.hpp"
#include "frame_lifecycle.hpp"
#include "game/model/vertex_types.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
#include <limits>
namespace engine::graphics {
namespace {
inline float Min_Scalar(float destination,float source){return destination<source?destination:source;}
inline float Max_Scalar(float destination,float source){return destination>source?destination:source;}
constexpr float kBoxMaxStart=3.4028234663852886e+38f;
constexpr float kBoxMinStart=-3.4028234663852886e+38f;
constexpr float kBoxHalf=0.5f;
template<class T> void Allocate_Array(game_stl::Vector<T>& v,std::size_t count){
 if(!count)return;
 if(count>std::numeric_limits<std::size_t>::max()/sizeof(T))throw std::bad_array_new_length();
 auto* first=static_cast<T*>(game_stl::Allocate_Bytes(count*sizeof(T)));
 v={first,first+count,first+count};
}
struct Staged_Arrays {
 Mesh_CPU_Arrays Arrays{};
 ~Staged_Arrays(){Clear_Mesh_CPU_Arrays(&Arrays);}
};
template<class Buffer> class Read_Lock {
 Buffer* Buffer_;bool Locked_=false;
public:
 void* Data=nullptr;
 explicit Read_Lock(Buffer* buffer):Buffer_(buffer){}
 HRESULT Lock(){auto status=Buffer_->Lock(0,0,&Data,D3DLOCK_READONLY);Locked_=SUCCEEDED(status);return status;}
 HRESULT Unlock(){if(!Locked_)return S_OK;Locked_=false;return Buffer_->Unlock();}
 ~Read_Lock(){if(Locked_)Buffer_->Unlock();}
};
}
void Clear_Mesh_CPU_Arrays(void* arrays) noexcept {
 auto& a=*static_cast<Mesh_CPU_Arrays*>(arrays);
 if(a.Indices.First)game_stl::Free_Storage(&a.Indices);
 if(a.Normals.First)game_stl::Free_Storage(&a.Normals);
 if(a.Positions.First)game_stl::Free_Storage(&a.Positions);
}
void Update_Mesh_Bounds(void* mesh) noexcept {
    auto* owner=static_cast<Mesh_Readback_View*>(mesh);
    const std::int32_t count = owner->Geometry.Vertices;
    const Mesh_Point* vertices = owner->CPU.Positions.First;

    // Initial accumulators: the minimum starts at +FLT_MAX and the maximum at -FLT_MAX.
    float min_x = kBoxMaxStart;
    float max_x = kBoxMinStart;
    float min_y = kBoxMaxStart;
    float max_y = kBoxMinStart;
    float min_z = kBoxMaxStart;
    float max_z = kBoxMinStart;

    std::int64_t done = 0;
    if (count >= 4) {
        const std::int64_t passes = ((static_cast<std::int64_t>(count) - 4) >> 2) + 1;
        done = passes * 4;
        for (std::int64_t pass = 0; pass < passes; ++pass) {
            const Mesh_Point* v = vertices + pass * 4;
            // Each axis chain starts from the first vertex, with the accumulator as source,
            // then continues with the accumulator as destination (minss/maxss order).
            float x0 = v[0].X;
            min_x = Min_Scalar(x0, min_x);
            max_x = Max_Scalar(x0, max_x);
            min_x = Min_Scalar(min_x, v[1].X);
            max_x = Max_Scalar(max_x, v[1].X);
            min_x = Min_Scalar(min_x, v[2].X);
            max_x = Max_Scalar(max_x, v[2].X);
            min_x = Min_Scalar(min_x, v[3].X);
            max_x = Max_Scalar(max_x, v[3].X);

            float yAcc = Min_Scalar(v[0].Y, min_y);
            yAcc = Min_Scalar(yAcc, v[1].Y);
            yAcc = Min_Scalar(yAcc, v[2].Y);
            yAcc = Min_Scalar(yAcc, v[3].Y);
            min_y = yAcc;
            max_y = Max_Scalar(v[0].Y, max_y);
            max_y = Max_Scalar(max_y, v[1].Y);
            max_y = Max_Scalar(max_y, v[2].Y);
            max_y = Max_Scalar(max_y, v[3].Y);

            float zAcc = Min_Scalar(v[0].Z, min_z);
            zAcc = Min_Scalar(zAcc, v[1].Z);
            zAcc = Min_Scalar(zAcc, v[2].Z);
            zAcc = Min_Scalar(zAcc, v[3].Z);
            min_z = zAcc;
            float zMax = Max_Scalar(v[0].Z, max_z);
            zMax = Max_Scalar(zMax, v[1].Z);
            zMax = Max_Scalar(zMax, v[2].Z);
            zMax = Max_Scalar(zMax, v[3].Z);
            max_z = zMax;
        }
    }

    // Remainder, one vertex at a time (the accumulators stay in the same registers).
    for (std::int64_t i = done; i < count; ++i) {
        const Mesh_Point& v = vertices[i];
        min_x = Min_Scalar(v.X, min_x);
        max_x = Max_Scalar(v.X, max_x);
        min_y = Min_Scalar(v.Y, min_y);
        max_y = Max_Scalar(v.Y, max_y);
        min_z = Min_Scalar(v.Z, min_z);
        max_z = Max_Scalar(v.Z, max_z);
    }

    // Centre = (max + min) * 0.5; half extent = |max - min| * 0.5 (fabs on the bits, then scale).
    owner->Centre[0] = (max_x + min_x) * kBoxHalf;
    owner->Half_Extent[0] = std::fabs(max_x - min_x) * kBoxHalf;
    owner->Centre[1] = (max_y + min_y) * kBoxHalf;
    owner->Half_Extent[1] = std::fabs(max_y - min_y) * kBoxHalf;
    owner->Centre[2] = (max_z + min_z) * kBoxHalf;
    owner->Half_Extent[2] = std::fabs(max_z - min_z) * kBoxHalf;
}


HRESULT Read_Mesh_CPU_Arrays(void* mesh){
 if(!mesh)return E_POINTER;
 auto& p=*static_cast<Mesh_Readback_View*>(mesh);auto& geometry=p.Geometry;
 if(geometry.Vertices<0 || geometry.Primitives<0)return E_INVALIDARG;
 auto result=model::Initialize_Vertex_Types();if(FAILED(result))return result;
 auto* type=model::Get_Vertex_Type(geometry.Format);if(!type)return E_INVALIDARG;
 if(geometry.Stride<type->Methods->Size(type))return E_INVALIDARG;
 const auto vertices=static_cast<std::size_t>(geometry.Vertices);
 const auto indices=static_cast<std::size_t>(geometry.Primitives)*3;
 const auto vertex_bytes=vertices*geometry.Stride,index_bytes=indices*sizeof(std::uint16_t);
 if(vertex_bytes>std::numeric_limits<UINT>::max() || index_bytes>std::numeric_limits<UINT>::max())return E_INVALIDARG;
 auto* vb=static_cast<IDirect3DVertexBuffer9*>(geometry.Vertices_Buffer);
 auto* ib=static_cast<IDirect3DIndexBuffer9*>(geometry.Indices);
 if((vertices && !vb)||(indices && !ib))return E_POINTER;
 if((vertices || indices) && FAILED(result=frames::Before_Mesh_Read()))return result;
 if(vertices){D3DVERTEXBUFFER_DESC desc{};result=vb->GetDesc(&desc);if(FAILED(result))return result;if(desc.Size<vertex_bytes)return E_INVALIDARG;}
 if(indices){D3DINDEXBUFFER_DESC desc{};result=ib->GetDesc(&desc);if(FAILED(result))return result;if(desc.Size<index_bytes || desc.Format!=D3DFMT_INDEX16)return E_INVALIDARG;}
 Staged_Arrays next;
 Allocate_Array(next.Arrays.Positions,vertices);Allocate_Array(next.Arrays.Normals,vertices);Allocate_Array(next.Arrays.Indices,indices);
 Read_Lock<IDirect3DVertexBuffer9> vl(vb);Read_Lock<IDirect3DIndexBuffer9> il(ib);
 if(vertices){result=vl.Lock();if(FAILED(result))return result;}
 if(indices){result=il.Lock();if(FAILED(result))return result;}
 auto* cursor=static_cast<const std::uint8_t*>(vl.Data);
 for(std::size_t i=0;i<vertices;++i,cursor+=geometry.Stride){
  float position[4]{},normal[4]{};
  type->Methods->Position(type,cursor,position);type->Methods->Normal(type,cursor,normal);
  next.Arrays.Positions.First[i]={position[0],position[1],position[2]};
  next.Arrays.Normals.First[i]={normal[0],normal[1],normal[2]};
 }
 if(indices)std::memcpy(next.Arrays.Indices.First,il.Data,index_bytes);
 result=il.Unlock();const auto vertex_result=vl.Unlock();if(FAILED(result))return result;if(FAILED(vertex_result))return vertex_result;
 Clear_Mesh_CPU_Arrays(&p.CPU);p.CPU=next.Arrays;next.Arrays={};Update_Mesh_Bounds(mesh);return S_OK;
}
bool Read_Mesh_CPU_Arrays_Entry(void* mesh){Read_Mesh_CPU_Arrays(mesh);return false;}
}
REIMPL_REPLACE(0x140188e50,engine::graphics::Read_Mesh_CPU_Arrays_Entry);
REIMPL_REPLACE(0x140189090,engine::graphics::Update_Mesh_Bounds);
REIMPL_REPLACE(0x140189d70,engine::graphics::Clear_Mesh_CPU_Arrays);
