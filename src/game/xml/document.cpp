#include "game/xml/document.hpp"
#include "game/foundation/memory.hpp"
#include <windows.h>
#include <algorithm>
#include <system_error>
#include <objidl.h>
#include <xmllite.h>
#include <cstring>
#include <cstdio>
#include <new>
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
// XmlLite lends UTF-16 spans until the next reader operation. Most tags and
// numeric values are ASCII. Copy those once and use strict UTF-8 for the rest.
void append(std::string& out,IXmlReader& reader,bool name=false){
    const wchar_t* text=nullptr;
    UINT count=0;
    check(name?reader.GetQualifiedName(&text,&count):reader.GetValue(&text,&count));
    if(!count)return;
    if(count>INT_MAX)throw std::length_error("XML value");
    const auto start=out.size();
    out.resize(start+count);
    for(UINT i=0;i<count;++i){
        if(text[i]<128){
            out[start+i]=static_cast<char>(text[i]);
            continue;
        }
        const auto remaining=static_cast<int>(count-i);
        const int bytes=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text+i,remaining,nullptr,0,nullptr,nullptr);
        if(!bytes)throw std::system_error(GetLastError(),std::system_category(),"XML conversion");
        out.resize(start+i+bytes);
        if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,text+i,remaining,out.data()+start+i,bytes,nullptr,nullptr))
            throw std::system_error(GetLastError(),std::system_category(),"XML conversion");
        break;
    }
}

// Preorder records use offsets so growth never invalidates a pending node.
// Parents precede their children, so no temporary child vectors are needed.
struct Staged {
    std::size_t Parent,Name,Text;
    std::size_t Children=0,Attributes=0;
};

// Only the most recently opened element can still receive leading text.
// Finish it before its first child, at its closing tag or immediately for <x/>.
struct Builder {
    std::vector<Staged> Nodes;
    std::string Pool,Text,Attributes;
    bool Trim=false;

    void Finish(){
        auto& node=Nodes.back();
        node.Text=Pool.size();
        std::string_view value=Text;
        if(Trim){
            constexpr std::string_view space=" \t\r\n";
            const auto first=value.find_first_not_of(space);
            if(first==value.npos)value={};
            else value=value.substr(first,value.find_last_not_of(space)-first+1);
        }
        Pool.append(value);
        Pool.push_back('\0');
        Pool.append(Attributes);
        Text.clear();
        Attributes.clear();
    }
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
    Builder builder{};
    builder.Trim=trim;
    builder.Pool.reserve((std::min)(size,std::size_t{1024*1024}));
    auto& nodes=builder.Nodes;
    nodes.reserve((std::min)(size/64,std::size_t{16384}));
    constexpr auto none=std::string::npos;
    std::size_t current=none;
    XmlNodeType type;HRESULT status;
    while((status=reader->Read(&type))==S_OK){
        if(type==XmlNodeType_Element){
            if(current!=none){
                if(!nodes[current].Children)builder.Finish();
                ++nodes[current].Children;
            }else if(!nodes.empty())throw Syntax{};
            auto& node=nodes.emplace_back(Staged{current,builder.Pool.size(),0});
            append(builder.Pool,*reader,true);
            builder.Pool.push_back('\0');
            auto attribute=reader->MoveToFirstAttribute();
            while(attribute==S_OK){
                append(builder.Attributes,*reader,true);
                builder.Attributes.push_back('\0');
                append(builder.Attributes,*reader);
                builder.Attributes.push_back('\0');
                ++node.Attributes;
                attribute=reader->MoveToNextAttribute();
            }
            check(attribute);check(reader->MoveToElement());
            if(reader->IsEmptyElement())builder.Finish();
            else current=nodes.size()-1;
        }else if(type==XmlNodeType_EndElement){
            if(current==none)throw Syntax{};
            if(!nodes[current].Children)builder.Finish();
            current=nodes[current].Parent;
        }else if(type==XmlNodeType_Text||type==XmlNodeType_CDATA||type==XmlNodeType_Whitespace){
            // Comments do not split leading text. Ignore all child tails.
            if(current!=none&&!nodes[current].Children)append(builder.Text,*reader);
        }
    }
    if(FAILED(status)){UINT line=0,column=0;reader->GetLineNumber(&line);reader->GetLinePosition(&column);std::fprintf(stderr,"XML parse failed: HRESULT=0x%08x;line=%u;column=%u\n",static_cast<unsigned>(status),line,column);}
    check(status);
    if(nodes.empty()||current!=none||!nodes.front().Children)return Invalid;

    Tree tree;
    tree.Nodes.reserve(nodes.size());
    tree.Pool.reset(static_cast<char*>(foundation::Allocate(builder.Pool.size())));
    auto* pool=tree.Pool.get();
    std::memcpy(pool,builder.Pool.data(),builder.Pool.size());
    for(const auto& s:nodes){
        auto* n=::new(foundation::Allocate(sizeof(Node))) Node{};
        tree.Nodes.push_back(n);
        n->Name=pool+s.Name;
        n->Text=pool+s.Text;
        array(n->Attributes,s.Attributes);
        array(n->Children,s.Children);
        n->Children.ActiveCount=0;
        if(s.Attributes){
            // XmlLite rejects embedded NULs. The pool contains consecutive
            // terminated key/value pairs immediately after the leading text.
            const char* key=n->Text+std::strlen(n->Text)+1;
            for(std::size_t i=0;i<s.Attributes;++i){
                const char* value=key+std::strlen(key)+1;
                n->Attributes.Vector[i]={key,value};
                key=value+std::strlen(value)+1;
            }
        }
        if(s.Parent!=none){
            n->Parent=tree.Nodes[s.Parent];
            auto& siblings=n->Parent->Children;
            n->SiblingIndex=siblings.ActiveCount;
            siblings.Vector[siblings.ActiveCount++]=n;
        }
    }
    auto* next=pool+builder.Pool.size();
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
