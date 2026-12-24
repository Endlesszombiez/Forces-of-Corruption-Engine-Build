#include "game/anim/clip_loading.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/asset_loading.hpp"
#include <memory>
namespace engine::animation {
bool Load_Animation_Into_Context(void*,void* input,void* context) noexcept {
 if(!input||!context)return false;try{auto& r=*static_cast<ChunkReaderClass*>(input);auto& c=*static_cast<graphics::Asset_Load_Context*>(context);std::unique_ptr<AnimationClipBase> clip;
  if(r.Cur_Chunk_Id()==0x300){auto value=std::make_unique<RawAnimation>();if(FAILED(Load_Raw_Clip(*value,r,c.Name.c_str())))return false;clip=std::move(value);}
  else if(r.Cur_Chunk_Id()==0x1000){auto value=std::make_unique<QuantizedAnimation>();if(FAILED(Load_Quantized_Clip(*value,r,c.Name.c_str())))return false;clip=std::move(value);}else return false;
  graphics::Add_Load_Animation(&c,clip.get());clip.release();return true;
 }catch(...){return false;}
}
}
