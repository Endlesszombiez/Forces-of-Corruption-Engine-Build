#include "light_source.hpp"
#include "asset_loading.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cmath>
#include <cstring>
#include <memory>
namespace engine::graphics {
namespace {
struct Invalid{};
void Require(bool b){if(!b)throw Invalid{};}
unsigned Remaining(ChunkReaderClass& r){Require(r.Depth>0);const auto n=static_cast<int>(r.Cur_Chunk_Length())-r.Counters[r.Depth-1];Require(n>=0);return static_cast<unsigned>(n);}
struct Chunk{ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Chunk());Open=false;}~Chunk(){if(Open)R.Close_Chunk();}};
struct Parameters{std::int32_t Mode;float Color[3],Intensity,Outer,Inner,InnerAngle,OuterAngle;};
static_assert(sizeof(Parameters)==0x24);
}
HRESULT Load_Light(Light_Source& target,ChunkReaderClass& reader)noexcept{
 try{Require(reader.Cur_Chunk_Id()==0x1300);std::string name;Parameters p{};bool named=false,parameters=false;
  while(Remaining(reader)){Require(reader.Open_Chunk());Chunk chunk{reader};const auto id=reader.Cur_Chunk_Id();if(id==0x1301){Require(reader.Read_String(&name,nullptr));named=true;}else if(id==0x1302){Require(Remaining(reader)==sizeof p&&reader.Read(&p,sizeof p,nullptr));parameters=true;}chunk.Close();}
  Require(named&&parameters&&p.Mode>=0&&p.Mode<=2);for(float f:p.Color)Require(std::isfinite(f));for(float f:{p.Intensity,p.Outer,p.Inner,p.InnerAngle,p.OuterAngle})Require(std::isfinite(f));Require(p.Outer>=0&&p.Inner>=0&&p.Inner<=p.Outer&&(p.Mode!=2||(p.InnerAngle>=0&&p.OuterAngle>=p.InnerAngle)));
  const float outer=std::cos(p.OuterAngle*.5f),inner=std::cos(p.InnerAngle*.5f);const float scale=1.f/(inner-outer);
  target.Light_Name.swap(name);target.Mode=p.Mode;std::memcpy(target.Color,p.Color,sizeof p.Color);target.Intensity=p.Intensity;target.Outer_Radius=p.Outer;target.Inner_Radius=p.Inner;target.Inner_Angle=p.InnerAngle;target.Outer_Angle=p.OuterAngle;target.Outer_Cosine=outer;target.Cone_Scale=scale;target.Flags[0]|=0x10;return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Load_Context_Light(void* context,ChunkReaderClass& reader)noexcept{if(!context)return E_POINTER;try{auto light=std::make_unique<Light_Source>();const auto status=Load_Light(*light,reader);if(FAILED(status)){Add_Load_Renderable(context,nullptr);return status;}Add_Load_Renderable(context,light.get());light.release();return S_OK;}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}}
}
namespace {bool Load(void* p,void* r){return p&&r&&SUCCEEDED(engine::graphics::Load_Light(*static_cast<engine::graphics::Light_Source*>(p),*static_cast<ChunkReaderClass*>(r)));}}
REIMPL_REPLACE(0x14014b300,Load);
