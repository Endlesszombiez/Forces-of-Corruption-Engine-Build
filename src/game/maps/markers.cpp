#include "game/maps/markers.hpp"
#include "game/maps/catalog.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <climits>
#include <cstring>
#include <memory>
#include <string>
#include <stdexcept>
namespace engine::maps {
namespace {
bool busy=false;
struct Guard {Guard(){if(busy)throw std::logic_error("Map markers synchronous reentry");busy=true;}~Guard(){busy=false;}};
void* delete_vector(void* p,std::uint32_t flags){foundation::free_dynamic_vector_storage(p);if(flags&1)foundation::Deallocate_Sized(p,sizeof(Markers));return p;}
void* table[]={reinterpret_cast<void*>(&delete_vector)};
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct VectorFree {void operator()(Markers* p)const noexcept{if(p){foundation::free_dynamic_vector_storage(p);foundation::Deallocate_Sized(p,sizeof(Markers));}}};
struct MarkerOwner {
 Markers Value{};
 MarkerOwner(){Install_Marker_Vector(Value);}
 ~MarkerOwner(){foundation::free_dynamic_vector_storage(&Value);}
};
struct Text {game_stl::String Value{};explicit Text(const std::string& s){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
struct Types {DynamicVectorClass<void*> Value{};~Types(){foundation::free_dynamic_vector_storage(&Value);}};
void destroy_values(MarkerNode* n)noexcept{
 if(!n||n->Nil)return;destroy_values(n->Left);destroy_values(n->Right);
 if(n->Values){foundation::free_dynamic_vector_storage(n->Values);foundation::Deallocate_Sized(n->Values,sizeof(Markers));n->Values=nullptr;}
}
void destroy_nodes(MarkerNode* n)noexcept{if(!n||n->Nil)return;destroy_nodes(n->Left);destroy_nodes(n->Right);foundation::Deallocate_Sized(n,sizeof(MarkerNode));}
struct TreeOwner {
 MarkerTree Value{};
 TreeOwner(){auto* h=static_cast<MarkerNode*>(foundation::Allocate(sizeof(MarkerNode)));*h={};h->Left=h->Parent=h->Right=h;h->Nil=h->Color=1;Value.Head=h;}
 ~TreeOwner(){if(Value.Head){destroy_values(Value.Head->Parent);destroy_nodes(Value.Head->Parent);foundation::Deallocate_Sized(Value.Head,sizeof(MarkerNode));}}
};
MarkerTree& tree(void* p){return *reinterpret_cast<MarkerTree*>(static_cast<unsigned char*>(p)+0x2a40);}
void close(ChunkReaderClass& r){if(!r.Close_Chunk())throw std::runtime_error("Invalid marker chunk close");}
bool parse(const game_stl::String& name,Markers& output){
 FileClass file(name.c_str());if(!file.Open(FILE_ACCESS_READ,false))return false;
 ChunkReaderClass r(&file);MarkerOwner staged;
 bool stop=false;
 while(!stop && file.Tell()<file.Size()){
  if(!r.Open_Chunk())throw std::runtime_error("Invalid marker top chunk");
  const auto kind=r.Cur_Chunk_Id();
  if(kind==2){
   while(r.Counters[r.Depth-1]<static_cast<std::int32_t>(r.Cur_Chunk_Length())){
    if(!r.Open_Chunk())throw std::runtime_error("Invalid marker child chunk");
    if(r.Cur_Chunk_Id()!=11){close(r);stop=true;break;}
    Marker value{};unsigned mask=0;
    while(r.Micro_Active||r.Counters[r.Depth-1]<static_cast<std::int32_t>(r.Cur_Chunk_Length())){
     if(!r.Open_Micro_Chunk())throw std::runtime_error("Invalid marker micro chunk");
     const auto id=r.Cur_Micro_Chunk_Id();
     if(id>=12&&id<=15){
      if(r.Cur_Micro_Chunk_Length()!=4)throw std::runtime_error("Invalid marker field length");
      // Last duplicate wins; unknown fields are skipped. Never publish partial records.
      if(!r.Read(reinterpret_cast<unsigned char*>(&value)+(id-12)*4,4,nullptr))throw std::runtime_error("Truncated marker field");
      mask|=1u<<(id-12);
     }
     if(!r.Close_Micro_Chunk())throw std::runtime_error("Invalid marker micro close");
    }
    if(mask==15)foundation::append_trivial_vector(&staged.Value,value);
    close(r);
   }
  }else if(kind!=0&&kind!=3)stop=true;
  close(r);
 }
 if(!staged.Value.ActiveCount)return false;
 // Reserve before touching prior output, so parser errors/allocation failures preserve it.
 const auto total=std::uint64_t(output.ActiveCount)+staged.Value.ActiveCount;
 if(total>static_cast<unsigned>(INT_MAX>>1))throw std::length_error("Map marker count");
 if(total>static_cast<unsigned>(output.VectorMax))foundation::resize_trivial_vector(&output,static_cast<unsigned>(total),false,true);
 std::memcpy(output.Vector+output.ActiveCount,staged.Value.Vector,staged.Value.ActiveCount*sizeof(Marker));output.ActiveCount=static_cast<int>(total);
 return true;
}
}
void Install_Marker_Vector(Markers& v)noexcept{v.VTable=table;}
bool Parse_Markers(const game_stl::String& filename,Markers& out){Guard guard;return parse(filename,out);}
namespace {
void detach_borrowers(void* bar)noexcept{
 auto& t=tree(bar);
 auto borrowed=[](auto&& visit,MarkerNode* n,std::uintptr_t p)->bool {
  if(!n||n->Nil)return false;
  if(n->Values&&n->Values->Vector){const auto first=reinterpret_cast<std::uintptr_t>(n->Values->Vector);const auto bytes=std::uint64_t(n->Values->ActiveCount)*sizeof(Marker);
   if(p>=first && p-first<bytes && (p-first)%sizeof(Marker)==0)return true;}
  return visit(visit,n->Left,p)||visit(visit,n->Right,p);
 };
 // Named component bindings are live here. Lists may omit hidden controls.
 for(int id=0x2df;id<0x339;++id){
  auto* node=static_cast<unsigned char*>(engine::ui::Named_Binding(id));
  // Component parent chains are acyclic by owner construction.
  while(node){auto*& slot=*reinterpret_cast<void**>(node+0x50);
   if(t.Head&&borrowed(borrowed,t.Head->Parent,reinterpret_cast<std::uintptr_t>(slot)))slot=nullptr;
   node=*reinterpret_cast<unsigned char**>(node+0x28);
  }
 }
 for(auto offset:{0x2a50,0x2a68,0x2a80,0x2a98})reinterpret_cast<DynamicVectorClass<void*>*>(static_cast<unsigned char*>(bar)+offset)->ActiveCount=0;
}
}
bool Marker_Operation_Active()noexcept{return busy;}
void Detach_Marker_Borrowers(void* bar){Guard guard;detach_borrowers(bar);}
void Clear_Marker_Payloads(void* bar){Guard guard;auto& t=tree(bar);if(t.Head)destroy_values(t.Head->Parent);}
void Load_Planet_Markers(void* bar){
 Guard guard;Types types;TreeOwner staged;
 leaf::Append_Filtered_Type_Pointers_KL(foundation::Type_Directory_Field<void,0>(),&types.Value,3);
 for(int i=0;i<types.Value.ActiveCount;++i){
  auto* type=types.Value.Vector[i];const auto& name=*reinterpret_cast<const game_stl::String*>(static_cast<unsigned char*>(type)+0x690);
  if(!name.Size)continue;
  Text filename(std::string("Data\\Art\\Maps\\")+std::string(name.c_str(),name.Size));
  MarkerOwner values;parse(filename.Value,values.Value);
  ScopedRecord header;Text owned(std::string(filename.Value.c_str(),filename.Value.Size));Parse(owned.Value,header.Value);
  auto& t=staged.Value;auto* candidate=t.Head;auto* n=t.Head->Parent;
  struct Position {MarkerNode* Parent;std::uint32_t Left,Padding;} where{t.Head,0,0};
  const auto key=reinterpret_cast<std::uintptr_t>(type);
  while(!n->Nil){where.Parent=n;if(n->Key<key){n=n->Right;where.Left=0;}else{candidate=n;n=n->Left;where.Left=1;}}
  std::unique_ptr<Markers,VectorFree> vector(static_cast<Markers*>(foundation::Allocate(sizeof(Markers))));*vector=values.Value;values.Value.Vector=nullptr;
  if(candidate->Nil||key<candidate->Key){
   std::unique_ptr<MarkerNode,Free> added(static_cast<MarkerNode*>(foundation::Allocate(sizeof(MarkerNode))));*added={};added->Key=key;added->Left=added->Parent=added->Right=t.Head;
   candidate=static_cast<MarkerNode*>(leaf::Insert_Tree_Node_QI(&t,&where,added.get()));added.release();
  }
  if(candidate->Values){foundation::free_dynamic_vector_storage(candidate->Values);foundation::Deallocate(candidate->Values);}
  candidate->Width=header.Value.ValueBC;candidate->Height=header.Value.ValueC0;candidate->Values=vector.release();
 }
 // Publication and retirement do not allocate. Borrower retirement is handled by the UI owner.
 detach_borrowers(bar);
 std::swap(tree(bar),staged.Value);
}
}
