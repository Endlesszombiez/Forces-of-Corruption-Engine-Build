#include "game/gui/texture_configuration.hpp"
#include "game/xml/document.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "core/hook.hpp"
#include <new>
#include <stdexcept>
namespace gui {
TextureStorage& Texture_Storage(void* owner) noexcept {return *reinterpret_cast<TextureStorage*>(static_cast<unsigned char*>(owner)+0xb8);}
const TextureStorage& Texture_Storage(const void* owner) noexcept {return *reinterpret_cast<const TextureStorage*>(static_cast<const unsigned char*>(owner)+0xb8);}
void Construct_Texture_Storage(void* owner){new(&Texture_Storage(owner))TextureStorage;}
void Destroy_Texture_Storage(void* owner) noexcept {Texture_Storage(owner).~TextureStorage();}
void Clear_Texture_Storage(void* owner) noexcept {auto& s=Texture_Storage(owner);for(auto& v:s.Defaults)v.clear();s.Overrides.Values.clear();}
void Destroy_Texture_Overrides(void* p) noexcept {static_cast<TextureOverrides*>(p)->~TextureOverrides();}
void Clear_Texture_Overrides(void* p) noexcept {static_cast<TextureOverrides*>(p)->Values.clear();}
bool Is_No_Texture(std::string_view name) noexcept {
    if(const auto n=name.find('\0');n!=name.npos)name=name.substr(0,n);
    if(name.size()!=4)return false;
    constexpr char expected[]="none";
    for(std::size_t i=0;i<4;++i){auto c=name[i];if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');if(c!=expected[i])return false;}
    return true;
}
const std::string* Select_Texture(const TextureStorage& s,std::string_view name,std::int32_t index) noexcept {
    if(index<0||index>=static_cast<std::int32_t>(s.Defaults.size()))return nullptr;
    const auto it=s.Overrides.Values.find(name);
    if(it!=s.Overrides.Values.end()&&static_cast<std::size_t>(index)<it->second.size()&&!it->second[index].empty())return &it->second[index];
    return &s.Defaults[index];
}
bool Read_Texture_Rect(const TextureStorage& s,const atlas::Index& atlas,std::string_view name,std::int32_t index,std::uint32_t* values){
    if(!values)return false;const auto* text=Select_Texture(s,name,index);
    return atlas::Find(&atlas,text?text->c_str():nullptr,values,values+1,values+2,values+3);
}
bool Prepare_Textures(const TextureStorage& current,void* cursor,const atlas::Index& atlas,PreparedTextures& output){
    if(!cursor)return false;
    auto* document=static_cast<engine_xml::Document*>(cursor);
    struct Cursor {engine_xml::Document* D;engine_xml::Node* Old;bool Success=false;~Cursor(){if(!Success)D->Selected=Old;}} restore{document,document->Selected};
    if(!document->Selected)return false;
    PreparedTextures staged;staged.Value=current;
    const auto failed=[](std::uint32_t status){return static_cast<std::int32_t>(status)<0;};
    const auto read=[&](std::string& key,std::string& value,std::int32_t& id){return !failed(engine_xml::Name(cursor,&key))&&Find_Component(key.c_str(),&id)&&!failed(engine_xml::Text(cursor,&value));};
    if(failed(engine_xml::Enter(cursor)))return false;
    do{
        std::string key,value;std::int32_t id=-1;if(!read(key,value,id))return false;
        if(!Is_No_Texture(value)&&!atlas::Find(&atlas,value.c_str(),nullptr,nullptr,nullptr,nullptr))staged.Pending.push_back(value);
        staged.Value.Defaults[id]=std::move(value);
    }while(!failed(engine_xml::Next(cursor)));
    if(failed(engine_xml::Leave(cursor)))return false;
    while(!failed(engine_xml::Next(cursor))){
        std::string name;if(failed(engine_xml::Name(cursor,&name))||failed(engine_xml::Enter(cursor)))return false;
        TextureList textures(ComponentRegistry::Count);
        do{
            std::string key,value;std::int32_t id=-1;if(!read(key,value,id))return false;
            textures[id]=std::move(value);
        }while(!failed(engine_xml::Next(cursor)));
        // Named override duplicates keep the first set, including within a file.
        staged.Value.Overrides.Values.try_emplace(std::move(name),std::move(textures));
        if(failed(engine_xml::Leave(cursor)))return false;
    }
    output.Value.Swap(staged.Value);output.Pending.swap(staged.Pending);restore.Success=true;return true;
}
bool Publish_Textures(TextureStorage& destination,PreparedTextures& staged) noexcept {
    if(!staged.Pending.empty())return false;destination.Swap(staged.Value);return true;
}
}
namespace {
struct NamedStrings {std::string Name;DynamicVectorClass<std::string> Strings;};
static_assert(offsetof(NamedStrings,Strings)==0x20&&sizeof(NamedStrings)==0x38);
struct InsertResult {void* Node;std::uint8_t Inserted;};
}
namespace leaf {
void* Insert_Named_String_List_TT(void* self,void* result,const void* source){
    auto& map=static_cast<gui::TextureOverrides*>(self)->Values;const auto& input=*static_cast<const NamedStrings*>(source);auto* out=static_cast<InsertResult*>(result);
    if(const auto found=map.find(input.Name);found!=map.end()){out->Node=&*found;out->Inserted=0;return result;}
    if(input.Strings.ActiveCount<0||input.Strings.ActiveCount>input.Strings.VectorMax||(input.Strings.ActiveCount&&!input.Strings.Vector))throw std::invalid_argument("Invalid GUI texture list");
    gui::TextureList values;if(input.Strings.ActiveCount)values.assign(input.Strings.Vector,input.Strings.Vector+input.Strings.ActiveCount);
    const auto [it,inserted]=map.try_emplace(input.Name,std::move(values));out->Node=&*it;out->Inserted=inserted;return result;
}
REIMPL_REPLACE(0x1401bf7e0,leaf::Insert_Named_String_List_TT);
bool Read_Override_Values_KW(void* self,const void* name,std::int32_t index,std::uint32_t* values){
    const auto* atlas=reinterpret_cast<const atlas::Index*>(static_cast<const unsigned char*>(self)+0xa0);
    return gui::Read_Texture_Rect(gui::Texture_Storage(self),*atlas,*static_cast<const std::string*>(name),index,values);
}
REIMPL_REPLACE(0x1401c3450,leaf::Read_Override_Values_KW);
REIMPL_REPLACE(0x1401c05c0,gui::Destroy_Texture_Overrides);
REIMPL_REPLACE(0x1401c99a0,gui::Clear_Texture_Overrides);
}
