#include "terrain_source.hpp"
#include "terrain_renderer.hpp"
#include "texture.hpp"
#include "texture_cache.hpp"
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {
template<class T> void Release_Field(T*& field){if(!field)return;auto* value=field;value->Release();field=nullptr;}
void Release_References(foundation::OwnedTrivialVector<RefCountClass*>& refs){for(int i=0;i<refs.Count();++i)Release_Field(refs[i]);refs.Clear();}
}
void* Terrain_Source::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Terrain_Source::operator delete(void* p) noexcept{foundation::Deallocate(p);}
Terrain_Source::Terrain_Source(Texture_Cache& cache){
 game_stl::Construct_Empty(&Name);for(auto& n:Water_Names)game_stl::Construct_Empty(&n);
 try{
  Resize_Terrain_Materials(&Materials.Value,64,true,false,cache);
  for(int i=0;i<2;++i){
   // Original stores length13, including the embedded terminator in this name.
   std::memcpy(Water_Names[i].Buffer,"W_WaterBump00",13);Water_Names[i].Buffer[13]=0;Water_Names[i].Size=13;
   auto* texture=cache.Find_Load(Water_Names[i].c_str(),true,true,0);if(texture)texture->AddRef();Water_Textures[i]=texture;
  }
 }catch(...){for(auto& texture:Water_Textures)Release_Field(texture);for(auto& n:Water_Names)game_stl::Tidy(&n);game_stl::Tidy(&Name);throw;}
}
void Terrain_Source::Release_Owned(){
 if(Renderer){Delete_Terrain_Renderer(Renderer,1);Renderer=nullptr;}
 // Frame batches borrow source attachments. Keep their resources and keys alive.
 auto* batches=*Shadow_Batch_Data<Shadow_Batch*>();
 for(int i=0;i<*Shadow_Batch_Count_Field();++i){batches[i].Members.Clear();batches[i].Items.Last=batches[i].Items.First;}
 Release_References(Shadows);Release_References(Decals);
 Tracks.Clear();Dynamic_Tracks.Clear();
 for(auto& texture:Water_Textures)Release_Field(texture);
 for(int i=2;i>=0;--i)game_stl::Tidy(&Water_Names[i]);
 for(auto* p=Extras.First;p!=Extras.Last;++p){auto* mesh=static_cast<RefCountClass*>(p->Mesh);Release_Field(mesh);p->Mesh=nullptr;}
 if(Extras.First)game_stl::Free_Storage(&Extras);
 game_stl::Tidy(&Name);Release_Field(Texture);
}
Terrain_Source::~Terrain_Source(){Release_Owned();}
void Terrain_Source::Destroy(){try{Release_Owned();}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
void* Delete_Terrain_Source(void* p,std::uint32_t flags){auto* source=static_cast<Terrain_Source*>(p);source->Release_Owned();source->~Terrain_Source();if(flags&1)foundation::Deallocate(p);return p;}
}
