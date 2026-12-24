#include "game/render/lightning.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/render/renderable.hpp"
#include "game/leaf/leaf_aci/leaf_api_aci.hpp"
#include "game/leaf/leaf_ada/leaf_api_ada.hpp"
#include "game/leaf/leaf_adc/leaf_api_adc.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include <array>
#include <algorithm>
namespace {
struct Owner {
 engine::graphics::Lightning_Manager Value{};
 Owner(){game_stl::Construct_Empty(&Value.Filename);game_stl::Construct_Empty(&Value.Name);game_stl::Construct_Empty(&Value.Texture);for(auto& f:Value.Start_Color)f=1;for(auto& f:Value.End_Color)f=1;}
 void Clear() noexcept {
  if(Value.Head){leaf::Erase_Tree_Releasing_Values_VP(&Value.Head,&Value.Head,Value.Head->Parent);game_stl::Game_Delete(Value.Head,0x30);Value.Head=nullptr;Value.Count=0;}
  game_stl::Tidy(&Value.Texture);game_stl::Tidy(&Value.Name);game_stl::Tidy(&Value.Filename);Value.Timestamp=0;Value.Loaded=0;
 }
 ~Owner(){Clear();}
};
Owner& Storage(){static Owner value;return value;}
const char* Name(void* p){return reinterpret_cast<game_stl::String*>(static_cast<char*>(p)+0x168)->c_str();}
}
engine::graphics::Lightning_Manager& engine::graphics::Lightning_Templates(){
 auto& value=Storage().Value;if(!value.Head){auto* head=static_cast<Lightning_Node*>(game_stl::Game_New(0x30));head->Left=head->Parent=head->Right=head;head->Color=head->Nil=1;value.Head=head;value.Count=0;}return value;
}
void engine::graphics::Shutdown_Lightning_Templates() noexcept{Storage().Clear();}
void engine::graphics::Install_Lightning_Tables(void* p){
 static const auto table=[] {std::array<void*,18> t;std::copy_n(Base_Renderable_Table(),18,t.begin());
  t[2]=reinterpret_cast<void*>(&leaf::Lightning_Deleting_Destroy_ACJ);t[5]=reinterpret_cast<void*>(&leaf::Clone_Lightning_Effect_ACJ);t[6]=reinterpret_cast<void*>(&Name);
  t[7]=reinterpret_cast<void*>(&leaf::Update_Lightning_Effect_ACH);t[8]=reinterpret_cast<void*>(&leaf::Call_Children_Slot8_With_Arg);t[10]=reinterpret_cast<void*>(&leaf::Get_Corner_Center_Radius);
  t[13]=reinterpret_cast<void*>(&leaf::LightningEffect_Attach_ACL);t[14]=reinterpret_cast<void*>(&leaf::Clear_Flag_And_Forward_Release);return t;}();
 static void* member[]={reinterpret_cast<void*>(&leaf::Lightning_Destroy_From_Interface10_ACJ)};
 static void* cull[]={reinterpret_cast<void*>(&leaf::Lightning_Destroy_From_Interface20_ACJ),Base_Renderable_Cull_Table()[1]};
 *static_cast<void* const**>(p)=table.data();*reinterpret_cast<void***>(static_cast<char*>(p)+0x10)=member;*reinterpret_cast<void***>(static_cast<char*>(p)+0x20)=cull;
}

#include "game/core/debug.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
#include <string>
namespace engine::graphics {
namespace {
const Renderable_Type* Bolt_Type() noexcept {
    static const Renderable_Type type{0, Base_Renderable_Type()};
    return &type;
}

const char* Bolt_Name(void* object) noexcept {
    return static_cast<char*>(object) + 0x255;
}

template<std::size_t Offset>
void* Delete_Bolt(void* subobject, std::uint32_t flags) {
    void* object = static_cast<char*>(subobject) - Offset;
    leaf::Destroy_Lightning_ADA(object);
    if (flags & 1) game_stl::Game_Delete(object, 0x3b0);
    return object;
}

void* Task_Bolt(const Lightning_Task& task) {
    auto* owner = static_cast<Renderable*>(task.Base.Task);
    if (owner) {
        for (auto* type = owner->Runtime_Type(); type; type = type->Parent)
            if (type == Bolt_Type()) return owner;
    }
    return nullptr;
}

// alLightningBoltRenderTask slots 2 and 3 (1407e2020, 1407e2160).
void Submit_Bolt(Lightning_Task* task, void* camera) {
    auto* bolt = Task_Bolt(*task);
    if (bolt && task->Buffer != -1 && task->Indices != -1) {
        leaf::Submit_Default_Lightning_Buffers_ADE(bolt, reinterpret_cast<std::uintptr_t>(camera),
                                                   task->Buffer, 0, task->Indices);
        static const bool observed = [task] {
            if (engine::development::Background() && engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND") == "1") {
                std::fprintf(stderr, "Fork compound lightning: vertices=%u indices=%u\n",
                             static_cast<unsigned>(task->Base.Pending >> 32), task->Base.Status);
                std::fflush(stderr);
            }
            return true;
        }();
    }
}

void Fill_Bolt(Lightning_Task* task, void* camera, std::int32_t buffer,
               std::int32_t secondary, std::int32_t indices) {
    if (auto* bolt = Task_Bolt(*task)) {
        task->Buffer = buffer;
        task->Secondary = secondary;
        task->Indices = indices;
        leaf::Prepare_Cable_Buffers_ACI(static_cast<char*>(bolt) + sizeof(Renderable), camera);
    }
}
}

void Install_Lightning_Bolt_Tables(void* object) {
    static const auto table = [] {
        std::array<void*, 18> slots;
        std::copy_n(Base_Renderable_Table(), slots.size(), slots.begin());
        slots[2] = reinterpret_cast<void*>(&Delete_Bolt<0>);
        slots[4] = reinterpret_cast<void*>(&Bolt_Type);
        slots[5] = reinterpret_cast<void*>(&leaf::Clone_Lightning_Bolt_ADE);
        slots[6] = reinterpret_cast<void*>(&Bolt_Name);
        slots[7] = reinterpret_cast<void*>(&leaf::Rotate_Cable_Nodes_ADC);
        slots[8] = reinterpret_cast<void*>(&leaf::Queue_Lightning_Render_ADA);
        slots[9] = reinterpret_cast<void*>(&leaf::Draw_Lightning_Default_Texture_ADA);
        slots[10] = reinterpret_cast<void*>(&leaf::Get_Cable_Bounds_ADC);
        slots[13] = reinterpret_cast<void*>(&statics::Call_Other_Slot<27>);
        slots[14] = reinterpret_cast<void*>(&statics::Call_Other_Slot<28>);
        return slots;
    }();
    static void* member[] = {reinterpret_cast<void*>(&Delete_Bolt<0x10>)};
    static void* cull[] = {reinterpret_cast<void*>(&Delete_Bolt<0x20>), Base_Renderable_Cull_Table()[1]};
    *static_cast<void* const**>(object) = table.data();
    *reinterpret_cast<void***>(static_cast<char*>(object) + 0x10) = member;
    *reinterpret_cast<void***>(static_cast<char*>(object) + 0x20) = cull;
}

void Install_Lightning_Task_Table(Lightning_Task* task) noexcept {
    static void* table[] = {reinterpret_cast<void*>(&Delete_Render_Task_78),
        reinterpret_cast<void*>(&Render_Task_Identity), reinterpret_cast<void*>(&Submit_Bolt),
        reinterpret_cast<void*>(&Fill_Bolt)};
    task->Base.VTable = table;
    task->Buffer = task->Secondary = task->Indices = -1;
}
}

namespace engine::graphics {
namespace {
int parse_depth=0;
void Upper_Parsed(std::string& value){if(value.size()<0x400){foundation::Uppercase(value.data());value.resize(std::strlen(value.c_str()));}}
}
int Lightning_Parse_Depth() noexcept{return parse_depth;}
void Parse_Lightning_Template(void* self,void* cursor){
 if(!cursor)return;auto& target=*static_cast<Lightning_Manager*>(self);auto& doc=*static_cast<engine_xml::Document*>(cursor);
 const auto depth=parse_depth;auto* selected=doc.Selected;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;~Restore(){Doc.Selected=Selected;parse_depth=Depth;}}restore{doc,selected,depth};
 if(!parse_depth){std::string name;leaf::Lookup_Text_Attribute_BP(cursor,"name",&name);Upper_Parsed(name);leaf::Assign_String_TA(&target.Name,name.data(),name.size());}
 for(;;){
  std::string key,value;engine_xml::Name(cursor,&key);engine_xml::Text(cursor,&value);Upper_Parsed(key);Upper_Parsed(value);
  if(!value.empty()){
   if(value=="TBD")Debug_Printf("Warning: LightningTypeManagerClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a337f0,0x20,19>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false)))Debug_Printf("Warning: LightningTypeManagerClass::Parse_Database_Entry() - unprocessed entry %s in object %s.\n",key.c_str(),target.Name.c_str());
  }
  if(engine_xml::Has_Children(cursor)){auto child=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(child)>=0&&child!=1){++parse_depth;Parse_Lightning_Template(self,cursor);engine_xml::Leave(cursor);--parse_depth;}}
  if(parse_depth<=0||engine_xml::Next(cursor)!=0)return;
 }
}
bool Load_Lightning_Templates(Lightning_Manager& target,const game_stl::String& filename,std::uint8_t reload){
 if(&filename!=&target.Filename)leaf::Assign_String_TA(&target.Filename,filename.c_str(),filename.Size);
 const std::string path=target.Filename.c_str();
 if(reload){bool changed=false;FileClass file(path);if(file.FileClass::Open(0,false)){const auto timestamp=file.FileClass::Get_Date_Time();if(timestamp>target.Timestamp){target.Timestamp=timestamp;changed=true;}file.FileClass::Close();}if(!changed){target.Loaded=1;return true;}}
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0)return false;
 do{
  leaf::Reset_Lightning_Default_Params(&target);std::string name;leaf::Lookup_Text_Attribute_BP(&doc.Value,"name",&name);foundation::Uppercase(name.data());leaf::Assign_String_TA(&target.Name,name.c_str(),std::strlen(name.c_str()));
  // Original reload parses fresh settings but does not rebuild prototypes.
  if(reload)leaf::Reset_Lightning_Default_Params(&target);
  Parse_Lightning_Template(&target,&doc.Value);
  if(!reload)leaf::Create_Lightning_Prototype_TO(&target);
 }while(engine_xml::Next(&doc.Value)==0);
 target.Loaded=1;return true;
}
}
