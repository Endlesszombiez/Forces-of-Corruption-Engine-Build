#include "animation_database.hpp"
#include "sound_manager_storage.hpp"
#include "sfx_manager.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/io/file_class.hpp"
#include "game/statics/static_templates.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <utility>
namespace audio {
namespace {
struct Live {Animation_Mapper* Mapper;Live* Next;};Live* live=nullptr;
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Record{Animation_Record Value{};Record(){game_stl::Construct_Empty(&Value.Name);}~Record(){game_stl::Tidy(&Value.Name);}};
struct Stage{Animation_Mapper Value;Stage(){Construct_Animation_Mapper(Value);}~Stage(){Destroy_Animation_Mapper(Value);}};
struct Global {Animation_Mapper Value;Global(){Construct_Animation_Mapper(Value);}~Global(){Destroy_Animation_Mapper(Value);}};
Global& Owner(){(void)Primary_Sound_Manager_Field<void>();static Global p;return p;}
void Empty_Head(Animation_Mapper& p){p.Head->Left=p.Head->Parent=p.Head->Right=p.Head;p.Count=0;}
struct Tokens {char* Cursor;char* Next(){if(!Cursor)return nullptr;auto* start=Cursor+std::strspn(Cursor," ,\t\n\r");if(!*start){Cursor=nullptr;return nullptr;}auto* end=start+std::strcspn(start," ,\t\n\r");if(*end){*end=0;Cursor=end+1;}else Cursor=nullptr;return start;}};
bool Borrows(Animation_Node* node,const SoundManagerStorage& manager){if(node->Nil)return false;if(Borrows(node->Left,manager)||Borrows(node->Right,manager))return true;for(auto* r=node->Records.First;r!=node->Records.Last;++r)if(!r->Kind && r->Sound)for(auto* n=manager.Resources.Head->Next;n!=manager.Resources.Head;n=n->Next)if(r->Sound==n->Value)return true;return false;}
}
Animation_Mapper& Animation_Database(){return Owner().Value;}
std::int32_t Initialize_Animation_Database(){auto& p=Animation_Database();if(!p.Head)Construct_Animation_Mapper(p);return 0;}
void Shutdown_Animation_Database()noexcept{Destroy_Animation_Mapper(Animation_Database());}
void Construct_Animation_Mapper(Animation_Mapper& p){p={};game_stl::Construct_Empty(&p.Filename);std::unique_ptr<Animation_Node,Free> head(static_cast<Animation_Node*>(foundation::Allocate(sizeof(Animation_Node))));auto* node=static_cast<Live*>(foundation::Allocate(sizeof(Live)));std::memset(head.get(),0,sizeof(Animation_Node));head->Left=head->Parent=head->Right=head.get();head->Color=head->Nil=1;p.Head=head.release();node->Mapper=&p;node->Next=live;live=node;}
void Destroy_Animation_Records(void* raw)noexcept{auto& p=*static_cast<game_stl::Vector<Animation_Record>*>(raw);for(auto* r=p.First;r!=p.Last;++r)statics::Destroy_String_Member<0x10>(reinterpret_cast<std::uint8_t*>(r));if(p.First)game_stl::Free_Storage(&p);}
void Destroy_Animation_Range(void*,std::uint8_t* first,std::uint8_t* last)noexcept{for(;first!=last;first+=sizeof(Animation_Record))statics::Destroy_String_Member<0x10>(first);}
void Erase_Animation_Tree(void* tree,void* allocator,void* raw)noexcept{auto* node=static_cast<Animation_Node*>(raw);while(node && !node->Nil){Erase_Animation_Tree(tree,allocator,node->Right);auto* left=node->Left;Destroy_Animation_Records(&node->Records);foundation::Deallocate_Sized(node,sizeof(*node));node=left;}}
void Clear_Animation_Mapper(Animation_Mapper& p)noexcept{p.Loaded=0;p.Timestamp=0;p.Filename.Size=0;if(p.Filename.Capacity>=16)p.Filename.Pointer[0]=0;else p.Filename.Buffer[0]=0;if(p.Head){Erase_Animation_Tree(&p.Head,&p.Head,p.Head->Parent);Empty_Head(p);}}
void Destroy_Animation_Mapper(Animation_Mapper& p)noexcept{Clear_Animation_Mapper(p);foundation::Deallocate_Sized(p.Head,sizeof(Animation_Node));p.Head=nullptr;game_stl::Tidy(&p.Filename);auto** at=&live;while(*at && (*at)->Mapper!=&p)at=&(*at)->Next;if(*at){auto* n=*at;*at=n->Next;foundation::Deallocate(n);}}
void Clear_Animation_SFX_Borrows(const SoundManagerStorage& manager)noexcept{if(!manager.Resources.Head)return;for(auto* n=live;n;n=n->Next)if(n->Mapper->Head && Borrows(n->Mapper->Head->Parent,manager))Clear_Animation_Mapper(*n->Mapper);}
bool Load_Animation_Database(Animation_Mapper& target,const game_stl::String& filename,std::uint8_t incremental){const std::string path(filename.c_str(),filename.Size);FileClass file(path);if(!file.Open(0,false)){Debug_Printf("Error: Can't open file %s\n",path.c_str());return false;}const auto timestamp=file.Get_Date_Time();if(incremental==1 && timestamp<=target.Timestamp)return false;Debug_Printf("AnimSFXMapperClass: Loading data from file '%s'\n",path.c_str());const auto size=file.Size();if(size>INT32_MAX)throw std::length_error("Animation mapper file too large");
 std::unique_ptr<char,Free> buffer(static_cast<char*>(foundation::Allocate(static_cast<std::size_t>(size)+2)));if(static_cast<std::uint32_t>(file.Read(buffer.get(),size))!=size)return false;file.Close();buffer.get()[size]=0;
 Stage stage;auto& p=stage.Value;leaf::Assign_String_TA(&p.Filename,path.c_str(),path.size());p.Timestamp=timestamp;Tokens tokens{buffer.get()};for(char* word=tokens.Next();word;word=tokens.Next()){
 if(_stricmp(word,"SOUND")==0){auto* key=tokens.Next();if(!key)continue;auto* percent=tokens.Next();if(!percent)continue;auto* name=tokens.Next();if(!name)continue;foundation::Uppercase(key);foundation::Uppercase(name);const auto hash=leaf::crc32_bytes_Entry(key,static_cast<std::uint32_t>(std::strlen(key)),0);const auto soundHash=leaf::crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);Record record;record.Value.Frame=static_cast<float>(std::atoi(percent))/100.0f;record.Value.Sound=leaf::Find_Map_Value_For_Key(Primary_Sound_Manager_Field<void>(),soundHash);if(record.Value.Sound && record.Value.Frame>=0){auto* records=static_cast<game_stl::Vector<Animation_Record>*>(leaf::Tree_Vector_Value_TB(&p.Head,&hash));if(records->Last==records->End)leaf::Insert_Named56_Vector_SO(records,records->Last,&record.Value);else{auto* out=records->Last;*out=record.Value;game_stl::Construct_Empty(&out->Name);++records->Last;}}}
 else if(_stricmp(word,"SURFACE")==0){auto* key=tokens.Next();if(!key)continue;auto* percent=tokens.Next();if(!percent)continue;auto* type=tokens.Next();if(!type)continue;auto* name=tokens.Next();if(!name)continue;leaf::Add_Weighted_Name_TK(&p,key,percent,type,name);}}
 p.Loaded=1;std::swap(target.Loaded,p.Loaded);std::swap(target.Filename,p.Filename);std::swap(target.Timestamp,p.Timestamp);std::swap(target.Head,p.Head);std::swap(target.Count,p.Count);return true;}
}
