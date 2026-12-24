#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/io/file_class.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
namespace {
// Original header type name unknown; the native signature is the RGMH fourcc.
struct MapHeaderCW {std::uint32_t Signature;std::uint8_t Gap4[0x10];std::uint32_t SkipBytes;std::uint8_t Rest[0x2010];};
static_assert(sizeof(MapHeaderCW)==0x2028 && offsetof(MapHeaderCW,SkipBytes)==0x14);
struct GroupObjectCW {std::uint8_t Gap0[0x348];std::uint8_t GroupState;};
struct GroupOwnerCW {std::uint8_t Gap0[0x2b0];GroupObjectCW* Group;std::uint8_t Gap2B8[0x7c];std::uint8_t State334;};
static_assert(offsetof(GroupOwnerCW,State334)==0x334);
static_assert(offsetof(GroupOwnerCW,Group)==0x2b0 && offsetof(GroupObjectCW,GroupState)==0x348);
}
namespace leaf {
void Skip_Optional_Map_Header_CW(void*,void* file) {
    auto* stream=static_cast<FileClass*>(file);MapHeaderCW header;
    const auto position=stream->Tell();
    if(stream->Read(&header.Signature,4)==4 && header.Signature==0x484d4752) {
        stream->Seek(position,FILE_SEEK_SET);
        // Enumeration can visit a truncated save before the full load preflight.
        if(stream->Read(&header,sizeof(header))!=sizeof(header))return;
        if(header.SkipBytes)stream->Seek(header.SkipBytes,FILE_SEEK_CUR);
    }else stream->Seek(position,FILE_SEEK_SET);
}
REIMPL_REPLACE(0x1400579a0,Skip_Optional_Map_Header_CW);
void Set_Group_Movement_State_CW(void*,void* object) {
    if(!object)return;
    auto* group=static_cast<GroupOwnerCW*>(object)->Group;
    if(!group || group->GroupState==255) {game::Set_Object_GUI_State(static_cast<GameObjectClass*>(object),3);return;}
    auto* component=reinterpret_cast<GameObjectClass*>(group)->Get_Interface(0x16);
    const auto count=collision::Interface_Member_Count(component);
    for(std::int32_t index=0;index<count;++index) {
        auto* member=collision::Interface_Member_At(component,index);
        if(member)game::Set_Object_GUI_State(static_cast<GameObjectClass*>(member),3);
    }
}
REIMPL_REPLACE(0x140044fe0,Set_Group_Movement_State_CW);
// Original name unknown. The single-object path deliberately passes even a
// null render interface to the original setter; group members are checked.
void Set_Group_Hover_Opacity_CW(void*,void* object,float opacity) {
    auto* owner=static_cast<GroupOwnerCW*>(object);
    if(owner->State334==255)return;
    auto* group=owner->Group;
    if(!group || group->GroupState==255) {
        auto* render=static_cast<GameObjectClass*>(object)->Get_Interface(2);
        leaf::Set_Value_48_And_Mirror_44_If_One(render,opacity);
        return;
    }
    auto* component=reinterpret_cast<GameObjectClass*>(group)->Get_Interface(0x16);
    const auto count=collision::Interface_Member_Count(component);
    for(std::int32_t index=0;index<count;++index) {
        auto* member=static_cast<GameObjectClass*>(collision::Interface_Member_At(component,index));
        // Native dereferences every member before testing its render interface.
        auto* render=member->Get_Interface(2);
        if(render)leaf::Set_Value_48_And_Mirror_44_If_One(render,opacity);
    }
}
REIMPL_REPLACE(0x140044f00,Set_Group_Hover_Opacity_CW);
}
