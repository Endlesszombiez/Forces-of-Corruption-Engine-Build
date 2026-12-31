#include "game/render/effect_serialization.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
struct Invalid_Record{};
void Require(bool valid){if(!valid)throw Invalid_Record{};}
std::uint32_t Remaining(ChunkReaderClass& r){Require(r.Depth>=0&&r.Depth<=256&&!r.Micro_Active);if(r.Depth){const auto consumed=r.Counters[r.Depth-1];Require(consumed>=0&&static_cast<unsigned>(consumed)<=r.Cur_Chunk_Length());return r.Cur_Chunk_Length()-consumed;}const auto size=r.Get_File_Size(),pos=r.Get_Position();Require(pos<=size);return size-pos;}
struct Fields {std::string Name,Texture;alignas(16) std::byte Value[16]{};bool Named=false,Valued=false;};
Fields Read_Fields(ChunkReaderClass& r,unsigned bytes,bool texture){Fields f;try{while(Remaining(r)){Require(r.Open_Micro_Chunk());switch(r.Cur_Micro_Chunk_Id()){
 case 1:Require(r.Read_String(&f.Name,nullptr));f.Named=true;break;
 case 2:if(texture)Require(r.Read_String(&f.Texture,nullptr));else {Require(r.Cur_Micro_Chunk_Length()==bytes);Require(r.Read(f.Value,bytes,nullptr));}f.Valued=true;break;
 default:break;
 }Require(r.Close_Micro_Chunk());}}catch(...){if(r.Micro_Active)r.Close_Micro_Chunk();throw;}Require(f.Named&&f.Valued);return f;}
void* Handle(alD3dEffectInstance& owner,const char* name){Require(owner.Effect&&owner.Effect->Effect);using Find=void*(*)(void*,void*,const char*);auto* effect=owner.Effect->Effect;return reinterpret_cast<Find>((*reinterpret_cast<void***>(effect))[9])(effect,nullptr,name);}
struct Delete {void operator()(Instance_Parameter* p)const noexcept{if(p)p->Methods->Delete(p,1);}};
void Append(alD3dEffectInstance& owner,std::unique_ptr<Instance_Parameter,Delete> value){auto& v=owner.Parameters;if(v.Last==v.End){const auto count=v.First?v.Last-v.First:0,capacity=v.First?v.End-v.First:0;const auto next=(std::max)(count+1,capacity+capacity/2);auto* data=static_cast<Instance_Parameter**>(game_stl::Allocate_Bytes(next*sizeof(void*)));if(count)std::memcpy(data,v.First,count*sizeof(void*));if(v.First)game_stl::Free_Storage(&v);v={data,data+count,data+next};}*v.Last++=value.release();}
}
void Load_Serialized_Numeric(alD3dEffectInstance& owner,ChunkReaderClass& r,Instance_Parameter_Kind kind){unsigned bytes=4;if(kind==Instance_Parameter_Kind::Vector3)bytes=12;else if(kind==Instance_Parameter_Kind::Vector4)bytes=16;else if(kind!=Instance_Parameter_Kind::Float&&kind!=Instance_Parameter_Kind::Int)throw std::invalid_argument("Serialized numeric kind");auto f=Read_Fields(r,bytes,false);if(auto* handle=Handle(owner,f.Name.c_str()))Append(owner,std::unique_ptr<Instance_Parameter,Delete>(New_Instance_Parameter(kind,handle,f.Name.c_str(),f.Value)));}
void Load_Serialized_Texture(alD3dEffectInstance& owner,ChunkReaderClass& r,const Effect_Instance_Load_Options& options){auto f=Read_Fields(r,0,true);auto* handle=Handle(owner,f.Name.c_str());if(!handle)return;int kind=0;bool discard=false;const auto& textures=owner.Effect->Textures;for(int i=0;i<textures.Count;++i)if(_stricmp(textures.Data[i].Name.c_str(),f.Name.c_str())==0){kind=textures.Data[i].Index;discard=(textures.Data[i].Flags&2)!=0;break;}const char* filename=f.Texture.c_str();if(discard&&options.Low_Detail_Textures){Require(options.Low_Detail_Texture);filename=options.Low_Detail_Texture;}Require(options.Textures);auto* texture=options.Textures->Find_Load(filename,true,true,kind);std::unique_ptr<Instance_Parameter,Delete> value(New_Instance_Parameter(Instance_Parameter_Kind::Texture,handle,f.Name.c_str()));Set_Instance_Texture(value.get(),texture);Append(owner,std::move(value));}
HRESULT Load_Effect_Instance(alD3dEffectInstance& target,ChunkReaderClass& r,const Effect_Instance_Load_Options& options) noexcept {
 try {alD3dEffectInstance staged;bool shader=false;while(Remaining(r)){Require(r.Open_Chunk());try{const auto id=r.Cur_Chunk_Id();if(id==0x10101){Require(!shader&&staged.Parameter_Count()==0);std::string name;Require(r.Read_String(&name,nullptr));staged.Set_Effect(Find_Engine_Effect(name.c_str(),options.Shader,options.May_Load));Require(staged.Effect);staged.Cached_Generation=staged.Effect->Generation();shader=true;}
 else if(id>=0x10102&&id<=0x10106){Require(shader);switch(id){case 0x10102:Load_Serialized_Numeric(staged,r,Instance_Parameter_Kind::Int);break;case 0x10103:Load_Serialized_Numeric(staged,r,Instance_Parameter_Kind::Float);break;case 0x10104:Load_Serialized_Numeric(staged,r,Instance_Parameter_Kind::Vector3);break;case 0x10105:Load_Serialized_Texture(staged,r,options);break;case 0x10106:Load_Serialized_Numeric(staged,r,Instance_Parameter_Kind::Vector4);break;}}
 }catch(...){r.Close_Chunk();throw;}Require(r.Close_Chunk());}
 Require(shader);Create_Instance_Parameters(&staged,1);staged.Phase=staged.Effect->Phase;staged.Processing=staged.Effect->Processing;
 std::swap(target.Effect,staged.Effect);std::swap(target.Parameters,staged.Parameters);target.Cached_Generation=staged.Cached_Generation;target.Phase=staged.Phase;target.Processing=staged.Processing;return S_OK;
 }catch(const Invalid_Record&){return HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
HRESULT Create_Loaded_Effect_Instance(ChunkReaderClass& reader,const Effect_Instance_Load_Options& options,alD3dEffectInstance** output) noexcept {
 engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetMaterial);
 if(!output)return E_POINTER;*output=nullptr;try{std::unique_ptr<alD3dEffectInstance> value(new alD3dEffectInstance);const auto status=Load_Effect_Instance(*value,reader,options);if(FAILED(status))return status;*output=value.release();return status;}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}}
}
namespace leaf {
void Load_Integer_Effect_Parameter_XS(void* p,void* r){engine::graphics::Load_Serialized_Numeric(*static_cast<alD3dEffectInstance*>(p),*static_cast<ChunkReaderClass*>(r),engine::graphics::Instance_Parameter_Kind::Int);}
void Load_Effect_Float_XO(void* p,ChunkReaderClass* r){engine::graphics::Load_Serialized_Numeric(*static_cast<alD3dEffectInstance*>(p),*r,engine::graphics::Instance_Parameter_Kind::Float);}
void Load_Effect_Vector_Parameter_XQ(void* p,void* r){engine::graphics::Load_Serialized_Numeric(*static_cast<alD3dEffectInstance*>(p),*static_cast<ChunkReaderClass*>(r),engine::graphics::Instance_Parameter_Kind::Vector3);}
void Load_Effect_Vector4_XO(void* p,ChunkReaderClass* r){engine::graphics::Load_Serialized_Numeric(*static_cast<alD3dEffectInstance*>(p),*r,engine::graphics::Instance_Parameter_Kind::Vector4);}
}
REIMPL_REPLACE(0x14018c050,leaf::Load_Integer_Effect_Parameter_XS);
REIMPL_REPLACE(0x14018c1f0,leaf::Load_Effect_Float_XO);
REIMPL_REPLACE(0x14018c390,leaf::Load_Effect_Vector_Parameter_XQ);
REIMPL_REPLACE(0x14018c530,leaf::Load_Effect_Vector4_XO);
