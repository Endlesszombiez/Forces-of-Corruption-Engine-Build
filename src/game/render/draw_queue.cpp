#include "game/foundation/reference_fixups.hpp"
#include "draw_queue.hpp"
#include "draw_text.hpp"
#include "game/text/text_record.hpp"
#include "primitive_buffers.hpp"
#include "overlay_snapshot.hpp"
#include "transparent_pass.hpp"
#include "stream_drawing.hpp"
#include "render_thread.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "texture_wrapper.hpp"
#include "texture.hpp"
#include "transform_state.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::graphics {
Draw_Queue& Queued_Draw_Primitives(){static Draw_Queue queue;return queue;}
namespace {
bool flushing=false,legacy_locked=false;
void Finish_Aborted_Reservation()noexcept{if(auto* pool=Primitive_Vertex_Buffers_24()){pool->Offset=pool->End;pool->Cursor=pool->Count;}Unlock_Primitive_Vertex_24();}
void Mutation(){if(flushing)throw std::logic_error("Draw queue mutation during flush");}
void Renderer(){if(!Is_Render_Thread())throw std::logic_error("Draw queue flush requires renderer thread");if(!Device())throw std::runtime_error("Draw queue requires a device");}
void Require(HRESULT result){if(FAILED(result))throw std::runtime_error("Queued primitive GPU operation failed");}
void Reserve(unsigned count){auto& q=Queued_Draw_Primitives();if(static_cast<std::uint64_t>(q.Count())+count>static_cast<unsigned>(q.VectorMax)){const auto cap=static_cast<unsigned>(q.VectorMax);foundation::resize_trivial_vector(q.Storage(),(std::max)(cap+(std::max)(cap/10,10u),static_cast<unsigned>(q.Count())+count),false,true);}}
void Consume(int count)noexcept{if(!count)return;auto& q=Queued_Draw_Primitives();std::move(q.Vector+count,q.Vector+q.Count(),q.Vector);q.ActiveCount-=count;}
template<class Fn> Fn Slot(void* self,unsigned index){return reinterpret_cast<Fn>((*static_cast<void***>(self))[index]);}
struct Quad{TextureClass* Texture;unsigned Blend;int End;};
struct Prepared {
 std::unique_ptr<Quad,decltype(&foundation::Deallocate)> Quads{nullptr,foundation::Deallocate};int Count=0,SourceCount=0;
 overlay::Input* Inputs=nullptr;
 Prepared(){text::Prepare_Text_Record_Owners();auto& q=Queued_Draw_Primitives();SourceCount=q.Count();if(!SourceCount)return;
  Quads.reset(static_cast<Quad*>(foundation::Allocate(static_cast<std::size_t>(SourceCount)*(sizeof(Quad)+sizeof(overlay::Input)))));
  Inputs=reinterpret_cast<overlay::Input*>(Quads.get()+SourceCount);
  for(int i=0;i<SourceCount;++i){auto* p=q[i];if(Empty_Draw_Text(p) || !Draw_Primitive_Has_Color(p))continue;auto& quad=Quads.get()[Count++];quad.Blend=p->Blend;if(quad.Blend>=14)throw std::out_of_range("Primitive blend mode");quad.Texture=Slot<TextureClass*(*)(void*)>(p,18)(p);quad.End=i+1;
   auto& input=Inputs[Count-1];
   for(int c=0;c<4;++c){
    input.upper[c]=Slot<const float*(*)(void*)>(p,6)(p)[c];
    input.lower[c]=Slot<const float*(*)(void*)>(p,7)(p)[c];
   }
   input.opacity=p->Opacity;
   input.additive=p->Blend==1;
   Slot<void(*)(void*,float*,float*,float*,float*)>(p,19)(p,&input.left,&input.right,&input.top,&input.bottom);
   auto& xy=input.xy;
   std::fill_n(xy,8,0.f);
   if(p->Rectangle){float x0,x1,y0,y1;Slot<void(*)(void*,float*,float*,float*,float*)>(p,20)(p,&x0,&x1,&y0,&y1);xy[0]=x0;xy[1]=y1;xy[2]=x1;xy[3]=y1;xy[4]=x1;xy[5]=y0;xy[6]=x0;xy[7]=y0;}
   else Slot<void(*)(void*,float*)>(p,21)(p,xy);
  }
 }
};
constexpr int max_quads=16383;
void Upload(const overlay::Input* quads,int count,int* buffer,unsigned* first){
 if(count<=0 || count>max_quads)throw std::length_error("Queued primitive batch exceeds ring capacity");
 Lock_Primitive_Vertex_24(count*4,buffer);if(*buffer<0)throw std::runtime_error("Cannot lock queued primitive vertices");
 struct Unlock{bool Active=true;~Unlock(){if(Active)Finish_Aborted_Reservation();}} unlock;
 void* output=nullptr;int offset=-1;Advance_Primitive_Vertex_24(count*4,&output,&offset);if(!output || offset<0)throw std::runtime_error("Cannot advance queued primitive vertices");
 overlay::Expand(quads,count,output);
 const auto result=Unlock_Primitive_Vertex_24();unlock.Active=false;Require(result);*first=static_cast<unsigned>(offset);
}
void Draw(const Quad& quad,int count,int buffer,unsigned first,int quality,bool* submitted=nullptr){
 auto* native=quad.Texture?quad.Texture->Resource:nullptr;Require(leaf::Set_Cached_Texture_LY(0,native?native->Native_Texture():nullptr));
 for(unsigned state:{1u,2u}){const bool same=Device_Cache_Field<unsigned,0x4e0>()[state]==1;const auto result=leaf::Cache_Sampler_State_MF(0,state,1);if(!same)Require(static_cast<HRESULT>(result));}
 constexpr unsigned identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;
 Require(static_cast<HRESULT>(Draw_Pooled_Primitive_Range(buffer,first,-1,0,count*4,count,4,quad.Blend,1,0,quality,submitted)));
}
int Batch_End(const Prepared& p,int start){int end=start+1;while(end<p.Count && end-start<max_quads && p.Quads.get()[end].Blend==p.Quads.get()[start].Blend && p.Quads.get()[end].Texture==p.Quads.get()[start].Texture)++end;return end;}
}
void Require_Draw_Queue_Mutation(){Mutation();}
void* Queue_Draw_Primitive(void* self){Mutation();Reserve(1);auto& q=Queued_Draw_Primitives();q.Vector[q.ActiveCount++]=static_cast<Draw_Primitive*>(self);return q.Vector;}
void Queue_Draw_Primitives(void* const* items,unsigned count){Mutation();Reserve(count);auto& q=Queued_Draw_Primitives();for(unsigned i=0;i<count;++i)q.Vector[q.ActiveCount++]=static_cast<Draw_Primitive*>(items[i]);}
void Queue_Draw_Primitive_Pair(void* first,void* second){Mutation();Reserve(second?2:1);auto& q=Queued_Draw_Primitives();q.Vector[q.ActiveCount++]=static_cast<Draw_Primitive*>(first);if(second)q.Vector[q.ActiveCount++]=static_cast<Draw_Primitive*>(second);}
bool Remove_Queued_Draw_Primitive(void* self){Mutation();auto& q=Queued_Draw_Primitives();const auto old=q.Count();int first=0;while(first<old && q[first]!=self)++first;if(first==old)return false;
 foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(q.Vector+first),static_cast<std::size_t>(old-first)*sizeof(void*));
 int out=first;for(int i=first;i<old;++i)if(q[i]!=self)q.Vector[out++]=q[i];for(int i=out;i<old;++i)q.Vector[i]=nullptr;q.ActiveCount=out;return true;
}
void Finalize_Draw_Queue(){Mutation();Queued_Draw_Primitives().Clear();}
std::int32_t Count_Queued_Primitives(int* first,int* second){Renderer();text::Prepare_Text_Record_Owners();if(legacy_locked)throw std::logic_error("Queued vertex reservation already active");int count=0;auto& q=Queued_Draw_Primitives();for(int i=0;i<q.Count();++i)if(!Empty_Draw_Text(q[i]) && Draw_Primitive_Has_Color(q[i]))++count;if(!count){*first=*second=-1;return 0;}if(count>max_quads)throw std::length_error("Use split draw queue flush for large queues");Lock_Primitive_Vertex_24(count*4,first);if(*first<0)throw std::runtime_error("Cannot lock queued vertices");legacy_locked=true;return count;}
std::int32_t Write_Queued_Primitive_Vertices(int count,int* next){
 if(!legacy_locked){if(!count)return 0;throw std::logic_error("Queued vertex reservation missing");}
 if(!Is_Render_Thread())throw std::logic_error("Queued vertex write requires renderer thread");
 try{Renderer();if(count<=0)throw std::length_error("Queued vertex count changed");Prepared p;if(count!=p.Count || count>max_quads)throw std::length_error("Queued vertex count changed");void* output=nullptr;Advance_Primitive_Vertex_24(count*4,&output,next);if(!output || *next<0)throw std::runtime_error("Queued vertex range missing");overlay::Expand(p.Inputs,count,output);}catch(...){Finish_Aborted_Reservation();legacy_locked=false;throw;}const auto result=Unlock_Primitive_Vertex_24();legacy_locked=false;Require(result);return result;}
void Draw_Queued_Primitive_Batches(int buffer,unsigned first,int quality){Renderer();Prepared p;for(int i=0;i<p.Count;){const auto end=Batch_End(p,i);Draw(p.Quads.get()[i],end-i,buffer,first+i*4,quality);i=end;}}
void Flush_Draw_Queue(int quality){if(!Queued_Draw_Primitives().Count())return;Renderer();if(legacy_locked)throw std::logic_error("Queued vertex reservation still active");if(flushing)throw std::logic_error("Recursive draw queue flush");struct Scope{Scope(){flushing=true;}~Scope(){flushing=false;}} scope;
 Prepared p;
 // All callbacks have returned. One contiguous reservation covers this
 // layer, while native effect, texture and consumption order stay on ACT.
 auto* pool=Primitive_Vertex_Buffers_24();
 const bool published=p.Count && frames::Transparent_Pass::Can_Publish_Overlay() &&
     overlay::Publish(pool,p.Inputs,p.Count);
 const int stream=published ? pool->Current : -1;
 const unsigned base=published ? unsigned(pool->Offset-p.Count*4) : 0;
 frames::Transparent_Pass layer(frames::Transparent_Pass::Overlay{published});
 int consumed=0;
 for(int i=0;i<p.Count;){
 const auto end=Batch_End(p,i);
 int buffer=stream;
 unsigned first=base+4*i;
 if(!published) Upload(p.Inputs+i,end-i,&buffer,&first);
 else if(frames::capturing) ++frames::capturing->result.overlay.groups;
 const auto upto=p.Quads.get()[end-1].End;bool submitted=false;
 try{Draw(p.Quads.get()[i],end-i,buffer,first,quality,&submitted);}catch(...){if(submitted)Consume(upto-consumed);throw;}
 Consume(upto-consumed);consumed=upto;i=end;}
 Consume(p.SourceCount-consumed);
}
namespace {void Initialize_Queue(){(void)Queued_Draw_Primitives();}}
REIMPL_REPLACE(0x140016e70,Initialize_Queue);
REIMPL_REPLACE(0x1407eea00,Finalize_Draw_Queue);
}
