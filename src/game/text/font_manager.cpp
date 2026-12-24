#include "game/ui/notifications.hpp"
#include "font_manager.hpp"
#include "raster_font.hpp"
#include "game/foundation/string_case.hpp"
#include "game/localization/language.hpp"
#include "core/hook.hpp"
#include <map>
#include <exception>
#include <limits>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::text {
namespace {
template<class T> struct Allocator {
 using value_type=T;Allocator()=default;template<class U>Allocator(const Allocator<U>&){}
 T* allocate(std::size_t n){if(n>SIZE_MAX/sizeof(T))throw std::bad_array_new_length();return static_cast<T*>(foundation::Allocate(n*sizeof(T)));}
 void deallocate(T* p,std::size_t n)noexcept{foundation::Deallocate_Sized(p,n*sizeof(T));}
 template<class U>bool operator==(const Allocator<U>&)const noexcept{return true;}
};
struct Catalog_Entry {
 TEXTMETRICA Metrics{};bool Enumerated=true;std::uint32_t Private_Refs=0;
 Catalog_Entry()=default;Catalog_Entry(const TEXTMETRICA& metrics):Metrics(metrics){}
};
using Catalog=std::map<std::string,Catalog_Entry,std::less<>,Allocator<std::pair<const std::string,Catalog_Entry>>>;
struct Manager {
 std::uint8_t Enabled=0,Padding[7]{};Font_Cache_Node* Head;std::uint64_t Count=0;
 // The old tree has no remaining direct consumers; catalog ownership is native.
 std::unique_ptr<Catalog> Names;Font_Cache_Node Sentinel{};
 void* ComponentFallback=nullptr;
 Manager():Head(&Sentinel){Sentinel.Next=Sentinel.Previous=&Sentinel;}
 ~Manager();
};
static_assert(offsetof(Manager,Head)==8 && offsetof(Manager,Count)==0x10);
Manager& Cast(void* p){return *static_cast<Manager*>(p);}
std::string Upper(const char* name){std::string key=name;foundation::Uppercase(key.data());return key;}
void Destroy_Node(Font_Cache_Node* n)noexcept{
 game_stl::Tidy(&n->Name);Destroy_Raster_Font(n->Font);foundation::Deallocate_Sized(n->Font,sizeof(Raster_Font));
 foundation::Deallocate_Sized(n,sizeof(Font_Cache_Node));
}
void Copy_Name(game_stl::String& dst,const game_stl::String& src){
 dst={};dst.Capacity=15;dst.Size=src.Size;
 if(src.Size<16)std::memcpy(dst.Buffer,src.c_str(),static_cast<std::size_t>(src.Size)+1);
 else{dst.Capacity=src.Size|15ULL;dst.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(dst.Capacity+1));std::memcpy(dst.Pointer,src.c_str(),static_cast<std::size_t>(src.Size)+1);}
}
struct Enumeration {Catalog Names;std::exception_ptr Failure;};
int CALLBACK Enumerate(const LOGFONTA* font,const TEXTMETRICA* metrics,DWORD,LPARAM context)noexcept{
 auto& enumeration=*reinterpret_cast<Enumeration*>(context);
 try{const auto* extended=reinterpret_cast<const ENUMLOGFONTEXA*>(font);enumeration.Names.try_emplace(Upper(reinterpret_cast<const char*>(extended->elfFullName)),*metrics);return 1;}
 catch(...){enumeration.Failure=std::current_exception();return 0;}
}
Manager::~Manager(){Shutdown_Font_Manager(this);}
}
void* Font_Manager(){static Manager manager;return &manager;}
void* Component_Fallback_Font() noexcept{return Cast(Font_Manager()).ComponentFallback;}
void Adopt_Component_Fallback_Font(void* incoming) noexcept{auto& m=Cast(Font_Manager());auto* old=m.ComponentFallback;if(old)Release_Font(&m,old);m.ComponentFallback=incoming;}
void Clear_Component_Fallback_Font() noexcept{Adopt_Component_Fallback_Font(nullptr);}
bool Initialize_Font_Manager(void* raw){
 auto& manager=Cast(raw);Enumeration enumeration;
 HDC dc=CreateCompatibleDC(nullptr);if(!dc)return false;
 LOGFONTA query{};query.lfCharSet=DEFAULT_CHARSET;
 const int enumerated=EnumFontFamiliesExA(dc,&query,Enumerate,reinterpret_cast<LPARAM>(&enumeration),0);
 const bool removed=DeleteDC(dc)!=0;
 if(enumeration.Failure)std::rethrow_exception(enumeration.Failure);
 if(!enumerated || !removed || enumeration.Names.empty())return false;
 // AddFontMemResourceEx faces are private and never appear in enumeration.
 if(manager.Names)for(const auto& [name,entry]:*manager.Names)if(entry.Private_Refs){
  auto [it,added]=enumeration.Names.try_emplace(name,entry.Metrics);if(added)it->second.Enumerated=false;it->second.Private_Refs=entry.Private_Refs;
 }
 auto catalog=std::make_unique<Catalog>();catalog->swap(enumeration.Names);manager.Names=std::move(catalog);manager.Enabled=1;return true;
}
void Shutdown_Font_Manager(void* raw)noexcept{
 if(!engine::ui::Release_Notification_Font_Borrowers(raw))return;
 auto& manager=Cast(raw);manager.ComponentFallback=nullptr;auto* head=manager.Head;auto* node=head->Next;
 while(node!=head){auto* next=node->Next;Destroy_Node(node);node=next;}
 head->Next=head->Previous=head;manager.Count=0;manager.Enabled=0;
}
void Clear_Font_Catalog(void* raw)noexcept{
 auto& names=Cast(raw).Names;if(!names)return;
 for(auto it=names->begin();it!=names->end();)if(it->second.Private_Refs){it->second.Enumerated=false;++it;}else it=names->erase(it);
 if(names->empty())names.reset();
}
bool Contains_Font(void* raw,const char* name){auto& names=Cast(raw).Names;return names && names->find(Upper(name))!=names->end();}
std::size_t Font_Catalog_Size(void* raw){return Cast(raw).Names?Cast(raw).Names->size():0;}
std::size_t Cached_Font_Count(void* raw){return Cast(raw).Count;}
const Font_Cache_Node* Cached_Font_Head(){return Cast(Font_Manager()).Head;}
void Insert_Font(void* raw,const char* name,const void* metrics){
 // Original null-metrics path copied uninitialized stack bytes. No caller reads
 // those bytes; retain an explicit unknown metric record instead.
 TEXTMETRICA unknown{};std::memset(&unknown,0xfe,sizeof(unknown));
 auto& names=Cast(raw).Names;if(!names)names=std::make_unique<Catalog>();
 names->try_emplace(Upper(name),metrics?*static_cast<const TEXTMETRICA*>(metrics):unknown);
}
void Pin_Private_Fonts(void* raw,const char* const* names,std::size_t count){
 Catalog pending;TEXTMETRICA unknown{};std::memset(&unknown,0xfe,sizeof(unknown));
 for(std::size_t i=0;i<count;++i){auto [it,added]=pending.try_emplace(Upper(names[i]),unknown);it->second.Enumerated=false;if(it->second.Private_Refs==UINT32_MAX)throw std::overflow_error("Private font reference count exceeded");++it->second.Private_Refs;}
 auto& catalog=Cast(raw).Names;
 // All potentially throwing key allocations and overflow checks precede commit.
 if(catalog)for(const auto& [key,value]:pending){auto it=catalog->find(key);if(it!=catalog->end() && it->second.Private_Refs>UINT32_MAX-value.Private_Refs)throw std::overflow_error("Private font reference count exceeded");}
 if(!catalog)catalog=std::make_unique<Catalog>();
 for(const auto& [key,value]:pending){auto it=catalog->find(key);if(it!=catalog->end())it->second.Private_Refs+=value.Private_Refs;}
 catalog->merge(pending); // same allocator; std::string comparison allocates nothing
}
void Unpin_Private_Fonts(void* raw,const char* const* names,std::size_t count)noexcept{
 auto& catalog=Cast(raw).Names;if(!catalog)return;
 for(std::size_t i=0;i<count;++i)for(auto it=catalog->begin();it!=catalog->end();++it)if(!foundation::Compare_Case_Insensitive(it->first.c_str(),names[i])){
  if(it->second.Private_Refs && !--it->second.Private_Refs && !it->second.Enumerated)catalog->erase(it);break;
 }
}
bool Retain_Font(void* raw,void* font){
 auto& m=Cast(raw);for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)if(n->Font==font){
  if(n->References==UINT32_MAX)throw std::overflow_error("Font reference count exceeded");++n->References;return true;}
 return false;
}
void* Acquire_Font(void* raw,const void* name,int height,std::uint8_t bold,std::uint8_t italic,std::uint8_t pixels,float stretch){
 auto& m=Cast(raw);if(!m.Enabled)throw std::logic_error("Font manager is not initialized");const auto& text=*static_cast<const game_stl::String*>(name);
 for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)if(!foundation::Compare_Case_Insensitive(n->Name.c_str(),text.c_str()) && n->Height==height && n->Bold==bold && n->Italic==italic && n->Pixels==pixels && (n->Stretch==stretch || std::isnan(n->Stretch)||std::isnan(stretch))){
  if(n->References==UINT32_MAX)throw std::overflow_error("Font reference count exceeded");++n->References;return n->Font;}
 auto* font=static_cast<Raster_Font*>(foundation::Allocate(sizeof(Raster_Font)));Construct_Raster_Font(font);
 auto cleanup=[](Raster_Font* f){Destroy_Raster_Font(f);foundation::Deallocate_Sized(f,sizeof(Raster_Font));};
 std::unique_ptr<Raster_Font,decltype(cleanup)> pending(font,cleanup);
 if(!Load_Windows_Font(font,localization::Current_As<int>(),name,height,bold,italic,pixels,stretch))return nullptr;
 auto* n=static_cast<Font_Cache_Node*>(foundation::Allocate(sizeof(Font_Cache_Node)));
 try{Copy_Name(n->Name,text);}catch(...){foundation::Deallocate_Sized(n,sizeof(Font_Cache_Node));throw;}
 n->Font=font;n->Height=height;n->References=1;n->Stretch=stretch;n->Pixels=pixels;n->Bold=bold;n->Italic=italic;
 n->Next=m.Head;n->Previous=m.Head->Previous;m.Head->Previous->Next=n;m.Head->Previous=n;++m.Count;pending.release();return font;
}
bool Release_Font(void* raw,void* font){
 if(!font)return false;auto& m=Cast(raw);
 if(!m.Enabled){Destroy_Raster_Font(font);foundation::Deallocate_Sized(font,sizeof(Raster_Font));return false;}
 for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)if(n->Font==font){
  if(n->References>1){--n->References;return true;}
  n->Previous->Next=n->Next;n->Next->Previous=n->Previous;--m.Count;Destroy_Node(n);return true;}
 return false;
}
bool Reload_Fonts(void* raw,int category){
 if(category<0 || category>=14)throw std::out_of_range("Font language category");
 auto& m=Cast(raw);
 // Preserve the two-pass reset: all glyph/raster buffers go before any load.
 for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)Release_Raster_Font(n->Font);
 for(auto* n=m.Head->Next;n!=m.Head;n=n->Next)Load_Windows_Font(n->Font,category,&n->Name,n->Height,n->Bold,n->Italic,n->Pixels,n->Stretch);
 return true;
}
std::intptr_t Add_Memory_Font(void* raw,void* bytes,std::uint32_t length,void* reserved,std::uint32_t* count,const char* name){
 HANDLE handle=AddFontMemResourceEx(bytes,length,reserved,reinterpret_cast<DWORD*>(count));if(!handle)return 0;
 try{Insert_Font(raw,name,nullptr);}catch(...){RemoveFontMemResourceEx(handle);throw;}
 return reinterpret_cast<std::intptr_t>(handle);
}
}
namespace leaf {
bool Initialize_Font_Manager_WT(void* p){return engine::text::Initialize_Font_Manager(p);}
std::uint32_t Contains_Uppercase_Name_US(void* p,const char* name){return engine::text::Contains_Font(p,name);}
void Insert_Named_Configuration_XQ(void* p,const char* name,const void* metrics){engine::text::Insert_Font(p,name,metrics);}
std::uint32_t Insert_Configuration_Unless_Excluded_XW(void* font,const void* metrics){engine::text::Insert_Font(engine::text::Font_Manager(),reinterpret_cast<const char*>(reinterpret_cast<ENUMLOGFONTEXA*>(font)->elfFullName),metrics);return 1;}
void* Find_Or_Load_Font_VS(void* p,const void* name,std::int32_t height,std::uint8_t bold,std::uint8_t italic,std::uint8_t pixels,float stretch){return engine::text::Acquire_Font(p,name,height,bold,italic,pixels,stretch);}
bool Release_Cached_Raster_QJ(void* p,void* font){return engine::text::Release_Font(p,font);}
bool Dispatch_Object_Records(void* p,std::uint32_t category){return engine::text::Reload_Fonts(p,static_cast<int>(category));}
std::int32_t Initialize_Font_Registry_KI(){engine::text::Font_Manager();return 0;}
void Destroy_Name_Registry_ADB(){engine::text::Shutdown_Font_Manager(engine::text::Font_Manager());engine::text::Clear_Font_Catalog(engine::text::Font_Manager());}
}
REIMPL_REPLACE(0x140261280,leaf::Initialize_Font_Manager_WT);
REIMPL_REPLACE(0x1402610e0,leaf::Contains_Uppercase_Name_US);
REIMPL_REPLACE(0x140260a00,leaf::Insert_Named_Configuration_XQ);
REIMPL_REPLACE(0x140260fe0,leaf::Insert_Configuration_Unless_Excluded_XW);
REIMPL_REPLACE(0x140260cc0,leaf::Find_Or_Load_Font_VS);
REIMPL_REPLACE(0x140260f10,leaf::Release_Cached_Raster_QJ);
REIMPL_REPLACE(0x1402611c0,leaf::Dispatch_Object_Records);
REIMPL_REPLACE(0x140015950,leaf::Initialize_Font_Registry_KI);
REIMPL_REPLACE(0x1407ee5b0,leaf::Destroy_Name_Registry_ADB);
