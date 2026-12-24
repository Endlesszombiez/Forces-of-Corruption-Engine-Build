#include "game/render/model_access.hpp"
#include "game/render/renderable.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
namespace {
struct Part {std::int32_t Key;std::uint32_t Padding;std::uint64_t Value;};
struct Names {unsigned char Prefix[0x30];std::int16_t* Ids;};
struct Name_Table {Names* Arrays;std::int32_t Count;};
struct Hierarchy {unsigned char Prefix[0xe8];Name_Table* Table;Part* First;Part* Last;};
struct Model_Owner {unsigned char Prefix[0xb0];void* Model;unsigned char GapB8[0x238];std::uint32_t Id;};
static_assert(offsetof(Hierarchy,First)==0xf0 && offsetof(Model_Owner,Id)==0x2f0);
}
namespace engine::graphics {
std::int64_t Hierarchy_Part_Count(void* self){auto* p=static_cast<Hierarchy*>(self);return p->First?p->Last-p->First:0;}
std::int32_t Hierarchy_Part_Key(void* self,std::int32_t i){auto* p=static_cast<Hierarchy*>(self);const auto n=static_cast<std::int32_t>(Hierarchy_Part_Count(self));return i<0||i>=n?0:p->First[i].Key;}
std::uint64_t Hierarchy_Part_By_Name_Id(void* self,std::int32_t index){
    if(index==0)return 0;auto* p=static_cast<Hierarchy*>(self);const auto n=static_cast<std::int32_t>(Hierarchy_Part_Count(self));
    for(std::int32_t i=0;i<n;++i)if(p->First[i].Key==static_cast<std::int32_t>(p->Table->Arrays->Ids[index]))return p->First[i].Value;return 0;
}
std::int32_t Geometry_Vertex_Count(const void* p){return p?*reinterpret_cast<const std::int32_t*>(static_cast<const unsigned char*>(p)+0x20):0;}
std::uint32_t Resolve_Hierarchy_Part_Id(void* self,void* hierarchy,void** out){
    auto* s=static_cast<Model_Owner*>(self);
    if(!s->Id){const auto count=Hierarchy_Part_Count(hierarchy);for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i)if(leaf::Pair16_Value_At(hierarchy,i)==self)s->Id=static_cast<std::uint32_t>(Hierarchy_Part_Key(hierarchy,i));}
    if(out)*out=reinterpret_cast<void*>(Hierarchy_Part_By_Name_Id(hierarchy,static_cast<std::int32_t>(s->Id)));return s->Id;
}
}
REIMPL_REPLACE(0x14012d6d0,engine::graphics::Hierarchy_Part_Count);
REIMPL_REPLACE(0x14012d730,engine::graphics::Hierarchy_Part_Key);
REIMPL_REPLACE(0x14012db30,engine::graphics::Hierarchy_Part_By_Name_Id);
REIMPL_REPLACE(0x14013e860,engine::graphics::Geometry_Vertex_Count);
namespace leaf {
std::uint32_t Resolve_Model_Id_OU(void* self,void** out){
    auto* s=static_cast<Model_Owner*>(self);if(out)*out=nullptr;if(s->Id&&!out)return s->Id;
    auto* model=s->Model;if(!model)return s->Id;auto* typed=static_cast<game::RenderTypeObject*>(model);auto* node=typed->VTable->Get_Type(typed);
    while(node&&node!=engine::graphics::Hierarchy_Type<game::RenderTypeDescriptor>())node=node->Parent;
    if(!node)return s->Id;return engine::graphics::Resolve_Hierarchy_Part_Id(self,model,out);
}
REIMPL_REPLACE(0x14013c870,leaf::Resolve_Model_Id_OU);
std::int32_t Get_Texture_Field_SE(void* self){
    auto** geometry=*reinterpret_cast<void***>(static_cast<unsigned char*>(self)+0xf0);return engine::graphics::Geometry_Vertex_Count(*geometry);
}
REIMPL_REPLACE(0x14014d2e0,leaf::Get_Texture_Field_SE);
}

namespace {void* Hierarchy_Type_Entry(){return engine::graphics::Hierarchy_Type_Identity();}}
REIMPL_REPLACE(0x14012ef90,Hierarchy_Type_Entry);
