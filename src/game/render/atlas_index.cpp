#include "game/render/atlas_index.hpp"
#include "game/io/file_class.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <algorithm>
#include <climits>
#include <memory>
#include <stdexcept>
#include <vector>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t)noexcept;}
namespace atlas {
namespace {
struct Texture_Owner {
    void* Value=nullptr;
    ~Texture_Owner(){if(Value){using Release=std::uint32_t(*)(void*);(*reinterpret_cast<Release**>(Value))[1](Value);Value=nullptr;}}
};
}
void*& Command_Bar_Texture(){static Texture_Owner owner;return owner.Value;}
std::uint32_t Release_Command_Bar_Texture(){auto*& texture=Command_Bar_Texture();if(!texture)return 0;using Release=std::uint32_t(*)(void*);const auto result=(*reinterpret_cast<Release**>(texture))[1](texture);texture=nullptr;return result;}

namespace {
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
std::uint32_t key(const std::string& name){if(name.size()>UINT32_MAX)throw std::length_error("Atlas name too long");return game::crc32_bytes(name.data(),static_cast<std::uint32_t>(name.size()),0);}
std::uint32_t word(const char* p){std::uint32_t value;std::memcpy(&value,p,4);return value;}
}
bool Load(Index& index,const std::string& path){
    FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false))return false;
    const auto size=file.Size();if(size<4)return false;
    char header[4];if(file.Read(header,4)!=4)return false;const auto count=word(header);
    if(!count||4ull+81ull*count!=size)return false;
    // Stage complete input; no partial records become visible on short I/O,
    // malformed names or an allocation exception. Duplicate CRCs: last wins.
    Index staged;
    for(std::uint32_t i=0;i<count;++i){
        char bytes[81];if(file.Read(bytes,sizeof(bytes))!=sizeof(bytes))return false;
        const auto* end=static_cast<const char*>(std::memchr(bytes,0,64));if(!end)return false;
        Record record;record.Name.assign(bytes,static_cast<std::size_t>(end-bytes));record.X=word(bytes+64);record.Y=word(bytes+68);
        record.Width=word(bytes+72);record.Height=word(bytes+76);record.Flag=static_cast<std::uint8_t>(bytes[80]);
        const auto crc=key(record.Name);staged.insert_or_assign(crc,std::move(record));
    }
    index.swap(staged);return true;
}
bool Save(const Index& index,const std::string& path){
    if(index.empty()||index.size()>UINT32_MAX)return false;
    // Validate and serialize before opening the destination. Write failures are
    // reported; this API does not promise an atomic filesystem replacement.
    std::vector<char> bytes;if(index.size()>(SIZE_MAX-4)/81)throw std::bad_array_new_length();bytes.reserve(4+81*index.size());
    const auto append=[&](const void* p,std::size_t n){const auto* c=static_cast<const char*>(p);bytes.insert(bytes.end(),c,c+n);};
    const auto count=static_cast<std::uint32_t>(index.size());append(&count,4);
    for(const auto& [crc,r]:index){
        if(r.Name.size()>=64||r.Name.find('\0')!=std::string::npos)return false;
        char name[64]{};std::memcpy(name,r.Name.data(),r.Name.size());append(name,64);
        append(&r.X,4);append(&r.Y,4);append(&r.Width,4);append(&r.Height,4);append(&r.Flag,1);
    }
    FileClass file(path);if(!file.Open(FILE_ACCESS_WRITE,false))return false;
    std::size_t total=0;while(total<bytes.size()){
        const auto amount=static_cast<int>((std::min)(bytes.size()-total,std::size_t(INT_MAX)));
        const auto wrote=file.Write(bytes.data()+total,amount);if(wrote<=0)return false;total+=wrote;
    }return true;
}
bool Update(Index& index,const RecordRange& source){
    if(source.First==source.Last){index.clear();return false;}
    const auto a=reinterpret_cast<std::uintptr_t>(source.First),b=reinterpret_cast<std::uintptr_t>(source.Last);
    if(!a||b<a||(b-a)%sizeof(Record))return false;
    Index staged(index);
    for(auto* record=source.First;record!=source.Last;++record)staged.insert_or_assign(key(record->Name),*record);
    index.swap(staged);return true;
}
bool Find(const Index* index,const char* name,std::uint32_t* x,std::uint32_t* y,std::uint32_t* width,std::uint32_t* height){
    // Files use ASCII texture labels. Match the recovered uppercased CRC lookup
    // without its fixed128-byte stack copy or image CRT call.
    const Record* record=nullptr;
    if(index&&name&&*name){std::string upper(name);for(char& c:upper)if(c>='a'&&c<='z')c-=32;
        const auto found=index->find(key(upper));if(found!=index->end())record=&found->second;
    }
    if(x)*x=record?record->X:0;if(y)*y=record?record->Y:0;
    if(width)*width=record?record->Width:0;if(height)*height=record?record->Height:0;
    return record!=nullptr;
}
void* Construct_Index(void* self){if(self)new(self)Index;return self;}
void Destroy_Index(void* self)noexcept{if(self)static_cast<Index*>(self)->~Index();}
Index& Command_Bar(){static Index index;return index;}
}
namespace leaf {
std::uint32_t Load_Atlas_Index_TP(void* self,const void* path){return self&&path&&atlas::Load(*static_cast<atlas::Index*>(self),*static_cast<const std::string*>(path))?1:0;}
bool Find_Name_Values_KQ(void* self,const char* name,std::uint32_t* x,std::uint32_t* y,std::uint32_t* w,std::uint32_t* h){return atlas::Find(static_cast<const atlas::Index*>(self),name,x,y,w,h);}
bool Update_Catalog_By_Crc_TF(void* self,void* source){return self&&source&&atlas::Update(*static_cast<atlas::Index*>(self),*static_cast<const atlas::RecordRange*>(source));}
void* Copy_Catalog_UC(void* self,void* source){
    atlas::Construct_Index(self);if(!self)return self;
    try{if(source)atlas::Update(*static_cast<atlas::Index*>(self),*static_cast<const atlas::RecordRange*>(source));}
    catch(...){atlas::Destroy_Index(self);throw;}return self;
}
std::uint32_t Write_Texture_Map_TG(void* self,const void* path){return self&&path&&atlas::Save(*static_cast<const atlas::Index*>(self),*static_cast<const std::string*>(path))?1:0;}
void Clear_Two_Game_Strings_And_Flags(void* self){if(!self)return;auto& record=*static_cast<atlas::Record*>(self);std::string{}.swap(record.Name);std::string{}.swap(record.Texture);record.Width=record.Height=0;record.Flag=0;}
// Legacy subtree ABI retained for registered callers; nodes have the same
// MSVC0x80 layout. The active native map uses its compiler-owned lifecycle.
struct AtlasNode {AtlasNode *Left,*Parent,*Right;std::uint8_t Color,Nil,Pad[6];std::uint32_t Key,Padding;atlas::Record Value;};
static_assert(sizeof(AtlasNode)==0x80&&offsetof(AtlasNode,Value)==0x28);
static void subtree(AtlasNode* node)noexcept{
    while(node&&!node->Nil){subtree(node->Right);auto* next=node->Left;node->Value.~Record();foundation::Deallocate(node);node=next;}
}
void Destroy_Node_Chain_Entry(void*,void*,void* node){subtree(static_cast<AtlasNode*>(node));}
}
namespace {
std::int32_t initialize_commandbar(){atlas::Command_Bar().clear();return 0;}
void destroy_commandbar(){atlas::Command_Bar().clear();}
}
REIMPL_REPLACE(0x140238a70,atlas::Construct_Index);
REIMPL_REPLACE(0x140238b80,atlas::Destroy_Index);
REIMPL_REPLACE(0x140238e80,leaf::Load_Atlas_Index_TP);
REIMPL_REPLACE(0x140239500,leaf::Find_Name_Values_KQ);
REIMPL_REPLACE(0x140238be0,leaf::Update_Catalog_By_Crc_TF);
REIMPL_REPLACE(0x140238af0,leaf::Copy_Catalog_UC);
REIMPL_REPLACE(0x140239220,leaf::Write_Texture_Map_TG);
REIMPL_REPLACE(0x1402396e0,leaf::Clear_Two_Game_Strings_And_Flags);
REIMPL_REPLACE(0x140239660,leaf::Destroy_Node_Chain_Entry);
REIMPL_REPLACE(0x140017b20,initialize_commandbar);
REIMPL_REPLACE(0x1407efe10,destroy_commandbar);

namespace {std::int32_t initialize_commandbar_texture(){(void)atlas::Command_Bar_Texture();return 0;}void destroy_commandbar_texture(){atlas::Release_Command_Bar_Texture();}}
REIMPL_REPLACE(0x140017b10,initialize_commandbar_texture);
REIMPL_REPLACE(0x1407efdf0,destroy_commandbar_texture);
