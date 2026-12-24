#include "game/players/ship_names.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/config/game_constants.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/random_state.hpp"
#include <atomic>
#include <bit>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>
#include <stdexcept>
#include <string>
namespace players::ship_names {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
const Delete manager_table[]{Delete_Manager};
struct Holder_Table {void(*Release)(void*);Delete Destroy;};
struct Holder_Storage {const Holder_Table* Table;Manager* Instance;};
void Release_Holder(void*);
const Holder_Table holder_table{Release_Holder,Delete_Holder};
constinit Holder_Storage holder{&holder_table,nullptr};
enum class Phase {Cold,Constructing,Ready,Destroying};
constinit Phase phase=Phase::Cold;
bool exit_registered=false;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
bool fail_registration=false;
#endif
class Operation {
public:
 explicit Operation(void* object):Object(object),Previous(active){for(auto* p=active;p;p=p->Previous)if(p->Object==object)throw std::logic_error("Recursive ship-name operation");active=this;}
 ~Operation(){active=Previous;}
 static void Check(void* object){for(auto* p=active;p;p=p->Previous)if(p->Object==object)throw std::logic_error("Recursive ship-name operation");}
private:void* Object;Operation* Previous;static thread_local Operation* active;
};
thread_local Operation* Operation::active=nullptr;
void Clear_Map(Manager& m){
 for(auto* n=m.Map.sentinel->next;n!=m.Map.sentinel;n=n->next){auto* list=reinterpret_cast<Name_List*>(n->value);if(list)list->Release();n->value=0;}
 foundation::clear_identity_map(&m.Map);
}
void Destroy_Contents(Manager& m){
 for(auto* p=m.References.First;p!=m.References.Last;++p){if(p->Reference)p->Reference->Release();p->Reference=nullptr;}
 game_stl::Free_Storage(&m.References);
 if(m.Map.sentinel){Clear_Map(m);foundation::Destroy_Identity_Map(&m.Map);m.Map={};}
}
struct Source {std::uint64_t Prefix,Key;game_stl::String Filename;};
static_assert(sizeof(Source)==0x30 && offsetof(Source,Filename)==0x10);
foundation::IdentityNode* Find_Or_Insert(Manager& m,std::uint64_t key){foundation::IdentityInsertResult out{};return foundation::get_or_create_identity(&m.Map,&out,&key)->node;}
void Set(foundation::IdentityNode* node,Name_List* value,foundation::IdentityNode* source=nullptr){
 if(reinterpret_cast<Name_List*>(node->value)==value)return;
 if(auto* old=reinterpret_cast<Name_List*>(node->value)){old->Release();if(source)value=reinterpret_cast<Name_List*>(source->value);}
 node->value=reinterpret_cast<std::uintptr_t>(value);if(value)value->AddRef();
}
void Append_Name(Name_List& list,const std::wstring& text){
 auto* value=reinterpret_cast<const game_stl::WString*>(&text);
 if(list.Names.Last==list.Names.End)leaf::Insert_Wide_String_TC(&list.Names,list.Names.Last,value);
 else {leaf::Copy_Construct_WString(list.Names.Last,value);++list.Names.Last;}
}
// One borrowed result object survives manager shutdown and is overwritten by
// later calls, including failed calls. Its native CRT lifetime owns its buffer exactly once.
struct Owned_Wide {
 game_stl::WString Value{};
 Owned_Wide() noexcept {Value.Capacity=7;}
 ~Owned_Wide(){game_stl::Tidy(&Value);}
 Owned_Wide(const Owned_Wide&)=delete;
 Owned_Wide& operator=(const Owned_Wide&)=delete;
 void Move_To(game_stl::WString& destination) noexcept {
  game_stl::Tidy(&destination);destination=Value;Value={};Value.Capacity=7;
 }
};
Owned_Wide& Name_Output(){static Owned_Wide output;return output;}
constinit std::atomic_flag output_busy=ATOMIC_FLAG_INIT;
class Output_Use {
public:
 Output_Use(){if(output_busy.test_and_set(std::memory_order_acquire))throw std::logic_error("Overlapping ship-name output operation");}
 ~Output_Use(){output_busy.clear(std::memory_order_release);}
};
constinit std::uint8_t subtractive_roman=1;
// Opaque Shuffle_Records32_QL ABI; its second MT buffer is written before use.
struct Name_Random {std::uint32_t Index;std::uint32_t Words[1248];std::uint32_t Mask;};
struct Name_Random_Adaptor {Name_Random* Engine;std::uint64_t Bits,Maximum;};
static_assert(offsetof(Name_Random,Words)==4 && offsetof(Name_Random,Mask)==0x1384 && sizeof(Name_Random)==0x1388);
static_assert(sizeof(Name_Random_Adaptor)==0x18 && offsetof(Name_Random_Adaptor,Bits)==8);
struct Roman_Step {std::int32_t Value;const wchar_t* Text;std::int32_t Subtractive;const wchar_t* Subtractive_Text;};
constexpr Roman_Step roman_steps[]{
 {1000,L"M",900,L"CM"},{500,L"D",400,L"CD"},{100,L"C",90,L"XC"},
 {50,L"L",40,L"XL"},{10,L"X",9,L"IX"},{5,L"V",4,L"IV"},{1,L"I",1,L"I"}
};
std::uint64_t Roman_Text(std::int32_t cycle,wchar_t (&text)[32]) {
 std::uint64_t used=0;
 auto append=[&](const wchar_t* token){while(*token){if(used==31)throw std::length_error("Ship-name Roman suffix too long");text[used++]=*token++;}};
 for(const auto& step:roman_steps){
  while(step.Value<=cycle){append(step.Text);cycle-=step.Value;}
  if(subtractive_roman && step.Subtractive<=cycle){append(step.Subtractive_Text);cycle-=step.Subtractive;}
  if(cycle<=0)break;
 }
 text[used]=0;return used;
}
void Release_Holder(void* p){
 auto& h=*static_cast<Holder_Storage*>(p);
 if(phase==Phase::Constructing||phase==Phase::Destroying)throw std::logic_error("Recursive ship-name lifetime operation");
 if(!h.Instance)return;
 Operation::Check(h.Instance);
 phase=Phase::Destroying;
 try{Delete_Manager(h.Instance,1);h.Instance=nullptr;foundation::Remove_Singleton_Holder(&h);phase=Phase::Cold;}
 catch(...){phase=Phase::Ready;throw;}
}
}
Name_List::Name_List() noexcept {Filename={};Filename.Capacity=15;}
Name_List::~Name_List(){for(auto* n=Names.First;n!=Names.Last;++n)game_stl::Tidy(n);game_stl::Free_Storage(&Names);game_stl::Tidy(&Filename);}
void* Name_List::operator new(std::size_t size){return game_stl::Game_New(size);}
void Name_List::operator delete(void* p) noexcept {game_stl::Game_Delete(p,sizeof(Name_List));}
void* Delete_Name_List(void* p,std::uint32_t flags){auto* list=static_cast<Name_List*>(p);list->~Name_List();if(flags&1)Name_List::operator delete(p);return p;}
void* Construct(void* storage){
 auto& m=*static_cast<Manager*>(storage);m={};m.Table=const_cast<Delete*>(manager_table);
 try{foundation::Initialize_Identity_Map(&m.Map);Load_External_Names(&m);}
 catch(...){Destroy_Contents(m);throw;}
 return storage;
}
void* Delete_Manager(void* p,std::uint32_t flags){
 Operation guard(p);auto& m=*static_cast<Manager*>(p);m.Table=const_cast<Delete*>(manager_table);Destroy_Contents(m);
 if(flags&1)game_stl::Game_Delete(p,sizeof(Manager));return p;
}
bool Load_External_Names(void* p){
 Operation guard(p);auto& m=*static_cast<Manager*>(p);m.Loaded=0;Clear_Map(m);
 auto& sources=*engine::config::Game_Constants_Field<game_stl::Vector<Source>,0x119a8>();
 // Preserve the recovered signed source-count gate and source order.
 const auto count=static_cast<std::int32_t>(sources.size());
 for(std::int32_t i=0;i<count;++i){const auto& source=sources.First[i];auto* existing=m.Map.sentinel->next;
  while(existing!=m.Map.sentinel){auto* list=reinterpret_cast<Name_List*>(existing->value);if(list&&_stricmp(list->Filename.c_str(),source.Filename.c_str())==0)break;existing=existing->next;}
  if(existing!=m.Map.sentinel){Set(Find_Or_Insert(m,source.Key),reinterpret_cast<Name_List*>(existing->value),existing);continue;}
  FileClass file(*reinterpret_cast<const std::string*>(&source.Filename));if(!file.FileClass::Open(0,false))continue;
  file.Set_Unicode(true);std::wstring line;Name_List* published=nullptr;
  while(file.Read_Line(line)){
   if(line.empty())continue;
   if(!published){
    auto staged=std::make_unique<Name_List>();leaf::Copy_String_Construct(&staged->Filename,&source.Filename);
    auto* node=Find_Or_Insert(m,source.Key);Set(node,staged.get());published=staged.release();
   }
   Append_Name(*published,line);
  }
 }
 return true;
}
void Reset_Cursors(void* p){Operation guard(p);leaf_ei::Clear_Dword_Pairs_For_Each_Entry(p);}
std::uint8_t& Subtractive_Roman_Mode() noexcept {return subtractive_roman;}
game_stl::WString* Next_Name(void* p,const void* object_type) {
 if(*engine::modes::Manager_Field<std::uint8_t,0x1e4>())return nullptr;
 Operation operation(p);Output_Use use;
 auto& output=Name_Output().Value;auto& manager=*static_cast<Manager*>(p);
 if(!manager.Loaded){
  manager.Loaded=1;
  Name_Random random;random.Index=624;random.Mask=0xffffffffu;
  random.Words[0]=engine::simulation::Random_State();
  for(std::uint32_t i=1;i<624;++i){const auto previous=random.Words[i-1];random.Words[i]=1812433253u*(previous^(previous>>30))+i;}
  // Alias keys intentionally shuffle the same list again with the same engine.
  for(auto* node=manager.Map.sentinel->next;node!=manager.Map.sentinel;node=node->next){
   auto* list=reinterpret_cast<Name_List*>(node->value);Name_Random_Adaptor adaptor{&random,32,0xffffffffu};
   leaf::Shuffle_Records32_QL(list->Names.First,list->Names.Last,&adaptor);
  }
 }
 const auto key=static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(object_type));foundation::IdentityNode* node=nullptr;
 foundation::find_identity(&manager.Map,&node,&key);if(node==manager.Map.sentinel)return nullptr;
 auto* list=reinterpret_cast<Name_List*>(node->value);if(list->Names.First==list->Names.Last)return nullptr;
 const auto index_bits=static_cast<std::uint32_t>(list->Cursor);const auto index=std::bit_cast<std::int32_t>(index_bits);
 const auto cycle=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(list->Cursor>>32));
 // The original dereferences these invalid indices. Report an explicit error.
 if(index<0 || static_cast<std::uint64_t>(index)>=list->Names.size())throw std::out_of_range("Ship-name cursor index out of range");
 const auto& selected=list->Names.First[index];
 if(&selected!=&output)leaf::Assign_Wide_Text_TC(&output,selected.c_str(),selected.Size);
 if(cycle!=0){
  // Preserve the defined base-copy prefix; never scan the original's unwritten
  // Roman scratch for negative cycles or cycles above 3999.
  if(cycle<0 || cycle>3999)throw std::out_of_range("Unsupported ship-name Roman cycle");
  wchar_t text[32];const auto length=Roman_Text(cycle,text);
  Owned_Wide roman,space,suffix;leaf::Assign_Wide_Text_TC(&roman.Value,text,length);leaf::Assign_Wide_Text_TC(&space.Value,L" ",1);
  leaf::Concat_Wide_Moving_SI(&suffix.Value,0,&space.Value,&roman.Value);
  leaf::Append_WString_ST(&output,suffix.Value.c_str(),suffix.Value.Size);
 }
 // Cursor halves are updated independently. Re-read the node's list before
 // the exhaustion comparison and after the high-word store, as the original.
 std::uint32_t next=index_bits+1u;list=reinterpret_cast<Name_List*>(node->value);
 const auto count=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(list->Names.size()));
 if(std::bit_cast<std::int32_t>(next)>=count){
  const auto high=static_cast<std::uint32_t>(list->Cursor>>32)+1u;
  list->Cursor=(list->Cursor&0xffffffffull)|(static_cast<std::uint64_t>(high)<<32);
  list=reinterpret_cast<Name_List*>(node->value);next=0;
 }
 list->Cursor=(list->Cursor&0xffffffff00000000ull)|next;
 // Quoting happens after consumption, so a later allocation failure does not
 // roll the cursor back. Temporaries own partial constructions on exceptions.
 Owned_Wide close,open,quoted;leaf::Assign_Wide_Text_TC(&close.Value,L"\"",1);leaf::Assign_Wide_Text_TC(&open.Value,L"\"",1);
 leaf::Append_WString_ST(&open.Value,output.c_str(),output.Size);
 leaf::Concat_Wide_Moving_SI(&quoted.Value,0,&open.Value,&close.Value);quoted.Move_To(output);
 return &output;
}
Manager* Get(){
 if(phase==Phase::Constructing||phase==Phase::Destroying)throw std::logic_error("Recursive ship-name acquisition");
 if(holder.Instance){Operation::Check(holder.Instance);return holder.Instance;}
 foundation::Singleton_Registry();
 if(!exit_registered){int result=0;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
  if(fail_registration){fail_registration=false;result=-1;}else
#endif
  result=std::atexit(Shutdown);
  if(result)throw std::runtime_error("Ship-name exit registration failed");exit_registered=true;
 }
 phase=Phase::Constructing;void* raw=nullptr;bool constructed=false;
 try{raw=game_stl::Game_New(sizeof(Manager));Construct(raw);constructed=true;foundation::Append_Singleton_Holder(&holder);holder.Instance=static_cast<Manager*>(raw);phase=Phase::Ready;return holder.Instance;}
 catch(...){if(raw){if(constructed)Delete_Manager(raw,1);else game_stl::Game_Delete(raw,sizeof(Manager));}phase=Phase::Cold;throw;}
}
Manager* Peek() noexcept{return holder.Instance;}
void* Holder() noexcept{return &holder;}
void Reset_Holder() noexcept{holder.Table=&holder_table;}
std::int32_t Initialize_Holder(){Reset_Holder();return 0;}
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder_Storage*>(p)->Table=&holder_table;if(flags&1)game_stl::Game_Delete(p,sizeof(Holder_Storage));return p;}
void Shutdown(){Release_Holder(&holder);}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Next_Exit_Registration() noexcept {fail_registration=true;} void Reset_Name_Output(){Output_Use use;game_stl::Tidy(&Name_Output().Value);}}
#endif
}

REIMPL_REPLACE(0x1404e5b30,players::ship_names::Next_Name);
