#include "hierarchy_model.hpp"
#include "collision_children.hpp"
#include "asset_loading.hpp"
#include "asset_manager_state.hpp"
#include "asset_paths.hpp"
#include "renderable_mesh.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <memory>
#include <stdexcept>
#include <cstring>
namespace engine::graphics {
namespace {
struct Invalid{};
void Require(bool v){if(!v)throw Invalid{};}
unsigned Remaining(ChunkReaderClass& r){Require(r.Depth>0);const auto n=r.Micro_Active?static_cast<int>(r.Cur_Micro_Chunk_Length())-r.Micro_Consumed:static_cast<int>(r.Cur_Chunk_Length())-r.Counters[r.Depth-1];Require(n>=0);return static_cast<unsigned>(n);}
struct Chunk{ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Chunk());Open=false;}~Chunk(){if(Open)R.Close_Chunk();}};
struct Micro{ChunkReaderClass& R;bool Open=true;void Close(){Require(R.Close_Micro_Chunk());Open=false;}~Micro(){if(Open)R.Close_Micro_Chunk();}};
template<class F>void Fields(ChunkReaderClass& r,F visit){while(Remaining(r)){Require(r.Open_Micro_Chunk());Micro m{r};visit(r.Cur_Micro_Chunk_Id());m.Close();}}
void Integer(ChunkReaderClass& r,int& out){Require(Remaining(r)==4&&r.Read(&out,4,nullptr));}
bool Mesh(Renderable* p){for(auto* t=p->Runtime_Type();t;t=t->Parent)if(t==Mesh_Renderable_Type())return true;return false;}
Renderable* Cached(void*,const char* name){auto* manager=*Asset_Manager_Storage();return manager?static_cast<Renderable*>(Clone_Asset_Renderable(manager,Asset_Basename(name).c_str())):nullptr;}
}
HRESULT Load_Hierarchy(Hierarchy_Model& target,ChunkReaderClass& r,const void* context,Hierarchy_Resolver resolver,void* resolver_context) noexcept{
 try{Require(context&&r.Cur_Chunk_Id()==0x600);const auto& c=*static_cast<const Asset_Load_Context*>(context);Require(c.Renderable);Hierarchy_Model staged;staged.Model_Name=c.Name;staged.Skeleton=new animation::Skeleton(*static_cast<const animation::Skeleton*>(c.Renderable));
  Require(r.Open_Chunk());int internal=0,external=0;{Chunk h{r};Require(r.Cur_Chunk_Id()==0x601);Fields(r,[&](unsigned id){if(id==1)Integer(r,internal);else if(id==4)Integer(r,external);});h.Close();}
  Require(internal>=0&&external>=0&&static_cast<std::uint64_t>(internal)+external<=Remaining(r)/8);if(!resolver)resolver=Cached;
  for(int i=0;i<internal+external;++i){Require(r.Open_Chunk());Chunk child{r};const bool local=i<internal;Require(r.Cur_Chunk_Id()==(local?0x602u:0x603u));int object=-1,bone=-1,hidden=0,alternate_flag=0;std::string filename;
   Fields(r,[&](unsigned id){if(local){if(id==2)Integer(r,object);else if(id==3)Integer(r,bone);}else{if(id==5)Require(r.Read_String(&filename,nullptr));else if(id==6)Integer(r,bone);else if(id==7)Integer(r,hidden);else if(id==8)Integer(r,alternate_flag);}});child.Close();
   std::unique_ptr<Renderable> owned;int alternate=-1;if(local){Require(object>=0&&object<Load_Renderable_Count(&c));auto* value=static_cast<Renderable*>(Get_Load_Renderable(&c,object));if(value)owned.reset(static_cast<Renderable*>(value->Clone()));}
   else if(!filename.empty()&&bone>=0){alternate=Parse_Mesh_Alternate(filename.c_str());if(alternate!=-1){for(auto* marker:{*Alternate_Marker_Field(),*LOD_Marker_Field()})if(marker){const auto pos=filename.find(marker);if(pos!=std::string::npos)filename.resize(pos);}}owned.reset(resolver(resolver_context,filename.c_str()));}
   if(!owned)continue;Require(bone>=0&&bone<staged.Skeleton->Count);if(local&&Mesh(owned.get())&&(owned->Flags[1]&8))bone=0;
   if(!local){if(hidden)owned->Flags[0]|=1;if(alternate!=-1){owned->Index=alternate;if(alternate_flag)owned->Flags[1]|=0x20;}}
   staged.Add_Child(owned.get(),bone);owned.release();
  }
  while(Remaining(r)){Require(r.Open_Chunk());Chunk unknown{r};unknown.Close();}
  int maximum=-1;for(auto* p=staged.Children.First;p!=staged.Children.Last;++p)maximum=std::max(maximum,p->Object->Index);if(staged.Children.First!=staged.Children.Last&&maximum!=-1){staged.Index=0;staged.Last_Variant=-2;staged.Update_Visibility();}staged.Refresh_Bounds();
  // Retain target identity, root transform and owner. Only complete file data
  // replaces its owned state; staged destruction releases the previous contents.
  motion::Invalidate(target.Transform);
  collision_children::Changed(&target);collision_children::Changed(&staged);
  using std::swap;target.Model_Name.swap(staged.Model_Name);swap(target.Skeleton,staged.Skeleton);swap(target.Children,staged.Children);swap(target.Bounds,staged.Bounds);swap(target.Marked_Bounds,staged.Marked_Bounds);swap(target.Index,staged.Index);swap(target.Last_Variant,staged.Last_Variant);swap(target.Last_LOD,staged.Last_LOD);
  for(auto* p=target.Children.First;p!=target.Children.Last;++p)p->Object->Set_Attachment_Parent(&target);
  for(auto* p=staged.Children.First;p!=staged.Children.Last;++p)p->Object->Set_Attachment_Parent(&staged);
  target.Flags[0]|=0x30;return S_OK;
 }catch(const Invalid&){return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
bool Load_Hierarchy_Entry(void* self,ChunkReaderClass* reader,const void* context){return self&&reader&&SUCCEEDED(Load_Hierarchy(*static_cast<Hierarchy_Model*>(self),*reader,context));}
}
