#include "terrain_material.hpp"
#include "texture.hpp"
#include "texture_cache.hpp"
#include "texture_policy.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <windows.h>
namespace engine::graphics {
namespace {
void Empty(Terrain_Material& m)noexcept{std::memset(&m,0,sizeof m);game_stl::Construct_Empty(&m.Name);game_stl::Construct_Empty(&m.Normal_Name);}
void Assign(game_stl::String& to,const char* from,std::size_t length){
 if(length<16){game_stl::Tidy(&to);std::memcpy(to.Buffer,from,length);to.Buffer[length]=0;to.Size=length;return;}
 auto* p=static_cast<char*>(game_stl::Allocate_Bytes(length+1));std::memcpy(p,from,length);p[length]=0;game_stl::Tidy(&to);to.Pointer=p;to.Size=to.Capacity=length;
}
void Bind(alD3dTexture*& to,alD3dTexture* value){if(to==value)return;if(value)value->AddRef();auto* old=to;to=value;if(old)old->Release();}
struct Record {
 Terrain_Material Value;
 Record(){Empty(Value);}
 explicit Record(Texture_Cache& cache){Construct_Terrain_Material(&Value,cache);}
 ~Record(){Destroy_Terrain_Material(&Value);}
};
void Check(const Terrain_Material_Vector& v){if(v.ActiveCount<0||v.VectorMax<v.ActiveCount||(v.VectorMax&&!v.Vector))throw std::invalid_argument("Malformed terrain material vector");}
void Free(Terrain_Material* p,int capacity,bool heap){
 if(!p)return;for(int i=capacity;i>0;--i)Destroy_Terrain_Material(p+i-1);
 if(heap)HeapFree(GetProcessHeap(),0,p);else foundation::Deallocate(reinterpret_cast<std::uint64_t*>(p)-1);
}
struct Vector {
 Terrain_Material_Vector Value{};
 ~Vector(){Clear_Terrain_Material_Vector(&Value);}
};
void Swap(Terrain_Material_Vector& a,Terrain_Material_Vector& b)noexcept{
 auto* data=a.Vector;const auto count=a.ActiveCount,capacity=a.VectorMax;const bool heap=a.IsAllocated!=0;
 a.Vector=b.Vector;a.ActiveCount=b.ActiveCount;a.VectorMax=b.VectorMax;a.IsAllocated=b.IsAllocated;
 b.Vector=data;b.ActiveCount=count;b.VectorMax=capacity;b.IsAllocated=heap?-1:0;
}
void Allocate(Terrain_Material_Vector& v,int capacity,Texture_Cache& cache){
 if(capacity<0||capacity>0x3fffffff)throw std::length_error("Terrain material capacity exceeded");if(!capacity)return;
 const auto bytes=std::size_t(capacity)*sizeof(Terrain_Material);const bool heap=v.IsAllocated!=0;
 void* block=heap?HeapAlloc(GetProcessHeap(),0,bytes):foundation::Allocate(bytes+8);if(!block)throw std::bad_alloc();
 auto* entries=heap?static_cast<Terrain_Material*>(block):reinterpret_cast<Terrain_Material*>(static_cast<std::uint64_t*>(block)+1);
 if(!heap)*static_cast<std::uint64_t*>(block)=std::uint64_t(capacity);
 int initialized=0;try{for(;initialized<capacity;++initialized)Construct_Terrain_Material(entries+initialized,cache);}
 catch(...){Free(entries,initialized,heap);throw;}
 v.Vector=entries;v.VectorMax=capacity;v.ActiveCount=0;
}
void** Table(){static void* table[]={reinterpret_cast<void*>(&Delete_Terrain_Material_Vector)};return table;}
bool End(const ChunkReaderClass& r){if(r.Depth>0)return r.Counters[r.Depth-1]==int(r.Headers[r.Depth-1].Size&0x7fffffffu);return r.File&&r.File->Tell()==r.File->Size();}
enum class Read_Result {End,Loaded,Invalid};
struct Chunk_Scope {ChunkReaderClass& Reader;bool Active=true;~Chunk_Scope(){if(Active)Reader.Close_Chunk();}bool Close(){Active=false;return Reader.Close_Chunk();}};
Read_Result Read_Record(Terrain_Material& value,ChunkReaderClass& reader,Texture_Cache& cache,bool low){
 if(!reader.Open_Chunk())return End(reader)?Read_Result::End:Read_Result::Invalid;
 Chunk_Scope scope{reader};if(reader.Cur_Chunk_Id()!=3){scope.Close();return Read_Result::End;}
 Record pending;Copy_Terrain_Material(&pending.Value,&value);auto& m=pending.Value;
 while(!End(reader)){
  if(!reader.Open_Micro_Chunk())return Read_Result::Invalid;
  bool ok=true;
  switch(reader.Cur_Micro_Chunk_Id()){
  case 6:ok=reader.Read(&m.Shininess,4,nullptr);break;case 7:ok=reader.Read(&m.Scale,4,nullptr);break;
  case 8:ok=reader.Read(&m.AngleA,4,nullptr);break;case 9:ok=reader.Read(&m.AngleB,4,nullptr);break;
  case 10:ok=reader.Read_Three_Dwords(m.Diffuse,nullptr);break;case 11:ok=reader.Read_Three_Dwords(m.Specular,nullptr);break;
  case 12:case 19:{std::string text;ok=reader.Read_String(&text,nullptr);if(ok)Assign(reader.Cur_Micro_Chunk_Id()==12?m.Name:m.Normal_Name,text.data(),text.size());break;}
  case 13:ok=reader.Read(&m.Enabled,1,nullptr);break;case 18:ok=reader.Read(&m.Cover,1,nullptr);break;
  case 20:ok=reader.Read(&m.Value,4,nullptr);break;case 35:ok=reader.Read(&m.Overlay,1,nullptr);break;
  default:break;
  }
  if(!ok||!reader.Close_Micro_Chunk())return Read_Result::Invalid;
 }
 if(m.Name.Size)Bind(m.Texture,cache.Find_Load(m.Name.c_str(),true,true,0));
 Bind(m.Normal,cache.Find_Load(m.Normal_Name.Size&&!low?m.Normal_Name.c_str():Flat_Bump_Texture_Name(),true,true,0));Build_Terrain_Material_Matrix(&m);
 if(!scope.Close())return Read_Result::Invalid;std::swap(value,m);return Read_Result::Loaded;
}
}
Texture_Cache& Terrain_Material_Textures(){auto* manager=static_cast<Asset_Manager*>(*Asset_Manager_Storage());if(!manager)throw std::invalid_argument("Missing terrain material asset manager");return manager->Textures;}
void* Construct_Terrain_Material(void* object,Texture_Cache& cache){
 auto& m=*static_cast<Terrain_Material*>(object);Empty(m);std::fill_n(m.Diffuse,3,1.f);std::fill_n(m.Specular,3,1.f);m.Shininess=64;m.Scale=100;
 Bind(m.Normal,cache.Find_Load(Flat_Bump_Texture_Name(),true,true,0));Build_Terrain_Material_Matrix(&m);return object;
}
std::uintptr_t Destroy_Terrain_Material(void* object){
 auto& m=*static_cast<Terrain_Material*>(object);game_stl::Tidy(&m.Normal_Name);if(m.Normal){auto* p=m.Normal;m.Normal=nullptr;p->Release();}game_stl::Tidy(&m.Name);
 if(m.Texture){auto* p=m.Texture;m.Texture=nullptr;return p->Release();}return 0;
}
void* Copy_Terrain_Material(void* object,const void* source){
 if(object==source)return object;auto& to=*static_cast<Terrain_Material*>(object);const auto& from=*static_cast<const Terrain_Material*>(source);Record pending;
 Assign(pending.Value.Name,from.Name.c_str(),std::size_t(from.Name.Size));Assign(pending.Value.Normal_Name,from.Normal_Name.c_str(),std::size_t(from.Normal_Name.Size));
 std::memcpy(pending.Value.Diffuse,from.Diffuse,0x60);Bind(pending.Value.Texture,from.Texture);Bind(pending.Value.Normal,from.Normal);std::swap(to,pending.Value);return object;
}
void* Delete_Terrain_Materials(void* object,std::uint32_t flags){
 if(!(flags&2)){Destroy_Terrain_Material(object);if(flags&1)foundation::Deallocate(object);return object;}
 auto* cookie=reinterpret_cast<std::uint64_t*>(object)-1;for(auto n=*cookie;n;--n)Destroy_Terrain_Material(static_cast<Terrain_Material*>(object)+n-1);if(flags&1)foundation::Deallocate(cookie);return cookie;
}
void Initialize_Terrain_Material_Vector(void* object,bool heap)noexcept{auto& v=*static_cast<Terrain_Material_Vector*>(object);v={Table(),nullptr,0,0,heap?-1:0};}
void Clear_Terrain_Material_Vector(void* object){auto& v=*static_cast<Terrain_Material_Vector*>(object);Free(v.Vector,v.VectorMax,v.IsAllocated!=0);v.Vector=nullptr;v.ActiveCount=v.VectorMax=0;}
void Destroy_Terrain_Material_Vector(void* object){auto& v=*static_cast<Terrain_Material_Vector*>(object);v.VTable=Table();Clear_Terrain_Material_Vector(object);}
void* Delete_Terrain_Material_Vector(void* object,std::uint32_t flags){Destroy_Terrain_Material_Vector(object);if(flags&1)foundation::Deallocate(object);return object;}
void Resize_Terrain_Materials(void* object,int capacity,bool activate,bool preserve,Texture_Cache& cache){
 auto& v=*static_cast<Terrain_Material_Vector*>(object);Check(v);Vector pending;pending.Value.IsAllocated=v.IsAllocated;Allocate(pending.Value,capacity,cache);
 if(preserve)for(int i=0;i<std::min(v.VectorMax,capacity);++i)Copy_Terrain_Material(pending.Value.Vector+i,v.Vector+i);
 pending.Value.ActiveCount=activate?capacity:std::min(v.ActiveCount,capacity);Swap(v,pending.Value);
}
void Reset_Terrain_Materials(void* object,Texture_Cache& cache){auto& v=*static_cast<Terrain_Material_Vector*>(object);Check(v);Vector pending;pending.Value.IsAllocated=v.IsAllocated;Allocate(pending.Value,v.VectorMax,cache);Swap(v,pending.Value);}
bool Load_Terrain_Material(void* object,ChunkReaderClass& reader,Texture_Cache& cache,bool low){return Read_Record(*static_cast<Terrain_Material*>(object),reader,cache,low)==Read_Result::Loaded;}
bool Load_Terrain_Materials(void* source,ChunkReaderClass& reader,int count,Texture_Cache& cache,bool low){
 if(!source||count<0)return false;auto& v=*reinterpret_cast<Terrain_Material_Vector*>(static_cast<std::byte*>(source)+0xc0);Check(v);Vector pending;pending.Value.IsAllocated=v.IsAllocated;Allocate(pending.Value,std::max(v.VectorMax,count),cache);
 for(int i=0;i<count;++i){Record record(cache);for(;;){const auto result=Read_Record(record.Value,reader,cache,low);if(result==Read_Result::Invalid)return false;if(result==Read_Result::End)break;
  auto& next=pending.Value;if(next.ActiveCount==next.VectorMax){const auto growth=std::max(next.VectorMax/10,10);if(next.VectorMax>0x3fffffff-growth)throw std::length_error("Terrain material growth exceeded");Resize_Terrain_Materials(&next,next.VectorMax+growth,false,true,cache);}
  Copy_Terrain_Material(next.Vector+next.ActiveCount,&record.Value);++next.ActiveCount;
 }}
 Swap(v,pending.Value);return true;
}
namespace {
bool Trig(float angle)noexcept{return (std::bit_cast<unsigned>(angle)&0x7f800000u)>0x1d000000u;}
float Sine(float a){return Trig(a)?std::sin(a):a;}
float Cosine(float a){return Trig(a)?std::cos(a):1.f;}
}
void Build_Terrain_Material_Matrix(void* self) {
    struct TextureTransform {std::byte Pad[0x44];float Divisor,AngleA,AngleB,Matrix[3][4];};
    auto* transform = static_cast<TextureTransform*>(self);
    auto& m = transform->Matrix;
    m[1][1] = 1.0f; m[1][2] = 0.0f;
    m[0][1] = 0.0f; m[0][2] = 0.0f;
    m[0][3] = 0.0f; m[1][0] = 0.0f;
    m[1][3] = 0.0f; m[2][0] = 0.0f; m[2][1] = 0.0f;
    m[2][2] = 1.0f; m[2][3] = 0.0f;
    const auto inverse = 1.0f / transform->Divisor;
    m[0][0] = inverse;
    m[0][1] = inverse * m[0][1]; m[0][2] = inverse * m[0][2];
    m[1][0] = inverse * m[1][0]; m[1][1] = inverse * m[1][1]; m[1][2] = inverse * m[1][2];
    m[2][0] = inverse * m[2][0]; m[2][1] = inverse * m[2][1]; m[2][2] = inverse * m[2][2];
    const auto b = transform->AngleB;
    const auto sb = Sine(b);
    const auto cb = Cosine(b);
    const auto retained = m[0][1] * cb + m[0][2] * sb;
    m[0][2] = m[0][2] * cb - m[0][1] * sb;
    const auto m12 = m[1][2];
    m[0][1] = retained;
    m[1][2] = m12 * cb - m[1][1] * sb;
    m[1][1] = m[1][1] * cb + m12 * sb;
    const auto m21 = m[2][1];
    m[2][1] = m21 * cb + m[2][2] * sb;
    m[2][2] = m[2][2] * cb - m21 * sb;
    const auto a = transform->AngleA;
    const auto sa = Sine(a);
    const auto ca = Cosine(a);
    const auto m00 = m[0][0];
    m[0][0] = m00 * ca + retained * sa;
    m[0][1] = retained * ca - m00 * sa;
    const auto m11 = m[1][1];
    m[1][1] = m11 * ca - m[1][0] * sa;
    m[1][0] = m[1][0] * ca + m11 * sa;
    const auto m20 = m[2][0];
    m[2][0] = m20 * ca + m[2][1] * sa;
    m[2][1] = m[2][1] * ca - m20 * sa;
}
}
