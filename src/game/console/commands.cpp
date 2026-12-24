#include "commands.hpp"
#include "resources.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/foundation/formatting.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/wide_strings.hpp"
#include <bit>
#include <cctype>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>
namespace engine::console {
namespace {
Game_Command_Actions actions{};
struct Narrow {game_stl::String Value{};Narrow(){Value.Capacity=15;}~Narrow(){game_stl::Tidy(&Value);}};
void Assign(game_stl::String& result,const char* text){
 game_stl::Construct_Empty(&result);const auto length=std::strlen(text);
 if(length<16)std::memcpy(result.Buffer,text,length+1);
 else{result.Capacity=length|15ULL;result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(result.Capacity+1));std::memcpy(result.Pointer,text,length+1);}result.Size=length;
}
// These slots are bare RET in every shipped command table, not missing work.
void Unchanged(void*){}
void Empty_Execute(void*,const char*){}
void Execute_Switch(void*,const char*){if(!actions.Switch_Sides)throw std::logic_error("Switch command service is unbound");actions.Switch_Sides();}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* base_table[]={ENTRY(Delete_Command),ENTRY(Unchanged),ENTRY(Unchanged),ENTRY(Empty_Execute),ENTRY(Empty_Description)};
void* players_table[]={ENTRY(Delete_Players_Command),ENTRY(Unchanged),ENTRY(Update_Players_Command),ENTRY(Set_Players_Mode),ENTRY(Players_Description)};
void* switch_table[]={ENTRY(Delete_Command),ENTRY(Unchanged),ENTRY(Unchanged),ENTRY(Execute_Switch),ENTRY(Switch_Description)};
#undef ENTRY
void Clear_Players(Players_Command& p){
 for(auto** item=p.Text.First;item!=p.Text.Last;++item)if(*item){void* ref=static_cast<char*>(*item)+0x40;reinterpret_cast<void(*)(void*)>((*static_cast<void***>(ref))[1])(ref);*item=nullptr;}p.Text.Last=p.Text.First;
 if(p.Extra){auto* extra=p.Extra;reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(extra))[0])(extra,1);p.Extra=nullptr;}
}
void Print(void* self,const char* format,...){std::va_list args;va_start(args,format);try{Append_Formatted(self,format,args);}catch(...){va_end(args);throw;}va_end(args);}
std::string Format_V(const char* format,std::va_list args){
 std::va_list copy;va_copy(copy,args);const auto options=foundation::formatting::Printf_Options();const auto length=foundation::formatting::Narrow(options|2,nullptr,0,format,nullptr,copy);va_end(copy);
 if(length<0)throw std::runtime_error("Command formatting failed");std::vector<char> bytes(static_cast<std::size_t>(length)+1);if(foundation::formatting::Narrow(options|1,bytes.data(),bytes.size(),format,nullptr,args)<0)throw std::runtime_error("Command formatting failed");return {bytes.data()};
}
std::string Format_No_Arguments(const char* format,...){
 // Deliberately supplies no arguments for the recovered dynamic format call.
 // %% is defined; conversions consuming absent arguments remain an ABI boundary.
 std::va_list args;va_start(args,format);try{auto out=Format_V(format,args);va_end(args);return out;}catch(...){va_end(args);throw;}
}
std::string Input_UTF8(const game_stl::WString& input){
 const auto units=std::wcslen(input.c_str());if(units>INT_MAX)throw std::length_error("Console input too long");
 const int count=WideCharToMultiByte(CP_UTF8,0,input.c_str(),static_cast<int>(units),nullptr,0,nullptr,nullptr);std::string out(static_cast<std::size_t>(count),'\0');if(count)WideCharToMultiByte(CP_UTF8,0,input.c_str(),static_cast<int>(units),out.data(),count,nullptr,nullptr);return out;
}
bool Space(std::int8_t c){if(c < -1)return MB_CUR_MAX>1 && _isctype_l(c,8,nullptr)!=0;return std::isspace(static_cast<int>(c))!=0;}
void List(State& s){
 std::string listing="Commands available: ";bool first=true;
 for(auto** p=s.Commands.First;p!=s.Commands.Last;++p){const auto& name=static_cast<Command*>(*p)->Name;
  const auto limit=static_cast<std::uint32_t>(s.Columns)-1;
  if(listing.size()+name.Size>=limit){listing+=',';Print(&s,listing.c_str());listing.clear();}else if(!first)listing+=',';
  first=false;listing.append(name.c_str());
 }if(!listing.empty())Print(&s,listing.c_str());
}
struct Cursor_Restore {
 State& S;bool Restore;bool Active=true;
 ~Cursor_Restore(){if(Active && Restore){try{Set_Cursor(&S,1);}catch(...){/* keep input valid while unwinding */}}}
 void Finish(){Active=false;Set_Cursor(&S,static_cast<std::uint8_t>(Restore));}
};
}
void* Construct_Command(void* self,const char* name){auto& p=*static_cast<Command*>(self);p.Table=base_table;Assign(p.Name,name);return self;}
void Destroy_Command(void* self){auto& p=*static_cast<Command*>(self);p.Table=base_table;game_stl::Tidy(&p.Name);}
void* Delete_Command(void* self,std::uint32_t flags){Destroy_Command(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Command));return self;}
void* Delete_Players_Command(void* self,std::uint32_t flags){auto& p=*static_cast<Players_Command*>(self);Clear_Players(p);if(p.Text.First)game_stl::Free_Storage(&p.Text);Destroy_Command(self);if(flags&1)game_stl::Game_Delete(self,sizeof(Players_Command));return self;}
void* Empty_Description(void*,void* out){Assign(*static_cast<game_stl::String*>(out),"");return out;}
void* Players_Description(void*,void* out){Assign(*static_cast<game_stl::String*>(out),"Toggles player list display");return out;}
void* Switch_Description(void*,void* out){Assign(*static_cast<game_stl::String*>(out),"Switch players in playback mode");return out;}
void Set_Players_Mode(void* self,const char* text){
 auto& p=*static_cast<Players_Command*>(self);const auto next=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(p.Mode)+1);auto mode=next<3?next:0;
 if(text && *text){const auto parsed=foundation::Parse_Integer(text);if(parsed>=0 && parsed<3)mode=parsed;}p.Mode=mode;if(!mode)Clear_Players(p);
}
void Update_Players_Command(void* self){auto& p=*static_cast<Players_Command*>(self);if(!p.Mode){Clear_Players(p);return;}if(!actions.Refresh_Players)throw std::logic_error("Player display service is unbound");actions.Refresh_Players(self);}
void Register_Command(void* self,void* command){
 if(!command)return;auto& s=*static_cast<State*>(self);for(auto** p=s.Commands.First;p!=s.Commands.Last;++p)if(*p==command)throw std::invalid_argument("Console already owns this command");
 foundation::Append_Qword(&s.Commands,reinterpret_cast<std::uintptr_t>(command));
 // The recovered debug print is empty, but retrieving/destroying the description
 // is observable. Ownership has transferred even if description allocation fails.
 Narrow description;reinterpret_cast<void*(*)(void*,void*)>((*static_cast<void***>(command))[4])(command,&description.Value);
}
void Register_Startup_Commands(void* self,Game_Command_Actions services){
 if(!services.Refresh_Players || !services.Switch_Sides)throw std::invalid_argument("Startup command services are incomplete");
 auto& s=*static_cast<State*>(self);using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
 Block players_memory(game_stl::Game_New(sizeof(Players_Command)),foundation::Deallocate);auto* players=static_cast<Players_Command*>(players_memory.get());Construct_Command(players,"players");players->Base.Table=players_table;players->Mode=0;players->Text={};players->Extra=nullptr;
 auto delete_players=[](Players_Command* p){if(p)Delete_Players_Command(p,1);};std::unique_ptr<Players_Command,decltype(delete_players)> owned_players(players,delete_players);players_memory.release();
 Block switch_memory(game_stl::Game_New(sizeof(Command)),foundation::Deallocate);auto* change=static_cast<Command*>(Construct_Command(switch_memory.get(),"switch_player"));change->Table=switch_table;auto delete_switch=[](Command* p){if(p)Delete_Command(p,1);};std::unique_ptr<Command,decltype(delete_switch)> owned_switch(change,delete_switch);switch_memory.release();
 State staged(s.Columns,s.Rows);for(auto** p=s.Commands.First;p!=s.Commands.Last;++p)foundation::Append_Qword(&staged.Commands,reinterpret_cast<std::uintptr_t>(*p));Register_Command(&staged,players);Register_Command(&staged,change);
 std::swap(s.Commands,staged.Commands);actions=services;owned_players.release();owned_switch.release();
}
void List_Commands(void* self){List(*static_cast<State*>(self));}
std::uint32_t Execute_Command(void* self,const char* text){
 auto& s=*static_cast<State*>(self);const bool restore=s.Editing!=0;if(restore)Set_Cursor(&s,0);Cursor_Restore cursor{s,restore};
 const auto converted=text?std::string(text):Input_UTF8(s.Input);std::string buffer=Format_No_Arguments(converted.c_str());
 if(!text)foundation::Assign_Wide_String(&s.Input,L"",0);
 if(buffer.empty()){cursor.Active=false;return 0;} // shipped empty-input cursor quirk
 while(!buffer.empty() && Space(static_cast<std::int8_t>(buffer.back())))buffer.pop_back();
 if(buffer.empty()){cursor.Finish();return 0;} // bounds repair for whitespace-only input
 char* command=foundation::Tokenize(buffer.data()," ");char* arguments=foundation::Tokenize(nullptr,"");if(!command){cursor.Finish();return 0;}
 std::uint32_t result=0;
 if(*command=='?'){List(s);result=1;}
 else{
  Command* match=nullptr;bool collision=false;const auto prefix=std::strlen(command);
  for(auto** p=s.Commands.First;p!=s.Commands.Last;++p){auto* candidate=static_cast<Command*>(*p);if(!foundation::Compare_Case_Insensitive_Bounded(command,candidate->Name.c_str(),prefix)){if(match){collision=true;break;}match=candidate;}}
  if(collision)Print(self,"* Command name collision for \"%s\". Use more letters.",command);
  if(!match || collision)Print(self,"* Unrecognized command \"%s\" *",command);
  else{if(arguments && *arguments=='?'){Narrow description;auto* value=reinterpret_cast<game_stl::String*(*)(void*,void*)>(match->Table[4])(match,&description.Value);Print(self,"%s: %s",match->Name.c_str(),value->c_str());}else reinterpret_cast<void(*)(void*,const char*)>(match->Table[3])(match,arguments);result=1;}
 }cursor.Finish();return result;
}
}
