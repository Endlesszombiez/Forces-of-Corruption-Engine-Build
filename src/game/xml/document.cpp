#include "game/xml/document.hpp"
#include "game/application/content_title.hpp"
#include "game/io/content.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <objidl.h>
#include <xmllite.h>
#include <cstring>
#include <cstdio>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace engine_xml {
namespace {
template<class T>struct Release {void operator()(T* p)const noexcept{if(p)p->Release();}};
template<class T>using Com=std::unique_ptr<T,Release<T>>;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Global {HGLOBAL Value;~Global(){if(Value)GlobalFree(Value);}};
struct Syntax {};
void check(HRESULT hr){if(hr==E_OUTOFMEMORY)throw std::bad_alloc();if(FAILED(hr))throw Syntax{};}
std::string value(IXmlReader& r,bool name=false){
    const wchar_t* text=nullptr;UINT size=0;
    check(name?r.GetQualifiedName(&text,&size):r.GetValue(&text,&size));
    return engine_io::detail::Utf8_Path(std::wstring(text,size));
}
std::string trimmed(std::string text){
    const auto first=text.find_first_not_of(" \t\r\n");
    if(first==std::string::npos)return {};
    return text.substr(first,text.find_last_not_of(" \t\r\n")-first+1);
}
struct Staged {
    std::string Name,Text;
    std::vector<std::pair<std::string,std::string>> Attributes;
    std::vector<std::size_t> Children;
};
template<class T>void array(DynamicVectorClass<T>& out,std::size_t count){
    if(count>INT_MAX||count>SIZE_MAX/sizeof(T))throw std::bad_array_new_length();
    if(count)out.Vector=static_cast<T*>(foundation::Allocate(count*sizeof(T)));
    out.ActiveCount=static_cast<int>(count);out.VectorMax=static_cast<int>(count);
    // These layout-only vectors are operated on by the native XML service.
    // No image dispatch pointer or process-heap allocation flag is installed.
}
struct Tree {
    std::vector<Node*> Nodes;
    std::unique_ptr<char,Free> Pool;
    ~Tree(){for(auto* p:Nodes){foundation::Deallocate(p->Attributes.Vector);foundation::Deallocate(p->Children.Vector);foundation::Deallocate(p);}}
};
// XmlLite accepts US-ASCII but rejects the ASCII alias used by FoC mod
// sound tables. Only normalize that declaration on a seven-bit stream.
// Leave BOMs, other encodings, attributes and the document body to XmlLite.
std::size_t ascii_alias(std::string_view xml){
    if(!xml.starts_with("<?xml")||xml.size()<=5||std::string_view(" \t\r\n").find(xml[5])==xml.npos)return xml.npos;
    const auto end=xml.find_first_of("<>?",5);
    if(end==xml.npos||xml.substr(end,2)!="?>")return xml.npos;
    const auto header=xml.substr(0,end);
    constexpr std::string_view spaces=" \t\r\n";
    auto p=header.find("encoding",5);
    if(p==header.npos||spaces.find(header[p-1])==spaces.npos)return xml.npos;
    p=header.find_first_not_of(spaces,p+8);
    if(p==header.npos||header[p]!='=')return xml.npos;
    p=header.find_first_not_of(spaces,p+1);
    if(p==header.npos||header.size()-p<7||(header[p]!='\''&&header[p]!='"')||
       header[p+6]!=header[p]||_strnicmp(header.data()+p+1,"ASCII",5))return xml.npos;
    if(xml.size()>INT_MAX-3)throw Syntax{};
    for(unsigned char c:xml)if(c>=0x80)throw Syntax{};
    return p+1;
}
// Installed AI templates use an XML declaration terminated by just '>'.
// Repair only that initial delimiter; XmlLite still validates the declaration
// grammar and the entire document. Never scan/repair arbitrary processing
// instructions, quoted attribute data, or malformed element content.
std::vector<unsigned char> legacy_declaration(const void* bytes,std::size_t size){
    const auto* data=static_cast<const unsigned char*>(bytes);
    std::size_t start=0,width=1;bool big=false;
    if(size>=3&&data[0]==0xef&&data[1]==0xbb&&data[2]==0xbf)start=3;
    else if(size>=2&&data[0]==0xff&&data[1]==0xfe){start=2;width=2;}
    else if(size>=2&&data[0]==0xfe&&data[1]==0xff){start=2;width=2;big=true;}
    else if(size>=4&&data[0]=='<'&&data[1]==0&&data[2]=='?'&&data[3]==0)width=2;
    else if(size>=4&&data[0]==0&&data[1]=='<'&&data[2]==0&&data[3]=='?'){width=2;big=true;}
    const auto unit=[&](std::size_t p)->unsigned{
        if(p>=size||size-p<width)return 0x10000;
        return width==1?data[p]:big?(unsigned(data[p])<<8)|data[p+1]:data[p]|(unsigned(data[p+1])<<8);
    };
    const char prefix[]="<?xml";
    for(std::size_t i=0;i<5;++i)if(unit(start+i*width)!=unsigned(prefix[i]))return {};
    const auto space=unit(start+5*width);if(space!=' '&&space!='\t'&&space!='\r'&&space!='\n')return {};
    unsigned quote=0;
    for(std::size_t p=start+6*width;p<size;p+=width){
        const auto c=unit(p);
        if(quote){if(c==quote)quote=0;continue;}
        if(c=='\''||c=='"'){quote=c;continue;}
        if(c=='?'||c=='<')return {};
        if(c!='>')continue;
        if(size>INT_MAX-width)return {};
        std::vector<unsigned char> result;result.reserve(size+width);
        result.insert(result.end(),data,data+p);
        if(width==1)result.push_back('?');
        else{result.push_back(big?0:'?');result.push_back(big?'?':0);}
        result.insert(result.end(),data+p,data+size);return result;
    }return {};
}
// Repair only known shipped byte streams in the private read buffer.
// Modded documents are parsed as provided. FileClass and archive bytes
// remain unchanged for all readers.
std::string legacy_document(const char* data,std::size_t size,const std::string& path){
    struct Patch {
        std::size_t Size;
        std::uint64_t Fingerprint;
        const char* Wrong;
        const char* Correct;
        std::vector<std::size_t> Offsets;
    };
    // FNV-1a over the entire file before decoding. Replace from the end.
    // EaW SpaceUnitsCorvettes.xml declares a 20 s Turbo with 60 s recharge
    // but omits the gunboat's space countdown behavior. Without it the
    // modifier never expires and the native save lacks component 1158.
    // Attach the same standard behavior as the corvette. Leave both times,
    // HUD eligibility, event dispatch, and serialization to the engine.
    static const Patch gunboat{72191,0x937ac827f328907fULL,
        "<SpaceBehavior> SIMPLE_SPACE_LOCOMOTOR",
        "<SpaceBehavior> ABILITY_COUNTDOWN, SIMPLE_SPACE_LOCOMOTOR",{20986}};
    static const Patch patches[]{
        // GUIDialogs.xml and SurfaceFX.xml
        {185035,0x93b178b1d803e1b9ULL,"</Bottom_Color>","</Top_Color>",
            {145201,149548,149831,152529,152864,153205,153548,154682,181367}},
        {16499,0x463fbbb09b1d94bdULL,"</SoundFX_name>","</SoundFX_Name>",
            {7402,7618,7836,8128,8344,8563,8856,9072,9291,9574,9790,10014,10297,10513,10732}},
        // GoalFunctions and Goals. Never infer an AI goal from a closing tag.
        {6540,0x728d99dda5013769ULL,"</Fire_Hypervelocity>","</Fire_Magnepulse>",{3748}},
        {1859,0x609a063fb88b5c13ULL,"</Build_Assault_Forces_Greedy>","</Build_Space_Forces>",{316}},
        {595,0xf7cf2f8f4ef52bfaULL,"</Debug_Goal_Galactic>","</Debug_Goal_Galactic_3>",{463}},
        {7378,0xddf3a01eeba70a71ULL,"</Global_Exclusions>","</Is_Like>",{6633,7268}},
        {9625,0x66231ef934d202e2ULL,"</Space_Test_Goal>","</Space_Escort_Goal>",{2984}}
    };
    auto apply=[&](const Patch& patch)->std::string{
        if(size!=patch.Size)return {};
        std::uint64_t hash=14695981039346656037ULL;
        for(std::size_t i=0;i<size;++i)hash=(hash^static_cast<unsigned char>(data[i]))*1099511628211ULL;
        if(hash!=patch.Fingerprint)return {};
        std::string result(data,size);
        const auto length=std::strlen(patch.Wrong);
        for(auto p=patch.Offsets.rbegin();p!=patch.Offsets.rend();++p){
            if(result.compare(*p,length,patch.Wrong)!=0)return {};
            result.replace(*p,length,patch.Correct);
        }
        return result;
    };
    for(const auto& patch:patches)if(size==patch.Size){
        auto fixed=apply(patch);
        if(!fixed.empty())return fixed;
    }
    if(size==gunboat.Size&&engine::application::Base_Title()&&
       !_stricmp(path.c_str()+(path.find_last_of("/\\")+1),"SpaceUnitsCorvettes.xml")){
        auto fixed=apply(gunboat);
        if(!fixed.empty())std::fprintf(stderr,"Fork EaW compatibility: CORELLIAN_GUNBOAT space ABILITY_COUNTDOWN\n");
        return fixed;
    }
    return {};
}
std::uint32_t parse(Document& doc,const void* bytes,std::size_t size,bool trim){
    if((!bytes&&size)||size>INT_MAX)return Invalid;
    auto repaired=legacy_declaration(bytes,size);
    if(!repaired.empty()){bytes=repaired.data();size=repaired.size();}
    if(size){
        const auto alias=ascii_alias({static_cast<const char*>(bytes),size});
        if(alias!=std::string_view::npos){
            const auto* data=static_cast<const unsigned char*>(bytes);
            if(repaired.empty())repaired.assign(data,data+size);
            repaired.insert(repaired.begin()+alias,{'U','S','-'});
            bytes=repaired.data();size=repaired.size();
        }
    }
    Global memory{GlobalAlloc(GMEM_MOVEABLE,size?size:1)};if(!memory.Value)throw std::bad_alloc();
    void* mapped=GlobalLock(memory.Value);if(!mapped)throw std::bad_alloc();
    if(size)std::memcpy(mapped,bytes,size);GlobalUnlock(memory.Value);
    IStream* raw=nullptr;check(CreateStreamOnHGlobal(memory.Value,TRUE,&raw));memory.Value=nullptr;Com<IStream> stream(raw);
    ULARGE_INTEGER length;length.QuadPart=size;check(stream->SetSize(length));
    IXmlReader* raw_reader=nullptr;check(CreateXmlReader(__uuidof(IXmlReader),reinterpret_cast<void**>(&raw_reader),nullptr));Com<IXmlReader> reader(raw_reader);
    check(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit));
    check(reader->SetProperty(XmlReaderProperty_MaxElementDepth,4096));
    // Installed XML includes undeclared Windows-1252 punctuation. Prefer UTF8;
    // use the legacy encoding only as a hint for otherwise invalid byte input.
    // An explicit XML encoding or BOM still overrides the hint in XmlLite.
    const bool utf8=size==0||MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,static_cast<const char*>(bytes),static_cast<int>(size),nullptr,0)>0;
    const auto* signature=static_cast<const unsigned char*>(bytes);
    const wchar_t* encoding=utf8?L"utf-8":L"windows-1252";
    // An unmarked UTF16 declaration has an unambiguous four-byte signature.
    if(size>=4&&signature[0]=='<'&&signature[1]==0&&signature[2]=='?'&&signature[3]==0)encoding=L"utf-16le";
    else if(size>=4&&signature[0]==0&&signature[1]=='<'&&signature[2]==0&&signature[3]=='?')encoding=L"utf-16be";
    IXmlReaderInput* raw_input=nullptr;
    check(CreateXmlReaderInputWithEncodingName(stream.get(),nullptr,encoding,TRUE,nullptr,&raw_input));
    Com<IXmlReaderInput> input(raw_input);check(reader->SetInput(input.get()));
    std::vector<Staged> staged;std::vector<std::size_t> stack;
    XmlNodeType type;HRESULT status;
    while((status=reader->Read(&type))==S_OK){
        if(type==XmlNodeType_Element){
            const auto index=staged.size();Staged node;node.Name=value(*reader,true);
            if(!stack.empty()){staged[stack.back()].Children.push_back(index);}
            else if(!staged.empty())throw Syntax{};
            auto attribute=reader->MoveToFirstAttribute();
            while(attribute==S_OK){node.Attributes.emplace_back(value(*reader,true),value(*reader));attribute=reader->MoveToNextAttribute();}
            check(attribute);check(reader->MoveToElement());
            staged.push_back(std::move(node));if(!reader->IsEmptyElement())stack.push_back(index);
        }else if(type==XmlNodeType_EndElement){if(stack.empty())throw Syntax{};stack.pop_back();}
        else if(type==XmlNodeType_Text||type==XmlNodeType_CDATA||type==XmlNodeType_Whitespace){
            // Recovered loaders consume leading text; child tails are ignored.
            // Comments do not split a node's text. XmlLite decodes entities.
            if(!stack.empty()&&staged[stack.back()].Children.empty())staged[stack.back()].Text+=value(*reader);
        }
    }
    if(FAILED(status)){UINT line=0,column=0;reader->GetLineNumber(&line);reader->GetLinePosition(&column);std::fprintf(stderr,"XML parse failed: HRESULT=0x%08x;line=%u;column=%u\n",static_cast<unsigned>(status),line,column);}
    check(status);if(staged.empty()||!stack.empty()||staged.front().Children.empty())return Invalid;
    Tree tree;tree.Nodes.reserve(staged.size());std::size_t pool_size=0;
    const auto add_size=[&](const std::string& s){if(s.size()>=SIZE_MAX-pool_size)throw std::bad_array_new_length();pool_size+=s.size()+1;};
    for(auto& s:staged){if(trim)s.Text=trimmed(std::move(s.Text));add_size(s.Name);add_size(s.Text);for(auto& a:s.Attributes){add_size(a.first);add_size(a.second);}}
    tree.Pool.reset(static_cast<char*>(foundation::Allocate(pool_size)));char* next=tree.Pool.get();
    const auto copy=[&](const std::string& s){char* p=next;std::memcpy(p,s.c_str(),s.size()+1);next+=s.size()+1;return p;};
    for(const auto& s:staged){
        auto* n=static_cast<Node*>(foundation::Allocate(sizeof(Node)));std::memset(n,0,sizeof(*n));tree.Nodes.push_back(n);
        n->Name=copy(s.Name);n->Text=copy(s.Text);array(n->Attributes,s.Attributes.size());array(n->Children,s.Children.size());
        for(std::size_t i=0;i<s.Attributes.size();++i)n->Attributes.Vector[i]={copy(s.Attributes[i].first),copy(s.Attributes[i].second)};
    }
    for(std::size_t i=0;i<staged.size();++i){
        auto* n=tree.Nodes[i];for(std::size_t j=0;j<staged[i].Children.size();++j){auto* child=tree.Nodes[staged[i].Children[j]];n->Children.Vector[j]=child;child->Parent=n;child->SiblingIndex=static_cast<int>(j);}
    }
    UINT line=0,column=0;check(reader->GetLineNumber(&line));check(reader->GetLinePosition(&column));
    Clear(doc);doc.Root=tree.Nodes.front();doc.Selected=doc.Root->Children.ActiveCount?doc.Root->Children.Vector[0]:nullptr;
    doc.Buffer=tree.Pool.release();doc.Cursor=doc.End=next;doc.Line=line;doc.Column=column;doc.Trim=trim?1:0;
    tree.Nodes.clear();return 0;
}
template<class T>void free_array(DynamicVectorClass<T>& v)noexcept{
    if(v.IsAllocated)HeapFree(GetProcessHeap(),0,v.Vector);else foundation::Deallocate(v.Vector);
    v={};
}
}
std::uint32_t Parse(Document& doc,const void* bytes,std::size_t size,bool trim){try{return parse(doc,bytes,size,trim);}catch(const Syntax&){return Invalid;}}
std::uint32_t Load(Document& doc,const std::string& path,bool trim){
    std::string name(path);FileClass file(name);if(!file.Open(FILE_ACCESS_READ,false)){std::fprintf(stderr,"XML open failed: %s\n",name.c_str());return Invalid;}
    const auto size=file.Size();if(size>INT_MAX)return Invalid;
    std::unique_ptr<char,Free> bytes(static_cast<char*>(foundation::Allocate(size)));
    unsigned total=0;while(total<size){const auto got=file.Read(bytes.get()+total,size-total);if(got<=0)return Invalid;total+=got;}
    const auto fixed=legacy_document(bytes.get(),size,path);
    const auto result=fixed.empty()?Parse(doc,bytes.get(),size,trim):Parse(doc,fixed.data(),fixed.size(),trim);
    if(!result)doc.Filename.swap(name);
    return result;
}
void Delete_Node(Node* root,bool free_storage)noexcept{
    // Destructive postorder needs neither recursion nor allocation, even when
    // unwinding an allocation failure or deleting a deeply nested document.
    auto* node=root;
    while(node){
        if(node->Children.ActiveCount>0){auto* child=node->Children.Vector[--node->Children.ActiveCount];if(child){node=child;continue;}continue;}
        auto* parent=node->Parent;const bool done=node==root;
        free_array(node->Children);free_array(node->Attributes);
        if(!done||free_storage)foundation::Deallocate(node);
        else{node->Name=node->Text=nullptr;node->Parent=nullptr;node->SiblingIndex=0;}
        if(done)break;node=parent;
    }
}
void Clear(Document& doc)noexcept{Delete_Node(doc.Root);foundation::Deallocate(doc.Buffer);doc.Selected=doc.Root=nullptr;doc.Buffer=doc.Cursor=doc.End=nullptr;}
}
namespace leaf {
std::uint32_t Parse_Xml_File_WI(void* self,const void* name,std::uint8_t trim){
    if(!self||!name)return engine_xml::Invalid;
    return engine_xml::Load(*static_cast<engine_xml::Document*>(self),*static_cast<const std::string*>(name),trim!=0);
}
void* Delete_XML_Node_VN(void* self,std::uint32_t flags){engine_xml::Delete_Node(static_cast<engine_xml::Node*>(self),(flags&1)!=0);return self;}
}
REIMPL_REPLACE(0x1402397d0,leaf::Parse_Xml_File_WI);
REIMPL_REPLACE(0x1401c0b50,leaf::Delete_XML_Node_VN);
