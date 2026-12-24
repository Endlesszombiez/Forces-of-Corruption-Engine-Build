#include "model_loading.hpp"
#include "mesh_loading.hpp"
#include "callback_queue.hpp"
#include "render_thread.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/foundation/memory.hpp"
#include <algorithm>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <unordered_map>
#include <utility>
namespace engine::graphics {
namespace {
struct Invalid {};
void Require(bool value){if(!value)throw Invalid{};}
std::uint32_t Remaining(ChunkReaderClass& r){Require(r.Depth>0&&r.Depth<=256&&!r.Micro_Active);auto consumed=r.Counters[r.Depth-1];Require(consumed>=0&&static_cast<unsigned>(consumed)<=r.Cur_Chunk_Length());return r.Cur_Chunk_Length()-consumed;}
struct Chunk {ChunkReaderClass& Reader;bool Open=true;void Close(){Require(Reader.Close_Chunk());Open=false;}~Chunk(){if(Open)Reader.Close_Chunk();}};
struct Header {std::int32_t Count;float Minimum[3],Maximum[3];std::uint32_t Unknown;std::int32_t Flag,Special;std::byte Remainder[0x58];};
static_assert(sizeof(Header)==0x80);
struct Assembly {std::string Name;Mesh_Submeshes Parts;float Centre[3],Extent[3];std::int32_t Alternate,LOD,First_Bone=0;std::uint8_t Header_Flags=0;bool Skin=false;};
struct Generation {std::uint64_t Value=0;std::size_t Pending=0;};
std::mutex requests_lock;std::unordered_map<void*,Generation> requests;
void Supersede(void* target){std::lock_guard guard(requests_lock);if(auto i=requests.find(target);i!=requests.end())++i->second.Value;}
void Commit(Renderable_Mesh_Fields& target,Assembly& next){
 Clear_Submeshes(&target.Submeshes);std::swap(target.Submeshes.Data,next.Parts.Data);std::swap(target.Submeshes.Count,next.Parts.Count);std::swap(target.Submeshes.Capacity,next.Parts.Capacity);target.Name.swap(next.Name);
 target.Alternate=next.Alternate;target.LOD=next.LOD;target.First_Bone=next.First_Bone;
 std::memcpy(target.Centre,next.Centre,12);std::memcpy(target.Half_Extent,next.Extent,12);
 target.Flags=static_cast<std::uint8_t>((target.Flags&0x7e)|next.Header_Flags|0x10);target.Mesh_Flags=static_cast<std::uint8_t>((target.Mesh_Flags&~8u)|(next.Skin?8u:0u));
}
HRESULT Assemble(void* object,ChunkReaderClass& r,const Model_Load_Options& options,std::uint64_t ticket=0) noexcept {
 try{
  Require(r.Cur_Chunk_Id()==0x400&&Remaining(r)==r.Cur_Chunk_Length());Assembly next;
  Require(r.Open_Chunk());{Chunk chunk{r};Require(r.Cur_Chunk_Id()==0x401&&r.Read_String(&next.Name,nullptr));chunk.Close();}
  Header header{};Require(r.Open_Chunk());{Chunk chunk{r};Require(r.Cur_Chunk_Id()==0x402&&r.Cur_Chunk_Length()==sizeof header&&r.Read(&header,sizeof header,nullptr));chunk.Close();}
  Require(header.Count>=0&&static_cast<std::uint64_t>(header.Count)<=Remaining(r)/8);
  for(unsigned a=0;a<3;++a){Require(std::isfinite(header.Minimum[a])&&std::isfinite(header.Maximum[a]));next.Centre[a]=(header.Maximum[a]+header.Minimum[a])*.5f;next.Extent[a]=std::fabs(header.Maximum[a]-header.Minimum[a])*.5f;Require(std::isfinite(next.Centre[a])&&std::isfinite(next.Extent[a]));}
  next.Header_Flags=static_cast<std::uint8_t>((header.Flag==1?1:0)|(header.Special==1?0x80:0));next.LOD=Parse_Mesh_LOD(next.Name.c_str());next.Alternate=Parse_Mesh_Alternate(next.Name.c_str());Resize_Submeshes(&next.Parts,header.Count,1,0);
  int current=0;
  while(Remaining(r)){
   Require(r.Open_Chunk());Chunk chunk{r};const auto id=r.Cur_Chunk_Id();
   if(id==0x10100){
    Require(current<header.Count&&!next.Parts.Data[current].Effect);alD3dEffectInstance* effect=nullptr;const auto status=Create_Loaded_Effect_Instance(r,options.Material,&effect);if(FAILED(status))return status;
    next.Parts.Data[current].Effect=effect;effect->AddRef();if(options.Low_Memory&&effect->Phase==6&&!(next.Header_Flags&0x80))return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
   }else if(id==0x10000){
    Require(current<header.Count);auto* mesh=Create_Loaded_Mesh(&r,next.Parts.Data[current].Effect);Require(mesh);next.Parts.Data[current].Mesh=mesh;++current;
   }
   chunk.Close();
  }
  Require(current==header.Count);
  for(int i=0;i<next.Parts.Count;++i){auto& part=next.Parts.Data[i];auto* mesh=static_cast<alD3dMesh*>(part.Mesh);Require(mesh);const bool skin=Mesh_Has_Skin(mesh);next.Skin|=skin;
   if(!part.Effect){alD3dEffectInstance* effect=nullptr;const auto status=Create_Gloss_Effect(skin,options.Material.Shader,options.Material.May_Load,&effect);if(FAILED(status))return status;part.Effect=effect;effect->AddRef();}
   static_cast<alD3dEffectInstance*>(part.Effect)->Set_Context(mesh);
  }
  if(next.Skin&&next.Parts.Count){const auto* mesh=static_cast<alD3dMesh*>(next.Parts.Data[0].Mesh);for(int i=0;i<Mesh_Bone_Count(mesh);++i){const auto value=Mesh_Bone_Index(mesh,i);if(value){next.First_Bone=static_cast<std::int32_t>(value);break;}}}
  if(ticket){std::lock_guard guard(requests_lock);auto i=requests.find(object);if(i==requests.end()||i->second.Value!=ticket)return S_FALSE;Commit(*static_cast<Renderable_Mesh_Fields*>(object),next);}
  else Commit(*static_cast<Renderable_Mesh_Fields*>(object),next);
  return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
struct Pending_Model {
 void* Target;RefCountClass* Owner=nullptr;RAMFileClass File;Model_Load_Options Options;std::string Low_Texture;std::uint64_t Ticket=0;bool Registered=false;
 static void* operator new(std::size_t n){return foundation::Allocate(n);}static void operator delete(void* p) noexcept{foundation::Deallocate(p);}
 Pending_Model(void* target,const Model_Load_Options& options):Target(target),Options(options){if(options.Material.Low_Detail_Texture){Low_Texture=options.Material.Low_Detail_Texture;Options.Material.Low_Detail_Texture=Low_Texture.c_str();}}
 ~Pending_Model(){if(Registered){std::lock_guard guard(requests_lock);auto i=requests.find(Target);if(i!=requests.end()&&!--i->second.Pending)requests.erase(i);}if(Owner)Owner->Release();}
};
void Complete(void* pointer){
 std::unique_ptr<Pending_Model> job(static_cast<Pending_Model*>(pointer));
 {std::lock_guard guard(requests_lock);auto i=requests.find(job->Target);if(i==requests.end()||i->second.Value!=job->Ticket)return;}
 Require(job->File.Seek(0,FILE_SEEK_SET)==0);ChunkReaderClass reader(&job->File);Require(reader.Open_Chunk());const auto status=Assemble(job->Target,reader,job->Options,job->Ticket);reader.Close_Chunk();if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Queued model assembly failed");
}
HRESULT Queue(void* target,ChunkReaderClass& reader,const Model_Load_Options& options){
 const auto bytes=Remaining(reader);Require(bytes==reader.Cur_Chunk_Length()&&bytes<=INT_MAX-8);auto* owner=static_cast<RefCountClass*>(target);if(!std::atomic_ref<std::uint32_t>(owner->RefCount).load(std::memory_order_acquire))return E_INVALIDARG;
 auto job=std::unique_ptr<Pending_Model>(new Pending_Model(target,options));Require(job->File.Open(FILE_ACCESS_WRITE,false));ChunkHeader header{reader.Cur_Chunk_Id(),bytes|kChunkHasSubchunks};Require(job->File.Write(&header,8)==8);
 const auto length=static_cast<int>(bytes+8);if(length>job->File.Capacity)job->File.Grow_Buffer(length-job->File.Capacity);Require(reader.Read(static_cast<std::byte*>(job->File.Buffer)+8,static_cast<int>(bytes),nullptr));job->File.Length=length;Require(job->File.Open(FILE_ACCESS_READ,false));owner->AddRef();job->Owner=owner;
 {std::lock_guard guard(requests_lock);auto& generation=requests[target];const auto previous=generation.Value;job->Ticket=++generation.Value;++generation.Pending;
  try{Enqueue_Before(Complete,job.get());job->Registered=true;}catch(...){generation.Value=previous;if(!--generation.Pending)requests.erase(target);throw;}
 }
 job.release();return S_FALSE;
}
}
HRESULT Load_Renderable_Mesh(void* target,ChunkReaderClass& reader,const Model_Load_Options& options) noexcept {
 if(!target)return E_POINTER;
 try{if(!Is_Render_Thread())return Queue(target,reader,options);Supersede(target);return Assemble(target,reader,options);}
 catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
}
