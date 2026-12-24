#include "global_values.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include <cstdlib>
#include <exception>
#include <stdexcept>
namespace engine::lua {
namespace {
constinit Global_Value_Map values{};
constinit bool busy=false,pending_shutdown=false,registered=false,destroying=false;
void Free_Nodes(Global_Value_Node* node){
 std::exception_ptr error;
 while(node){auto* next=node->Next;auto* value=node->Value;node->Value=nullptr;
  try{if(value)value->Release();}catch(...){if(!error)error=std::current_exception();}
  game_stl::Tidy(&node->Name);game_stl::Game_Delete(node,sizeof(Global_Value_Node));node=next;
 }
 if(error)std::rethrow_exception(error);
}
Global_Value_Node* Detach(Global_Value_Map& map){
 auto* head=map.Head;if(!head||head->Next==head)return nullptr;
 auto* first=head->Next;head->Previous->Next=nullptr;head->Next=head;head->Previous=head;map.Size=0;
 for(auto* p=map.Buckets.First;p!=map.Buckets.Last;++p)*p=reinterpret_cast<std::uint64_t>(head);
 return first;
}
void Destroy_Raw(){
 auto detached=values;values={};pending_shutdown=false;destroying=true;
 auto* nodes=Detach(detached);auto* head=detached.Head;
 game_stl::Deallocate_Bytes(detached.Buckets.First,detached.Buckets.size()*8);
 std::exception_ptr error;try{Free_Nodes(nodes);}catch(...){error=std::current_exception();}
 if(head)game_stl::Game_Delete(head,sizeof(Global_Value_Node));
 destroying=false;if(error)std::rethrow_exception(error);
}
struct Guard {
 Guard(){if(busy)throw std::logic_error("Reentrant GlobalValue map operation");busy=true;}
 ~Guard()noexcept(false){
  if(pending_shutdown){try{Destroy_Raw();}catch(...){busy=false;if(!std::uncaught_exceptions())throw;}}
  busy=false;
 }
};
void Ensure(){
 if(values.Head)return;
 Global_Value_Map pending{};Initialize_Member_Map(&pending);
 try{if(!registered){if(std::atexit(Destroy_Global_Values))throw std::runtime_error("GlobalValue exit registration failed");registered=true;}}
 catch(...){game_stl::Deallocate_Bytes(pending.Buckets.First,pending.Buckets.size()*8);game_stl::Game_Delete(pending.Head,sizeof(Global_Value_Node));throw;}
 values=pending;
}
void** Slot(const game_stl::String& name){return static_cast<void**>(leaf::Find_Or_Insert_String_Qword_NG(&values,&name));}
template<class F>decltype(auto) Operation(F&& call){return With_User_Invocation(nullptr,[&]{Guard guard;return call();});}
}
const Global_Value_Map* Peek_Global_Values()noexcept{return values.Head?&values:nullptr;}
void Initialize_Global_Values(){Operation([]{Ensure();});}
void Destroy_Global_Values(){if(busy){if(!destroying)pending_shutdown=true;return;}Operation([]{Destroy_Raw();});}
void Clear_Global_Values(){Operation([]{if(values.Head)Free_Nodes(Detach(values));});}
void Set_Global_Value(const game_stl::String& name,luascript::LuaVar* value){Operation([&]{
 Ensure();if(value)value->AddRef();void** slot;
 try{slot=Slot(name);}catch(...){if(value)value->Release();throw;}
 auto* old=static_cast<luascript::LuaVar*>(*slot);*slot=value;
 // Publish and retain before releasing the previous value; no node access follows callbacks.
 if(old)old->Release();
 });}
luascript::LuaTable* Return_Global_Value(luascript::LuaUserVar* self,const game_stl::String& name){return Operation([&]()->luascript::LuaTable*{
 Ensure();auto* value=static_cast<luascript::LuaVar*>(Find_Member(&values,name));
 // Guard prevents reentrant mutation while Return_Variable retains its result.
 return luascript::Return_Variable(self,value);
 });}
std::uint32_t Save_Global_Values(void* writer){return Operation([&]()->std::uint32_t{
 Ensure();auto* w=static_cast<ChunkWriterClass*>(writer);std::uint8_t good=1;
 for(auto* node=values.Head->Next;node!=values.Head;node=node->Next){
  good&=static_cast<std::uint8_t>(w->Begin_Chunk(0));good&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1));
  good&=static_cast<std::uint8_t>(w->Write_String(node->Name.c_str(),nullptr));good&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
  good&=static_cast<std::uint8_t>(w->End_Chunk());good&=static_cast<std::uint8_t>(w->Begin_Chunk(2));
  good&=static_cast<std::uint8_t>(leaf::Save_Script_Value_YQ(writer,node->Value,nullptr));good&=static_cast<std::uint8_t>(w->End_Chunk());
 }
 return good;
 });}
std::uint32_t Load_Global_Values(void* reader){return Operation([&]()->std::uint32_t{
 Ensure();Free_Nodes(Detach(values));auto* r=static_cast<ChunkReaderClass*>(reader);game_stl::String name{};name.Capacity=15;
 return With_Cleanup(&name,Tidy_String,[&]()->std::uint32_t{
  std::uint8_t good=1;
  while(r->Open_Chunk()){
   if(r->Cur_Chunk_Id()==0){while(r->Open_Micro_Chunk()){if(r->Cur_Micro_Chunk_Id()==1)r->Read_String(reinterpret_cast<std::string*>(&name),nullptr);r->Close_Micro_Chunk();}}
   else if(r->Cur_Chunk_Id()==2)good&=leaf::Load_Lua_Value_VO(reader,Slot(name),nullptr);
   r->Close_Chunk();
  }
  return good;
 });
 });}
}
