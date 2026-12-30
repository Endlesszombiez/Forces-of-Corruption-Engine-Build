#include "skeleton.hpp"
#include "pose_publication.hpp"
#include "game/render/asset_loading.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/render_statistics.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::animation {
namespace {
struct Invalid {};
void Require(bool value){if(!value)throw Invalid{};}
template<class T> void Clear(game_stl::Vector<T>& v) noexcept {
 if(v.First){for(auto* p=v.Last;p!=v.First;)(--p)->~T();game_stl::Free_Storage(&v);}v={};
}
template<class T> void Size(game_stl::Vector<T>& v,std::size_t count){
 if(count>static_cast<std::size_t>(INT_MAX)/sizeof(T))throw std::length_error("Skeleton storage");
 if(!count)return;
 auto* data=static_cast<T*>(game_stl::Allocate_Bytes(count*sizeof(T)));v={data,data,data+count};
 for(std::size_t i=0;i<count;++i){::new(v.Last) T{};++v.Last;}
}
template<class T> void Copy(game_stl::Vector<T>& out,const game_stl::Vector<T>& in,std::size_t count){
 Size(out,count);const auto keep=(std::min)(count,in.First?static_cast<std::size_t>(in.Last-in.First):std::size_t{0});for(std::size_t i=0;i<keep;++i)out.First[i]=in.First[i];
}
void Identity(Bone_Matrix& m){m={{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};}
void Compose(Bone_Matrix& out,const Bone_Matrix& parent,const Bone_Matrix& local){
 for(unsigned row=0;row<3;++row){for(unsigned c=0;c<3;++c)out.Row[row][c]=(local.Row[1][c]*parent.Row[row][1]+local.Row[0][c]*parent.Row[row][0])+parent.Row[row][2]*local.Row[2][c];
 out.Row[row][3]=(parent.Row[row][1]*local.Row[1][3]+parent.Row[row][0]*local.Row[0][3])+(local.Row[2][3]*parent.Row[row][2]+parent.Row[row][3]);}
}
void Inverse(const Bone_Matrix& m,Bone_Matrix& out){
 // General affine inverse: bind transforms can contain nonuniform scale/shear.
 const double a=m.Row[0][0],b=m.Row[0][1],c=m.Row[0][2],d=m.Row[1][0],e=m.Row[1][1],f=m.Row[1][2],g=m.Row[2][0],h=m.Row[2][1],i=m.Row[2][2];
 const double det=a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);Require(std::isfinite(det)&&det!=0);
 const double inverse[3][3]={{(e*i-f*h)/det,(c*h-b*i)/det,(b*f-c*e)/det},{(f*g-d*i)/det,(a*i-c*g)/det,(c*d-a*f)/det},{(d*h-e*g)/det,(b*g-a*h)/det,(a*e-b*d)/det}};
 for(unsigned r=0;r<3;++r){double t=0;for(unsigned k=0;k<3;++k){out.Row[r][k]=static_cast<float>(inverse[r][k]);t-=inverse[r][k]*m.Row[k][3];Require(std::isfinite(out.Row[r][k]));}out.Row[r][3]=static_cast<float>(t);Require(std::isfinite(out.Row[r][3]));}
}
std::size_t Vector_Count(const auto& v){return v.First?static_cast<std::size_t>(v.Last-v.First):0;}
void Validate(const Skeleton& s){
 Require(s.Count>=0&&s.Constants);const auto n=static_cast<std::size_t>(s.Count);const auto& c=*s.Constants;
 Require(Vector_Count(s.Flags)>=n&&Vector_Count(c.Parents)>=n&&Vector_Count(c.Local)>=n&&Vector_Count(c.Inverse_Bind)>=n);
 for(const auto& m:s.Matrices)Require(Vector_Count(m)>=n);
 for(std::size_t i=1;i<n;++i)Require(c.Parents.First[i]<i);
}
std::uint32_t Remaining(ChunkReaderClass& r){Require(r.Depth>0&&r.Depth<=256&&!r.Micro_Active);const auto used=r.Counters[r.Depth-1];Require(used>=0&&static_cast<unsigned>(used)<=r.Cur_Chunk_Length());return r.Cur_Chunk_Length()-used;}
struct Chunk {ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Chunk());Open=false;}~Chunk(){if(Open)R.Close_Chunk();}};
void Swap(Skeleton& a,Skeleton& b) noexcept {using std::swap;swap(a.Constants,b.Constants);swap(a.Count,b.Count);swap(a.Flags,b.Flags);for(unsigned i=0;i<3;++i)swap(a.Matrices[i],b.Matrices[i]);}
}
void* Skeleton_Constants::operator new(std::size_t n){return foundation::Allocate(n);}
void Skeleton_Constants::operator delete(void* p) noexcept {foundation::Deallocate(p);}
Skeleton_Constants::~Skeleton_Constants(){Clear(Inverse_Bind);Clear(Local);Clear(Lengths);Clear(Parents);Clear(Names);}
void* Skeleton::operator new(std::size_t n){return foundation::Allocate(n);}
void Skeleton::operator delete(void* p) noexcept {foundation::Deallocate(p);}
Skeleton::~Skeleton(){if(Animation)Animation->Release();if(Constants)Constants->Release();for(auto& m:Matrices)Clear(m);Clear(Flags);}
Skeleton::Skeleton(const Skeleton& source):Skeleton(){
 // Retain only after every potentially throwing array copy succeeds.
 try{Copy(Flags,source.Flags,Vector_Count(source.Flags));for(unsigned i=0;i<3;++i)Copy(Matrices[i],source.Matrices[i],Vector_Count(source.Matrices[i]));}
 catch(...){for(auto& m:Matrices)Clear(m);Clear(Flags);throw;}
 Count=source.Count;Reserved=source.Reserved;Constants=source.Constants;Animation=source.Animation;Rate=source.Rate;Tail=source.Tail;if(Constants)Constants->AddRef();if(Animation)Animation->AddRef();
}
void Resize_Skeleton_Constants(void* object,std::int32_t requested){
 if(requested<0)throw std::length_error("Negative bone count");auto& c=*static_cast<Skeleton_Constants*>(object);Skeleton_Constants next;
 Copy(next.Names,c.Names,requested);Copy(next.Parents,c.Parents,requested);Copy(next.Lengths,c.Lengths,requested);Copy(next.Local,c.Local,requested);Copy(next.Inverse_Bind,c.Inverse_Bind,requested);
 std::swap(c.Names,next.Names);std::swap(c.Parents,next.Parents);std::swap(c.Lengths,next.Lengths);std::swap(c.Local,next.Local);std::swap(c.Inverse_Bind,next.Inverse_Bind);
}
void Read_Skeleton_Bone(void* object,std::int32_t index,void* input){
 poses::publication.Revoke(object);
 auto& s=*static_cast<Skeleton*>(object);auto& r=*static_cast<ChunkReaderClass*>(input);Require(index>=0&&index<s.Count);Validate(s);auto& c=*s.Constants;
 Require(Vector_Count(c.Names)>static_cast<unsigned>(index)&&Vector_Count(c.Lengths)>static_cast<unsigned>(index));
 std::string name;Require(r.Open_Chunk());{Chunk chunk{r};Require(r.Cur_Chunk_Id()==0x203&&r.Read_String(&name,nullptr));chunk.Close();}
 std::uint32_t parent=0,enabled=1,kind=0;Bone_Matrix local{};
 Require(r.Open_Chunk());{Chunk chunk{r};const auto id=r.Cur_Chunk_Id();Require(id==0x204||id==0x205||id==0x206);const unsigned bytes=id==0x204?0x34:id==0x205?0x38:0x3c;Require(r.Cur_Chunk_Length()==bytes&&r.Read(&parent,4,nullptr));if(id!=0x204)Require(r.Read(&enabled,4,nullptr));if(id==0x206)Require(r.Read(&kind,4,nullptr));Require(r.Read(&local,sizeof local,nullptr));chunk.Close();}
 Require(!Remaining(r)&&(!index||parent<static_cast<unsigned>(index))&&kind<=15);
 for(const auto& row:local.Row)for(float v:row)Require(std::isfinite(v));
 const float x=local.Row[0][3],y=local.Row[1][3],z=local.Row[2][3];const float length=std::sqrt((y*y+x*x)+z*z);Require(std::isfinite(length));
 c.Names.First[index].swap(name);c.Parents.First[index]=static_cast<std::uint16_t>(parent);c.Lengths.First[index]=length;
 if(kind==6||kind==7)for(auto& row:local.Row)row[3]=0;c.Local.First[index]=local;
 s.Flags.First[index]=static_cast<std::uint8_t>((s.Flags.First[index]&0x86)|(enabled!=0)|(kind<<3));Identity(c.Inverse_Bind.First[index]);for(auto& m:s.Matrices)Identity(m.First[index]);
}
void Update_Skeleton_Bind_Pose(void* object){
 poses::publication.Revoke(object);
 auto& s=*static_cast<Skeleton*>(object);Validate(s);if(s.Count)Identity(s.Matrices[0].First[0]);
 for(int i=1;i<s.Count;++i){Compose(s.Matrices[0].First[i],s.Matrices[0].First[s.Constants->Parents.First[i]],s.Constants->Local.First[i]);Compose(s.Matrices[1].First[i],s.Matrices[0].First[i],s.Constants->Inverse_Bind.First[i]);auto& f=s.Flags.First[i];f=static_cast<std::uint8_t>((f&~4u)|((f&1u)<<2));}
 auto* counter=graphics::Statistics_Field<float,0x24>()+graphics::Statistics().Index*12;*counter+=static_cast<float>(s.Count);
}
HRESULT Load_Skeleton(Skeleton& target,ChunkReaderClass& r) noexcept {
 try{Require(r.Cur_Chunk_Id()==0x200&&Remaining(r)==r.Cur_Chunk_Length());Skeleton next;
  Require(r.Open_Chunk());{Chunk chunk{r};Require(r.Cur_Chunk_Id()==0x201&&r.Cur_Chunk_Length()==0x80);std::uint32_t header[32]{};Require(r.Read(header,sizeof header,nullptr));Require(header[0]<=32768);next.Count=static_cast<std::int32_t>(header[0]);chunk.Close();}
  // At least a nested chunk header is required for every bone before allocating.
  Require(static_cast<std::uint64_t>(next.Count)*8<=Remaining(r));next.Constants=new Skeleton_Constants;next.Constants->AddRef();Resize_Skeleton_Constants(next.Constants,next.Count);Size(next.Flags,next.Count);for(auto* p=next.Flags.First;p!=next.Flags.Last;++p)*p=5;for(auto& m:next.Matrices)Size(m,next.Count);
  for(int i=0;i<next.Count;++i){Require(r.Open_Chunk());Chunk chunk{r};Require(r.Cur_Chunk_Id()==0x202);Read_Skeleton_Bone(&next,i,&r);chunk.Close();}
  // Unknown top-level records retain the chunk reader's ordinary skip behavior.
  while(Remaining(r)){Require(r.Open_Chunk());Chunk chunk{r};chunk.Close();}
  Update_Skeleton_Bind_Pose(&next);for(int i=1;i<next.Count;++i)Inverse(next.Matrices[0].First[i],next.Constants->Inverse_Bind.First[i]);
  for(int i=0;i<next.Count;++i)if(next.Flags.First[i]&0x78)++next.Constants->Animated;
  poses::publication.Revoke(&target);
  Swap(target,next);return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Create_Loaded_Skeleton(ChunkReaderClass& r,Skeleton** output) noexcept {if(!output)return E_POINTER;*output=nullptr;try{auto value=std::unique_ptr<Skeleton>(new Skeleton);const auto status=Load_Skeleton(*value,r);if(FAILED(status))return status;*output=value.release();return status;}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}}
bool Load_Skeleton_Into_Context(void*,void* input,void* context){if(!input||!context)return false;Skeleton* value=nullptr;const auto status=Create_Loaded_Skeleton(*static_cast<ChunkReaderClass*>(input),&value);if(FAILED(status))return false;graphics::Set_Load_Skeleton(context,value);return true;}
void* Copy_Skeleton(void* out,const void* source){return ::new(out) Skeleton(*static_cast<const Skeleton*>(source));}
void Destroy_Skeleton(void* object){static_cast<Skeleton*>(object)->~Skeleton();}
void* Delete_Skeleton_Constants(void* object,std::uint32_t flags){static_cast<Skeleton_Constants*>(object)->~Skeleton_Constants();if(flags&1)foundation::Deallocate(object);return object;}
}
REIMPL_REPLACE(0x140145770,engine::animation::Copy_Skeleton);
REIMPL_REPLACE(0x1401459e0,engine::animation::Destroy_Skeleton);
REIMPL_REPLACE(0x140145cb0,engine::animation::Read_Skeleton_Bone);
REIMPL_REPLACE(0x140146030,engine::animation::Update_Skeleton_Bind_Pose);
REIMPL_REPLACE(0x1401482d0,engine::animation::Delete_Skeleton_Constants);
REIMPL_REPLACE(0x140148c10,engine::animation::Resize_Skeleton_Constants);

namespace leaf {std::uint8_t Load_Skeleton_VS(void* self,void* reader,void*){if(!self||!reader)return 0;return SUCCEEDED(engine::animation::Load_Skeleton(*static_cast<engine::animation::Skeleton*>(self),*static_cast<ChunkReaderClass*>(reader)))?1:0;}}
REIMPL_REPLACE(0x140145ab0,leaf::Load_Skeleton_VS);

REIMPL_REPLACE(0x140144270,engine::animation::Load_Skeleton_Into_Context);
