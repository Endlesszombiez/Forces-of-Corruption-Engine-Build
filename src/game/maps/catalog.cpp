#include "game/maps/catalog.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/string_vector_storage.hpp"
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
#include "game/io/content.hpp"
#include "game/localization/database.hpp"
#include "game/foundation/utf8.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <cwctype>
#include <memory>
#include <stdexcept>
#include <string>
namespace engine::maps {
namespace {
bool busy=false;
struct Guard {
    Guard(){if(busy)throw std::logic_error("Map catalog synchronous reentry");busy=true;}
    ~Guard(){busy=false;}
};
void destroy(Record& r) noexcept {
    foundation::Deallocate(r.Data);r.Data=nullptr;r.DataSize=0;
    foundation::free_dynamic_vector_storage(&r.Points);
    game_stl::Tidy(&r.UpperName);game_stl::Tidy(&r.Description);
    game_stl::Tidy(&r.DisplayName);game_stl::Tidy(&r.Name);game_stl::Tidy(&r.Filename);
}
void* delete_records(void* self,std::uint32_t flags) noexcept {
    if(!self)return nullptr;
    auto* r=static_cast<Record*>(self);
    if(!(flags&2)){destroy(*r);if(flags&1)foundation::Deallocate_Sized(r,sizeof(Record));return self;}
    auto* cookie=reinterpret_cast<std::uint64_t*>(r)-1;
    for(auto n=*cookie;n;--n)destroy(r[n-1]);
    if(flags&1)foundation::Deallocate_Sized(cookie,*cookie*sizeof(Record)+8);
    return cookie;
}
void* delete_points(void* self,std::uint32_t flags){
    foundation::free_dynamic_vector_storage(self);
    if(flags&1)foundation::Deallocate_Sized(self,sizeof(DynamicVectorClass<Point>));
    return self;
}
void* point_table[]={reinterpret_cast<void*>(&delete_points)};
struct Owner {
    Catalog Value{};
    game_stl::String Defaults[3]{};
    Owner(){for(auto& s:Defaults)game_stl::Construct_Empty(&s);}
    ~Owner(){delete_records(Value.Records,3);for(auto& s:Defaults)game_stl::Tidy(&s);}
};
Owner& owner(){static Owner value;return value;}
std::size_t default_index(std::uintptr_t slot){
    switch(slot){case 0x140a2a170:return 0;case 0x140a2a190:return 1;case 0x140a2a1b0:return 2;default:throw std::invalid_argument("Map default slot");}
}
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Text {game_stl::String Value{};Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}};
struct Wide {game_stl::WString Value{};Wide(){Value.Capacity=7;}~Wide(){game_stl::Tidy(&Value);}};
struct Strings {
    DynamicVectorClass<std::string> Value{};
    ~Strings(){foundation::clear_string_vector(&Value);}
};
struct RecordOwner {Record Value;RecordOwner(){Construct(Value);}~RecordOwner(){destroy(Value);}};
void read(ChunkReaderClass& reader,void* p,std::int32_t bytes){if(!reader.Read(p,bytes,nullptr))throw std::runtime_error("Truncated map header field");}
void parse(game_stl::String& filename,Record& output){
    FileClass file(filename.c_str());
    if(!file.Open(FILE_ACCESS_READ,false))return;
    ChunkReaderClass reader(&file);
    RecordOwner staged;
    auto& r=staged.Value;
    r.Type=UINT32_MAX;r.Players=1;r.Version=1;r.Flags=0;r.PlayerMask=0;
    r.CachedCRC=output.CachedCRC;
    // The original leaves an existing display name untouched when metadata name is empty.
    leaf::Assign_Wide_Text_TC(&r.DisplayName,output.DisplayName.c_str(),output.DisplayName.Size);
    Wide name,description,upper;
    bool metadata=false;
    while(file.Tell()<file.Size()){
        if(!reader.Open_Chunk())throw std::runtime_error("Invalid map header chunk");
        const auto id=reader.Cur_Chunk_Id();
        if(id==0){
            while(reader.Micro_Active || reader.Counters[reader.Depth-1]<static_cast<std::int32_t>(reader.Cur_Chunk_Length())){
                if(!reader.Open_Micro_Chunk())throw std::runtime_error("Invalid map metadata");
                void* destination=nullptr;std::int32_t bytes=4;std::uint32_t unused=0;
                switch(reader.Cur_Micro_Chunk_Id()){
                case 0:case 4:case 7:destination=&unused;break;
                case 1:destination=&r.Type;break;case 2:destination=&r.Players;break;
                case 3:destination=&r.Version;break;case 5:destination=&r.PlayerMask;break;
                case 6:destination=&r.Flags;break;
                case 8:case 9:case 10:{
                    auto* text=reader.Cur_Micro_Chunk_Id()==8?&name.Value:reader.Cur_Micro_Chunk_Id()==9?&description.Value:&upper.Value;
                    std::wstring native;
                    if(!reader.Read_WString(&native,nullptr))throw std::runtime_error("Invalid map wide text");
                    leaf::Assign_Wide_Text_TC(text,native.c_str(),native.size());break;
                }
                case 11:destination=&r.HasData;bytes=1;break;
                case 16:destination=&r.ValueBC;break;case 17:destination=&r.ValueC0;break;
                case 18:destination=&r.Early;bytes=1;break;default:break;
                }
                if(destination)read(reader,destination,bytes);
                if(!reader.Close_Micro_Chunk())throw std::runtime_error("Invalid map micro close");
            }
            metadata=true;
        }else if(id==3){
            std::uint32_t count=0;read(reader,&count,4);
            if(count>INT_MAX/8 || std::uint64_t(count)*8+4>reader.Cur_Chunk_Length())throw std::length_error("Map point count");
            if(!count){r.Points.ActiveCount=0;}else{
            std::unique_ptr<void,Free> points(foundation::Allocate(std::size_t(count)*8));
            if(count)read(reader,points.get(),static_cast<int>(count*8));
            foundation::free_dynamic_vector_storage(&r.Points);
            r.Points.Vector=static_cast<Point*>(points.release());r.Points.VectorMax=count;r.Points.ActiveCount=count;
            }
        }else if(id==19){
            const auto count=reader.Cur_Chunk_Length();if(count>INT_MAX)throw std::length_error("Map data size");
            if(count){
                std::unique_ptr<void,Free> data(foundation::Allocate(count));
                read(reader,data.get(),static_cast<int>(count));
                foundation::Deallocate(r.Data);r.Data=data.release();r.DataSize=count;
            }
        }
        if(!reader.Close_Chunk())throw std::runtime_error("Invalid map chunk close");
        if(metadata&&(!r.Early||r.Points.ActiveCount))break;
    }
    wchar_t buffer[1024];const auto n=(std::min)(upper.Value.Size,std::uint64_t{1023});
    for(std::size_t i=0;i<n;++i)buffer[i]=static_cast<wchar_t>(std::towupper(upper.Value.c_str()[i]));buffer[n]=0;
    leaf::Assign_Wide_Text_TC(&r.UpperName,buffer,n);
    leaf::Assign_Wide_Text_TC(&r.Description,description.Value.c_str(),description.Value.Size);
    leaf::Assign_String_TA(&r.Filename,filename.c_str(),filename.Size);
    const auto converted=foundation::UTF8_To_Wide(std::string_view(filename.c_str(),filename.Size));
    leaf::Assign_Wide_Text_TC(&r.Name,converted.c_str(),converted.size());
    if(name.Value.Size){
        leaf::Assign_Wide_Text_TC(&r.Name,name.Value.c_str(),name.Value.Size);
        if(name.Value.Size>INT_MAX)throw std::length_error("Map localization key");
        const auto length=WideCharToMultiByte(CP_UTF8,0,name.Value.c_str(),-1,nullptr,0,nullptr,nullptr);
        std::string key(length?length:1,'\0');
        if(length)WideCharToMultiByte(CP_UTF8,0,name.Value.c_str(),-1,key.data(),length,nullptr,nullptr);
        auto& db=localization::Master_Text();
        const auto hash=game::crc32_bytes(key.c_str(),static_cast<std::uint32_t>(std::strlen(key.c_str())),0);
        bool found=false;auto* localized=localization::Find(&db,hash,&found);
        if(db.Loaded && !found){
            localization::Set(db,hash,std::wstring(name.Value.c_str(),name.Value.Size));
            localized=localization::Find(&db,hash);
        }
        const auto display=*localized==L"[MISSING]"?std::wstring(name.Value.c_str(),name.Value.Size):*localized;
        std::wstring text=L"("+std::to_wstring(static_cast<std::int32_t>(r.Players))+L") "+display;
        // Original output buffer limits the formatted display to 259 wide characters.
        leaf::Assign_Wide_Text_TC(&r.DisplayName,text.c_str(),(std::min)(text.size(),std::size_t{259}));
    }
    std::swap(output,r);
}
void append_files(const char* pattern,DynamicVectorClass<std::string>& list){
    auto* manager=The_Archive_Manager();if(!manager)return;
    WIN32_FIND_DATAA data{};
    void* handle=engine_io::Find_First(*manager,pattern,&data);
    if(handle==INVALID_HANDLE_VALUE)return;
    struct Search {void* Value;~Search(){engine_io::Close_Search(nullptr,Value);}} search{handle};
    std::string directory(pattern);const auto slash=directory.find_last_of("\\/");
    directory=slash==std::string::npos?std::string{}:directory.substr(0,slash+1);
    do {
        if(!std::strcmp(data.cFileName,".")||!std::strcmp(data.cFileName,".."))continue;
        const auto path=directory+data.cFileName;bool found=false;
        auto* entries=reinterpret_cast<game_stl::String*>(list.Vector);
        for(int i=0;i<list.ActiveCount;++i)if(!std::strcmp(path.c_str(),entries[i].c_str())){found=true;break;}
        if(found)continue;
        Text name;leaf::Assign_String_TA(&name.Value,path.c_str(),path.size());
        if(list.ActiveCount>=list.VectorMax){
            const auto capacity=std::int64_t(list.VectorMax)+(std::max)(list.VectorMax/10,10);
            if(capacity>INT_MAX)throw std::length_error("Map file list");
            foundation::set_string_vector_capacity(&list,static_cast<std::uint32_t>(capacity),0,1);
        }
        auto& destination=reinterpret_cast<game_stl::String*>(list.Vector)[list.ActiveCount];
        leaf::Assign_String_TA(&destination,name.Value.c_str(),name.Value.Size);++list.ActiveCount;
    }while(engine_io::Find_Next(manager,handle,&data));
}
}
Catalog* Get(){if(busy)throw std::logic_error("Map catalog synchronous reentry");return &owner().Value;}
void Construct(Record& r)noexcept{
    r.Filename={};game_stl::Construct_Empty(&r.Filename);
    for(auto* text:{&r.Name,&r.DisplayName,&r.Description,&r.UpperName}){*text={};text->Capacity=7;}
    r.Type=r.Flags=r.PlayerMask=UINT32_MAX;r.Players=r.Version=0;r.HasData=r.Early=0;
    r.CachedCRC=0;r.ValueBC=r.ValueC0=0;r.Points={};r.Points.VTable=point_table;r.Data=nullptr;r.DataSize=0;
}
void Destroy(Record& r){Guard guard;destroy(r);}
ScopedRecord::~ScopedRecord(){destroy(Value);}
void* Delete(void* p,std::uint32_t flags){Guard guard;return delete_records(p,flags);}
void Clear(Catalog& c){Guard guard;auto* p=c.Records;c.Records=nullptr;c.Count=0;delete_records(p,3);}
void Shutdown(){if(busy)return;Clear(owner().Value);}
void Parse(game_stl::String& filename,Record& r){
    Guard guard;
    struct Consume{game_stl::String& Value;~Consume(){game_stl::Tidy(&Value);}} consume{filename};
    parse(filename,r);
}
void Append_Files(const char* p,DynamicVectorClass<std::string>& out){Guard guard;append_files(p,out);}
void Enumerate(Catalog& c){
    Guard guard;Strings base,custom;
    append_files(".\\Data\\Art\\Maps\\*.TED",base.Value);
    append_files(".\\Data\\CustomMaps\\*.TED",custom.Value);
    const auto& roots=FileClass::Priority_Data_Roots();
    for(int i=0;i<roots.ActiveCount;++i){
        const auto& root=reinterpret_cast<const game_stl::String*>(roots.Vector)[i];
        const auto pattern=std::string(root.c_str(),root.Size)+"\\Data\\Art\\Maps\\*.TED";
        append_files(pattern.c_str(),custom.Value);
    }
    if(base.Value.ActiveCount<=0)return;
    const auto total=std::uint64_t(base.Value.ActiveCount)+custom.Value.ActiveCount;
    if(total>INT_MAX || total>(SIZE_MAX-8)/sizeof(Record))throw std::length_error("Map catalog count");
    auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(total*sizeof(Record)+8));*cookie=total;
    auto* records=reinterpret_cast<Record*>(cookie+1);
    for(std::size_t i=0;i<total;++i)Construct(records[i]);
    struct Array{Record* Value;~Array(){delete_records(Value,3);}} staged{records};
    int count=0;
    for(int i=0;i<base.Value.ActiveCount;++i){
        Text name;const auto& src=reinterpret_cast<game_stl::String*>(base.Value.Vector)[i];
        leaf::Assign_String_TA(&name.Value,src.c_str(),src.Size);parse(name.Value,records[count++]);
    }
    for(int i=0;i<custom.Value.ActiveCount;++i){
        Text name;const auto& src=reinterpret_cast<game_stl::String*>(custom.Value.Vector)[i];
        leaf::Assign_String_TA(&name.Value,src.c_str(),src.Size);parse(name.Value,records[count]);
        if(records[count].HasData==1)++count;
    }
    auto* old=c.Records;c.Records=records;c.Count=count;staged.Value=nullptr;delete_records(old,3);
}
Record* Find(Catalog& c,const game_stl::String& key){
    Guard guard;for(int i=0;i<c.Count;++i)if(!_stricmp(c.Records[i].Filename.c_str(),key.c_str()))return c.Records+i;return nullptr;
}
game_stl::String* Empty(std::uintptr_t slot){Guard guard;return &owner().Defaults[default_index(slot)];}
void Destroy_Empty(std::uintptr_t slot){Guard guard;game_stl::Tidy(&owner().Defaults[default_index(slot)]);}
std::uint32_t CRC(Record* r){
    Guard guard;if(!r)return 0;if(r->CachedCRC)return r->CachedCRC;
    FileClass file(r->Filename.c_str());if(!file.Open(FILE_ACCESS_READ,false))return 0;
    const auto bytes=file.Size();if(!bytes || bytes>INT_MAX)return 0;
    std::unique_ptr<void,Free> data(foundation::Allocate(bytes));
    if(file.Read(data.get(),bytes)!=static_cast<int>(bytes))return 0;
    return r->CachedCRC=game::crc32_bytes(data.get(),bytes,0);
}
}
