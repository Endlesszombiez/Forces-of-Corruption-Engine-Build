#include "terrain_loading.hpp"
#include "terrain_source.hpp"
#include "terrain_header.hpp"
#include "terrain_cell_loading.hpp"
#include "terrain_decal_loading.hpp"
#include "terrain_track.hpp"
#include "terrain_source_grid.hpp"
#include "terrain_decal_projection.hpp"
#include "terrain_baking.hpp"
#include "terrain_rendering.hpp"
#include "render_thread.hpp"
#include "callback_queue.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
bool End(const ChunkReaderClass& r){return r.Depth>0?r.Counters[r.Depth-1]==int(r.Headers[r.Depth-1].Size&0x7fffffffu):r.File&&r.File->Tell()==r.File->Size();}
struct Close{ChunkReaderClass& Reader;bool Active=true;~Close(){if(Active)Reader.Close_Chunk();}bool Finish(){Active=false;return Reader.Close_Chunk();}};
bool Defaults(float* destination,ChunkReaderClass& reader){float values[4];std::memcpy(values,destination,16);while(!End(reader)){if(!reader.Open_Chunk())return false;Close close{reader};if(reader.Cur_Chunk_Id()==0xaa45bcd){while(!End(reader)){if(!reader.Open_Micro_Chunk())return false;const auto id=reader.Cur_Micro_Chunk_Id();if(id<4&&!reader.Read(values+id,4,nullptr))return false;if(!reader.Close_Micro_Chunk())return false;}}if(!close.Finish())return false;}std::memcpy(destination,values,16);return true;}
struct Completion {
 Terrain_Source* Source;Effect_Load_Options Options;
 Completion(Terrain_Source& source,const Effect_Load_Options& options):Source(&source),Options(options){Source->AddRef();}
 ~Completion(){Source->Release();}
 static void* operator new(std::size_t n){return foundation::Allocate(n);}static void operator delete(void* p)noexcept{foundation::Deallocate(p);}
 static void Run(void* p){auto& job=*static_cast<Completion*>(p);if(!Complete_Terrain_Load(*job.Source,job.Options))throw std::runtime_error("Terrain baking failed");}
 static void Release(void* p)noexcept{delete static_cast<Completion*>(p);}
};
}
bool Read_Terrain_Section(Terrain_Source& source,ChunkReaderClass& reader,Texture_Cache& cache,const Effect_Load_Options& options,bool low){
 if(reader.Depth<=0||reader.Micro_Active||reader.Cur_Chunk_Id()!=0x101)return false;
 Reset_Terrain_Load_Textures(source);Terrain_Load_Counts counts;bool changed=false;
 while(!End(reader)){if(!reader.Open_Chunk())return false;Close close{reader};bool ok=true;switch(reader.Cur_Chunk_Id()){
 case 0:{Terrain_Header_Dimensions dimensions;ok=Load_Terrain_Header(source,reader,counts,dimensions);if(ok){if(source.Width!=dimensions.Width||source.Height!=dimensions.Height)Resize_Terrain_Source_Grid(&source,dimensions.Width-2,dimensions.Height-2,options,false,false);changed=true;}break;}
 case 1:case 5:ok=Load_Terrain_Cell_Chunk(&source,reader,counts.Cells);changed=changed||ok;break;
 case 2:ok=Load_Terrain_Materials(&source,reader,counts.Materials,cache,low);changed=changed||ok;break;
 case 6:ok=Load_Terrain_Decals(source,reader);changed=changed||ok;break;
 case 7:case 8:ok=Defaults(source.Defaults[reader.Cur_Chunk_Id()-7],reader);break;
 case 9:ok=Load_Terrain_Tracks(source,reader);changed=changed||ok;break;
 default:break;
 }if(!ok||!close.Finish())return false;}
 if(!changed)return false;Resolve_Terrain_Load_Textures(source,cache);source.Dirty=1;return true;
}
bool Complete_Terrain_Load(Terrain_Source& source,const Effect_Load_Options& options){
 if(Render_Thread_Id()!=0&&!Is_Render_Thread())throw std::logic_error("Terrain completion requires renderer thread");
 auto* renderer=Rebuild_Terrain_Source_Renderer(&source,options,true);
 for(int i=0;i<source.Decals.Count();++i){if(!source.Decals[i])throw std::invalid_argument("Null terrain decal");Attach_Terrain_Decal_Source(*static_cast<Terrain_Decal*>(source.Decals[i]),&source,options.Maximum);}
 auto* mode=Terrain_Baked_Mode_Field();struct Restore{std::uint8_t* Mode;std::uint8_t Old;~Restore(){*Mode=Old;}}restore{mode,*mode};*mode=0;return Bake_Terrain_Renderer_Textures(renderer);
}
bool Schedule_Terrain_Load_Completion(Terrain_Source& source,const Effect_Load_Options& options,Terrain_Load_Dispatch dispatch){
 if(dispatch!=Terrain_Load_Dispatch::Automatic&&dispatch!=Terrain_Load_Dispatch::Immediate&&dispatch!=Terrain_Load_Dispatch::Deferred)throw std::invalid_argument("Unknown terrain dispatch mode");
 if(dispatch==Terrain_Load_Dispatch::Immediate&&Render_Thread_Id()!=0&&!Is_Render_Thread())throw std::logic_error("Immediate terrain load requires renderer thread");
 if(dispatch==Terrain_Load_Dispatch::Immediate||(dispatch==Terrain_Load_Dispatch::Automatic&&Is_Render_Thread()))return Complete_Terrain_Load(source,options);
 auto job=std::make_unique<Completion>(source,options);Enqueue_Before_Owned(Completion::Run,job.get(),Completion::Release);job.release();return true;
}
bool Load_Terrain_Section(Terrain_Source& source,ChunkReaderClass& reader,Texture_Cache& cache,const Effect_Load_Options& options,bool low,Terrain_Load_Dispatch dispatch){
 if(dispatch!=Terrain_Load_Dispatch::Automatic&&dispatch!=Terrain_Load_Dispatch::Immediate&&dispatch!=Terrain_Load_Dispatch::Deferred)throw std::invalid_argument("Unknown terrain dispatch mode");
 if(dispatch==Terrain_Load_Dispatch::Immediate&&Render_Thread_Id()!=0&&!Is_Render_Thread())throw std::logic_error("Immediate terrain load requires renderer thread");
 if(!Read_Terrain_Section(source,reader,cache,options,low))return false;
 return Schedule_Terrain_Load_Completion(source,options,dispatch);
}
}
