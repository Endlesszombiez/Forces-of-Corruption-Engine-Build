#include "terrain_decal_loading.hpp"
#include "terrain_decal.hpp"
#include "terrain_source.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
bool End(const ChunkReaderClass& r){return r.Depth>0?r.Counters[r.Depth-1]==int(r.Headers[r.Depth-1].Size&0x7fffffffu):r.File&&r.File->Tell()==r.File->Size();}
enum class Result{End,Loaded,Invalid};
struct Close {ChunkReaderClass& Reader;bool Active=true;~Close(){if(Active)Reader.Close_Chunk();}bool Finish(){Active=false;return Reader.Close_Chunk();}};
Result Read(Terrain_Decal& decal,ChunkReaderClass& reader){
 if(!reader.Open_Chunk())return End(reader)?Result::End:Result::Invalid;Close scope{reader};if(reader.Cur_Chunk_Id()!=0x10)return scope.Finish()?Result::End:Result::Invalid;
 // Only serialized scalar properties; no copied owning arrays or memberships.
 std::uint32_t values[12];values[0]=decal.Flags220;values[1]=decal.Flags224;std::memcpy(values+2,&decal.Mode,4);std::memcpy(values+3,decal.Position,12);std::memcpy(values+6,&decal.Angle,4);std::memcpy(values+7,decal.Size,8);std::memcpy(values+9,&decal.Opacity,4);values[10]=decal.Flags154;values[11]=decal.Flags158;
 float lifetime=decal.Lifetime;auto flag=decal.Flags160;
 while(!End(reader)){
  if(!reader.Open_Micro_Chunk())return Result::Invalid;void* to=nullptr;int bytes=4;const auto id=reader.Cur_Micro_Chunk_Id();
  switch(id){case 0:to=values;break;case 1:to=values+1;bytes=1;break;case 2:to=values+2;break;case 3:to=values+3;bytes=12;break;case 4:to=values+6;break;case 5:to=values+7;bytes=8;break;case 6:to=values+9;break;case 7:to=values+10;break;case 8:to=values+11;break;case 9:{double value;if(!reader.Read(&value,8,nullptr))return Result::Invalid;lifetime=float(value);break;}case 10:to=&lifetime;break;case 11:to=&flag;break;default:break;}
  if(to&&!reader.Read(to,bytes,nullptr))return Result::Invalid;if(!reader.Close_Micro_Chunk())return Result::Invalid;
 }
 if(!scope.Finish())return Result::Invalid;
 decal.Flags220=values[0];decal.Flags224=std::uint8_t(values[1]);std::memcpy(&decal.Mode,values+2,4);std::memcpy(decal.Position,values+3,12);std::memcpy(&decal.Angle,values+6,4);std::memcpy(decal.Size,values+7,8);std::memcpy(&decal.Opacity,values+9,4);decal.Flags154=values[10];decal.Flags158=values[11];decal.Lifetime=lifetime;decal.Flags160=flag;return Result::Loaded;
}
struct Pending {
 foundation::OwnedTrivialVector<RefCountClass*> Objects;
 ~Pending(){for(int i=0;i<Objects.Count();++i)Objects[i]->Release();}
};
}
void* Construct_Terrain_Decal(void* p){return ::new(p)Terrain_Decal;}
void* Destroy_Terrain_Decal(void* p){static_cast<Terrain_Decal*>(p)->~Terrain_Decal();return *static_cast<void**>(p);}
void* Delete_Terrain_Decal(void* p,std::uint32_t flags){Destroy_Terrain_Decal(p);if(flags&1)foundation::Deallocate(p);return p;}
bool Load_Terrain_Decal_Properties(Terrain_Decal& d,ChunkReaderClass& r){return Read(d,r)==Result::Loaded;}
bool Load_Terrain_Decals(Terrain_Source& source,ChunkReaderClass& reader){
 if(reader.Depth<=0||reader.Micro_Active||reader.Cur_Chunk_Id()!=6)return false;Pending pending;
 while(!End(reader)){
  auto object=std::make_unique<Terrain_Decal>();auto status=Read(*object,reader);if(status==Result::Invalid)return false;if(status==Result::End)break;
  pending.Objects.Append(object.get());object->AddRef();object.release();
 }
 if(!pending.Objects.Count())return true;
 auto& old=source.Decals;if(old.Count()<0||old.VectorMax<old.Count()||(old.Count()&&!old.Vector)||std::int64_t(old.Count())+pending.Objects.Count()>0x7fffffff)throw std::length_error("Invalid terrain decal array");
 foundation::OwnedTrivialVector<RefCountClass*> combined;combined.IsAllocated=old.IsAllocated;
 auto needed=old.Count()+pending.Objects.Count();auto capacity=old.VectorMax;while(capacity<needed){const auto growth=(std::max)(capacity/10,10);if(capacity>INT32_MAX-growth)throw std::length_error("Terrain decal capacity");capacity+=growth;}
 foundation::resize_trivial_vector(combined.Storage(),unsigned(capacity),false,false);
 if(old.Count())std::memcpy(combined.Vector,old.Vector,std::size_t(old.Count())*8);std::memcpy(combined.Vector+old.Count(),pending.Objects.Vector,std::size_t(pending.Objects.Count())*8);combined.ActiveCount=needed;
 std::swap(old.Vector,combined.Vector);std::swap(old.ActiveCount,combined.ActiveCount);auto previous=old.VectorMax;old.VectorMax=combined.VectorMax;combined.VectorMax=previous;
 pending.Objects.ActiveCount=0;source.Dirty=1;return true;
}
}
