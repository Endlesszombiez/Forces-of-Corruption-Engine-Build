#include "game/localization/database.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/utf8.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <cstdlib>
#include <memory>
#include <new>
#include <Windows.h>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t)noexcept;}
namespace localization {
namespace {
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
template<class T>T* array(std::uint32_t count){
    auto* block=static_cast<std::uint64_t*>(foundation::Allocate(8+std::size_t(count)*sizeof(T)));*block=0;
    auto* values=reinterpret_cast<T*>(block+1);
    try{for(;*block<count;++*block)new(values+*block) T();}catch(...){while(*block)values[--*block].~T();foundation::Deallocate(block);throw;}
    return values;
}
template<class T>void free_array(T* values) noexcept{
    if(!values)return;auto* block=reinterpret_cast<std::uint64_t*>(values)-1;
    while(*block)values[--*block].~T();foundation::Deallocate(block);
}
std::uint32_t dword(const char* p){std::uint32_t value;std::memcpy(&value,p,4);return value;}
std::wstring& missing(){static std::wstring text=L"[MISSING]";return text;}
std::wstring utf8(const char* text){
    const auto bytes=std::strlen(text);if(bytes>INT_MAX)throw std::length_error("Localization key too long");
    if(!bytes)return {};const auto count=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text,static_cast<int>(bytes),nullptr,0);
    if(!count)throw std::invalid_argument("Localization key is not UTF8");
    std::wstring result(count,L'\0');MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,text,static_cast<int>(bytes),result.data(),count);return result;
}
}
void Clear_Arrays(Database& db) noexcept{
    foundation::Deallocate(db.Records);free_array(db.Wide);free_array(db.Narrow);
    db.Loaded=0;db.Unsorted=0;db.Count=0;db.Records=nullptr;db.Wide=nullptr;db.Narrow=nullptr;
}
Database::~Database(){Clear_Arrays(*this);}
bool Load_Path(Database& db,const std::string& path){
    FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false))return false;
    const auto size=file.Size();if(size<4||size>INT_MAX)return false;
    std::unique_ptr<char,Free> bytes(static_cast<char*>(foundation::Allocate(size)));
    unsigned read=0;while(read<size){const auto got=file.Read(bytes.get()+read,size-read);if(got<=0)return false;read+=got;}
    const auto count=dword(bytes.get());if(!count||count>(size-4)/12)return false;
    const auto* raw=bytes.get()+4;std::uint64_t payload=4ull+12ull*count;std::uint32_t previous=0;bool sorted=true;
    for(unsigned i=0;i<count;++i){const auto* p=raw+12ull*i;const auto key=dword(p);if(i&&key<previous)sorted=false;previous=key;payload+=2ull*dword(p+4)+dword(p+8);if(payload>size)return false;}
    if(payload!=size)return false;
    // All validation precedes publication. Partially constructed strings are
    // destroyed by the staging database on allocation or I/O failures.
    Database staged;staged.Count=count;
    staged.Records=static_cast<Record*>(foundation::Allocate(std::size_t(count)*sizeof(Record)));
    staged.Wide=array<std::wstring>(count);staged.Narrow=array<std::string>(count);
    for(unsigned i=0;i<count;++i){const auto* p=raw+12ull*i;staged.Records[i]={i,dword(p),dword(p+4),dword(p+8)};}
    const auto* p=raw+12ull*count;
    for(unsigned i=0;i<count;++i){const auto length=staged.Records[i].WideLength;staged.Wide[i].resize(length);if(length)std::memcpy(staged.Wide[i].data(),p,2ull*length);p+=2ull*length;}
    for(unsigned i=0;i<count;++i){const auto length=staged.Records[i].NarrowLength;staged.Narrow[i].assign(p,length);p+=length;}
    Clear_Arrays(db);db.Count=count;db.Loaded=1;db.Unsorted=sorted?0:1;db.Records=staged.Records;db.Wide=staged.Wide;db.Narrow=staged.Narrow;
    staged.Records=nullptr;staged.Wide=nullptr;staged.Narrow=nullptr;return true;
}
bool Load_Localized(Database& db,const std::string& base,int language){auto path=Localized_Path(base,language);return !path.empty()&&Load_Path(db,path);}
const Record* Find_Record(const Database& db,std::uint32_t key) noexcept{
    if(!db.Records||!db.Count)return nullptr;
    if(db.Unsorted){for(unsigned i=0;i<db.Count;++i)if(db.Records[i].Key==key)return db.Records+i;return nullptr;}
    const Record search{0,key,0,0};
    // Retain the CRT's selection among equal CRCs. Installed text data contains
    // collisions; a hash alone cannot identify their original label uniquely.
    return static_cast<const Record*>(std::bsearch(&search,db.Records,db.Count,sizeof(Record),[](const void* a,const void* b){const auto x=static_cast<const Record*>(a)->Key,y=static_cast<const Record*>(b)->Key;return x<y?-1:x>y?1:0;}));
}
std::wstring* Find(Database* db,std::uint32_t key,bool* found){
    if(found)*found=false;
    if(db&&db->Loaded){const auto it=db->Overrides.find(key);if(it!=db->Overrides.end()){if(found)*found=true;return &it->second;}
        if(const auto* record=Find_Record(*db,key)){if(record->Index<db->Count){if(found)*found=true;return db->Wide+record->Index;}}
    }return &missing();
}
void Set(Database& db,std::uint32_t key,const std::wstring& text){
    std::wstring copy(text);auto it=db.Overrides.find(key);if(it!=db.Overrides.end())it->second.swap(copy);else db.Overrides.emplace(key,std::move(copy));
}
std::wstring* Find_Name(Database* db,const char* name){
    if(!db||!db->Loaded||!name)return &missing();const auto length=std::strlen(name);if(length>UINT32_MAX)throw std::length_error("Localization key too long");
    const auto key=game::crc32_bytes(name,static_cast<std::uint32_t>(length),0);bool found=false;auto* result=Find(db,key,&found);
    if(!found){Set(*db,key,utf8(name));result=Find(db,key);}return result;
}
std::wstring* Find_Name_Value(Database* db,std::string_view name,bool add_missing){
    if(!db||!db->Loaded)return &missing();
    const auto nul=name.find('\0');const auto length=nul==std::string_view::npos?name.size():nul;
    if(length>UINT32_MAX||name.size()>INT_MAX)throw std::length_error("Localization key too long");
    const auto key=game::crc32_bytes(name.data(),static_cast<std::uint32_t>(length),0);
    bool found=false;auto* result=Find(db,key,&found);
    if(!found&&add_missing){Set(*db,key,foundation::UTF8_To_Wide(name));result=Find(db,key);}
    return result;
}
Database& Credits_Text(){static Database value;return value;}
std::uint32_t Row_Count(const void* db) noexcept{return db?static_cast<const Database*>(db)->Count:0;}
std::wstring* Wide_Row(Database& db,std::uint32_t row) noexcept{return row<db.Count&&db.Wide?db.Wide+row:nullptr;}
std::string* Narrow_Row(Database& db,std::uint32_t row) noexcept{return row<db.Count&&db.Narrow?db.Narrow+row:nullptr;}
Database& Master_Text(){static Database value;return value;}
bool Initialize_Master_Text(int requested){const auto selection=Select_Master_Text(requested);if(!selection.Found)return false;
    if(!Load_Path(Master_Text(),selection.Path))return false;Current_Language()=selection.Selected;return true;}
bool Load_Configured_Master_Text(){return Load_Localized(Master_Text(),Text_Files().Master,Current_Language());}
bool Load_Configured_Credits_Text(){return Load_Localized(Credits_Text(),Text_Files().Credits,Current_Language());}
void Ensure_Mod_Labels(){
    const char* keys[]={"TEXT_MODS_OPTIONS","TEXT_SELECT_MOD_TITLE"};const wchar_t* values[]={L"Mods",L"Select Mod"};
    auto& db=Master_Text();for(unsigned i=0;i<2;++i){bool found=false;const auto key=game::crc32_bytes(keys[i],static_cast<std::uint32_t>(std::strlen(keys[i])),0);Find(&db,key,&found);if(!found)Set(db,key,values[i]);}
}
bool Load_File(void* self,std::int32_t language,const void* base){return self&&base&&Load_Localized(*static_cast<Database*>(self),static_cast<const char*>(base),language);}
}
namespace leaf {
std::uint32_t Load_Localized_String_File_TM(void* self,const char* base,std::int32_t language){return localization::Load_File(self,language,base)?1:0;}
void* Init_Tree_Header(void* self){if(self)new(self) localization::Database;return self;}
void Clear_Owned_Text_Arrays_KW(void* self){if(self)localization::Clear_Arrays(*static_cast<localization::Database*>(self));}
void* Find_Localized_Text_TY(void* self,std::uint32_t key,std::uint8_t* found){bool yes=false;auto* result=localization::Find(static_cast<localization::Database*>(self),key,&yes);if(found)*found=yes?1:0;return result;}
bool Find_Localized_Text_TZ(void* self,std::uint32_t key,void* output){if(!output)return false;auto* db=static_cast<localization::Database*>(self);bool found=false;auto* text=localization::Find(db,key,&found);auto& out=*static_cast<std::wstring*>(output);if(!db||!db->Loaded)out.clear();else out=*text;return found;}
void Set_Localized_Text_TY(void* self,std::uint32_t key,const void* text){if(self&&text)localization::Set(*static_cast<localization::Database*>(self),key,*static_cast<const std::wstring*>(text));}
void* Find_Localized_Text_UP(void* self,const char* key){return localization::Find_Name(static_cast<localization::Database*>(self),key);}
}
void Reset_Tree_Owner(void* self){if(self)static_cast<localization::Database*>(self)->~Database();}
bool Set_Flag_On_Callback_Success(std::uint8_t* self,std::int32_t language,const void* base){return localization::Load_File(self,language,static_cast<const char*>(base));}
REIMPL_REPLACE(0x1401fabc0,leaf::Load_Localized_String_File_TM);
REIMPL_REPLACE(0x1401f99b0,leaf::Init_Tree_Header);
REIMPL_REPLACE(0x1401f9a10,Reset_Tree_Owner);
REIMPL_REPLACE(0x1401f9aa0,leaf::Clear_Owned_Text_Arrays_KW);
REIMPL_REPLACE(0x1401f9a60,Set_Flag_On_Callback_Success);
REIMPL_REPLACE(0x1401fb370,leaf::Find_Localized_Text_TY);
REIMPL_REPLACE(0x1401fb4f0,leaf::Find_Localized_Text_TZ);
REIMPL_REPLACE(0x1401faa80,leaf::Set_Localized_Text_TY);
REIMPL_REPLACE(0x1401fa460,leaf::Find_Localized_Text_UP);

namespace leaf {
void Destroy_WString_Tree_ADA(){auto& db=localization::Master_Text();localization::Clear_Arrays(db);db.Overrides.clear();}
std::int32_t Initialize_Master_Text_Database(){auto& db=localization::Master_Text();localization::Clear_Arrays(db);db.Overrides.clear();return 0;}
}
REIMPL_REPLACE(0x140014210,leaf::Initialize_Master_Text_Database);
REIMPL_REPLACE(0x1407ec490,leaf::Destroy_WString_Tree_ADA);

namespace leaf {
std::int32_t Initialize_Credits_Text_Database(){auto& db=localization::Credits_Text();localization::Clear_Arrays(db);db.Overrides.clear();return 0;}
void Destroy_Global_Wide_Record_Tree_ADD(){auto& db=localization::Credits_Text();localization::Clear_Arrays(db);db.Overrides.clear();}
}
REIMPL_REPLACE(0x1400141b0,leaf::Initialize_Credits_Text_Database);
REIMPL_REPLACE(0x1407ec430,leaf::Destroy_Global_Wide_Record_Tree_ADD);
REIMPL_REPLACE(0x1401faa70,localization::Row_Count);

namespace leaf {void Ensure_Mod_Labels_UK(){localization::Ensure_Mod_Labels();}}
REIMPL_REPLACE(0x14004f150,leaf::Ensure_Mod_Labels_UK);
