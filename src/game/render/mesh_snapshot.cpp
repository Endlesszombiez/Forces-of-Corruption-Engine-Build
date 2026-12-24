#include "mesh_snapshot.hpp"
#include "dynamic_buffers.hpp"
#include "effect_bindings.hpp"
#include "transform_state.hpp"
#include "primitive_topology.hpp"
#include "render_statistics.hpp"
#include "game/model/vertex_types.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::graphics {
namespace {
struct General_Vertex {Snapshot_Point Position,Normal;Snapshot_UV UV;std::uint64_t Defaults[3];std::uint8_t Rest38[0x38],MatrixIndex,Rest71[0x1f];};
static_assert(sizeof(General_Vertex)==0x90 && offsetof(General_Vertex,MatrixIndex)==0x70);
struct Matrix34 {float Row[3][4];};
struct DrawCounter {float Vertices;std::uint8_t Padding[0x2c];};
struct Draw_Counter_SQ {float Draws;std::uint8_t Pad04[0x1c];float Vertices;std::uint8_t Pad24[0xc];};
static_assert(sizeof(DrawCounter)==0x30 && sizeof(Draw_Counter_SQ)==0x30);
}
// The original mode byte is loader-zeroed BSS. SY/ZT set it after successful
// application setup. All recovered readers and writers use this one owner.
std::uint8_t* Indexed_Snapshot_Mode() noexcept {static std::uint8_t mode=0;return &mode;}
std::uint8_t Get_Indexed_Snapshot_Mode() noexcept {return *Indexed_Snapshot_Mode();}
void* Initialize_Mesh_Snapshot(void* object) {
 auto* s=static_cast<Mesh_Snapshot*>(object);s->Count=0;s->Positions=nullptr;s->Normals=nullptr;s->UV=nullptr;s->MatrixIndices=nullptr;return object;
}
void Clear_Mesh_Snapshot(void* object) noexcept {
 auto* s=static_cast<Mesh_Snapshot*>(object);
 foundation::Deallocate(s->Positions);s->Positions=nullptr;
 foundation::Deallocate(s->Normals);s->Normals=nullptr;
 foundation::Deallocate(s->UV);s->UV=nullptr;
 foundation::Deallocate(s->MatrixIndices);s->MatrixIndices=nullptr;
}
void Decode_Mesh_Snapshot(void* object,const void* vertices,std::int32_t count,std::int32_t format) {
 if(count<0)throw std::bad_array_new_length();
 if(FAILED(model::Initialize_Vertex_Types()))throw std::bad_alloc();
 auto* type=model::Get_Vertex_Type(format);
 if(!type || (count && !vertices))throw std::invalid_argument("Invalid mesh snapshot source");
 const auto stride=type->Methods->Size(type);
 Mesh_Snapshot next{};next.Count=count;
 try {
  next.Positions=static_cast<Snapshot_Point*>(foundation::Allocate(static_cast<std::size_t>(count)*12));
  next.Normals=static_cast<Snapshot_Point*>(foundation::Allocate(static_cast<std::size_t>(count)*12));
  next.UV=static_cast<Snapshot_UV*>(foundation::Allocate(static_cast<std::size_t>(count)*8));
  next.MatrixIndices=static_cast<std::uint8_t*>(foundation::Allocate(static_cast<std::size_t>(count)));
  // Unpack_Vertex reuses the owned general-vertex initializer, including
  // zero defaults for omitted normals, UVs and matrix indices.
  General_Vertex vertex{};auto* source=static_cast<const std::uint8_t*>(vertices);
  for(std::int32_t i=0;i<count;++i,source+=stride) {
   model::Unpack_Vertex(format,&vertex,source);
   next.Positions[i]=vertex.Position;next.Normals[i]=vertex.Normal;next.UV[i]=vertex.UV;next.MatrixIndices[i]=vertex.MatrixIndex;
  }
 }catch(...){Clear_Mesh_Snapshot(&next);throw;}
 auto* s=static_cast<Mesh_Snapshot*>(object);Clear_Mesh_Snapshot(s);
 s->Count=next.Count;s->Positions=next.Positions;s->Normals=next.Normals;s->UV=next.UV;s->MatrixIndices=next.MatrixIndices;
}
void Draw_Mesh_Snapshot(void* self,void* indices,std::uint32_t primitive_count) {
    auto* mesh=static_cast<Mesh_Snapshot*>(self);
    if(Get_Indexed_Snapshot_Mode()) { Draw_Indexed_Mesh_Snapshot(self,indices,primitive_count); return; }
    auto* matrices=reinterpret_cast<Matrix34*>(Copy_Indexed_Transforms(&Transforms(),nullptr));
    auto* stream=static_cast<Dynamic_Vertex_Buffer*>(Shared_Dynamic_Vertex_32());
    auto* output=static_cast<float*>(Lock_Dynamic_Vertex_32(stream,mesh->Count));
    for(std::int32_t i=0;i<mesh->Count;++i,output+=8) {
        const auto p=mesh->Positions[i],n=mesh->Normals[i];
        const auto& m=matrices[mesh->MatrixIndices[i]].Row;
        // Preserve ADDSS grouping: translation is added to the Z product
        // before that sum is combined with the X/Y products.
        output[0]=(p.X*m[0][0]+p.Y*m[0][1])+(p.Z*m[0][2]+m[0][3]);
        output[1]=(p.Y*m[1][1]+p.X*m[1][0])+(p.Z*m[1][2]+m[1][3]);
        output[2]=(p.Y*m[2][1]+p.X*m[2][0])+(p.Z*m[2][2]+m[2][3]);
        output[3]=(n.X*m[0][0]+n.Y*m[0][1])+n.Z*m[0][2];
        output[4]=(n.Y*m[1][1]+n.X*m[1][0])+n.Z*m[1][2];
        output[5]=(n.Y*m[2][1]+n.X*m[2][0])+n.Z*m[2][2];
        output[6]=mesh->UV[i].X; output[7]=mesh->UV[i].Y;
    }
    // D3D vertex buffer slot 12 = Unlock; the receiver is the shared
    // vertex buffer allocated by Get_Shared_Vertex_Buffer_32.
    static_cast<IDirect3DVertexBuffer9*>(stream->Buffer)->Unlock();
    leaf::Set_Cached_Indices_LY(indices);
    leaf::Set_Global_FVF_RX(stream->Format);
    leaf::Set_Stream_Source_MS(0,stream->Buffer,0,32);
    leaf::Draw_Indexed_Primitive_NA(engine::graphics::Primitive_Types[0],static_cast<std::int32_t>(stream->Position),0,stream->Pending,0,primitive_count);
    stream->Position+=stream->Pending; stream->Pending=0;
    auto& counter=engine::graphics::Statistics_Field<DrawCounter,52>()[*engine::graphics::Statistics_Field<std::int32_t,0>()];
    counter.Vertices=static_cast<float>(mesh->Count)+counter.Vertices;
}
void Draw_Indexed_Mesh_Snapshot(void* self,void* indices,std::uint32_t primitive_count) {
    auto* mesh=static_cast<Mesh_Snapshot*>(self); auto** transforms=static_cast<float**>(Transform_Pointers(&Transforms()));
    auto* stream=static_cast<Dynamic_Vertex_Buffer*>(Shared_Dynamic_Vertex_32()); auto* out=static_cast<float*>(Lock_Dynamic_Vertex_32(stream,mesh->Count));
    for(std::int32_t i=0;i<mesh->Count;++i,out+=8) {
        const auto* m=transforms[mesh->MatrixIndices[i]]; const auto p=mesh->Positions[i]; const auto n=mesh->Normals[i];
        for(int k=0;k<3;++k) out[k]=((p.Y*m[4+k]+p.X*m[k])+p.Z*m[8+k])+m[12+k];
        for(int k=0;k<3;++k) out[3+k]=(n.Y*m[4+k]+n.X*m[k])+n.Z*m[8+k];
        out[6]=mesh->UV[i].X; out[7]=mesh->UV[i].Y;
    }
    // D3D vertex buffer slot 12 = Unlock (receiver from shared vertex buffer).
    static_cast<IDirect3DVertexBuffer9*>(stream->Buffer)->Unlock();
    leaf::Set_Cached_Indices_LY(indices); leaf::Set_Global_FVF_RX(stream->Format); leaf::Set_Stream_Source_MS(0,stream->Buffer,0,32);
    leaf::Draw_Indexed_Primitive_NA(engine::graphics::Primitive_Types[0],static_cast<std::int32_t>(stream->Position),0,stream->Pending,0,primitive_count);
    stream->Position+=stream->Pending; stream->Pending=0;
    auto& counter=engine::graphics::Statistics_Field<Draw_Counter_SQ,20>()[*engine::graphics::Statistics_Field<std::int32_t,0>()]; counter.Vertices=static_cast<float>(mesh->Count)+counter.Vertices;
}

}
REIMPL_REPLACE(0x1401b4990,engine::graphics::Initialize_Mesh_Snapshot);
REIMPL_REPLACE(0x1401b49c0,engine::graphics::Decode_Mesh_Snapshot);
REIMPL_REPLACE(0x1401b4ec0,engine::graphics::Clear_Mesh_Snapshot);
REIMPL_REPLACE(0x1401b49b0,engine::graphics::Clear_Mesh_Snapshot);
REIMPL_REPLACE(0x1401b4b80,engine::graphics::Draw_Mesh_Snapshot);
REIMPL_REPLACE(0x1401b4f30,engine::graphics::Draw_Indexed_Mesh_Snapshot);
REIMPL_REPLACE(0x14013f2e0,engine::graphics::Get_Indexed_Snapshot_Mode);
