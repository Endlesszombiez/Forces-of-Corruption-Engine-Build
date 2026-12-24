#include "game/io/content.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <objidl.h>
#include <xmllite.h>
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>

namespace engine_io {
namespace {
template<class T>struct Release {void operator()(T* p)const noexcept{if(p)p->Release();}};
template<class T>using Com=std::unique_ptr<T,Release<T>>;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Global {HGLOBAL Value;~Global(){if(Value)GlobalFree(Value);}};
struct XmlError:std::runtime_error {using std::runtime_error::runtime_error;};
void check(HRESULT result){if(result==E_OUTOFMEMORY)throw std::bad_alloc();if(FAILED(result))throw XmlError("Manifest XML error "+std::to_string(static_cast<unsigned>(result)));}
std::string trim(const std::string& text){const auto first=text.find_first_not_of(" \t\r\n");if(first==std::string::npos)return {};return text.substr(first,text.find_last_not_of(" \t\r\n")-first+1);}
std::vector<std::string> parse(FileClass& file){
    const auto bytes=file.Size();if(bytes==UINT32_MAX||bytes>INT_MAX)throw XmlError("Manifest input exceeds file interface");
    std::unique_ptr<char,Free> data(static_cast<char*>(foundation::Allocate(bytes)));
    unsigned total=0;
    while(total<bytes){const auto got=file.Read(data.get()+total,bytes-total);if(got<=0)throw XmlError("Short manifest input");total+=got;}
    Global memory{GlobalAlloc(GMEM_MOVEABLE,bytes?bytes:1)};if(!memory.Value)throw std::bad_alloc();
    auto* buffer=GlobalLock(memory.Value);if(!buffer)throw std::bad_alloc();if(bytes)std::memcpy(buffer,data.get(),bytes);GlobalUnlock(memory.Value);
    IStream* raw_stream=nullptr;check(CreateStreamOnHGlobal(memory.Value,TRUE,&raw_stream));memory.Value=nullptr;Com<IStream> stream(raw_stream);
    ULARGE_INTEGER length;length.QuadPart=bytes;check(stream->SetSize(length));
    IXmlReader* raw_reader=nullptr;check(CreateXmlReader(__uuidof(IXmlReader),reinterpret_cast<void**>(&raw_reader),nullptr));Com<IXmlReader> reader(raw_reader);
    check(reader->SetProperty(XmlReaderProperty_DtdProcessing,DtdProcessing_Prohibit));
    check(reader->SetInput(stream.get()));
    std::vector<std::string> paths;bool root=false,closed=false,in_file=false;std::wstring text;
    XmlNodeType type;HRESULT status;
    while((status=reader->Read(&type))==S_OK){
        UINT depth=0;check(reader->GetDepth(&depth));
        if(type==XmlNodeType_Element){
            const wchar_t* name=nullptr;const wchar_t* prefix=nullptr;check(reader->GetLocalName(&name,nullptr));check(reader->GetPrefix(&prefix,nullptr));
            if(depth==0){if(root||std::wcscmp(name,L"Mega_Files")!=0||*prefix)throw XmlError("Expected Mega_Files root");root=true;closed=reader->IsEmptyElement()!=FALSE;}
            else if(depth==1&&std::wcscmp(name,L"File")==0){if(*prefix)throw XmlError("Qualified File element");in_file=reader->IsEmptyElement()==FALSE;text.clear();}
            else if(in_file)throw XmlError("Nested element inside manifest File");
        }else if(type==XmlNodeType_Text||type==XmlNodeType_CDATA||type==XmlNodeType_Whitespace){
            if(in_file){const wchar_t* value=nullptr;UINT count=0;check(reader->GetValue(&value,&count));text.append(value,count);}
        }else if(type==XmlNodeType_EndElement){
            // XmlLite reports the still-open nesting level on EndElement.
            if(depth==2&&in_file){auto path=trim(detail::Utf8_Path(text));if(!path.empty())paths.push_back(std::move(path));in_file=false;text.clear();}
            if(depth==1)closed=true;
        }
    }
    check(status);if(!root||!closed||in_file)throw XmlError("Incomplete archive manifest");return paths;
}
MountResult mount(ArchiveManagerClass& manager,std::string path,unsigned mode){
    MountResult entry;entry.Path=std::move(path);
    if(manager.Contains(entry.Path)){entry.State=MountState::AlreadyMounted;return entry;}
    entry.Id=manager.Mount(entry.Path,mode);if(entry.Id!=-1)entry.State=MountState::Mounted;return entry;
}
void rollback(ArchiveManagerClass& manager,std::vector<MountResult>& entries){
    for(auto it=entries.rbegin();it!=entries.rend();++it)if(it->State==MountState::Mounted){manager.Unmount(it->Id);it->Id=-1;it->State=MountState::RolledBack;}
}
}
ManifestResult Load_Manifest(ArchiveManagerClass& manager,const std::string& root,const std::string& name,std::uint32_t mode){
    ManifestResult result;result.Path=Join_Content_Path(root,name);
    FileClass file(result.Path);
    if(!file.Open(FILE_ACCESS_READ,false)){
        const auto attributes=GetFileAttributesW(detail::Wide_Path(result.Path).c_str());const auto error=GetLastError();
        if(attributes!=INVALID_FILE_ATTRIBUTES||(error!=ERROR_FILE_NOT_FOUND&&error!=ERROR_PATH_NOT_FOUND&&error!=ERROR_INVALID_NAME)){
            result.State=ManifestState::Invalid;result.Error="Cannot open archive manifest";
        }
        return result;
    }
    std::vector<std::string> paths;
    try{paths=parse(file);}catch(const XmlError& error){result.State=ManifestState::Invalid;result.Error=error.what();return result;}
    result.Entries.reserve(paths.size());
    try{for(const auto& path:paths)result.Entries.push_back(mount(manager,Join_Content_Path(root,path),mode));}
    catch(...){rollback(manager,result.Entries);throw;}
    result.State=ManifestState::Loaded;return result;
}
ContentResult Initialize_Content(ArchiveManagerClass& manager,const std::string& base_root,const std::string& local_root){
    ContentResult result;result.Manifests.reserve(base_root.empty()?1:2);result.Patches.reserve(base_root.empty()?3:6);
    const auto undo=[&]{rollback(manager,result.Patches);for(auto it=result.Manifests.rbegin();it!=result.Manifests.rend();++it)rollback(manager,it->Entries);};
    try{
        for(const auto& root:base_root.empty()?std::vector<std::string>{local_root}:std::vector<std::string>{base_root,local_root}){
            auto manifest=Load_Manifest(manager,root);const auto invalid=manifest.State==ManifestState::Invalid;result.Manifests.push_back(std::move(manifest));
            if(invalid){undo();return result;}
            for(const char* patch:{"Data\\Patch.meg","Data\\Patch2.meg","Data\\64Patch.meg"})result.Patches.push_back(mount(manager,Join_Content_Path(root,patch),0));
        }
        if(!base_root.empty())FileClass::Add_Fallback_Data_Root(base_root);
    }catch(...){undo();throw;}
    result.Success=true;return result;
}
}
namespace leaf {
void Load_Megafile_Manifest_WO(void* self,const char* root){
    if(!self||!root)return;
    const auto result=engine_io::Load_Manifest(*static_cast<ArchiveManagerClass*>(self),root);
    if(result.State==engine_io::ManifestState::Invalid)OutputDebugStringA((result.Path+": "+result.Error+"\n").c_str());
}
}
REIMPL_REPLACE(0x140217740,leaf::Load_Megafile_Manifest_WO);
