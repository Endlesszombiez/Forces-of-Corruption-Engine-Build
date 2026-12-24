#include "game/foundation/type_directory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
// Original descriptive names unknown. Exact original evidence: ORIGINAL_DISASM.txt.
#include "leaf_api_bx.hpp"
#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/crc32.hpp"
#include "game/foundation/type_name_scratch.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include <cstddef>
#include <cstring>
#include <map>
#include <list>
#include <new>
#include <vector>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
namespace leaf {
namespace {
struct GroupCollection { void* VTable; std::vector<void*> Groups; };
static_assert(offsetof(GroupCollection, Groups) == 8);
struct BehaviorName { std::string Name; std::uint8_t Reserved_20[0x10]; };
static_assert(sizeof(BehaviorName) == 0x30);
struct BehaviorNames { BehaviorName Names[77]; };
struct NamedBehavior { std::uint8_t Reserved_00[0x200]; std::string Name; };
static_assert(offsetof(NamedBehavior, Name) == 0x200);
struct NameRecords { std::uint8_t Reserved_00[0x40]; std::map<std::uint32_t,void*> ByName; };
static_assert(offsetof(NameRecords, ByName) == 0x40);
struct HeadingOwner { std::uint8_t Reserved_00[0x150]; float Heading; };
static_assert(offsetof(HeadingOwner, Heading) == 0x150);
struct Histogram { std::uint8_t Reserved_00[0x18]; std::vector<std::uint32_t> Values; };
static_assert(offsetof(Histogram, Values) == 0x18);
}
void* Find_Group_For_Object_BX(void* self, void* object) {
    if (!object) return nullptr;
    auto* owner = static_cast<GroupCollection*>(self);
    for (std::uint32_t i = 0; i < owner->Groups.size(); ++i) {
        void* group = owner->Groups[i];
        if (group && static_cast<bool>(leaf::Group_Contains_Object_CA(group, object))) return group;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140426140, Find_Group_For_Object_BX);
std::string* Construct_Behavior_Name_BX(void* self, std::string* output, std::int32_t index, void* type) {
    if (type) {
        const auto kind = collision::Type_Behavior_Index(type,index);
        if (kind <= 76) {
            auto* behavior = static_cast<NamedBehavior*>(Pointer_Vector_1ab0_At(type,index));
            const auto& name = behavior && !behavior->Name.empty() ? behavior->Name : static_cast<BehaviorNames*>(self)->Names[kind].Name;
            return new(output) std::string(name);
        }
    }
    return new(output) std::string();
}
REIMPL_REPLACE(0x14043eaf0, Construct_Behavior_Name_BX);
// 0x140407db0: direct uint32-key lookup in the same manager tree as name CRCs.
void* Find_Record_By_Id_BX(void* self, std::uint32_t id) {
    return foundation::Find_Type_Directory_Key(self,id);
}
REIMPL_REPLACE(0x140407db0, Find_Record_By_Id_BX);
namespace {
void* Lookup_Type_Name(void* directory, const char* name) {
    // The directory uses a CRC of the uppercased C string, excluding its terminator.
    std::string upper(name);
    // Retain the shared uppercase scratch for names that fit the recovered buffer.
    if (upper.size() < sizeof(foundation::Type_Name_Scratch))
        return foundation::Find_Type_Directory_Key(directory, Crc32_Of_Uppercase_Name(&upper));
    foundation::Uppercase(upper.data());
    return foundation::Find_Type_Directory_Key(directory,
        game::crc32_bytes(upper.data(), static_cast<std::uint32_t>(upper.size()), 0));
}
}
void* Find_Name_Record_BX(void* self, const char* name) {
    if (!name || !*name) return nullptr;
    return Lookup_Type_Name(self, name);
}
REIMPL_REPLACE(0x140407e00, Find_Name_Record_BX);
void* Find_Name_Record_String_BX(void* self, const std::string* name) {
    return Lookup_Type_Name(self, name->c_str());
}
REIMPL_REPLACE(0x140407c00, Find_Name_Record_String_BX);
void* Resolve_Object_Type_BX(void* self) {
    auto* object = static_cast<GameObjectClass*>(self);
    auto* fleet = object->Get_Interface(4);
    auto* transport = object->Get_Interface(5);
    auto* team = object->Get_Interface(22);
    void* result = nullptr;
    if (fleet) result = reinterpret_cast<void*>(tiny::Get_Qword_Through_Second<0xc0, 0x70>(fleet,object));
    else if (transport) result = gameobject::Transport_Definition(transport, object);
    else if (team) result = Owner_Ext110_Ptr_50_Or_Null(team);
    return result ? result : object->Type;
}
REIMPL_REPLACE(0x1404d3900, Resolve_Object_Type_BX);
void* Rotate_Offset_By_Heading_BX(void* self, void* destination, const void* source) {
    auto* output=static_cast<float*>(destination);
    const auto* input=static_cast<const float*>(source);
    output[0]=input[0]; output[1]=input[1]; output[2]=input[2];
    float angle=static_cast<HeadingOwner*>(self)->Heading;
    std::uint32_t bits; std::memcpy(&bits,&angle,sizeof(bits));
    float cosine=1.0f;
    if ((bits & 0x7f800000u)>0x1d000000u) cosine=foundation::Cosine(angle);
    if ((bits & 0x7f800000u)>0x1d000000u) angle=foundation::Sine(angle);
    const float y=angle*output[0]+cosine*output[1];
    const float x=cosine*output[0]-angle*output[1];
    output[1]=y; output[0]=x;
    return output;
}
REIMPL_REPLACE(0x140559350, Rotate_Offset_By_Heading_BX);
std::uint32_t Sum_Histogram_Range_BX(void* self, std::int32_t first, std::int32_t last) {
    auto& values=static_cast<Histogram*>(self)->Values;
    const auto count=static_cast<std::int32_t>(values.size());
    const auto maximum=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1u);
    if(last>maximum) last=maximum;
    if(count==0) return 0xffffffffu;
    // Original upper bound is exclusive even after clamping to size-1.
    std::uint32_t sum=0;
    for(std::int64_t i=first;i<last;++i) sum+=values[i];
    return sum;
}
REIMPL_REPLACE(0x140691250, Sum_Histogram_Range_BX);
}

namespace leaf {
namespace {
// Multiplayer options/configuration layouts are owned by game/config/multiplayer.hpp.
struct StringEntry { char* Text; std::uint64_t Value; };
static_assert(sizeof(StringEntry)==16);
struct StringEntryVector {
    void* VTable; StringEntry* Entries; std::int32_t Count;
    std::uint32_t Capacity:31; std::uint32_t Heap:1;
};
static_assert(offsetof(StringEntryVector,Count)==0x10);
static_assert(sizeof(StringEntryVector)==0x18);
}
// Multiplayer option entry and registration moved to game/config/multiplayer.cpp.
void* Assign_String_Entry_Vector_BX(void* self, const void* source) {
    return foundation::Assign_Name_Reference_Vector(self,source);
}
REIMPL_REPLACE(0x1404c4880, Assign_String_Entry_Vector_BX);
}

namespace leaf {
namespace {
struct ClampedFloatSum {
    std::uint8_t Reserved_00[0x18]; std::list<float> Values;
    float Lower, Upper; std::uint8_t HasLower, HasUpper;
};
static_assert(offsetof(ClampedFloatSum,Values)==0x18);
static_assert(offsetof(ClampedFloatSum,Lower)==0x28);
static_assert(offsetof(ClampedFloatSum,HasUpper)==0x31);
}
float Sum_Clamped_Float_List_BX(void* self) {
    auto* owner=static_cast<ClampedFloatSum*>(self);
    float sum=0;
    auto it=owner->Values.begin();
    if(it!=owner->Values.end()) {
        sum=*it++;
        for(;it!=owner->Values.end();++it) sum=sum+*it;
    }
    if(owner->HasLower==1 && owner->Lower>sum) sum=owner->Lower;
    // Unordered upper comparison follows the original jp path to Upper.
    if(owner->HasUpper==1 && !(owner->Upper>sum) && sum!=owner->Upper) return owner->Upper;
    return sum;
}
REIMPL_REPLACE(0x1404b40b0,Sum_Clamped_Float_List_BX);
}
