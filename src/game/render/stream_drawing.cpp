#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/render/draw_scope.hpp"
#include "primitive_program_session.hpp"
#include "game/render/postprocess_resources.hpp"
#include <stdexcept>
#include "game/render/stream_drawing.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/primitive_drawing.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/render_statistics.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "core/hook.hpp"
#include <bit>
namespace {
template<class F> F Slot(void* p,unsigned n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
}
namespace engine::graphics {
std::uint32_t Bind_Stream_Indices(Dynamic_Index_Buffer& indices,std::uint32_t* first,std::uint32_t* count,std::uint8_t consume){
 auto result=leaf::Set_Cached_Indices_LY(indices.Buffer);if(first)*first=static_cast<std::uint32_t>(indices.Position);if(count)*count=static_cast<std::uint32_t>(indices.Pending);
 if(consume){indices.Position=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(indices.Position)+static_cast<std::uint32_t>(indices.Pending));indices.Pending=0;}return result;
}
bool Draw_Indexed_Stream_Range(Dynamic_Vertex_Buffer& vertices,std::int32_t topology,Dynamic_Index_Buffer& indices,std::uint8_t consume){
 std::uint32_t start,count;Bind_Stream_Indices(indices,&start,&count,consume);leaf::Set_Global_FVF_RX(vertices.Format);leaf::Set_Stream_Source_MS(0,vertices.Buffer,0,24);
 auto primitives=std::bit_cast<std::int32_t>(count);switch(topology){case 0:primitives/=3;break;case 1:case 2:primitives=std::bit_cast<std::int32_t>(count-2);break;case 3:primitives/=2;break;case 4:primitives/=4;break;default:break;}
 leaf::Draw_Indexed_Primitive_NA(Primitive_Types[topology],vertices.Position,0,static_cast<std::uint32_t>(vertices.Pending),start,static_cast<std::uint32_t>(primitives));
 if(consume){vertices.Position=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(vertices.Position)+static_cast<std::uint32_t>(vertices.Pending));vertices.Pending=0;}return true;
}
std::uintptr_t Draw_Stream_Passes(std::int32_t topology,void* effect,IDirect3DIndexBuffer9* quad_indices,Quad_Index_Source quad_source){
 auto* indices=Primitive_Indices();const auto index_count=indices->Pending;
 if(index_count>0)Unlock_Dynamic_Index_Buffer(indices);
 auto stream=[](){return Primitive_Vertex_24();};Unlock_Dynamic_Vertex_Buffer(stream());
 const auto count=Slot<std::int32_t(*)(void*,std::uint32_t,std::uint32_t)>(effect,8)(effect,0,0);std::uint8_t result=0;
 if(count<=0)Discard_Unused_Indices(indices,index_count);
 for(std::int32_t i=0;i<count;++i){
  Slot<void(*)(void*,std::int32_t)>(effect,9)(effect,i);
  if(index_count>0)result=Draw_Indexed_Stream_Range(*stream(),topology,*Primitive_Indices(),i==count-1);
  else if(topology==4){topology=0;result=Draw_Indexed_Vertex_Buffer(*stream(),0,quad_source?quad_source():quad_indices,static_cast<std::uint32_t>((stream()->Pending>>2)*2),i==count-1,24);}
  else result=Draw_Vertex_Buffer(*stream(),topology,i==count-1,24);
  Slot<void(*)(void*)>(effect,10)(effect);
 }
 Slot<void(*)(void*)>(effect,11)(effect);return result;
}
bool Lock_Stream_Vertices(std::int32_t count,std::uint64_t* output){Statistics().Samples[Statistics().Index].Values[0]=static_cast<float>(count)+Statistics().Samples[Statistics().Index].Values[0];*output=reinterpret_cast<std::uint64_t>(Lock_Dynamic_Vertex_24(Primitive_Vertex_24(),count));return true;}
std::uint8_t Draw_Stream(std::int32_t topology,void* effect,IDirect3DIndexBuffer9* quad_indices,Quad_Index_Source quad_source){Statistics().Samples[Statistics().Index].Values[1]+=1.0f;return static_cast<std::uint8_t>(Draw_Stream_Passes(topology,effect,quad_indices,quad_source));}
}
namespace leaf {
bool Store_Vertex_Stream24_Lock(std::int32_t count,std::uint64_t* output){*output=reinterpret_cast<std::uint64_t>(engine::graphics::Lock_Dynamic_Vertex_24(engine::graphics::Primitive_Vertex_24(),count));return true;}
bool Add_Int_To_Indexed_Entry_And_Lock(std::int32_t count,std::uint64_t* output){return engine::graphics::Lock_Stream_Vertices(count,output);}
void Bind_And_Read_Vertex_Range(void* self,std::uint32_t* first,std::uint32_t* count,std::uint8_t consume){engine::graphics::Bind_Stream_Indices(*static_cast<engine::graphics::Dynamic_Index_Buffer*>(self),first,count,consume);}
bool Draw_Vertex_Range_SY(void* self,std::int32_t topology,void* indices,std::uint8_t consume){return engine::graphics::Draw_Indexed_Stream_Range(*static_cast<engine::graphics::Dynamic_Vertex_Buffer*>(self),topology,*static_cast<engine::graphics::Dynamic_Index_Buffer*>(indices),consume);}
}
REIMPL_REPLACE(0x14017fbe0,leaf::Store_Vertex_Stream24_Lock);
REIMPL_REPLACE(0x14013d460,leaf::Add_Int_To_Indexed_Entry_And_Lock);
REIMPL_REPLACE(0x1401acef0,leaf::Bind_And_Read_Vertex_Range);
REIMPL_REPLACE(0x140185c00,leaf::Draw_Vertex_Range_SY);

namespace engine::graphics {
namespace {
struct Pooled_Draw_Range {
    std::uint32_t First,Start,Vertices,Primitives,Topology;
    bool Indexed,Record;
    Pooled_Draw_Range(int buffer,std::uint32_t first,int index,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,bool lit=false,bool record=true):First(first),Start(start),Vertices(vertices),Primitives(primitives),Record(record) {
        if(topology<0||static_cast<unsigned>(topology)>=Primitive_Types.size())throw std::out_of_range("Primitive topology");
        auto* vp=lit?Primitive_Vertex_Buffers_36():Primitive_Vertex_Buffers_24();auto* ip=Primitive_Index_Buffers();
        if(!vp||buffer<0||static_cast<std::uint64_t>(buffer)>=vp->Buffers.size())throw std::out_of_range("Primitive vertex buffer");
        auto* vertex=vp->Buffers.First[buffer];
        auto result=static_cast<HRESULT>(leaf::Set_Global_FVF_RX(vp->Format));
        if(FAILED(result))throw std::runtime_error("Primitive FVF binding failed");
        result=static_cast<HRESULT>(leaf::Set_Stream_Source_MS(0,vertex->Buffer,0,lit?36:24));
        if(FAILED(result))throw std::runtime_error("Primitive vertex binding failed");
        Indexed=index!=-1;
        IDirect3DIndexBuffer9* indices=nullptr;
        if(Indexed){
            if(!ip||index<0||static_cast<std::uint64_t>(index)>=ip->Buffers.size())throw std::out_of_range("Primitive index buffer");
            indices=ip->Buffers.First[index]->Buffer;
        }else if(topology==4){Indexed=true;indices=Postprocess().Resources.Indices;topology=0;Primitives*=2;Start=0;}
        if(Indexed){if(!indices)throw std::runtime_error("Primitive index storage missing");result=leaf::Set_Cached_Indices_LY(indices);if(FAILED(result))throw std::runtime_error("Primitive index binding failed");}
        Topology=Primitive_Types[topology];
    }
    HRESULT Draw() const {
        if(Record)Statistics().Samples[Statistics().Index].Values[1]+=1.0f;
        return Indexed?leaf::Draw_Indexed_Primitive_NA(Topology,static_cast<std::int32_t>(First),0,Vertices,Start,Primitives):static_cast<HRESULT>(leaf::Draw_Primitive_MF(Topology,First,Primitives));
    }
};
}
std::uintptr_t Draw_Pooled_Primitive_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,unsigned mode,int alternate,int cull,int quality,bool* submitted) {
    if(submitted)*submitted=false;
    programs::Draw program;
    detail::Primitive_Draw_Scope scope(mode,alternate,cull,quality,false,programs::mode && (mode==1 || mode==2) ? &program : nullptr);
    if(FAILED(scope.Status))return static_cast<std::uint32_t>(scope.Finish(scope.Status));
    Pooled_Draw_Range range(buffer,first,indices,start,vertices,primitives,topology);
    const auto result=range.Draw();
    if(submitted)*submitted=SUCCEEDED(result);
    return static_cast<std::uint32_t>(scope.Finish(result));
}
std::uintptr_t Draw_Pooled_Effect_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,void* effect) {
    if(!effect)return static_cast<std::uint32_t>(E_POINTER);
    Pooled_Draw_Range range(buffer,first,indices,start,vertices,primitives,topology);
    detail::Effect_Draw_Scope scope(effect);
    for(int pass=0;pass<scope.Count;++pass){
        auto result=scope.Begin_Pass(pass);if(FAILED(result))return static_cast<std::uint32_t>(result);
        result=range.Draw();const auto end=scope.End_Pass();
        if(FAILED(result))return static_cast<std::uint32_t>(result);
        if(FAILED(end))return static_cast<std::uint32_t>(end);
    }
    return scope.Finish();
}
}

namespace engine::graphics {
std::uintptr_t Draw_Pooled_Lit_Primitive_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,unsigned mode,int alternate,int cull,int quality,bool record){
 detail::Primitive_Draw_Scope scope(mode,alternate,cull,quality,true);if(FAILED(scope.Status))return static_cast<std::uint32_t>(scope.Finish(scope.Status));
 Pooled_Draw_Range range(buffer,first,indices,start,vertices,primitives,topology,true,record);return static_cast<std::uint32_t>(scope.Finish(range.Draw()));
}
std::uintptr_t Draw_Pooled_Lit_Effect_Range(int buffer,std::uint32_t first,int indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,int topology,void* effect){
 if(!effect)return static_cast<std::uint32_t>(E_POINTER);Pooled_Draw_Range range(buffer,first,indices,start,vertices,primitives,topology,true);
 detail::Effect_Draw_Scope scope(effect);for(int pass=0;pass<scope.Count;++pass){auto result=scope.Begin_Pass(pass);if(FAILED(result))return static_cast<std::uint32_t>(result);result=range.Draw();const auto end=scope.End_Pass();if(FAILED(result))return static_cast<std::uint32_t>(result);if(FAILED(end))return static_cast<std::uint32_t>(end);}return scope.Finish();
}
}
