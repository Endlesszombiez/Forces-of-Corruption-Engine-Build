#include "game/render/effect_cache.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/effect_state_manager.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/allocator.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "core/hook.hpp"
#include <vector>
#include <memory>
#include <stdexcept>
#include <cstring>
namespace engine::graphics {
namespace {
std::uint8_t ready=0;
struct Search_Paths {std::vector<std::string,foundation::Allocator<std::string>> Values;};
Search_Paths& Paths(){static Search_Paths paths;return paths;}
template<class F> F Slot(void* object,unsigned index){return reinterpret_cast<F>((*static_cast<void***>(object))[index]);}
alD3dEffect* Owner(MultiLinkedListNode* node) noexcept {return node->Reserved18?reinterpret_cast<alD3dEffect*>(static_cast<std::byte*>(node->Reserved18)-0x10):nullptr;}
// Snapshot construction must release references already acquired if growth fails.
struct Retained_Snapshot {
    std::vector<alD3dEffect*,foundation::Allocator<alD3dEffect*>> Values;
    ~Retained_Snapshot(){for(auto* object:Values)object->Release();}
    void Capture(){auto& list=Effect_Cache_Registry();Values.reserve(list.Count);for(auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext){auto* object=Owner(node);Values.push_back(object);object->AddRef();}}
};
HRESULT Attach_Manager(alD3dEffect* effect,void* manager){return Slot<HRESULT(*)(void*,void*)>(effect->Effect,71)(effect->Effect,manager);}
void Keep_Failure(HRESULT& result,HRESULT next){if(SUCCEEDED(result)&&FAILED(next))result=next;}
HRESULT Reload(bool force,bool check_stamp,alD3dEffect* skip,alD3dEffect* context,const Effect_Load_Options& options) noexcept {
    HRESULT result=S_OK;
    try {Retained_Snapshot snapshot;snapshot.Capture();
        for(auto* object:snapshot.Values){
            if(context){unsigned passes=0;auto status=Begin_Effect_Rendering(context,nullptr,nullptr,&passes);Keep_Failure(result,status);if(SUCCEEDED(status)){if(passes){Keep_Failure(result,Begin_Effect_Pass(context,0));Keep_Failure(result,End_Effect_Pass(context));}Keep_Failure(result,End_Effect_Rendering(context));}}
            if(object==skip)continue;
            std::uintptr_t stamp=reinterpret_cast<std::uintptr_t>(object->File_Context);
            if(check_stamp){FileClass file(object->Filename.c_str());if(!file.Open(FILE_ACCESS_READ,false))continue;stamp=file.Get_Date_Time();if(!file.Close()){Keep_Failure(result,E_FAIL);continue;}if(!force&&stamp==reinterpret_cast<std::uintptr_t>(object->File_Context))continue;}
            std::string message="Reloading shader: ";message+=object->Filename.c_str();message+="\r\n";OutputDebugStringA(message.c_str());
            const auto status=Load_Effect_File(object,object->Name.c_str(),object->Filename.c_str(),reinterpret_cast<void*>(stamp),options);Keep_Failure(result,status);
            if(SUCCEEDED(status))Keep_Failure(result,Attach_Manager(object,Effect_Manager()));
        }
    }catch(const std::bad_alloc&){Keep_Failure(result,E_OUTOFMEMORY);}catch(...){Keep_Failure(result,E_FAIL);}
    Update_Effect_Cache_Ready();return result;
}
}
Particle_Reference_List& Effect_Cache_Registry() noexcept {static Particle_Reference_List list;return list;}
bool Cache_Effect(alD3dEffect* effect){if(!effect)throw std::invalid_argument("Null effect");if(!leaf::Prepend_Intrusive_Membership_BS(&Effect_Cache_Registry(),static_cast<MultiLinkedListMember*>(effect),1))return false;effect->AddRef();Update_Effect_Cache_Ready();return true;}
void Clear_Effect_Cache(){Effect_Cache_Registry().Clear();Update_Effect_Cache_Ready();}
std::uint8_t Effect_Cache_Ready() noexcept{return ready;}
void Update_Effect_Cache_Ready() noexcept {bool any=false,all=true;auto& list=Effect_Cache_Registry();for(auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext){auto* effect=Owner(node);if(effect->Processing==5||effect->Processing==6){any=true;all=all&&effect->Technique!=nullptr;}}ready=static_cast<std::uint8_t>(any&&all);}
std::string Effect_Cache_Key(const char* name){if(!name)throw std::invalid_argument("Null effect name");std::string key(name);if(key.size()>259)key.resize(259);for(auto i=key.size();i>0;--i){const char c=key[i-1];if(c=='.')key.resize(i-1);else if(c=='/'||c=='\\')break;}for(auto& c:key)if(c>='a'&&c<='z')c=static_cast<char>(c-'a'+'A');return key;}
alD3dEffect* Find_Cached_Effect(const char* name){const auto key=Effect_Cache_Key(name);auto& list=Effect_Cache_Registry();for(auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext){auto* effect=Owner(node);if(std::strcmp(effect->Name_Text(),key.c_str())==0)return effect;}return nullptr;}
void Add_Effect_Search_Path(const char* prefix){if(!prefix)throw std::invalid_argument("Null shader search path");Paths().Values.emplace_back(prefix);}
void Clear_Effect_Search_Paths() noexcept {std::vector<std::string,foundation::Allocator<std::string>>{}.swap(Paths().Values);}
std::size_t Effect_Search_Path_Count() noexcept{return Paths().Values.size();}
const std::string& Effect_Search_Path(std::size_t index){return Paths().Values.at(index);}
HRESULT Load_Cached_Effect_File(const char* name,const char* extension,const Effect_Load_Options& options,alD3dEffect** output) noexcept {
    if(!output)return E_POINTER;*output=nullptr;if(!name||!extension)return E_POINTER;
    engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetShader);
    HRESULT result=S_OK;
    try {std::string suffix=name;suffix+=extension;std::string candidate=suffix;FileClass file(candidate);bool opened=file.Open(FILE_ACCESS_READ,false);
        if(!opened)for(const auto& prefix:Paths().Values){candidate=prefix+suffix;if(file.Open_Name(candidate.c_str(),FILE_ACCESS_READ,false,false)){opened=true;break;}}
        if(!opened)result=HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
        else {const auto stamp=file.Get_Date_Time();if(!file.Close())result=E_FAIL;
            else {result=Initialize_Effect_Pool();if(SUCCEEDED(result))result=Initialize_Effect_State_Manager();if(SUCCEEDED(result)){
                std::unique_ptr<alD3dEffect> object(new alD3dEffect);
                result=Load_Effect_File(object.get(),name,candidate.c_str(),reinterpret_cast<void*>(static_cast<std::uintptr_t>(stamp)),options);
                if(SUCCEEDED(result))result=Attach_Manager(object.get(),Effect_Manager());
                if(SUCCEEDED(result)){Cache_Effect(object.get());*output=object.release();}
            }}
        }
    }catch(const std::bad_alloc&){result=E_OUTOFMEMORY;}catch(...){result=E_FAIL;}
    Update_Effect_Cache_Ready();return result;
}
HRESULT Reload_Cached_Effect_Files(bool force,alD3dEffect* skip,const Effect_Load_Options& options) noexcept{return Reload(force,true,skip,nullptr,options);}
HRESULT Reload_All_Cached_Effects(alD3dEffect* skip,alD3dEffect* context,const Effect_Load_Options& options) noexcept{return Reload(true,false,skip,context,options);}
HRESULT Set_Cached_Effect_State_Manager(void* manager) noexcept {HRESULT result=S_OK;auto& list=Effect_Cache_Registry();for(auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext)Keep_Failure(result,Attach_Manager(Owner(node),manager));return result;}
}
namespace leaf {
void Destroy_Static_Reference_List_ADE(){engine::graphics::Clear_Effect_Cache();}
void Update_Flag_From_Node_List(){engine::graphics::Update_Effect_Cache_Ready();}
std::int32_t Set_Effect_State_Manager_NM(void* manager){return engine::graphics::Set_Cached_Effect_State_Manager(manager);}
void Add_Global_Text_TQ(const char* text){engine::graphics::Add_Effect_Search_Path(text);}
}
namespace {
void* Delete_Effect_Reference_List(void* self,std::uint32_t flags){static_cast<engine::graphics::Particle_Reference_List*>(self)->engine::graphics::Particle_Reference_List::~Particle_Reference_List();if(flags&1)foundation::Deallocate_Sized(self,0x48);return self;}
}
REIMPL_REPLACE(0x14018b090,leaf::Update_Flag_From_Node_List);
REIMPL_REPLACE(0x14018b010,leaf::Set_Effect_State_Manager_NM);
REIMPL_REPLACE(0x14018acb0,engine::graphics::Effect_Cache_Ready);
REIMPL_REPLACE(0x14018a3b0,leaf::Add_Global_Text_TQ);
REIMPL_REPLACE(0x14018a4c0,engine::graphics::Clear_Effect_Search_Paths);
REIMPL_REPLACE(0x1407eba40,engine::graphics::Clear_Effect_Search_Paths);
REIMPL_REPLACE(0x140189f20,Delete_Effect_Reference_List);

REIMPL_REPLACE(0x1407ebaf0,leaf::Destroy_Static_Reference_List_ADE);
