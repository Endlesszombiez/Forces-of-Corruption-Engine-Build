#include "mesh_loading.hpp"
#include "game/simulation/work_profile.hpp"
#include "vertex_batch.hpp"
#include "game/application/development_session.hpp"
#include <chrono>
#include "mesh_collision.hpp"
#include "callback_queue.hpp"
#include "device.hpp"
#include "effect_instance.hpp"
#include "memory_usage.hpp"
#include "render_thread.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "game/model/vertex_types.hpp"
#include "game/model/vertex_formats.hpp"
#include "core/hook.hpp"
#include <cstdio>
#include <atomic>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
struct Uncharged_Delete {
 void operator()(alD3dMesh* mesh) const noexcept {if(mesh){mesh->Vertices=mesh->Primitives=0;mesh->Stride=0;delete mesh;}}
};
using Staged_Mesh=std::unique_ptr<alD3dMesh,Uncharged_Delete>;
using Bytes=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
Bytes Allocate_Bytes(std::size_t n){return Bytes(n?foundation::Allocate(n):nullptr,&foundation::Deallocate);}
std::uint32_t Remaining(ChunkReaderClass& r){
 if(r.Depth>0)return r.Cur_Chunk_Length()-static_cast<std::uint32_t>(r.Counters[r.Depth-1]);
 return r.Get_File_Size()-r.Get_Position();
}
struct Chunk_Scope {ChunkReaderClass& Reader;~Chunk_Scope(){Reader.Close_Chunk();}};
struct Collision_Delete {void operator()(Mesh_Collision_Data* p) const noexcept {if(p){Clear_Mesh_Collision_Data(p);foundation::Deallocate(p);}}};
template<class T> void Size_Array(game_stl::Vector<T>& v,std::uint32_t count){
 if(count>static_cast<std::uint32_t>(INT_MAX)/sizeof(T))throw std::length_error("Mesh collision array too large");
 game_stl::Vector<T> next{};
 if(count){next.First=static_cast<T*>(game_stl::Allocate_Bytes(static_cast<std::size_t>(count)*sizeof(T)));next.Last=next.End=next.First+count;}
 if(v.First)game_stl::Free_Storage(&v);v=next;
}
bool Read(ChunkReaderClass& r,void* p,std::size_t bytes){return bytes<=INT_MAX&&r.Read(p,static_cast<std::int32_t>(bytes),nullptr);}
bool Dimensions(const alD3dMesh& mesh,std::size_t& vb,std::size_t& ib){
 if(mesh.Vertices<0||mesh.Primitives<0)return false;
 auto* type=model::Get_Vertex_Type(mesh.Format);
 if(!type||mesh.Stride<type->Methods->Size(type))return false;
 vb=static_cast<std::size_t>(mesh.Vertices)*mesh.Stride;ib=static_cast<std::size_t>(mesh.Primitives)*6;
 return vb<=INT_MAX&&ib<=INT_MAX;
}
// Stage COM resources locally; no original allocator, memcpy or D3D wrapper.
template<class Interface> struct COM {
 Interface* P=nullptr;~COM(){if(P)P->Release();}
 Interface* Take(){return std::exchange(P,nullptr);}
};
template<class Interface> HRESULT Copy_Buffer(Interface* buffer,const void* source,UINT bytes){
 void* out=nullptr;auto result=buffer->Lock(0,bytes,&out,0);if(FAILED(result))return result;
 std::memcpy(out,source,bytes);return buffer->Unlock();
}
HRESULT Make_Vertex_Buffer(alD3dMesh& mesh,const void* bytes,std::size_t count,COM<IDirect3DVertexBuffer9>& out){
 if(!count)return S_OK;if(!Device())return D3DERR_INVALIDCALL;
 auto result=Device()->CreateVertexBuffer(static_cast<UINT>(count),0,mesh.FVF,D3DPOOL_MANAGED,&out.P,nullptr);
 return FAILED(result)?result:Copy_Buffer(out.P,bytes,static_cast<UINT>(count));
}
struct Mesh_Options {
 unsigned workers;
 bool profile;
};
Mesh_Options Mesh_Settings() noexcept {
 const unsigned processors=GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
 Mesh_Options options{processors>2 ? (std::min)(jobs::Max_Workers,processors/2u) : 0u,false};
 try {
  if(development::Background()) {
   const auto requested=development::Environment("EAW_FORK_WORKERS");
   if(requested.size()==1 && requested[0]>='0' && requested[0]<='4')
    options.workers=static_cast<unsigned>(requested[0]-'0');
   options.profile=development::Environment("EAW_FORK_MESH_METRICS")=="1";
  }
 } catch(...) {}
 return options;
}
bool Read_Vertices(alD3dMesh& mesh,ChunkReaderClass& r,unsigned record_size,Bytes& bytes){
 std::size_t vb=0,ib=0;if(!Dimensions(mesh,vb,ib))return false;
 const auto input_bytes=record_size?static_cast<std::size_t>(mesh.Vertices)*record_size:vb;
 if(input_bytes>Remaining(r))return false;
 bytes=Allocate_Bytes(vb);
 if(!record_size)return Read(r,bytes.get(),vb);
 auto* type=model::Get_Vertex_Type(mesh.Format);auto* destination=static_cast<std::uint8_t*>(bytes.get());
 // Retain only a bounded block. Chunk accounting, virtual file reads,
 // publication and upload stay on the caller. No source cursor on workers.
 const auto count=static_cast<unsigned>(mesh.Vertices);
 if(count>=256 && !r.Micro_Active){
  static const auto settings=Mesh_Settings();
  const auto capacity=(std::min)(count,8192u);
  auto input=std::unique_ptr<std::uint8_t[]>(new(std::nothrow) std::uint8_t[capacity*record_size]);
  if(input){
   using Clock=std::chrono::steady_clock;
   const auto begin=settings.profile ? Clock::now() : Clock::time_point{};
   unsigned offloaded=0;
   for(unsigned first=0;first<count;){
    const auto n=(std::min)(capacity,count-first);
    if(!Read(r,input.get(),n*record_size))return false;
    const Vertex_Batch block{*type,input.get(),destination,record_size,mesh.Stride};
    offloaded+=jobs::Ranges(block,n,1024).Join(settings.workers);
    destination+=std::size_t(n)*mesh.Stride;
    first+=n;
   }
   if(settings.profile){
    const auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-begin).count();
    std::fprintf(stderr,"Fork mesh count=%u workers=%u offloaded=%u ns=%lld\n",count,settings.workers,offloaded,ns);
   }
   return true;
  }
 }
 for(std::int32_t i=0;i<mesh.Vertices;++i){
  std::uint8_t general[144]{},legacy[128]{};
  if(record_size==128){if(!Read(r,legacy,sizeof legacy))return false;model::upgrade_legacy_vertex(general,legacy);}
  else if(!Read(r,general,sizeof general))return false;
  type->Methods->Pack(type,destination,general);destination+=mesh.Stride;
 }
 return true;
}
void Read_Converted_Chunk(void* object,void* reader,unsigned record_size){
 auto& mesh=*static_cast<alD3dMesh*>(object);auto& r=*static_cast<ChunkReaderClass*>(reader);
 if(FAILED(model::Initialize_Vertex_Types()))throw std::bad_alloc();
 Bytes bytes(nullptr,&foundation::Deallocate);if(!Read_Vertices(mesh,r,record_size,bytes))throw std::runtime_error("Invalid mesh vertex chunk");
 std::size_t vb=0,ib=0;Dimensions(mesh,vb,ib);
 if(mesh.Deferred){foundation::Deallocate(mesh.Deferred->Vertices);mesh.Deferred->Vertices=bytes.release();}
 else {COM<IDirect3DVertexBuffer9> staged;const auto result=Make_Vertex_Buffer(mesh,bytes.get(),vb,staged);if(FAILED(result))throw std::runtime_error("Mesh vertex upload failed");if(mesh.Vertex_Buffer)mesh.Vertex_Buffer->Release();mesh.Vertex_Buffer=staged.Take();}
}
std::int32_t Override_Type(void* source){
 if(!source)return -1;
 struct Link {void* Opaque;Link* Next;};
 auto* link=reinterpret_cast<Link*(*)(void*)>((*static_cast<void***>(source))[4])(source);
 for(;link;link=link->Next)if(static_cast<const void*>(link)==Effect_Instance_Type()){
  void* data=nullptr;std::memcpy(&data,static_cast<std::uint8_t*>(source)+0x30,8);if(!data)return -1;
  std::int32_t index;std::memcpy(&index,static_cast<std::uint8_t*>(data)+0x94,4);return index;
 }
 return -1;
}
bool Parse(alD3dMesh& mesh,ChunkReaderClass& r,void* source){
 const auto override_type=Override_Type(source);bool header=false,format=false,vertices=false,indices=false;
 mesh.Deferred=static_cast<Mesh_Deferred_Data*>(foundation::Allocate(sizeof(Mesh_Deferred_Data)));*mesh.Deferred={};
 while(r.Open_Chunk()){
  Chunk_Scope scope{r};switch(r.Cur_Chunk_Id()){
   case 0x1200:{
    std::unique_ptr<Mesh_Collision_Data,Collision_Delete> data(static_cast<Mesh_Collision_Data*>(foundation::Allocate(sizeof(Mesh_Collision_Data))));Initialize_Mesh_Collision_Data(data.get());
    if(!Load_Mesh_Collision_Chunks(data.get(),&r))return false;Collision_Delete{}(mesh.Collision);mesh.Collision=data.release();break;
   }
   case 0x10001:{
    std::uint32_t values[32]{};if(!Read(r,values,sizeof values)||values[0]>INT_MAX||values[1]>INT_MAX||vertices||indices)return false;
    mesh.Vertices=static_cast<std::int32_t>(values[0]);mesh.Primitives=static_cast<std::int32_t>(values[1]);header=true;break;
   }
   case 0x10002:{
    if(vertices)return false;std::string name;if(!r.Read_String(&name,nullptr))return false;
    auto index=model::Find_Vertex_Type(name.c_str());if(index==-1){std::fprintf(stderr,"Unrecognized mesh vertex type: %s; using alD3dVertNC\n",name.c_str());index=1;}
    if(override_type!=-1)index=override_type;auto* type=model::Get_Vertex_Type(index);if(!type)return false;
    mesh.Format=index;mesh.Stride=type->Methods->Size(type);mesh.FVF=type->Methods->Format(type);format=true;break;
   }
   case 0x10003:case 0x10005:case 0x10007:{
    if(!header||!format)return false;Bytes bytes(nullptr,&foundation::Deallocate);
    const auto id=r.Cur_Chunk_Id();if(!Read_Vertices(mesh,r,id==0x10003?0:id==0x10005?128:144,bytes))return false;
    foundation::Deallocate(mesh.Deferred->Vertices);mesh.Deferred->Vertices=bytes.release();vertices=true;break;
   }
   case 0x10004:{
    if(!header)return false;const auto n=static_cast<std::size_t>(mesh.Primitives)*6;if(n>INT_MAX||n>Remaining(r))return false;auto bytes=Allocate_Bytes(n);if(!Read(r,bytes.get(),n))return false;
    foundation::Deallocate(mesh.Deferred->Indices);mesh.Deferred->Indices=bytes.release();indices=true;break;
   }
   case 0x10006:{
    const auto bytes=r.Cur_Chunk_Length();if(bytes%4)return false;foundation::set_dword_vector_capacity(&mesh.Bones,bytes/4,1,0);if(!Read(r,mesh.Bones.Values,bytes))return false;break;
   }
   default:break;
  }
 }
 if(Remaining(r)!=0||!header||!format||(mesh.Vertices&&!vertices)||(mesh.Primitives&&!indices))return false;
 std::size_t vb=0,ib=0;if(!Dimensions(mesh,vb,ib))return false;
 auto* order=static_cast<const std::uint16_t*>(mesh.Deferred->Indices);
 for(std::size_t i=0;i<ib/2;++i)if(order[i]>=mesh.Vertices)return false;
 return true;
}
void Commit(alD3dMesh& destination,alD3dMesh& source){
 Release_Mesh_Storage(&destination);Clear_Mesh_CPU_Arrays(&destination.CPU);destination.Bones.Clear();
 destination.Vertices=source.Vertices;destination.Primitives=source.Primitives;destination.Format=source.Format;destination.FVF=source.FVF;destination.Stride=source.Stride;
 destination.Indices=std::exchange(source.Indices,nullptr);destination.Vertex_Buffer=std::exchange(source.Vertex_Buffer,nullptr);
 destination.Collision=std::exchange(source.Collision,nullptr);destination.Snapshot=std::exchange(source.Snapshot,nullptr);destination.Deferred=std::exchange(source.Deferred,nullptr);
 destination.Bones.Values=std::exchange(source.Bones.Values,nullptr);destination.Bones.Count=std::exchange(source.Bones.Count,0);destination.Bones.Capacity=std::exchange(source.Bones.Capacity,0);
 destination.CPU=source.CPU;source.CPU={};std::memcpy(destination.Centre,source.Centre,24);
 const auto bytes=destination.Stride*static_cast<std::uint32_t>(destination.Vertices)+static_cast<std::uint32_t>(destination.Primitives)*6u;
 *Memory_Usage_Field()+=static_cast<float>(static_cast<std::int32_t>(bytes));
}
struct Pending_Load {
 alD3dMesh* Destination;Staged_Mesh Stage;
 static void* operator new(std::size_t n){return foundation::Allocate(n);}
 static void operator delete(void* p) noexcept {foundation::Deallocate(p);}
 Pending_Load(alD3dMesh* p,Staged_Mesh stage):Destination(p),Stage(std::move(stage)){Destination->AddRef();}
 ~Pending_Load(){Destination->Release();}
};
void Complete_Load(void* pointer){
 auto job=std::unique_ptr<Pending_Load>(static_cast<Pending_Load*>(pointer));const auto result=Upload_Mesh_Storage(job->Stage.get());
 if(FAILED(result)){
  // The old mesh remains live. A throwing callback stops this drain, so the
  // retained job retries on a later drain, rather than spinning this cycle.
  Enqueue_Before(Complete_Load,job.get());job.release();throw std::runtime_error("Deferred mesh upload failed; queued for retry");
 }
 Commit(*job->Destination,*job->Stage);
}
}
bool Load_Mesh_Collision_Chunks(void* object,void* reader){
 if(!object||!reader)return false;auto& r=*static_cast<ChunkReaderClass*>(reader);
 Mesh_Collision_Data data{};Initialize_Mesh_Collision_Data(&data);
 struct Cleanup {Mesh_Collision_Data& Data;~Cleanup(){Clear_Mesh_Collision_Data(&Data);}} cleanup{data};
 bool records=false,words=false;
 while(r.Open_Chunk()){
  Chunk_Scope scope{r};switch(r.Cur_Chunk_Id()){
   case 0x1201:{
    std::int32_t rc=-1,wc=-1;while(r.Open_Micro_Chunk()){
     bool valid=true;switch(r.Cur_Micro_Chunk_Id()){
      case 0:valid=Read(r,data.Origin,12);break;case 1:valid=Read(r,data.Extents,12);break;
      case 2:valid=Read(r,&rc,4);break;case 3:valid=Read(r,&wc,4);break;default:break;
     }
     if(!r.Close_Micro_Chunk()||!valid)return false;
    }
    if(Remaining(r)||rc<0||wc<0)return false;
    if(static_cast<std::uint64_t>(rc)*10+static_cast<std::uint64_t>(wc)*2>r.Get_File_Size()-r.Get_Position())return false;
    Size_Array(data.Records,static_cast<std::uint32_t>(rc));Size_Array(data.Words,static_cast<std::uint32_t>(wc));break;
   }
   case 0x1202:if(!Read(r,data.Records.First,data.Records.size()*10))return false;records=true;break;
   case 0x1203:if(!Read(r,data.Words.First,data.Words.size()*2))return false;words=true;break;
   default:break;
  }
 }
 if(Remaining(r)||(data.Records.size()&&!records)||(data.Words.size()&&!words))return false;
 auto& destination=*static_cast<Mesh_Collision_Data*>(object);Clear_Mesh_Collision_Data(&destination);
 std::memcpy(destination.Origin,data.Origin,24);destination.Records=data.Records;destination.Words=data.Words;data.Records={};data.Words={};return true;
}
HRESULT Upload_Mesh_Storage(void* object){
 if(!object)return E_POINTER;auto& mesh=*static_cast<alD3dMesh*>(object);
 if(!Is_Render_Thread())return D3DERR_INVALIDCALL;
 try{
  if(!mesh.Deferred)return Read_Mesh_CPU_Arrays(&mesh);
  const auto init=model::Initialize_Vertex_Types();if(FAILED(init))return init;
  std::size_t vb=0,ib=0;if(!Dimensions(mesh,vb,ib))return E_INVALIDARG;
  if((vb&&!mesh.Deferred->Vertices)||(ib&&!mesh.Deferred->Indices))return E_POINTER;
  Staged_Mesh next(new alD3dMesh);next->Vertices=mesh.Vertices;next->Primitives=mesh.Primitives;next->Format=mesh.Format;next->FVF=mesh.FVF;next->Stride=mesh.Stride;
  COM<IDirect3DIndexBuffer9> index;COM<IDirect3DVertexBuffer9> vertex;
  if(ib){if(!Device())return D3DERR_INVALIDCALL;auto result=Device()->CreateIndexBuffer(static_cast<UINT>(ib),0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&index.P,nullptr);if(FAILED(result))return result;result=Copy_Buffer(index.P,mesh.Deferred->Indices,static_cast<UINT>(ib));if(FAILED(result))return result;}
  auto result=Make_Vertex_Buffer(mesh,mesh.Deferred->Vertices,vb,vertex);if(FAILED(result))return result;
  next->Indices=index.Take();next->Vertex_Buffer=vertex.Take();result=Read_Mesh_CPU_Arrays(next.get());if(FAILED(result))return result;
  if(mesh.Indices)mesh.Indices->Release();if(mesh.Vertex_Buffer)mesh.Vertex_Buffer->Release();Clear_Mesh_CPU_Arrays(&mesh.CPU);
  if(mesh.Snapshot){Clear_Mesh_Snapshot(mesh.Snapshot);foundation::Deallocate(mesh.Snapshot);mesh.Snapshot=nullptr;}
  mesh.Indices=std::exchange(next->Indices,nullptr);mesh.Vertex_Buffer=std::exchange(next->Vertex_Buffer,nullptr);mesh.CPU=next->CPU;next->CPU={};std::memcpy(mesh.Centre,next->Centre,24);
  foundation::Deallocate(mesh.Deferred->Indices);foundation::Deallocate(mesh.Deferred->Vertices);foundation::Deallocate(mesh.Deferred);mesh.Deferred=nullptr;return S_OK;
 }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
}
std::uint32_t Upload_Mesh_Storage_Entry(void* object){return static_cast<std::uint32_t>(Upload_Mesh_Storage(object));}
bool Load_Mesh_Chunks(void* object,ChunkReaderClass* reader,void* source){
 if(!object||!reader)return false;auto* mesh=static_cast<alD3dMesh*>(object);
 const auto init=model::Initialize_Vertex_Types();if(FAILED(init))throw std::bad_alloc();
 Staged_Mesh next(new alD3dMesh);if(!Parse(*next,*reader,source))return false;
 if(Is_Render_Thread()){
  const engine::simulation::Work_Profile::Sample upload_time;
  const auto status=Upload_Mesh_Storage(next.get());
  upload_time.Finish(engine::simulation::Work_Profile::AssetUpload);
  if(FAILED(status))return false;Commit(*mesh,*next);return true;
 }
 if(!std::atomic_ref<std::uint32_t>(mesh->RefCount).load(std::memory_order_acquire))return false;
 auto job=std::unique_ptr<Pending_Load>(new Pending_Load(mesh,std::move(next)));Enqueue_Before(Complete_Load,job.get());job.release();return true;
}
alD3dMesh* Create_General_Mesh(const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds){
 std::unique_ptr<alD3dMesh> mesh(new alD3dMesh);
 if(!Create_Mesh_From_General(mesh.get(),vertices,count,indices,index_count,source,bounds))return nullptr;
 return mesh.release();
}
bool Create_Mesh_From_General(void* object,const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds){
 if(!object||count<0||index_count<0||index_count%3||(count&&!vertices)||(index_count&&!indices))return false;
 if(FAILED(model::Initialize_Vertex_Types()))throw std::bad_alloc();
 Staged_Mesh next(new alD3dMesh);next->Vertices=count;next->Primitives=index_count/3;
 const auto override_type=Override_Type(source);next->Format=override_type==-1?model::Find_Vertex_Type("alD3dVertNU2C"):override_type;
 auto* type=model::Get_Vertex_Type(next->Format);if(!type)return false;next->Stride=type->Methods->Size(type);next->FVF=type->Methods->Format(type);
 std::size_t vb=0,ib=0;if(!Dimensions(*next,vb,ib))return false;
 const auto* order=static_cast<const std::uint16_t*>(indices);for(int i=0;i<index_count;++i)if(order[i]>=count)return false;
 next->Deferred=static_cast<Mesh_Deferred_Data*>(foundation::Allocate(sizeof(Mesh_Deferred_Data)));*next->Deferred={};
 next->Deferred->Vertices=Allocate_Bytes(vb).release();next->Deferred->Indices=Allocate_Bytes(ib).release();
 auto* packed=static_cast<std::uint8_t*>(next->Deferred->Vertices);const auto* general=static_cast<const std::uint8_t*>(vertices);
 for(int i=0;i<count;++i)type->Methods->Pack(type,packed+static_cast<std::size_t>(i)*next->Stride,general+static_cast<std::size_t>(i)*144);
 if(ib)std::memcpy(next->Deferred->Indices,indices,ib);
 // Procedural creation returns completed GPU data; callers use the renderer.
 if(FAILED(Upload_Mesh_Storage(next.get())))return false;if(bounds)Build_Mesh_Bounds(next.get());Commit(*static_cast<alD3dMesh*>(object),*next);return true;
}
void Read_Mesh_Raw_Chunk(void* object,void* reader){Read_Converted_Chunk(object,reader,0);}
std::uintptr_t Read_Mesh_Index_Chunk(void* object,void* reader){
 auto& mesh=*static_cast<alD3dMesh*>(object);auto& r=*static_cast<ChunkReaderClass*>(reader);
 if(mesh.Primitives<0||static_cast<std::uint64_t>(mesh.Primitives)*6>INT_MAX)throw std::length_error("Invalid mesh index count");
 const auto bytes=static_cast<std::size_t>(mesh.Primitives)*6;if(bytes>Remaining(r))throw std::runtime_error("Short mesh index chunk");
 auto data=Allocate_Bytes(bytes);if(!Read(r,data.get(),bytes))throw std::runtime_error("Invalid mesh index chunk");
 if(mesh.Deferred){foundation::Deallocate(mesh.Deferred->Indices);mesh.Deferred->Indices=data.release();return 0;}
 COM<IDirect3DIndexBuffer9> buffer;if(bytes){if(!Device())throw std::runtime_error("Mesh index upload has no device");auto status=Device()->CreateIndexBuffer(static_cast<UINT>(bytes),0,D3DFMT_INDEX16,D3DPOOL_MANAGED,&buffer.P,nullptr);if(SUCCEEDED(status))status=Copy_Buffer(buffer.P,data.get(),static_cast<UINT>(bytes));if(FAILED(status))throw std::runtime_error("Mesh index upload failed");}
 if(mesh.Indices)mesh.Indices->Release();mesh.Indices=buffer.Take();return 0;
}
alD3dMesh* Create_Loaded_Mesh(ChunkReaderClass* reader,void* source){
 engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetMesh);
 auto mesh=std::unique_ptr<alD3dMesh>(new alD3dMesh);mesh->AddRef();if(!Load_Mesh_Chunks(mesh.get(),reader,source))return nullptr;return mesh.release();
}
void Read_Mesh_General_Chunk(void* object,void* reader){Read_Converted_Chunk(object,reader,144);}
void Read_Mesh_Legacy_Chunk(void* object,void* reader){Read_Converted_Chunk(object,reader,128);}
}
REIMPL_REPLACE(0x140187d40,engine::graphics::Load_Mesh_Chunks);
REIMPL_REPLACE(0x14013dfa0,engine::graphics::Create_Loaded_Mesh);
REIMPL_REPLACE(0x1401887a0,engine::graphics::Upload_Mesh_Storage_Entry);
REIMPL_REPLACE(0x1401a28b0,engine::graphics::Load_Mesh_Collision_Chunks);
REIMPL_REPLACE(0x140189800,engine::graphics::Read_Mesh_General_Chunk);
REIMPL_REPLACE(0x140189630,engine::graphics::Read_Mesh_Legacy_Chunk);
REIMPL_REPLACE(0x1401869c0,engine::graphics::Create_Mesh_From_General);
REIMPL_REPLACE(0x1401893d0,engine::graphics::Read_Mesh_Raw_Chunk);
REIMPL_REPLACE(0x140189500,engine::graphics::Read_Mesh_Index_Chunk);

REIMPL_REPLACE(0x14013def0,engine::graphics::Create_General_Mesh);
