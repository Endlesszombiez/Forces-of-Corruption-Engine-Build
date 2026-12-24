#include "game/render/line_sub.hpp"
#include "game/config/localized_menu_name.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/ability/manager_runtime.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/simulation/random_state.hpp"
#include "game/config/damage.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/shader_quality.hpp"
#include "game/text/raster_font.hpp"
// Ready-retry leaf_lu. Original names unknown except RTTI class names.
#include "core/hook.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/events/event.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
float* Float4_Set_One(float* out); // 0x1401f92f0
float* Float4_Set(float* out,float x,float y,float z,float w); // 0x1401f9340
namespace {
#define LU_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// DrawPrimitiveClass (RTTI 0x140859b80): constructors identify color,
// shape kind, rectangle, intensity, dirty flag and render-list owner.
struct DrawPrimitive {
    void* Vtable; float Color[4]; std::uint32_t Kind;
    float Left,Top,Right,Bottom,Intensity;
    std::uint8_t Dirty,Pad31[7]; void* Owner;
};
LU_FIELD(DrawPrimitive,Vtable,0); LU_FIELD(DrawPrimitive,Color,8);
LU_FIELD(DrawPrimitive,Kind,0x18); LU_FIELD(DrawPrimitive,Left,0x1c);
LU_FIELD(DrawPrimitive,Top,0x20); LU_FIELD(DrawPrimitive,Right,0x24);
LU_FIELD(DrawPrimitive,Bottom,0x28); LU_FIELD(DrawPrimitive,Intensity,0x2c);
LU_FIELD(DrawPrimitive,Dirty,0x30); LU_FIELD(DrawPrimitive,Owner,0x38);
// Raster-owner destructor: vector +0x50, string +0x68.
struct RasterOwner {
    std::uint8_t Pad00[0x50]; foundation::AnyDynamicVector Items; game_stl::String Name;
};
LU_FIELD(RasterOwner,Items,0x50); LU_FIELD(RasterOwner,Name,0x68);
// Light state stride 0x66 dwords, yaw +0xa8, pitch +0xb4.
struct LightState {
    std::uint8_t Pad00[0xa8]; float Yaw[3],Pitch[3]; std::uint8_t Padc0[0xd8];
};
LU_FIELD(LightState,Yaw,0xa8); LU_FIELD(LightState,Pitch,0xb4);
static_assert(sizeof(LightState)==0x198);
struct LightOwner {
    std::uint8_t Pad00[0x90]; LightState* States; std::uint8_t Pad98[8]; std::int32_t ActiveState;
};
LU_FIELD(LightOwner,States,0x90); LU_FIELD(LightOwner,ActiveState,0xa0);
// MSVC list nodes: link pair followed by payload and a key record at +0x20.
struct KeyNode {
    KeyNode *Next,*Previous; std::uint8_t Unknown10[0x10],Key[0x20];
};
LU_FIELD(KeyNode,Next,0); LU_FIELD(KeyNode,Previous,8); LU_FIELD(KeyNode,Key,0x20);
static_assert(sizeof(KeyNode)==0x40);
struct KeyList { KeyNode* Head; std::uint64_t Size; };
LU_FIELD(KeyList,Head,0); LU_FIELD(KeyList,Size,8);
// Selection record constructor/destructor 0x14029a070 / 0x14029aa30.
struct SelectionRecord {
    std::uint32_t ObjectId,IndexA,IndexB; std::uint8_t Pad0c[4];
    DynamicVectorClass<std::int32_t> Indices;
    std::uint32_t OtherId; std::uint8_t Pad2c[4]; game_stl::String Name; std::uint8_t Flag;
};
LU_FIELD(SelectionRecord,ObjectId,0); LU_FIELD(SelectionRecord,IndexA,4);
LU_FIELD(SelectionRecord,IndexB,8); LU_FIELD(SelectionRecord,Indices,0x10);
LU_FIELD(SelectionRecord,OtherId,0x28); LU_FIELD(SelectionRecord,Name,0x30);
LU_FIELD(SelectionRecord,Flag,0x50);
// GameObjectType string table: eleven 0x20-byte MSVC strings at +0x11cc8.
struct TypeStringOwner { std::uint8_t Pad00[0x11cc8]; game_stl::String Names[11]; };
LU_FIELD(TypeStringOwner,Names,0x11cc8);
struct ByteVector { std::uint8_t *First,*Last,*End; };
LU_FIELD(ByteVector,First,0); LU_FIELD(ByteVector,Last,8); LU_FIELD(ByteVector,End,0x10);
// 0x1402c90f0 clears live ranges but retains all container storage.
struct TypeCollections {
    std::uint8_t Pad00[0x1660]; ByteVector NamesA,NamesB,Records;
    std::uint32_t CountA; std::uint8_t Pad16ac[4]; ByteVector ObjectsA;
    std::uint32_t CountB; std::uint8_t Pad16cc[4]; ByteVector ObjectsB;
    std::uint8_t Lookup[0x10000];
};
LU_FIELD(TypeCollections,NamesA,0x1660); LU_FIELD(TypeCollections,NamesB,0x1678);
LU_FIELD(TypeCollections,Records,0x1690); LU_FIELD(TypeCollections,CountA,0x16a8);
LU_FIELD(TypeCollections,ObjectsA,0x16b0); LU_FIELD(TypeCollections,CountB,0x16c8);
LU_FIELD(TypeCollections,ObjectsB,0x16d0); LU_FIELD(TypeCollections,Lookup,0x16e8);
// 0x1402db920 destroys Color, wide text and narrow name, in that order.
struct NamedRecord {
    std::uint8_t Pad00[0x10]; game_stl::String Name; game_stl::WString Text;
    std::uint8_t Pad50[0x10]; float Color[4];
};
LU_FIELD(NamedRecord,Name,0x10); LU_FIELD(NamedRecord,Text,0x30); LU_FIELD(NamedRecord,Color,0x60);
// MSVC tree header; right subtree's minimum is the erase successor.
struct TreeNode { TreeNode *Left,*Parent,*Right; std::uint8_t Color,IsNil; };
LU_FIELD(TreeNode,Left,0); LU_FIELD(TreeNode,Parent,8);
LU_FIELD(TreeNode,Right,0x10); LU_FIELD(TreeNode,IsNil,0x19);
struct StringRecord { std::uint32_t Kind; std::uint8_t Pad04[4]; game_stl::String Text; };
LU_FIELD(StringRecord,Kind,0); LU_FIELD(StringRecord,Text,8);
static_assert(sizeof(StringRecord)==0x28);
// Object type fields read by 0x14035cf20: adjustment toggle, group, amount.
struct ObjectType {
    std::uint8_t Pad00[0x76],Adjust,Pad77[0x1de4-0x77]; std::int32_t Group;
    std::uint8_t Pad1de8[0x1f94-0x1de8]; float Adjustment;
};
LU_FIELD(ObjectType,Adjust,0x76); LU_FIELD(ObjectType,Group,0x1de4);
LU_FIELD(ObjectType,Adjustment,0x1f94);
struct Object {
    std::uint8_t Pad00[0x58]; std::int32_t OwnerIndex; std::uint8_t Pad5c[0x298-0x5c];
    ObjectType* Type; std::uint8_t Pad2a0[0x361-0x2a0],Flag361,Pad362[7],Flag369,Pad36a,Flag36b;
};
LU_FIELD(Object,OwnerIndex,0x58); LU_FIELD(Object,Type,0x298);
LU_FIELD(Object,Flag361,0x361); LU_FIELD(Object,Flag369,0x369); LU_FIELD(Object,Flag36b,0x36b);
struct GroupOwner {
    std::uint8_t Pad00[0x14]; float Value; std::uint8_t Pad18[0x1e0-0x18];
    DynamicVectorClass<Object*>* Groups; std::int32_t Count;
};
LU_FIELD(GroupOwner,Value,0x14); LU_FIELD(GroupOwner,Groups,0x1e0); LU_FIELD(GroupOwner,Count,0x1e8);
struct ObjectList { std::uint8_t Pad00[0x68]; std::int32_t Count; };
LU_FIELD(ObjectList,Count,0x68);
struct ObjectListOwner { std::uint8_t Pad00[0x18]; ObjectList* Objects; };
LU_FIELD(ObjectListOwner,Objects,0x18);
// SpecialAbilityManagerClass (RTTI 0x140865c20), constructor fields.
struct AbilityManager {
    void* Vtable; std::uint64_t State08,State10,State18;
    std::uint8_t Enabled,Pad21[7]; std::uint64_t State28,State30,State38;
};
LU_FIELD(AbilityManager,Vtable,0); LU_FIELD(AbilityManager,State08,8);
LU_FIELD(AbilityManager,State10,0x10); LU_FIELD(AbilityManager,State18,0x18);
LU_FIELD(AbilityManager,Enabled,0x20); LU_FIELD(AbilityManager,State28,0x28);
LU_FIELD(AbilityManager,State30,0x30); LU_FIELD(AbilityManager,State38,0x38);
struct ScalePair { std::uint8_t Pad00[8]; float X,Y; };
LU_FIELD(ScalePair,X,8); LU_FIELD(ScalePair,Y,0xc);
struct WordPair { std::uint8_t Pad00[0x18]; std::uint16_t X,Y; };
LU_FIELD(WordPair,X,0x18); LU_FIELD(WordPair,Y,0x1a);
struct FloatPair { float X,Y; };
LU_FIELD(FloatPair,X,0); LU_FIELD(FloatPair,Y,4);
// 0x188-byte vector element. Constructor deliberately leaves the gaps alone.
struct StateRecord {
    std::uint64_t State00,State08,State10,State18,State20,State28,State30;
    std::uint8_t Pad38[0x10]; std::uint64_t State48,State50,State58;
    std::uint8_t Pad60[0x28]; std::uint64_t State88,State90;
    std::uint8_t Pad98[0x48]; std::uint64_t StatesE0[13],State148,State150;
    std::uint8_t Pad158[0x28]; std::uint16_t Flags; std::uint8_t Pad182[6];
};
static_assert(sizeof(StateRecord)==0x188);
LU_FIELD(StateRecord,State00,0); LU_FIELD(StateRecord,State08,8);
LU_FIELD(StateRecord,State10,0x10); LU_FIELD(StateRecord,State18,0x18);
LU_FIELD(StateRecord,State20,0x20); LU_FIELD(StateRecord,State28,0x28);
LU_FIELD(StateRecord,State30,0x30); LU_FIELD(StateRecord,State48,0x48);
LU_FIELD(StateRecord,State50,0x50); LU_FIELD(StateRecord,State58,0x58);
LU_FIELD(StateRecord,State88,0x88); LU_FIELD(StateRecord,State90,0x90);
LU_FIELD(StateRecord,StatesE0,0xe0); LU_FIELD(StateRecord,State148,0x148);
LU_FIELD(StateRecord,State150,0x150); LU_FIELD(StateRecord,Flags,0x180);
// FormationClass (RTTI 0x140869830); embedded path owner starts at +0x10.
struct Formation {
    void* Vtable; std::uint64_t State08; std::uint8_t Paths[0x1d8-0x10];
    std::uint32_t NextFrame,PreviousFrame; std::uint8_t Pad1e0[0x258-0x1e0];
    void* Self; std::uint8_t Pad260[0x288-0x260]; std::uint32_t State288;
};
LU_FIELD(Formation,Vtable,0); LU_FIELD(Formation,State08,8); LU_FIELD(Formation,Paths,0x10);
LU_FIELD(Formation,NextFrame,0x1d8); LU_FIELD(Formation,PreviousFrame,0x1dc);
LU_FIELD(Formation,Self,0x258); LU_FIELD(Formation,State288,0x288);
// WaypointLineSubClass (three RTTI vtables): constructor's packed transform
// data, Color at +0x110 and geometry-storage state at +0x120 onward.
struct WaypointLine {
    void* Vtable; std::uint8_t Pad08[8]; void* LinksVtable;
    std::uint8_t Pad18[8]; void* CullVtable; std::uint8_t Pad28[0xc8-0x28];
    std::uint64_t ZeroC8,ZeroD0,ZeroD8; float OneE0; std::uint32_t ZeroE4;
    std::uint64_t ZeroE8; std::uint32_t ZeroF0; float OneF4;
    std::uint32_t ZeroF8,ZeroFc,Zero100,Zero104; float One108; std::uint32_t Zero10c;
    float Color[4]; std::uint64_t State120; std::uint32_t State128;
    std::uint8_t Pad12c[4]; std::uint64_t State130,State138,State140;
};
LU_FIELD(WaypointLine,Vtable,0); LU_FIELD(WaypointLine,LinksVtable,0x10);
LU_FIELD(WaypointLine,CullVtable,0x20); LU_FIELD(WaypointLine,ZeroC8,0xc8);
LU_FIELD(WaypointLine,ZeroD0,0xd0); LU_FIELD(WaypointLine,ZeroD8,0xd8);
LU_FIELD(WaypointLine,OneE0,0xe0); LU_FIELD(WaypointLine,ZeroE4,0xe4);
LU_FIELD(WaypointLine,ZeroE8,0xe8); LU_FIELD(WaypointLine,ZeroF0,0xf0);
LU_FIELD(WaypointLine,OneF4,0xf4); LU_FIELD(WaypointLine,ZeroF8,0xf8);
LU_FIELD(WaypointLine,ZeroFc,0xfc); LU_FIELD(WaypointLine,Zero100,0x100);
LU_FIELD(WaypointLine,Zero104,0x104); LU_FIELD(WaypointLine,One108,0x108);
LU_FIELD(WaypointLine,Zero10c,0x10c); LU_FIELD(WaypointLine,Color,0x110);
LU_FIELD(WaypointLine,State120,0x120); LU_FIELD(WaypointLine,State128,0x128);
LU_FIELD(WaypointLine,State130,0x130); LU_FIELD(WaypointLine,State138,0x138);
LU_FIELD(WaypointLine,State140,0x140);
// RepairHardpointEventClass: identifiers after its ScheduledEvent base.
struct RepairEvent { std::uint8_t Base[0x48]; std::uint32_t ObjectId,IndexA,IndexB; };
LU_FIELD(RepairEvent,ObjectId,0x48); LU_FIELD(RepairEvent,IndexA,0x4c); LU_FIELD(RepairEvent,IndexB,0x50);
#undef LU_FIELD

}
namespace leaf {
void* Copy_Draw_Primitive_LU(void* self,const void* source) {
    return engine::graphics::Copy_Draw_Primitive(self,source);
}
REIMPL_REPLACE(0x14026ec70,leaf::Copy_Draw_Primitive_LU);
void* Construct_Draw_Primitive_LU(void* self,float left,float top,float right,float bottom) {
    return engine::graphics::Construct_Draw_Primitive_Rect(self,left,top,right,bottom);
}
REIMPL_REPLACE(0x14026ecf0,leaf::Construct_Draw_Primitive_LU);
bool Destroy_Draw_Primitive_LU(void* self) {
    return engine::graphics::Destroy_Draw_Primitive(self);
}
REIMPL_REPLACE(0x14026edd0,leaf::Destroy_Draw_Primitive_LU);
void* Register_Draw_Primitive_LU(void* object) {
    return engine::graphics::Queue_Draw_Primitive(object);
}
REIMPL_REPLACE(0x14026f3c0,leaf::Register_Draw_Primitive_LU);
void* Destroy_Raster_Owner_LU(void* self) {
 return engine::text::Destroy_Raster_Font(self);
}
REIMPL_REPLACE(0x14026ff60,leaf::Destroy_Raster_Owner_LU);
void Refresh_Light_Directions_LU(void* self) {
    auto* object=static_cast<LightOwner*>(self);
    for(std::int32_t i=0;i<3;++i) {
        auto* state=object->States+object->ActiveState;
        Set_Light_Direction_Angles_BW(self,i,state->Yaw[i],state->Pitch[i],-1);
    }
}
REIMPL_REPLACE(0x1402774f0,leaf::Refresh_Light_Directions_LU);
void* Construct_Selection_Record_LU(void* self) {
    auto* record=static_cast<SelectionRecord*>(self);
    record->Indices.VectorMax=0; record->Indices.IsAllocated=-1;
    engine::modes::Install_Vector_Table(&record->Indices,engine::modes::Vector_Kind::Indices);
    record->Indices.Vector=nullptr; record->Indices.ActiveCount=0;
    record->ObjectId=0x3fffff; record->IndexA=UINT32_MAX; record->IndexB=UINT32_MAX;
    // Only the first qword of the inline buffer is zeroed by the original.
    record->Name.Pointer=nullptr; record->Name.Size=0; record->Flag=0;
    record->OtherId=0x3fffff; record->Name.Capacity=15; return self;
}
REIMPL_REPLACE(0x14029a070,leaf::Construct_Selection_Record_LU);
void* Destroy_Selection_Record_LU(void* self) {
    auto* record=static_cast<SelectionRecord*>(self); game_stl::Tidy(&record->Name);
    const bool empty=record->Indices.Vector==nullptr;
    engine::modes::Destroy_Indices(&record->Indices);
    return empty?*reinterpret_cast<void**>(&record->Indices):nullptr;
}
REIMPL_REPLACE(0x14029aa30,leaf::Destroy_Selection_Record_LU);
void* Type_String_Or_Default_LU(void* self,std::uint32_t index) {
    auto* fallback=engine::config::Empty_Localized_Menu_Name();
    auto* object=static_cast<TypeStringOwner*>(self);
    if(index<=10 && object->Names[index].Size!=0) return &object->Names[index];
    return fallback;
}
REIMPL_REPLACE(0x1402c8160,leaf::Type_String_Or_Default_LU);
void* Clear_Type_Collections_LU(void* self) {
    return engine::config::Reset_Damage_Configuration(self);
}
REIMPL_REPLACE(0x1402c90f0,leaf::Clear_Type_Collections_LU);
std::uintptr_t Forward_Position_Key_LU(void* self,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached) {
    return Add_Position_Offset_Key_KS(self,position,x,y,z,polar,object,flag,attached);
}
REIMPL_REPLACE(0x1402cd8f0,leaf::Forward_Position_Key_LU);
std::uintptr_t Forward_Rotation_Key_LU(void* self,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached) {
    return Add_Rotation_Offset_Key_KS(self,position,x,y,z,polar,object,flag,attached);
}
REIMPL_REPLACE(0x1402cd910,leaf::Forward_Rotation_Key_LU);
void Destroy_Named_Record_LU(void* self) {
    auto* record=static_cast<NamedRecord*>(self); tiny::Do_Nothing(); // Color at +0x60.
    game_stl::Tidy(&record->Text); game_stl::Tidy(&record->Name);
}
REIMPL_REPLACE(0x1402db920,leaf::Destroy_Named_Record_LU);
void* Erase_Tree_Node30_LU(void* self,void* value) {
    auto* node=static_cast<TreeNode*>(value); auto* successor=node->Right;
    if(successor->IsNil) {
        successor=node->Parent; auto* current=node;
        while(!successor->IsNil && current==successor->Right) { current=successor; successor=successor->Parent; }
    } else {
        auto* left=successor->Left;
        while(!left->IsNil) { successor=left; left=left->Left; }
    }
    void* extracted=Extract_Tree_Node_LH(self,value); game_stl::Game_Delete(extracted,0x30); return successor;
}
REIMPL_REPLACE(0x140320270,leaf::Erase_Tree_Node30_LU);
void* Move_String_Records40_LU(void* first,void* last,void* output) {
    auto* src=static_cast<StringRecord*>(first); auto* end=static_cast<StringRecord*>(last);
    auto* dst=static_cast<StringRecord*>(output);
    for(;src!=end;++src,++dst) {
        dst->Kind=src->Kind; dst->Text.Pointer=nullptr; dst->Text.Size=0; dst->Text.Capacity=0;
        // Keep both 16-byte transfers and reset order, including self-moves.
        std::uint8_t half[16];
        std::memcpy(half,&src->Text,16); std::memcpy(&dst->Text,half,16);
        std::memcpy(half,&src->Text.Size,16); std::memcpy(&dst->Text.Size,half,16);
        src->Text.Size=0; src->Text.Capacity=15; src->Text.Buffer[0]=0;
    }
    return dst;
}
REIMPL_REPLACE(0x140325d50,leaf::Move_String_Records40_LU);
void Remove_Object_From_Group_LU(void* self,void* value) {
    auto* owner=static_cast<GroupOwner*>(self); auto* object=static_cast<Object*>(value); auto* type=object->Type;
    if(type->Adjust) {
        const float difference=owner->Value-type->Adjustment;
        // COMISS+JA and MINSS: unordered keeps difference, including NaN.
        // .rdata 0x1408054d0 = 0.25f; 0x1407ffaf8 = 1.0f.
        owner->Value=0.25f>difference?0.25f:(1.0f<difference?1.0f:difference);
    }
    if(object->Flag361==0xff && object->Flag369==0xff) return;
    const auto index=object->OwnerIndex; if(index<0 || index>=owner->Count) return;
    type=object->Type; if(!type || type->Group<0) return;
    auto& group=owner->Groups[index]; if(type->Group>=group.ActiveCount) return;
    if(group.Vector[type->Group]==object) group.Vector[type->Group]=nullptr;
}
REIMPL_REPLACE(0x14035cf20,leaf::Remove_Object_From_Group_LU);
void Rebuild_Global_Object_List_LU(void* self,std::uint8_t populate) {
    gameobject::Clear_Update_Objects(); if(!populate) return;
    auto* owner=static_cast<ObjectListOwner*>(self); const auto count=owner->Objects->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* object=static_cast<Object*>(Cached_List_Element_At_Entry(owner->Objects,i));
        if(object && object->Type && object->Flag36b!=0xff) Append_Object_To_Global_Vector_LU_Entry(object);
    }
}
REIMPL_REPLACE(0x14035e7f0,leaf::Rebuild_Global_Object_List_LU);
void* Construct_Special_Ability_Manager_LU(void* self) {
    auto* manager=static_cast<AbilityManager*>(self); engine::ability::Install_Manager_Table(manager);
    manager->State08=0; manager->State10=0; manager->State18=0; manager->Enabled=0;
    manager->State28=0; manager->State30=0; manager->State38=0; return self;
}
REIMPL_REPLACE(0x14037b430,leaf::Construct_Special_Ability_Manager_LU);
void* Scale_Word_Pair_LU(void* self,const void* value) {
    static thread_local FloatPair result{};
    auto* output=&result;
    const auto* scale=static_cast<const ScalePair*>(self); const auto* input=static_cast<const WordPair*>(value);
    output->X=static_cast<float>(input->X)*scale->X; output->Y=static_cast<float>(input->Y)*scale->Y; return output;
}
REIMPL_REPLACE(0x1403b7e60,leaf::Scale_Word_Pair_LU);
void* Construct_State_Record_LU(void* self) {
    auto* record=static_cast<StateRecord*>(self);
    record->State00=0; record->State48=0; record->State50=0; record->State58=0;
    record->State88=0; record->State90=0; for(auto& state:record->StatesE0) state=0;
    record->Flags=0; record->State08=0; record->State20=0; record->State10=0;
    record->State28=0; record->State18=0; record->State30=0;
    record->State148=0; record->State150=0; return self;
}
REIMPL_REPLACE(0x1403c5c90,leaf::Construct_State_Record_LU);
void* Construct_Formation_LU(void* self) {
    auto* formation=static_cast<Formation*>(self); engine::modes::Install_Formation_Table(formation);
    formation->State08=0; Construct_Path_Owner_KY(formation->Paths); formation->State288=0;
    try {
    // Preserve CVTDQ2PS then CVTTSS2SI: large integer frame counts round.
    const auto duration=_mm_cvttss_si32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
    auto random=static_cast<std::uint32_t>(foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),1,duration));
    random+=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    const auto duration_again=_mm_cvttss_si32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())));
    formation->NextFrame=static_cast<std::uint32_t>(duration_again)+random;
    const auto previous=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-500u;
    formation->Self=self; formation->PreviousFrame=previous; return self;
    } catch(...) { Destroy_Formation_QK(formation->Paths); throw; }
}
REIMPL_REPLACE(0x14040d0d0,leaf::Construct_Formation_LU);
void* Construct_Waypoint_Line_LU(void* self) {
    Construct_Al_Renderable_LK(self); auto* line=static_cast<WaypointLine*>(self);
    engine::graphics::Install_Waypoint_Line_Tables(self);
    line->ZeroC8=0; line->ZeroD0=0; line->ZeroD8=0;
    line->OneE0=1.0f; line->ZeroE4=0; line->ZeroE8=0; line->ZeroF0=0;
    line->OneF4=1.0f; line->ZeroF8=0; line->ZeroFc=0; line->Zero100=0; line->Zero104=0;
    line->One108=1.0f; line->Zero10c=0; Float4_Set(line->Color,0.0f,0.0f,0.0f,1.0f);
    line->State120=0; line->State128=1; line->State130=0; line->State138=0; line->State140=0; return self;
}
REIMPL_REPLACE(0x1404285a0,leaf::Construct_Waypoint_Line_LU);
void* Construct_Repair_Hardpoint_Event_LU(void* self) {
    new(self) ScheduledEventClass(); auto* event=static_cast<RepairEvent*>(self);
    event->ObjectId=0x3fffff; reimpl::use_original_vtable(self,0x14086a8f8);
    event->IndexA=UINT32_MAX; event->IndexB=UINT32_MAX;
    static_cast<ScheduledEventClass*>(self)->Type=0x2d; return self;
}
REIMPL_REPLACE(0x140430750,leaf::Construct_Repair_Hardpoint_Event_LU);
}
