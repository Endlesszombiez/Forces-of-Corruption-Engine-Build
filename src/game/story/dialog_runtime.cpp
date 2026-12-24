#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "dialog_runtime.hpp"
#include "game/foundation/reference_fixups.hpp"
#include <windows.h>
#include <algorithm>
#include <new>
#include <type_traits>
#include "game/foundation/memory.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <cstdio>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::story {
namespace {
struct Node{Node* Left;Node* Parent;Node* Right;std::uint8_t Color,Nil,Pad[6];std::uint32_t Key,Pad24;Dialog_Script* Value;};
struct Tree{Node* Head=nullptr;std::uint64_t Size=0;};
static_assert(sizeof(Node)==0x30 && offsetof(Node,Key)==0x20 && sizeof(Dialog_Line)==0x20 && sizeof(Dialog_Parameter)==0x10 && sizeof(Dialog_Script)==0x38);
void Destroy_Parameter(Dialog_Parameter* p){if(!p)return;foundation::Deallocate(p->Value);foundation::Deallocate_Sized(p,0x10);}
void Destroy_Line(Dialog_Line* p){if(!p)return;for(auto** i=p->Parameters.First;i!=p->Parameters.Last;++i)Destroy_Parameter(*i);game_stl::Free_Storage(&p->Parameters);foundation::Deallocate_Sized(p,0x20);}
void Destroy_Script(Dialog_Script* p){if(!p)return;for(auto** i=p->Lines.First;i!=p->Lines.Last;++i)Destroy_Line(*i);game_stl::Free_Storage(&p->Lines);game_stl::Tidy(&p->Name);foundation::Deallocate_Sized(p,0x38);}
void Erase(Node* n){if(n->Nil)return;Erase(n->Left);Erase(n->Right);Destroy_Script(n->Value);foundation::Deallocate_Sized(n,0x30);}
struct Owner {Tree Value;~Owner(){if(Value.Head){Erase(Value.Head->Parent);foundation::Deallocate_Sized(Value.Head,0x30);}}};
Owner& Storage(){static Owner owner;return owner;}
std::uint32_t Hash(const char* p){return game::crc32_bytes(p,static_cast<std::uint32_t>(std::strlen(p)),0);}
Node* Find(std::uint32_t key){auto& t=Storage().Value;if(!t.Head)return nullptr;auto* node=t.Head->Parent;while(!node->Nil){if(key==node->Key)return node;node=key<node->Key?node->Left:node->Right;}return nullptr;}
template<class T>void Append(game_stl::Vector<T*>* v,T* p){if(v->Last!=v->End)*v->Last++=p;else leaf::Insert_Qword_SV(v,v->Last,&p);}
struct Keyword {const char* Name;std::uint32_t Type;};
constexpr Keyword keywords[]={{"SFX",3},{"MUSIC",3},{"DIALOG",3},{"MOVIE",3},{"MOVIE_ONCE",3},{"ANIM",1},{"IMAGE",3},{"TEXT",3},{"EXTRA_TEXT",0},{"TITLE",3},{"CLEARTEXT",0},{"TEXTCOLOR",4},{"NEWLINE",1},{"WAIT",1},{"PAUSE",1},{"LOADCINEMATIC",3},{"CLEARIMAGE",0},{"HIDECINEMATIC",1},{"STOPMOVIE",0},{"WAIT_SPEECH",0},{"[CHAPTER",1}};
struct Tokens {char* Cursor;char* Next(const char* delimiters){if(!Cursor)return nullptr;auto* p=Cursor;p+=std::strspn(p,delimiters);if(!*p){Cursor=nullptr;return nullptr;}auto* end=p+std::strcspn(p,delimiters);if(*end){*end=0;Cursor=end+1;}else Cursor=nullptr;return p;}};
}
namespace {
constexpr std::uint32_t Heap_Bit=0x80000000u;
static_assert(std::is_trivially_copyable_v<Dialog_Record>);
void Init_Record(Dialog_Record& r) noexcept {
    game_stl::Construct_Empty(&r.Text);
    game_stl::Construct_Empty(&r.Voice);
    game_stl::Construct_Empty(&r.Animation);
    r.Object=nullptr;r.ID=-1;
    std::memset(r.Flags,0,sizeof r.Flags);
}
void Destroy_Record(Dialog_Record& r) noexcept {
    game_stl::Tidy(&r.Animation);game_stl::Tidy(&r.Voice);game_stl::Tidy(&r.Text);
}
void Release_Records(Dialog_Record_Storage& s) noexcept {
    if(!s.Data)return;
    const auto capacity=s.Flags&~Heap_Bit;
    foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(s.Data),capacity*sizeof(Dialog_Record));
    for(auto i=capacity;i;--i)Destroy_Record(s.Data[i-1]);
    if(s.Flags&Heap_Bit)HeapFree(GetProcessHeap(),0,s.Data);
    else foundation::Deallocate_Sized(reinterpret_cast<std::uint64_t*>(s.Data)-1,8+capacity*sizeof(Dialog_Record));
    s={nullptr,0,s.Flags&Heap_Bit};
}
void Reserve_Records(Dialog_Record_Storage& s,std::uint32_t capacity) {
    if(capacity<= (s.Flags&~Heap_Bit))return;
    if(capacity>INT32_MAX)throw std::length_error("Story summary capacity");
    const auto bytes=capacity*sizeof(Dialog_Record);
    Dialog_Record* fresh;
    if(s.Flags&Heap_Bit) {
        fresh=static_cast<Dialog_Record*>(HeapAlloc(GetProcessHeap(),0,bytes));
        if(!fresh)throw std::bad_alloc();
    } else {
        auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(bytes+8));
        *cookie=capacity;fresh=reinterpret_cast<Dialog_Record*>(cookie+1);
    }
    // Move ownership once, including any still-pending saved pointer destinations.
    const auto count=s.Count;
    if(count) {
        std::memcpy(fresh,s.Data,count*sizeof(Dialog_Record));
        foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(s.Data),
            count*sizeof(Dialog_Record),reinterpret_cast<std::uintptr_t>(fresh));
        for(int i=0;i<count;++i)Init_Record(s.Data[i]);
    }
    for(auto i=static_cast<std::uint32_t>(count);i<capacity;++i)Init_Record(fresh[i]);
    Release_Records(s);
    s={fresh,count,(s.Flags&Heap_Bit)|capacity};
}
}
void Clear_Dialog_Records() noexcept {Release_Records(Dialog_Records_State());}
void Allocate_Dialog_Records(std::int32_t count) {
    auto& s=Dialog_Records_State();
    if(count<0 || s.Count)throw std::logic_error("Invalid story summary allocation");
    Reserve_Records(s,count);s.Count=count;
}
void Prepend_Dialog_Record(const char* name,std::int32_t chapter,const game_stl::String* text,
                           const game_stl::String* tag,void* value,std::uint8_t generated,std::uint8_t flag) {
    auto& s=Dialog_Records_State();
    Dialog_Record first{};Init_Record(first);
    try {
        // Arguments may refer to the old array, including the slot reused after reset.
        if(name)leaf::Assign_String_TA(&first.Text,name,std::strlen(name));
        if(text)leaf::Assign_String_TA(&first.Voice,text->c_str(),text->Size);
        if(tag)leaf::Assign_String_TA(&first.Animation,tag->c_str(),tag->Size);
        const auto capacity=s.Flags&~Heap_Bit;
        if(static_cast<std::uint32_t>(s.Count)==capacity)
            Reserve_Records(s,capacity+std::max(10u,capacity/10));
    }catch(...){Destroy_Record(first);throw;}
    first.Object=value;first.ID=chapter;first.Flags[2]=generated;first.Flags[3]=flag;
    auto* spare=s.Data+s.Count;
    foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(spare),sizeof first);
    Destroy_Record(*spare);
    if(s.Count) {
        const auto bytes=s.Count*sizeof first;
        std::memmove(s.Data+1,s.Data,bytes);
        foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(s.Data),bytes,
            reinterpret_cast<std::uintptr_t>(s.Data+1));
    }
    s.Data[0]=first;++s.Count;
}
void Remove_Dialog_Record(std::int32_t index) noexcept {
    auto& s=Dialog_Records_State();
    if(index<0 || index>=s.Count)return;
    auto* dst=s.Data+index;
    foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(dst),sizeof *dst);
    Destroy_Record(*dst);
    const auto bytes=(--s.Count-index)*sizeof *dst;
    if(bytes) {
        std::memmove(dst,dst+1,bytes);
        foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(dst+1),bytes,
            reinterpret_cast<std::uintptr_t>(dst));
    }
    Init_Record(s.Data[s.Count]);
}
void Initialize_Dialog_Cache(){auto& t=Storage().Value;if(t.Head)return;auto* n=static_cast<Node*>(foundation::Allocate(0x30));n->Left=n->Parent=n->Right=n;n->Color=1;n->Nil=1;t.Head=n;t.Size=0;}
void* Dialog_Cache(){Initialize_Dialog_Cache();return &Storage().Value;}
void Clear_Dialog_Cache() noexcept{auto& t=Storage().Value;if(!t.Head)return;Erase(t.Head->Parent);t.Head->Left=t.Head->Parent=t.Head->Right=t.Head;t.Size=0;}
void Destroy_Dialog_Cache() noexcept{auto& t=Storage().Value;Clear_Dialog_Cache();foundation::Deallocate_Sized(t.Head,0x30);t={};}
void Erase_Dialog(const char* name){if(!name)return;auto* node=Find(Hash(name));if(!node)return;auto* payload=node->Value;leaf::Extract_Tree_Node_LH(&Storage().Value,node);Destroy_Script(payload);foundation::Deallocate_Sized(node,0x30);}
Dialog_Script* Find_Dialog(const char* name){if(!name)return nullptr;auto* n=Find(Hash(name));return n?n->Value:nullptr;}
bool Parse_Dialog(char* input,void* raw){
 if(!input||!raw)return false;auto* out=static_cast<Dialog_Script*>(raw);game_stl::Vector<Dialog_Line*> lines{};Dialog_Line* current=nullptr;Dialog_Parameter* pending=nullptr;
 auto cleanup=[&]{Destroy_Parameter(pending);for(auto** i=lines.First;i!=lines.Last;++i)Destroy_Line(*i);game_stl::Free_Storage(&lines);};
 Tokens tokens{input};auto next=[&]{return tokens.Next(" \r\n\t]");};
 try{for(auto* token=tokens.Next(" \n\t\r]");token;token=tokens.Next(" \n\t\r]")){
  if(*token=='#'){tokens.Next("\n\r");continue;}foundation::Uppercase(token);unsigned keyword=0;while(keyword<21&&std::strcmp(token,keywords[keyword].Name))++keyword;
  if(keyword==21){Debug_Printf("Story script error!  Unrecognized keyword : %s\n",token);cleanup();return false;}
  if(keyword==20){auto* arg=next();if(!arg){cleanup();return false;}auto* line=static_cast<Dialog_Line*>(foundation::Allocate(0x20));line->Parameters={};line->Number=foundation::Parse_Integer(arg);try{Append(&lines,line);}catch(...){Destroy_Line(line);throw;}current=line;continue;}
  if(!current){cleanup();return false;}pending=static_cast<Dialog_Parameter*>(foundation::Allocate(0x10));pending->Keyword=keyword;pending->Type=keywords[keyword].Type;pending->Value=nullptr;
  if(pending->Type==1){auto* arg=next();if(!arg){cleanup();return false;}auto* value=static_cast<std::int32_t*>(foundation::Allocate(4));pending->Value=value;*value=foundation::Parse_Integer(arg);}
  else if(pending->Type==3){auto* arg=next();if(!arg){cleanup();return false;}auto bytes=std::strlen(arg)+1;pending->Value=foundation::Allocate(bytes);std::memcpy(pending->Value,arg,bytes);}
  else if(pending->Type==4){auto* color=static_cast<std::int32_t*>(foundation::Allocate(16));pending->Value=color;for(unsigned i=0;i<3;++i){auto* arg=next();if(!arg){cleanup();return false;}color[i]=foundation::Parse_Integer(arg);}auto* alpha=next();color[3]=alpha?foundation::Parse_Integer(alpha):255;}
  Append(&current->Parameters,pending);pending=nullptr;
 }
 if(!current){cleanup();return false;}
 // Publish the complete parsed segment after one allocation;failed parsing keeps out intact.
 const auto old=out->Lines.First?out->Lines.Last-out->Lines.First:0;const auto count=lines.Last-lines.First;auto* data=static_cast<Dialog_Line**>(foundation::Allocate((old+count)*sizeof(void*)));
 if(old)std::memcpy(data,out->Lines.First,old*sizeof(void*));std::memcpy(data+old,lines.First,count*sizeof(void*));game_stl::Free_Storage(&out->Lines);out->Lines={data,data+old+count,data+old+count};lines.Last=lines.First;cleanup();return true;
 }catch(...){cleanup();throw;}
}
std::uint32_t Load_Dialog(const char* name,char* supplied){
 if(!name)return 0;const auto key=Hash(name);Dialog_Cache();if(Find(key))return 0;
 char filename[256];const auto length=std::snprintf(filename,sizeof filename,"data/scripts/story/%s.txt",name);if(length<0||static_cast<std::size_t>(length)>=sizeof filename)throw std::length_error("Story dialog filename too long");Debug_Printf("Loading story dialog script %s\n",filename);
 FileClass file;char* input=supplied;bool ownInput=false;Dialog_Script* script=nullptr;
 try{
  if(!input){if(!file.FileClass::Open_Name(filename,0,false,false))return 0;const auto size=file.FileClass::Size();if(size==UINT32_MAX)throw std::length_error("Story dialog file too long");input=static_cast<char*>(foundation::Allocate(static_cast<std::size_t>(size)+1));ownInput=true;if(static_cast<std::uint32_t>(file.FileClass::Read(input,size))!=size){foundation::Deallocate(input);return 0;}input[size]=0;}
  script=static_cast<Dialog_Script*>(foundation::Allocate(0x38));game_stl::Construct_Empty(&script->Name);script->Lines={};
  if(!Parse_Dialog(input,script)){// Original consumes even supplied input on parse failure.
   foundation::Deallocate(input);input=nullptr;Destroy_Script(script);return 0;}
  leaf::Assign_String_TA(&script->Name,name,std::strlen(name));auto& t=Storage().Value;auto* node=t.Head->Parent;struct Location{Node* Parent;std::uint32_t Left,Pad;};Location location{node,0,0};
  while(!node->Nil){location.Parent=node;location.Left=key<=node->Key;node=location.Left?node->Left:node->Right;}
  auto* added=static_cast<Node*>(foundation::Allocate(0x30));added->Left=added->Parent=added->Right=t.Head;added->Color=added->Nil=0;added->Key=key;added->Value=script;leaf::Insert_Tree_Node_QI(&t,&location,added);script=nullptr;if(ownInput)foundation::Deallocate(input);return 1;
 }catch(...){Destroy_Script(script);if(ownInput)foundation::Deallocate(input);throw;}
}
}
