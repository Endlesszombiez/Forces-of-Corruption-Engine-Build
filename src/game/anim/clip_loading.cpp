#include "game/anim/clip_loading.hpp"
#include "game/anim/clip_storage.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/asset_loading.hpp"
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
void Require(bool v){if(!v)throw Invalid{};}
unsigned Remaining(ChunkReaderClass& r){Require(r.Depth>0&&r.Depth<=256);const auto n=r.Micro_Active?static_cast<int>(r.Cur_Micro_Chunk_Length())-r.Micro_Consumed:static_cast<int>(r.Cur_Chunk_Length())-r.Counters[r.Depth-1];Require(n>=0);return static_cast<unsigned>(n);}
struct Chunk {ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Chunk());Open=false;}~Chunk(){if(Open)R.Close_Chunk();}};
struct Micro {ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Micro_Chunk());Open=false;}~Micro(){if(Open)R.Close_Micro_Chunk();}};
bool Next(ChunkReaderClass& r){if(!Remaining(r))return false;Require(r.Open_Chunk());return true;}
template<class F> void Fields(ChunkReaderClass& r,F visit){while(Remaining(r)){Require(r.Open_Micro_Chunk());Micro m{r};visit(r.Cur_Micro_Chunk_Id());m.Close();}}
void Exact(ChunkReaderClass& r,void* out,unsigned size){Require(Remaining(r)==size&&size<=INT_MAX&&r.Read(out,static_cast<int>(size),nullptr));}
template<class T> void Value(ChunkReaderClass& r,T& value){Exact(r,&value,sizeof value);}
void Text(ChunkReaderClass& r,std::string& value){Require(r.Read_String(&value,nullptr));}
template<class T> void Array(ChunkReaderClass& r,std::vector<T>& out){const auto bytes=Remaining(r);Require(bytes%sizeof(T)==0&&bytes<=INT_MAX);out.resize(bytes/sizeof(T));Require(r.Read(out.data(),static_cast<int>(bytes),nullptr));}
void Bits(ChunkReaderClass& r,AnimationBits& bits,int frames){Require(Remaining(r)==static_cast<unsigned>((frames+7)/8));resize_animation_bits(&bits,frames);Exact(r,bits.Data,static_cast<unsigned>(animation_bits_byte_count(frames)));}
struct Header {int Frames=0,Tracks=0;float Rate=0;int Rotation=0,Translation=0,Scale=0;};
Header Read_Header(ChunkReaderClass& r,unsigned id){Require(Next(r));Chunk c{r};Require(r.Cur_Chunk_Id()==id);Header h;unsigned seen=0;
 Fields(r,[&](unsigned field){switch(field){case 1:Value(r,h.Frames);seen|=1;break;case 2:Value(r,h.Rate);seen|=2;break;case 3:Value(r,h.Tracks);seen|=4;break;case 11:Value(r,h.Rotation);break;case 12:Value(r,h.Translation);break;case 13:Value(r,h.Scale);break;default:break;}});c.Close();
 Require(seen==7&&h.Frames>0&&h.Frames<=0x1000000&&h.Tracks>=0&&h.Rate>0&&std::isfinite(h.Rate)&&h.Rotation>=0&&h.Translation>=0&&h.Scale>=0);
 Require(static_cast<unsigned>(h.Tracks)<=Remaining(r)/8);return h;
}
void Sample(ChunkReaderClass& r,AnimationSampleStorage& s,unsigned width,int frames){const auto bytes=Remaining(r);Require(bytes%width==0&&bytes<=INT_MAX);const auto count=bytes/width;Require(count==1||count==static_cast<unsigned>(frames));Clear_Raw_Sample(s);s.Backing=foundation::Allocate(bytes);s.Count=count;s.Flags=count;Exact(r,s.Backing,bytes);auto* data=static_cast<float*>(s.Backing);for(unsigned i=0;i<bytes/4;++i)Require(std::isfinite(data[i]));}
void Raw_Track(ChunkReaderClass& r,RawAnimationRecord& out,int frames){unsigned seen=0;
 while(Next(r)){Chunk c{r};const auto id=r.Cur_Chunk_Id();if(id==0x303){Fields(r,[&](unsigned field){if(field==4){Text(r,out.Name);seen|=1;}else if(field==5){std::uint32_t v=0;Value(r,v);out.Opaque20=v;}});}else if(id>=0x304&&id<=0x306){const auto index=id-0x304;Sample(r,out.Samples[index],index==2?16:12,frames);seen|=2u<<index;}else if(id==0x309||id==0x30a)Bits(r,id==0x309?out.Aux70:out.Aux80,frames);c.Close();}
 Require(seen==15);
}
struct Source {std::vector<std::uint16_t> Translation,Rotation;std::vector<std::uint8_t> Scale;};
void Quantized_Metadata(ChunkReaderClass& r,QuantizedAnimationRecord& out){bool name=false;Fields(r,[&](unsigned id){switch(id){
 case 4:Text(r,out.Name);name=true;break;case 5:Value(r,out.Word20);break;case 6:Exact(r,out.Offset28,12);break;case 7:Exact(r,out.Scale34,12);break;
 case 8:Exact(r,&out.Word44,12);break;case 9:Exact(r,&out.Word50,12);break;case 10:Exact(r,&out.Flags24,4);break;
 case 14:Value(r,out.TranslationIndex);break;case 15:Value(r,out.ScaleIndex);break;case 16:Value(r,out.RotationIndex);break;case 17:Exact(r,out.DefaultRotation,8);break;default:break;}});Require(name);
 for(float x:out.Offset28)Require(std::isfinite(x));for(float x:out.Scale34)Require(std::isfinite(x));
}
void Quantized_Track(ChunkReaderClass& r,QuantizedAnimationRecord& out,Source& source,int frames){bool metadata=false;
 while(Next(r)){Chunk c{r};switch(r.Cur_Chunk_Id()){case 0x1003:Quantized_Metadata(r,out);metadata=true;break;case 0x1004:Array(r,source.Translation);break;case 0x1005:Array(r,source.Scale);break;case 0x1006:Array(r,source.Rotation);break;case 0x1007:Bits(r,out.Aux68,frames);break;case 0x1008:Bits(r,out.Aux78,frames);break;default:break;}c.Close();}Require(metadata);
}
template<class T,class Channel,class Index> void Interleave(std::vector<T>& out,int& stride,QuantizedAnimation& clip,const std::vector<Source>& sources,unsigned width,Channel channel,Index index){
 std::size_t total=0;for(std::size_t i=0;i<sources.size();++i){const auto& v=channel(sources[i]);Require(v.empty()||v.size()==width||v.size()==static_cast<std::size_t>(clip.FrameCount)*width);auto& offset=index(clip.RecordBegin[i]);offset=0xffff;if(v.size()>width){Require(total+width<=0xffff);offset=static_cast<std::uint16_t>(total);total+=width;}}
 Require(total*static_cast<std::size_t>(clip.FrameCount)<=INT_MAX);stride=static_cast<int>(total);out.assign(total*clip.FrameCount,T{});
 for(int frame=0;frame<clip.FrameCount;++frame)for(std::size_t i=0;i<sources.size();++i){const auto offset=index(clip.RecordBegin[i]);if(offset!=0xffff){const auto& values=channel(sources[i]);std::copy_n(values.data()+static_cast<std::size_t>(frame)*width,width,out.data()+static_cast<std::size_t>(frame)*total+offset);}}
}
void Compact(QuantizedAnimation& clip,const std::vector<Source>& source){
 for(std::size_t i=0;i<source.size();++i){Require(source[i].Rotation.size()>=4);std::copy_n(source[i].Rotation.data(),4,clip.RecordBegin[i].DefaultRotation);}
 Interleave(clip.RotationWords,clip.RotationStride,clip,source,4,[](const Source& s)->const auto&{return s.Rotation;},[](QuantizedAnimationRecord& r)->auto&{return r.RotationIndex;});
 Interleave(clip.TranslationWords,clip.TranslationStride,clip,source,3,[](const Source& s)->const auto&{return s.Translation;},[](QuantizedAnimationRecord& r)->auto&{return r.TranslationIndex;});
 int stride=0;Interleave(clip.Bytes80,stride,clip,source,3,[](const Source& s)->const auto&{return s.Scale;},[](QuantizedAnimationRecord& r)->auto&{return r.ScaleIndex;});clip.Unrecovered_A0=static_cast<std::uint32_t>(stride);
}
void Check_Table(int frames,int stride,std::size_t size){Require(stride>=0&&static_cast<std::uint64_t>(frames)*stride<=INT_MAX&&size==static_cast<std::size_t>(frames)*stride);}
void Check_Index(std::uint16_t index,unsigned width,int stride){Require(index==0xffff||static_cast<unsigned>(index)+width<=static_cast<unsigned>(stride));}
void Validate(QuantizedAnimation& c){Check_Table(c.FrameCount,c.RotationStride,c.RotationWords.size());Check_Table(c.FrameCount,c.TranslationStride,c.TranslationWords.size());Require(c.Unrecovered_A0<=INT_MAX);Check_Table(c.FrameCount,static_cast<int>(c.Unrecovered_A0),c.Bytes80.size());for(auto* p=c.RecordBegin;p!=c.RecordEnd;++p){Check_Index(p->RotationIndex,4,c.RotationStride);Check_Index(p->TranslationIndex,3,c.TranslationStride);Check_Index(p->ScaleIndex,3,static_cast<int>(c.Unrecovered_A0));}}
void Swap_Base(AnimationClipBase& a,AnimationClipBase& b){a.Name.swap(b.Name);std::swap(a.FrameCount,b.FrameCount);std::swap(a.FrameRate,b.FrameRate);}
}
HRESULT Load_Raw_Clip(RawAnimation& target,ChunkReaderClass& r,const char* name) noexcept {
 try{Require(name&&r.Cur_Chunk_Id()==0x300);RawAnimation staged;staged.Name=name;const auto h=Read_Header(r,0x301);staged.FrameCount=h.Frames;staged.FrameRate=h.Rate;Allocate_Raw_Records(staged.Tracks,h.Tracks);int i=0;
  while(Next(r)){Chunk c{r};if(r.Cur_Chunk_Id()==0x302){Require(i<h.Tracks);Raw_Track(r,staged.Tracks.Data[i++],h.Frames);}c.Close();}Require(i==h.Tracks);Swap_Base(target,staged);std::swap(target.Tracks,staged.Tracks);return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(const std::length_error&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(...){return E_FAIL;}
}
HRESULT Load_Quantized_Clip(QuantizedAnimation& target,ChunkReaderClass& r,const char* name) noexcept {
 try{Require(name&&r.Cur_Chunk_Id()==0x1000);QuantizedAnimation staged;staged.Name=name;const auto h=Read_Header(r,0x1001);staged.FrameCount=h.Frames;staged.FrameRate=h.Rate;staged.RotationStride=h.Rotation;staged.TranslationStride=h.Translation;staged.Unrecovered_A0=static_cast<std::uint32_t>(h.Scale);Allocate_Quantized_Records(staged,h.Tracks);std::vector<Source> sources(h.Tracks);int i=0;
  while(Next(r)){Chunk c{r};switch(r.Cur_Chunk_Id()){case 0x1002:Require(i<h.Tracks);Quantized_Track(r,staged.RecordBegin[i],sources[i],h.Frames);++i;break;case 0x1009:Array(r,staged.RotationWords);break;case 0x100a:Array(r,staged.TranslationWords);break;case 0x100b:Array(r,staged.Bytes80);break;default:break;}c.Close();}Require(i==h.Tracks);
  if(std::any_of(sources.begin(),sources.end(),[](const Source& s){return !s.Translation.empty()||!s.Rotation.empty()||!s.Scale.empty();}))Compact(staged,sources);Validate(staged);
  Swap_Base(target,staged);using std::swap;swap(target.RecordBegin,staged.RecordBegin);swap(target.RecordEnd,staged.RecordEnd);swap(target.RecordCap,staged.RecordCap);swap(target.RotationWords,staged.RotationWords);swap(target.TranslationWords,staged.TranslationWords);swap(target.Bytes80,staged.Bytes80);swap(target.RotationStride,staged.RotationStride);swap(target.TranslationStride,staged.TranslationStride);swap(target.Unrecovered_A0,staged.Unrecovered_A0);return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(const std::length_error&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(...){return E_FAIL;}
}
bool Load_Raw_Clip_Entry(void* self,void* reader,const void* name){return self&&reader&&name&&SUCCEEDED(Load_Raw_Clip(*static_cast<RawAnimation*>(self),*static_cast<ChunkReaderClass*>(reader),static_cast<const game_stl::String*>(name)->c_str()));}
REIMPL_REPLACE(0x14019df60,engine::animation::Load_Raw_Clip_Entry);
bool Load_Quantized_Clip_Entry(void* self,ChunkReaderClass* reader,const game_stl::String* name){return self&&reader&&name&&SUCCEEDED(Load_Quantized_Clip(*static_cast<QuantizedAnimation*>(self),*reader,name->c_str()));}
REIMPL_REPLACE(0x14019fb80,engine::animation::Load_Quantized_Clip_Entry);

}
