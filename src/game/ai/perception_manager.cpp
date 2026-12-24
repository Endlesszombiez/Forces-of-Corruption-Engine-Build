#include "perception_manager.hpp"
#include "game/io/content.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cctype>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <vector>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace engine::ai {
namespace {
struct Backend {
    Perception_Alias Alias=nullptr;
    Perception_Allocate Allocate=nullptr;
    Perception_Check_Date Check=nullptr;
    Perception_Cache_Date Cache=nullptr;
    ArchiveManagerClass* Archive=nullptr;
    bool* Quit=nullptr;
    std::vector<std::string> Roots;
};
Backend& Host() {static Backend state;return state;}
struct Text {
    game_stl::String Value;
    explicit Text(const std::string& text) {game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,text.data(),text.size());}
    ~Text() {game_stl::Tidy(&Value);}
};
bool String_To_Function(void* self,const void* name,std::uint64_t* output) {
    if(auto* value=Find_Perception_Function(self,name)) {*output=reinterpret_cast<std::uint64_t>(value);return true;}
    return false;
}
void Cleanup(void*,void* function) {
    if(function) {
        using Delete=void*(*)(void*,std::uint32_t);
        (*static_cast<Delete**>(function))[0](function,1);
    }
}
void* base_table[]={reinterpret_cast<void*>(Delete_Perception_Manager),reinterpret_cast<void*>(String_To_Function),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(_purecall)};
void* derived_table[]={reinterpret_cast<void*>(Delete_Perception_Manager),reinterpret_cast<void*>(String_To_Function),reinterpret_cast<void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<void*>(Cleanup)};
struct Owner {
    void* Value=nullptr;
    Owner() {foundation::Initialize_Conversion_Names();}
    ~Owner() {if(Value)Delete_Perception_Manager(Value,1);}
};
Owner& State() {static Owner owner;return owner;}
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
bool Parse_File(Document& document,FileClass& file) {
    const auto bytes=file.Size();
    if(bytes>INT_MAX)return false;
    std::vector<char> buffer(bytes);
    unsigned read=0;
    while(read<bytes) {const auto count=file.Read(buffer.data()+read,bytes-read);if(count<=0)return false;read+=count;}
    return static_cast<std::int32_t>(engine_xml::Parse(document.Value,buffer.data(),buffer.size(),true))>=0;
}
bool Load(Document& document,const std::string& filename) {
    // DLL-local roots are appended by Init_Perception_DLL. Absolute disk paths
    // avoid accidentally consulting the host's separately changing root list.
    const auto normalized=Normalize_Archive_Path(filename);
    if(normalized.starts_with("DATA\\"))for(const auto& root:Host().Roots) {
        const auto path=std::filesystem::absolute(std::filesystem::path(root)/normalized).string();
        FileClass file(path);
        if(file.Open(FILE_ACCESS_READ,false))return Parse_File(document,file);
    }
    const auto disk=std::filesystem::absolute(filename).string();
    {FileClass file(disk);if(file.Open(FILE_ACCESS_READ,false))return Parse_File(document,file);}
    auto* archive=Host().Archive;
    if(!archive)return false;
    auto* stream=archive->Open_File(filename);
    if(stream==FileClass::kNoStream)return false;
    struct Close {ArchiveManagerClass* Archive;FileClass* Stream;~Close(){Archive->Close_File(Stream);}}close{archive,stream};
    return Parse_File(document,*stream);
}
}
void*& Perception_Manager_Slot() {return State().Value;}
void Create_Perception_Manager() {
    Text name("PerceptionFunctionClass");auto* memory=game_stl::Game_New(sizeof(Perception_Manager));
    try {Construct_Named_Pointer_Manager(memory,&name.Value,base_table,derived_table);}
    catch(...) {game_stl::Game_Delete(memory,sizeof(Perception_Manager));throw;}
    Perception_Manager_Slot()=memory;
}
void Shutdown_Perception_Manager(void* memory) {Clear_Proposal_Manager(memory);}
void* Delete_Perception_Manager(void* memory,std::uint32_t flags) {
    Shutdown_Perception_Manager(memory);Destroy_Named_Pointer_Manager_Base(memory,base_table);
    if(flags&1)game_stl::Game_Delete(memory,sizeof(Perception_Manager));return memory;
}
Perception_Function* Find_Perception_Function(void* memory,const void* name) {
    const auto& text=*static_cast<const game_stl::String*>(name);
    std::string key(text.c_str(),text.Size);
    for(auto& c:key)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    auto& map=static_cast<Perception_Manager*>(memory)->Names;
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(0,&key));
    void* position[2]{};
    auto* result=static_cast<void**>(leaf::Find_String_Hash_Position_KO(&map,position,&key,hash));
    auto* node=static_cast<foundation::Converter_Names::Node*>(result[1]);
    return node && node!=map.Head?reinterpret_cast<Perception_Function*>(node->Value):nullptr;
}
void* Perception_Iterator_Begin(void* memory,void* output) {
    *static_cast<foundation::Converter_Names::Node**>(output)=static_cast<Perception_Manager*>(memory)->Names.Head->Next;return output;
}
void* Perception_Iterator_End(void* memory,void* output) {
    *static_cast<foundation::Converter_Names::Node**>(output)=static_cast<Perception_Manager*>(memory)->Names.Head;return output;
}
bool Read_Perception_Equations(void* memory,const std::string& filename,bool reload) {
    Document document;
    if(!Load(document,filename)) {Report_Perception_Error(filename.c_str(),"Unable to read perception equation XML");return false;}
    bool success=true;
    do {
        std::string name,expression;
        if(static_cast<std::int32_t>(engine_xml::Name(&document.Value,&name))<0) {success=false;continue;}
        auto* function=Find_Perception_Function(memory,&name);
        if((reload && !function) || (!reload && function)) {
            Report_Perception_Error(name.c_str(),reload?"Reload introduced an unknown function":"Duplicate perception function");success=false;continue;
        }
        if(static_cast<std::int32_t>(engine_xml::Text(&document.Value,&expression))<0) {success=false;continue;}
        if(function) {
            // The original ignores the rebuild return here. File dates are
            // still cached when only an existing equation failed to rebuild.
            (void)Rebuild_Perception_Function(function,expression);
        } else {
            using Function_Owner=std::unique_ptr<Perception_Function,void(*)(Perception_Function*)>;
            Function_Owner created(Build_Perception_Function(expression,name),+[](Perception_Function* p){if(p)Delete_Perception_Function(p,1);});
            if(!created) {success=false;continue;}
            Text key(name);
            if(!Insert_Proposal_Value(memory,&key.Value,created.get())) {success=false;continue;}
            (void)created.release();
        }
    } while(!engine_xml::Next(&document.Value));
    return success;
}
bool Initialize_Perception_Manager(void* memory,ArchiveManagerClass* archive,bool reload) {
    if(!archive)return false;
    WIN32_FIND_DATAA entry{};
    void* search=engine_io::Find_First_With_Roots(*archive,".\\Data\\XML\\AI\\PerceptualEquations\\*.XML",&entry,Host().Roots,{});
    if(search==INVALID_HANDLE_VALUE)return false;
    struct Search {ArchiveManagerClass* Archive;void* Handle;~Search(){engine_io::Close_Search(Archive,Handle);}}owner{archive,search};
    bool success=true;
    do {
        if(entry.cFileName[0]=='.' && (entry.cFileName[1]==0 || (entry.cFileName[1]=='.' && entry.cFileName[2]==0)))continue;
        const std::string filename=".\\Data\\XML\\AI\\PerceptualEquations\\"+std::string(entry.cFileName);
        if(reload && Host().Check(filename))continue;
        if(Read_Perception_Equations(memory,filename,reload))Host().Cache(filename);else success=false;
    } while(engine_io::Find_Next(archive,search,&entry));
    return success;
}
void Initialize_Native_Perception(void* tokens,Perception_Alias alias,Perception_Evaluate evaluate,Perception_Hash hash,
    Perception_Random random,Perception_Allocate allocate,Perception_Check_Date check,Perception_Cache_Date cache,
    Perception_Conversion_Lookup conversion,Perception_Add add,Perception_Clear clear,ArchiveManagerClass* archive,
    bool* quit,const DynamicVectorClass<std::string>& roots) {
    if(!check || !cache)throw std::invalid_argument("Incomplete perception file-date callbacks");
    auto appended=Host().Roots;
    for(int i=0;i<roots.ActiveCount;++i)if(!roots.Vector[i].empty())appended.push_back(roots.Vector[i]);
    Configure_Perception_Functions({tokens,evaluate,hash,random,conversion,add,clear});
    auto& host=Host();host.Alias=alias;host.Allocate=allocate;host.Check=check;host.Cache=cache;
    host.Archive=archive;host.Quit=quit;host.Roots.swap(appended);
}
void* Get_Perception_Function(void* memory,const void* name) {return Find_Perception_Function(memory,name);}
bool Evaluate_Perception(const void* function,const void* context,void* output) {
    return Evaluate_Perception_Function(static_cast<const Perception_Function*>(function),static_cast<const Perception_Context*>(context),static_cast<double*>(output));
}
void* Get_Perception_Function_Token_String(void* function) {
    return const_cast<game_stl::String*>(Perception_Function_Token_Name(static_cast<const Perception_Function*>(function)));
}
}
