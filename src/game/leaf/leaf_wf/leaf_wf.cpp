#include "game/render/display_publication.hpp"
#include "game/ui/story_summary.hpp"
#include "game/ai/literal_index.hpp"
#include <iterator>
#include "game/modes/mode_vectors.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/simulation/target_randomization.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/collision/collision_common.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/weather.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/cleanup.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/terrain_tree.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/task_sort.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/xml/document.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "leaf_api_wf.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include <cstddef>
#include <cstdint>
#include "game/factions/database_runtime.hpp"
#include <cstring>

namespace {
using String = game_stl::String;
template<class Fn> Fn Slot(void* object, std::size_t index) { return (*reinterpret_cast<Fn**>(object))[index]; }
// LuaVar payload, as read by 1406d5e50. Original concrete names unknown.
struct LuaValue { void* Vtable; std::uint8_t Pad08[8]; union { game_stl::Vector<void*> Children; String Text; double Number; std::uint32_t Integer; std::uint8_t Byte; }; };
static_assert(offsetof(LuaValue,Children)==0x10 && offsetof(LuaValue,Text)==0x10 && offsetof(LuaValue,Number)==0x10 && offsetof(LuaValue,Integer)==0x10 && offsetof(LuaValue,Byte)==0x10);
// Weather pattern: pointer vector followed by a string at +0x18.
struct WeatherPattern { game_stl::Vector<void*> Entries; String Name; };
static_assert(offsetof(WeatherPattern,Entries)==0 && offsetof(WeatherPattern,Name)==0x18);
// Terrain patch numbering fields, from 1401b9f50/1401ba470.
struct PatchNode { std::uint32_t Index; std::uint8_t Pad04[0x2c]; PatchNode* Left; PatchNode* Right; };
struct PatchTree { std::uint32_t Count; std::uint8_t Pad04[4]; PatchNode* Root; };
struct PatchBounds { std::int32_t X0,X1,Y0,Y1; float Split; };
static_assert(offsetof(PatchNode,Index)==0 && offsetof(PatchNode,Left)==0x30 && offsetof(PatchNode,Right)==0x38);
static_assert(offsetof(PatchTree,Count)==0 && offsetof(PatchTree,Root)==8 && sizeof(PatchBounds)==0x14);
void Free_String_Buffer_WF(String& s) { if(s.Capacity>=16) game_stl::Deallocate_Bytes(s.Pointer,s.Capacity+1); }
}
namespace leaf {
// LuaVar slots 5 (tag), 0/1 (retain/release). Signature from call sites
// 1406d5e78, 1406d64bc and 1406d6507: only RCX is defined and consumed.
void Print_Goal_Debug_Value_WF(void* self,std::uint32_t key,void* raw) {
    auto* value=static_cast<LuaValue*>(raw);
    const auto kind=Slot<std::uint32_t(*)(void*)>(raw,5)(raw);
    if(kind==2) {
        Slot<void(*)(void*)>(raw,0)(raw);
        std::uint32_t i=0;
        if(value->Children.Last-value->Children.First!=0) do {
            if(auto* child=value->Children.First[i]) Print_Goal_Debug_Value_WF(self,key,child);
            ++i;
        } while(i<static_cast<std::uint64_t>(value->Children.Last-value->Children.First));
        Slot<void(*)(void*)>(raw,1)(raw); return;
    }
    if(kind!=4 && kind!=6 && kind!=10) return;
    String scalar{}; scalar.Capacity=15;
    if(kind==4 || kind==10) {
        char* buffer=reimpl::at<char>(0x140b3a970);
        if(kind==4) Format_Narrow_Unbounded_Flagged_IY(buffer,"%f",value->Number);
        else Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",value->Integer);
        Assign_String_TA(&scalar,buffer,std::strlen(buffer));
    }
    String separator{}; separator.Capacity=15; separator.Size=2; separator.Buffer[0]=':'; separator.Buffer[1]=' ';
    String key_text;
    void* symbols=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // signature from call site 1406d5f19: RCX symbols, RDX result, R8D key, RAX pointer result (slot 5).
    auto* name=Slot<void*(*)(void*,void*,std::uint32_t)>(symbols,5)(symbols,&key_text,key);
    String prefix; Concatenate_Moved_Strings_SV(&prefix,0,name,&separator);
    // 140058010 ignores RDX: its uninitialized home-byte load has no effect.
    if(kind==6) {
        const auto length=value->Text.Size;
        if(length>prefix.Capacity-prefix.Size) Grow_String_Append_SW(&prefix,length,0,value->Text.c_str(),length);
        else {
            char* dest=prefix.Capacity>=16?prefix.Pointer:prefix.Buffer;
            const auto old=prefix.Size; prefix.Size+=length;
            std::memmove(dest+old,value->Text.c_str(),length); dest[old+length]=0;
        }
        String line=prefix; game_stl::Construct_Empty(&prefix);
        Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&line);
        game_stl::Tidy(&line); game_stl::Tidy(&prefix); game_stl::Tidy(&key_text); Free_String_Buffer_WF(separator);
    } else {
        String line; Concatenate_Moved_Strings_SV(&line,0,&prefix,&scalar);
        Append_Console_Line_UT(engine::ai::Get_Diagnostics_Manager(),&line);
        game_stl::Tidy(&line); Free_String_Buffer_WF(prefix); game_stl::Tidy(&key_text); game_stl::Tidy(&separator); Free_String_Buffer_WF(scalar);
    }
}
REIMPL_REPLACE(0x1406d5e50,leaf::Print_Goal_Debug_Value_WF);
void* Construct_Weather_Pattern_WF(void* raw,void* cursor) {
    return engine::graphics::Construct_Weather_Phase(raw,cursor);
}
REIMPL_REPLACE(0x1406b6e50,leaf::Construct_Weather_Pattern_WF);
void Set_Static_Control_Localization_WF(const char* key) {
    String name{}; name.Size=10; name.Capacity=15; std::memcpy(name.Buffer,"IDC_STATIC",11);
    void* text=Find_Localized_Text_UP(localization::Master_As<void>(),key);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&name),text);
    Free_String_Buffer_WF(name);
}
REIMPL_REPLACE(0x1401096e0,leaf::Set_Static_Control_Localization_WF);
void* Create_Gloss_Effect_WF(bool skinned) { return engine::graphics::Create_Gloss_Effect_Entry(skinned); }
std::uint32_t Construct_Numbered_Patch_Tree_WF(void* raw,std::int32_t width,std::int32_t height,float split) {
    return engine::graphics::Build_Terrain_Tree(raw,width,height,split);
}
bool Evaluate_Default_Group_WF(void* self,void* input,double* output) {
    return Evaluate_Group_Perception_VY(self,input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43cfc>(),output);
}
REIMPL_REPLACE(0x1406d9f70,leaf::Evaluate_Default_Group_WF);
bool Maximum_Default_Evaluations_WF(void* self,void* input,double* output) {
    return Maximum_Matching_Evaluations_WB(self,input,output,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e8c>());
}
REIMPL_REPLACE(0x140669f10,leaf::Maximum_Default_Evaluations_WF);
}

#include <windows.h>
#include <cmath>
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
namespace {
struct MapGrid { std::uint8_t Pad00[0x2c]; float Width,Height; };
struct Minimap { std::uint8_t Pad00[0x88]; float CenterX,CenterY; std::uint32_t Unused90; float RadiusX,RadiusY,RadiusZ; std::uint8_t Pada0[0x48]; std::int32_t Width,Height; std::uint8_t Padf0[0x20]; MapGrid* Grid; void* Textures[2]; std::int32_t Buffer,Row; std::uint32_t Color; std::uint8_t Draw; };
struct LockedPixels { std::int32_t Pitch; std::uint32_t Padding; std::uint8_t* Pixels; };
static_assert(offsetof(MapGrid,Width)==0x2c && offsetof(MapGrid,Height)==0x30);
static_assert(offsetof(Minimap,CenterX)==0x88 && offsetof(Minimap,CenterY)==0x8c && offsetof(Minimap,RadiusX)==0x94 && offsetof(Minimap,RadiusY)==0x98 && offsetof(Minimap,RadiusZ)==0x9c && offsetof(Minimap,Width)==0xe8 && offsetof(Minimap,Height)==0xec && offsetof(Minimap,Grid)==0x110 && offsetof(Minimap,Textures)==0x118 && offsetof(Minimap,Buffer)==0x128 && offsetof(Minimap,Row)==0x12c && offsetof(Minimap,Color)==0x130 && offsetof(Minimap,Draw)==0x134);
static_assert(offsetof(LockedPixels,Pitch)==0 && offsetof(LockedPixels,Pixels)==8);
bool Suppress_Minimap_WF() { return GetCurrentThreadId()==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0; }
void Paint_Minimap_Rows_WF(Minimap* self,std::int32_t rows) {
    if(!leaf::Ensure_Minimap_Textures_VU(self,self->Width,self->Height,0) || !self->Grid) return;
    // UCOMISS JE also takes the unordered path.
    if(self->Grid->Height==0 || std::isnan(self->Grid->Height) || self->Grid->Width==0 || std::isnan(self->Grid->Width)) return;
    const int buffer=self->Buffer==0?1:0;
    LockedPixels* locked;
    {
        engine::graphics::frames::Display_Writer write(self->Textures[buffer],engine::graphics::frames::Display_Layer::Grid);
        leaf::Lock_2D_Texture_NA(self->Textures[buffer],nullptr,reinterpret_cast<void**>(&locked));
    }
    if(self->Row==0) {
        const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Width)*static_cast<std::uint32_t>(self->Height)*4);
        std::memset(locked->Pixels,0,static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));
    }
    std::int32_t limit=static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Row)+static_cast<std::uint32_t>(rows));
    if(limit>=self->Height) limit=self->Height;
    float norm=self->RadiusY*self->RadiusY+self->RadiusX*self->RadiusX; norm=norm+self->RadiusZ*self->RadiusZ;
    const bool bounded=norm!=0 && !std::isnan(norm);
    for(std::int32_t x=0;x<self->Width;++x) for(std::int32_t y=self->Row;y<limit;++y) {
        float storage[2]; float* point=leaf::Screen_To_Texture_CK(self,storage,static_cast<float>(x),static_cast<float>(y));
        const float px=point[0],py=point[1];
        const auto offset=static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(locked->Pitch)+static_cast<std::uint32_t>(x)*4;
        if(bounded && (std::fabs(px-self->CenterX)>self->RadiusX || std::fabs(py-self->CenterY)>self->RadiusY)) {
            *reinterpret_cast<std::uint32_t*>(locked->Pixels+offset)=0;
        } else if(self->Draw) {
            float query[3]{px,py,0};
            if(leaf::Grid_Point_Is_Clear_KL(self->Grid,query)) *reinterpret_cast<std::uint32_t*>(locked->Pixels+offset)=self->Color;
        }
    }
    leaf::Unlock_2D_Texture_MG(self->Textures[buffer]); self->Row=limit;
    if(limit==self->Height) {
        self->Row=0;
        self->Buffer=self->Buffer==0;
        ++engine::graphics::frames::grid_selection;
    }
}
// HardPointClass and its data/owner: fields directly evidenced by 381dc0/384850.
struct AccuracyOverride { std::uint8_t Pad[0x14]; float Spread; };
struct WeaponOwner { std::uint8_t Pad00[0x230]; AccuracyOverride* Accuracy; std::uint8_t Pad238[0x60]; void* Type; std::uint8_t Pad2a0[0xea]; std::uint8_t AccuracyTag; std::uint8_t Pad38b[0x15]; std::uint8_t Flags; };
struct HardPointData { String Name; std::uint8_t Pad20[0x28]; std::uint32_t Kind; std::uint8_t Pad4c; std::uint8_t UsesHealth; std::uint8_t Pad4e[0x336]; std::uint8_t AbilityAllowed[77]; std::uint8_t CanMove,MustMove,FireRocket,FireNormal; };
struct HardPoint { std::uint8_t Pad00[0x10]; WeaponOwner* Owner; std::uint8_t Pad18[8]; HardPointData* Data; float Health; std::uint8_t Pad2c[0x42]; std::uint8_t Disabled; };
static_assert(offsetof(AccuracyOverride,Spread)==0x14 && offsetof(WeaponOwner,Accuracy)==0x230 && offsetof(WeaponOwner,Type)==0x298 && offsetof(WeaponOwner,AccuracyTag)==0x38a && offsetof(WeaponOwner,Flags)==0x3a0);
static_assert(offsetof(HardPointData,Name)==0 && offsetof(HardPointData,Kind)==0x48 && offsetof(HardPointData,UsesHealth)==0x4d && offsetof(HardPointData,AbilityAllowed)==0x384 && offsetof(HardPointData,CanMove)==0x3d1 && offsetof(HardPointData,MustMove)==0x3d2 && offsetof(HardPointData,FireRocket)==0x3d3 && offsetof(HardPointData,FireNormal)==0x3d4);
static_assert(offsetof(HardPoint,Owner)==0x10 && offsetof(HardPoint,Data)==0x20 && offsetof(HardPoint,Health)==0x28 && offsetof(HardPoint,Disabled)==0x6e);
struct MoveNode { MoveNode* Next; void* Prev; std::int32_t Id; std::uint8_t Pad14[0xc]; void* Pending; };
struct MoveOwner { std::uint8_t Pad[0xe8]; MoveNode* Head; };
struct RegistryHolder {std::uint8_t Pad[0x18];void* Registry;};
static_assert(offsetof(MoveNode,Next)==0 && offsetof(MoveNode,Id)==0x10 && offsetof(MoveNode,Pending)==0x20 && offsetof(MoveOwner,Head)==0xe8 && offsetof(RegistryHolder,Registry)==0x18);
}
namespace leaf {
void Update_Minimap_WF(void* raw,bool complete) {
    if(Suppress_Minimap_WF()) return; auto* self=static_cast<Minimap*>(raw);
    int rows=9; if(complete) {self->Row=0;rows=self->Height;} Paint_Minimap_Rows_WF(self,rows);
}
REIMPL_REPLACE(0x1402689c0,leaf::Update_Minimap_WF);
void Set_Minimap_Grid_WF(void* raw,void* grid) {
    if(Suppress_Minimap_WF()) return; auto* self=static_cast<Minimap*>(raw);
    const bool changed=self->Grid!=grid;
    if(changed) self->Grid=static_cast<MapGrid*>(grid);
    if(Suppress_Minimap_WF()) return;
    if(changed) self->Row=0;
    Paint_Minimap_Rows_WF(self,changed?self->Height:9);
}
REIMPL_REPLACE(0x140269db0,leaf::Set_Minimap_Grid_WF);
float* Scatter_Hardpoint_Target_WF(void* raw,float* result,float scale,const float* point,std::uint64_t mask,std::uint32_t category) {
    auto* self=static_cast<HardPoint*>(raw);
    auto copy=[&](){result[0]=point[0];result[1]=point[1];result[2]=point[2];};
    if(engine::simulation::Target_Randomization_Bypass_Flag()==1) {copy();return result;}
    float spread=Get_Ability_Cost_WA(self->Owner->Type,category,self->Owner);
    auto* owner=self->Owner;
    if(owner->AccuracyTag!=255 && owner->Accuracy) spread=owner->Accuracy->Spread;
    auto random=[](float radius){return foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),-radius,radius);};
    if(spread>0) {
        const float x=random(spread),y=random(spread),z=random(spread);
        const float outz=z+point[2],outy=y+point[1],outx=x+point[0];
        result[2]=outz;result[1]=outy;result[0]=outx;return result;
    }
    float strength=Blended_Type_Value_RH(self->Data,mask,category,owner);
    float x=point[0],y=point[1],z=point[2];
    // COMISS 0,strength / JAE falls through on unordered, as does the scale test.
    if(!(0>=strength) && !(0>=scale)) {
        float divisor=Modified_Object_Value_RH(self);
        if(0>=divisor) {copy();return result;}
        const float radius=(strength*scale)/divisor;
        x=x+random(radius); y=y+random(radius); z=z+random(radius);
    }
    result[0]=x;result[1]=y;result[2]=z;return result;
}
REIMPL_REPLACE(0x140381dc0,leaf::Scatter_Hardpoint_Target_WF);
bool Hardpoint_State_Allows_Firing_WF(void* raw,void* target) {
    auto* self=static_cast<HardPoint*>(raw);
    if (!self || !self->Owner || !self->Owner->Type || !self->Data) return false;
    if(target && (static_cast<WeaponOwner*>(target)->Flags&0xc2)) {
        Debug_Printf("Dead, delete pending or death clone object passed to HardPointClass::Does_Weapon_State_Allow_Firing_At() for hardpoint %s\012",self->Data->Name.c_str()); return false;
    }
    auto* data=self->Data;
    if(data->Kind-5u>=6 || (data->UsesHealth==1 && self->Health<=0) || self->Disabled) return false;
    if(target && leaf::Object_Category_Mask_Check_X(data,target)) return false;
    for(std::uint32_t slot=0;slot!=2;++slot) {
        const auto ability=static_cast<std::uint32_t>(collision::Type_Behavior_Index(self->Owner->Type,static_cast<std::int32_t>(slot)));
        if (ability>=std::size(data->AbilityAllowed)) return false;
        if (ability && Is_Unit_Ability_Enabled_VU(self->Owner,static_cast<std::int32_t>(ability),1)) {
            if(!self->Data->AbilityAllowed[ability] || !gameobject::Check_Type_Slots(reinterpret_cast<GameObjectClass*>(self->Owner),1)) return false;
        }
    }
    if(!self->Data->CanMove && GameObject_Can_Move_OT(self->Owner)) return false;
    if(!self->Data->MustMove && !GameObject_Can_Move_OT(self->Owner)) return false;
    // XML has two independent fire permissions, including both-on and
    // both-off for modded hardpoints. Avoid querying the object twice.
    if (data->FireNormal && data->FireRocket) return true;
    if (!data->FireNormal && !data->FireRocket) return false;
    return Is_Unit_Ability_Enabled_VU(self->Owner,11,1) ? data->FireRocket : data->FireNormal;
}
REIMPL_REPLACE(0x140384850,leaf::Hardpoint_State_Allows_Firing_WF);
void Collect_Movable_Objects_WF(void* raw,void* output) {
    auto* self=static_cast<MoveOwner*>(raw); auto* out=static_cast<game_stl::Vector<void*>*>(output);
    for(auto* n=self->Head->Next;n!=self->Head;n=n->Next) {
        if(n->Pending) continue;
        auto* registry=(*engine::modes::Manager_Field<RegistryHolder*,0x38>())->Registry;
        void* object=collision::Find_Object_By_Id(registry,static_cast<std::uint32_t>(n->Id));
        if(!object) continue;
        // signature from call site 1404d3892: RCX object, EDX 0x29, RAX pointer result, slot 2.
        void* behavior=Slot<void*(*)(void*,std::uint32_t)>(object,2)(object,0x29);
        if(!behavior || !Can_Issue_Build_Request_WC(behavior,object) || !Record150_Level_Le_Global_Level_Entry(behavior,object)) continue;
        if(out->Last==out->End) Insert_Qword_Vector_TB(out,out->Last,reinterpret_cast<const std::uint64_t*>(&object));
        else { *out->Last=object;++out->Last; }
    }
}
REIMPL_REPLACE(0x1404d3830,leaf::Collect_Movable_Objects_WF);
}

#include <intrin.h>
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include <xmmintrin.h>
namespace {
using U32=std::uint32_t; using Word=std::uintptr_t;
struct TLSBlock {std::uint8_t Pad[0xd4];std::int32_t Epoch;};
static_assert(offsetof(TLSBlock,Epoch)==0xd4);
void Append_Selector_WF(game_stl::Vector<U32>* v,const U32* value){if(v->Last==v->End)leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);else{*v->Last=*value;++v->Last;}}
game_stl::Vector<U32>* Reset_Selector_WF(Word base,Word,const U32* value){auto* v=&engine::ai::Perception_Selector(base);if(v->Last-v->First!=0)v->Last=v->First;Append_Selector_WF(v,value);return v;}
// These two vectors retain their backing across evaluations. Each has its own
// native CRT lifetime gate at the same first-use point as the recovered routine.
// The vectors themselves are zero-initialized so explicit cleanup before first
// use remains a no-op and does not register a lifetime.
game_stl::Vector<U32> Ability_Ratio_Denominator_Storage_WF{};
game_stl::Vector<U32> Ability_Ratio_Numerator_Storage_WF{};
void Destroy_Ability_Ratio_Denominator_WF() {
    if(Ability_Ratio_Denominator_Storage_WF.First)
        game_stl::Free_Storage(&Ability_Ratio_Denominator_Storage_WF);
}
void Destroy_Ability_Ratio_Numerator_WF() {
    if(Ability_Ratio_Numerator_Storage_WF.First)
        game_stl::Free_Storage(&Ability_Ratio_Numerator_Storage_WF);
}
template<void (*Cleanup)()>
struct Ability_Ratio_Lifetime_WF {
    ~Ability_Ratio_Lifetime_WF() { Cleanup(); }
};
game_stl::Vector<U32>* Ability_Ratio_Denominator_WF() {
    static Ability_Ratio_Lifetime_WF<Destroy_Ability_Ratio_Denominator_WF> lifetime;
    return &Ability_Ratio_Denominator_Storage_WF;
}
game_stl::Vector<U32>* Ability_Ratio_Numerator_WF() {
    static Ability_Ratio_Lifetime_WF<Destroy_Ability_Ratio_Numerator_WF> lifetime;
    return &Ability_Ratio_Numerator_Storage_WF;
}
void Reset_Ability_Selector_WF(game_stl::Vector<U32>* v,const U32* value) {
    if(v->Last-v->First!=0) v->Last=v->First;
    Append_Selector_WF(v,value);
}
struct BindingMap {std::uint8_t Flags[4];float Load;game_stl::ListNode* Head;Word Size;game_stl::Vector<Word> Buckets;Word Mask,Count;};
struct BaseBindings {void* Vtable;BindingMap Map;Word Value;U32 State;std::uint8_t Pad54[4];};
struct Bindings {BaseBindings Base;void* Context;U32* First;U32* Last;Word State;};
struct EvalType {std::uint8_t Pad[0x4c];std::int32_t Id;};
struct Evaluator {std::uint8_t Pad[0x98];EvalType* Type;};
struct EvalContext {BindingMap Map;void* Source;void* Item;void* Extra;};
struct EvalInput {std::uint8_t Pad00[8];BindingMap Map;std::uint64_t Value;U32 State;std::uint8_t Pad54[4];EvalContext* Context;};
struct KeyOwner {std::uint8_t Pad[0x478];U32 Key;};
static_assert(offsetof(KeyOwner,Key)==0x478);
static_assert(offsetof(BindingMap,Head)==8 && offsetof(BindingMap,Size)==0x10 && offsetof(BindingMap,Buckets)==0x18 && offsetof(BindingMap,Mask)==0x30 && offsetof(BindingMap,Count)==0x38 && sizeof(BindingMap)==0x40);
static_assert(offsetof(BaseBindings,Map)==8 && offsetof(BaseBindings,Value)==0x48 && offsetof(BaseBindings,State)==0x50 && sizeof(BaseBindings)==0x58);
static_assert(offsetof(Bindings,Context)==0x58 && offsetof(Bindings,First)==0x60 && offsetof(Bindings,Last)==0x68 && offsetof(Bindings,State)==0x70 && sizeof(Bindings)==0x78);
static_assert(offsetof(Evaluator,Type)==0x98 && offsetof(EvalType,Id)==0x4c);
static_assert(offsetof(EvalContext,Source)==0x40 && offsetof(EvalContext,Item)==0x48 && offsetof(EvalContext,Extra)==0x50 && sizeof(EvalContext)==0x58);
static_assert(offsetof(EvalInput,Map)==8 && offsetof(EvalInput,Value)==0x48 && offsetof(EvalInput,State)==0x50 && offsetof(EvalInput,Context)==0x58);
void Setup_Bindings_WF(Bindings& b,void* context,game_stl::Vector<U32>* selector){leaf::Construct_Perception_Bindings_QF(&b);b.Context=context;b.First=selector->First;b.Last=selector->Last;b.State=0;}
void Assign_Bindings_WF(Bindings& target,Bindings& source){leaf::Assign_Perception_Bindings_QF(&target,&source);target.Context=source.Context;target.First=source.First;target.Last=source.Last;target.State=source.State;}
// Perception evaluator slots: source slot 8 returns its vector, item slot 5
// returns its evaluator, evaluator slot 1 consumes RCX/RDX/R8 and returns AL.
// Signature from call sites 14065cdd3/14065cf1a/14065cf3c (RDX/R8 at
// the first call are untouched input parameters; no implementation reads them).
game_stl::Vector<void*>* Evaluation_Items_WF(void* source){return Slot<game_stl::Vector<void*>*(*)(void*)>(source,8)(source);}
void* Item_Evaluator_WF(void* item){return Slot<void*(*)(void*)>(item,5)(item);}
bool Evaluate_WF(void* evaluator,Bindings& bindings,double* result){return Slot<bool(*)(void*,void*,double*)>(evaluator,1)(evaluator,&bindings,result);}
void Construct_Frame_WF(EvalContext& frame,void* source,void* item){
    frame.Map.Flags[0]=0;frame.Map.Load=0;frame.Map.Head=nullptr;frame.Map.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));head->Next=head;head->Prev=head;frame.Map.Head=head;
    frame.Map.Buckets={nullptr,nullptr,nullptr};frame.Map.Mask=7;frame.Map.Count=8;frame.Map.Load=1;
    frame.Map.Buckets.First=static_cast<Word*>(game_stl::Game_New(0x80));frame.Map.Buckets.Last=frame.Map.Buckets.End=frame.Map.Buckets.First+16;
    for(auto* p=frame.Map.Buckets.First;p!=frame.Map.Buckets.Last;++p)*p=reinterpret_cast<Word>(head);
    frame.Extra=nullptr;frame.Item=item;frame.Source=source;
}
// Particle render and update layouts from 168600/16b260.
struct ParticleParent {std::uint8_t Pad00[0xc8];std::uint8_t Frozen;std::uint8_t Padc9[0x12f];float Bounds[6];};
struct ParticleType {std::uint8_t Pad00[0x418];std::int32_t Mode;std::uint8_t Pad41c[0x454];std::int32_t VerticesPerParticle;std::uint8_t Pad874[0x54];void* Texture;std::uint8_t Pad8d0[0x400];void* SecondaryTexture;};
struct ParticleRecord {std::uint8_t Data[0x1c];};
struct Particles {std::uint8_t Pad00[0x100];ParticleParent* Parent;std::uint8_t Active;std::uint8_t Pad109[3];float Time;std::uint8_t Pad110[8];ParticleType* Type;float Seed;std::uint8_t Pad124[0x34];U32 Transform[12];float Center[3];std::uint8_t Pad194[0x10];U32 Origin[3];std::uint8_t Pad1b0[4];float Delta;std::uint8_t Pad1b8[0xb8];ParticleRecord* First;ParticleRecord* Last;std::uint8_t Pad280[0x44];std::int32_t VertexCount;U32 RenderState;};
static_assert(offsetof(ParticleParent,Frozen)==0xc8 && offsetof(ParticleParent,Bounds)==0x1f8);
static_assert(offsetof(ParticleType,Mode)==0x418 && offsetof(ParticleType,VerticesPerParticle)==0x870 && offsetof(ParticleType,Texture)==0x8c8 && offsetof(ParticleType,SecondaryTexture)==0xcd0);
static_assert(offsetof(Particles,Parent)==0x100 && offsetof(Particles,Active)==0x108 && offsetof(Particles,Time)==0x10c && offsetof(Particles,Type)==0x118 && offsetof(Particles,Seed)==0x120 && offsetof(Particles,Transform)==0x158 && offsetof(Particles,Center)==0x188 && offsetof(Particles,Origin)==0x1a4 && offsetof(Particles,Delta)==0x1b4 && offsetof(Particles,First)==0x270 && offsetof(Particles,Last)==0x278 && offsetof(Particles,VertexCount)==0x2c4 && offsetof(Particles,RenderState)==0x2c8);
struct RenderStatistics {float Values[12];};static_assert(sizeof(RenderStatistics)==0x30);
}
namespace leaf {
bool Evaluate_Ability_Ratio_WF(void*,void* raw,double* output,bool active){
    auto* input=static_cast<EvalInput*>(raw);
    auto* denominator=Ability_Ratio_Denominator_WF();
    Reset_Ability_Selector_WF(denominator,engine::ai::Perception_Token_Field<U32,0x140a43c70>());
    Append_Selector_WF(denominator,engine::ai::Perception_Token_Field<U32,0x140a43e10>());
    auto* numerator=Ability_Ratio_Numerator_WF();
    Reset_Ability_Selector_WF(numerator,engine::ai::Perception_Token_Field<U32,0x140a43c58>());
    void* item=input->Context->Item;
    // signature from call site 14072d784: RCX item, slot 6, pointer-sized RAX is tested.
    if(item && Slot<Word(*)(void*)>(item,6)(item)) Append_Selector_WF(numerator,engine::ai::Perception_Token_Field<U32,0x140a43e08>());
    Append_Selector_WF(numerator,reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(active?0x140a43e14:0x140a43e18)));
    return input->Context->Source && static_cast<std::uint8_t>(Evaluate_Ratio_WB(input->Context->Source,input,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator)))!=0;
}
REIMPL_REPLACE(0x14072d620,leaf::Evaluate_Ability_Ratio_WF);
REIMPL_REPLACE(0x1407fabe0,Destroy_Ability_Ratio_Denominator_WF);
REIMPL_REPLACE(0x1407facc0,Destroy_Ability_Ratio_Numerator_WF);
bool Evaluate_Player_Ability_Ratio_WF(void*,void* raw,double* output,bool active){
    auto* input=static_cast<EvalInput*>(raw);
    auto* denominator=(&engine::ai::Perception_Selector(0x140b3aee8));if(denominator->Last-denominator->First!=0)denominator->Last=denominator->First;
    U32 key=static_cast<KeyOwner*>(input->Context->Extra)->Key;Append_Selector_WF(denominator,&key);
    const auto* selector=reinterpret_cast<U32*>(&engine::ai::Perception_Token_Slot(active?0x140a43e14:0x140a43e18));Append_Selector_WF(denominator,selector);
    auto* numerator=Reset_Selector_WF(0x140b3af08,0x1407fad30,engine::ai::Perception_Token_Field<U32,0x140a43c58>());
    void* item=input->Context->Item;
    // signature from call site 14072da39: RCX item, slot 6, full RAX tested.
    if(item && Slot<Word(*)(void*)>(item,6)(item))Append_Selector_WF(numerator,engine::ai::Perception_Token_Field<U32,0x140a43e08>());
    Append_Selector_WF(numerator,selector);
    return input->Context->Source && static_cast<std::uint8_t>(Evaluate_Ratio_WB(input->Context->Source,input,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator)))!=0;
}
REIMPL_REPLACE(0x14072d8c0,leaf::Evaluate_Player_Ability_Ratio_WF);
bool Evaluate_Configured_Player_Ratio_WF(void* raw,void* data,double* output){
    auto* self=static_cast<Evaluator*>(raw);auto* input=static_cast<EvalInput*>(data);
    auto* denominator=Reset_Selector_WF(0x140b3b228,0x1407fb800,engine::ai::Perception_Token_Field<U32,0x140a43c70>());Append_Selector_WF(denominator,engine::ai::Perception_Token_Field<U32,0x140a43e10>());
    auto* numerator=(&engine::ai::Perception_Selector(0x140b3b248));if(numerator->Last-numerator->First!=0)numerator->Last=numerator->First;
    U32 key=reinterpret_cast<KeyOwner*>(self->Type)->Key;Append_Selector_WF(numerator,&key);Append_Selector_WF(numerator,engine::ai::Perception_Token_Field<U32,0x140a43e10>());
    return input->Context->Source && static_cast<std::uint8_t>(Evaluate_Ratio_WB(input->Context->Source,input,output,reinterpret_cast<const std::uint64_t*>(numerator),reinterpret_cast<const std::uint64_t*>(denominator)))!=0;
}
REIMPL_REPLACE(0x140735290,leaf::Evaluate_Configured_Player_Ratio_WF);
bool Normalize_Same_Sign_Evaluation_WF(void* raw,void* data,double* output){
    auto* self=static_cast<Evaluator*>(raw);auto* input=static_cast<EvalInput*>(data);
    if(!self->Type || !input->Context->Source)return false;
    auto* list=Evaluation_Items_WF(input->Context->Source);
    // signature from call site 14065cde8: RCX config, EDX=3, R8 is vtable scratch, RAX result (slot 2).
    void* configured=Slot<void*(*)(void*,U32)>(self->Type,2)(self->Type,3);
    auto* signs=Reset_Selector_WF(0x140b39ab0,0x1407f65e0,engine::ai::Perception_Token_Field<U32,0x140a43c88>());
    auto* values=Reset_Selector_WF(0x140b39ad0,0x1407f6980,engine::ai::Perception_Token_Field<U32,0x140a43d10>());
    Bindings sign;Setup_Bindings_WF(sign,input->Context,signs);
    const auto index=gameobject::Planetary_Index(configured);
    void* evaluator=Item_Evaluator_WF(list->First[index]);double signValue=0;
    if(!Evaluate_WF(evaluator,sign,&signValue)){Destroy_Perception_Bindings_VT(&sign);return false;}
    const bool positive=signValue>0;Bindings value;Setup_Bindings_WF(value,input->Context,values);
    bool ok=Evaluate_WF(evaluator,value,output);double maximum=0;
    if(ok){
        U32 i=0;if(list->Last-list->First!=0)do{
            Bindings temporary;Setup_Bindings_WF(temporary,input->Context,signs);Assign_Bindings_WF(sign,temporary);Destroy_Perception_Bindings_VT(&temporary);
            evaluator=Item_Evaluator_WF(list->First[i]);
            if(!Evaluate_WF(evaluator,sign,&signValue)){ok=false;break;}
            // COMISD 0,value / JB excludes NaN when the reference sign is nonpositive.
            if((signValue>0 && positive) || (signValue<=0 && !positive)){
                double candidate=0;Setup_Bindings_WF(temporary,input->Context,values);Assign_Bindings_WF(value,temporary);Destroy_Perception_Bindings_VT(&temporary);
                if(!Evaluate_WF(evaluator,value,&candidate)){ok=false;break;}
                // COMISD maximum,candidate / JA: unordered selects candidate.
                if(!(maximum>candidate))maximum=candidate;
            }
            ++i;
        }while(static_cast<Word>(i)<static_cast<Word>(list->Last-list->First));
        if(ok)*output=maximum!=0?*output/maximum:0;
    }
    Destroy_Perception_Bindings_VT(&value);Destroy_Perception_Bindings_VT(&sign);return ok;
}
REIMPL_REPLACE(0x14065cd80,leaf::Normalize_Same_Sign_Evaluation_WF);
bool Sum_Player_Matching_Evaluations_WF(void* raw,void* data,double* output){
    auto* self=static_cast<Evaluator*>(raw);auto* input=static_cast<EvalInput*>(data);void* source=input->Context->Source;auto* list=Evaluation_Items_WF(source);
    auto* values=Reset_Selector_WF(0x140b3a070,0x1407f7c60,engine::ai::Perception_Token_Field<U32,0x140a43c58>());Append_Selector_WF(values,engine::ai::Perception_Token_Field<U32,0x140a43ef8>());
    auto* ids=Reset_Selector_WF(0x140b3a090,0x1407f7640,engine::ai::Perception_Token_Field<U32,0x140a43c58>());Append_Selector_WF(ids,engine::ai::Perception_Token_Field<U32,0x140a43dc4>());*output=0;
    for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(list->Last-list->First);++i){
        EvalContext frame;Construct_Frame_WF(frame,source,list->First[i]);void* evaluator=Item_Evaluator_WF(list->First[i]);Lookup_Key_Ptr_Flag_Entry(&frame,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),evaluator);frame.Extra=input->Context->Extra;
        Bindings id;Setup_Bindings_WF(id,&frame,ids);double number;
        bool ok=static_cast<std::uint8_t>(Evaluate_Next_Token_OK(source,&id,&number))!=0;
        if(ok && self->Type->Id==_mm_cvttsd_si32(_mm_set_sd(number))){
            Bindings value;Setup_Bindings_WF(value,&frame,values);
            if(&value.Base.Map!=&input->Map){std::memcpy(&value.Base.Map.Flags,&input->Map.Flags,8);Assign_Binding_List_PH(&value.Base.Map.Head,input->Map.Head->Next,input->Map.Head);auto buckets=Bucket_Count_For_Size_JL(&value.Base.Map,value.Base.Map.Size);Rehash_Integer_Table_KU(&value.Base.Map,buckets);}
            value.Base.Value=input->Value;value.Base.State=input->State;double amount=0;
            ok=static_cast<std::uint8_t>(Evaluate_Next_Token_OK(source,&value,&amount))!=0;if(ok)*output=amount+*output;
            Destroy_Perception_Bindings_VT(&value);
        }
        Destroy_Perception_Bindings_VT(&id);foundation::Destroy_Trivial_Hash_Map32(&frame);if(!ok)return false;
    }
    return true;
}
REIMPL_REPLACE(0x14066b3c0,leaf::Sum_Player_Matching_Evaluations_WF);
void Initialize_Particle_Origin_WF(void* raw,const U32* point){
    auto* self=static_cast<Particles*>(raw);if(self->Parent->Frozen && !*engine::graphics::Particle_Override_Field())return;
    U32 matrix[12];auto* source=static_cast<const U32*>(Interpolate_Particle_Transform_NO(self->Parent,matrix,1.0f));
    for(int i=0;i!=12;++i)self->Transform[i]=source[i];
    auto* parent=self->Parent;self->Center[1]=parent->Bounds[4]+parent->Bounds[1];self->Center[0]=parent->Bounds[0]+parent->Bounds[3];self->Center[2]=parent->Bounds[5]+parent->Bounds[2];
    self->Active=0;self->Origin[0]=point[0];self->Origin[1]=point[1];self->Origin[2]=point[2];self->Time=0;self->Seed=-1;
    Update_Particle_System_VR(self,self->Delta);self->Origin[0]=self->Origin[1]=self->Origin[2]=0;self->Active=1;
}
REIMPL_REPLACE(0x140168600,leaf::Initialize_Particle_Origin_WF);
void Render_Particle_Vertices_WF(void* raw,const void* camera){
    auto* self=static_cast<Particles*>(raw);const std::int32_t count=static_cast<std::int32_t>(self->Last-self->First);
    auto& stat=engine::graphics::Statistics_Field<RenderStatistics,40>()[*engine::graphics::Statistics_Field<std::int32_t,0>()];stat.Values[0]=static_cast<float>(count)+stat.Values[0];
    // Identity rows verified at RIP targets 140800820/830/840.
    const U32 identity[12]{0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_Matrix_And_Enable_SQ(identity);
    self->VertexCount=static_cast<std::int32_t>(static_cast<U32>(self->Last-self->First)*static_cast<U32>(self->Type->VerticesPerParticle));
    std::uint64_t output;Add_Int_To_Indexed_Entry_And_Lock(self->VertexCount,&output);Write_Particle_Vertices_VT(self,camera,reinterpret_cast<void*>(output));
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,self->Type->Texture,0,0);
    if(self->Type->Mode==4 || self->Type->Mode==5 || self->Type->Mode==6)reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(1,self->Type->SecondaryTexture,0,0);
    Bump_Slot_B_Then_Tail_14017fc70(self->RenderState,static_cast<U32>(self->Type->Mode),0,0);
}
REIMPL_REPLACE(0x14016b260,leaf::Render_Particle_Vertices_WF);
}

#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct ColliderType_WF {std::uint8_t Pad[0x57];std::uint8_t Flag;};
struct Collider_WF {std::uint8_t Pad[0x298];ColliderType_WF* Type;};
static_assert(offsetof(ColliderType_WF,Flag)==0x57 && offsetof(Collider_WF,Type)==0x298);
struct ComponentEntry_WF {const char* Name;void* Component;};
static_assert(offsetof(ComponentEntry_WF,Component)==8);
// LuaVar slot 4 signature from call sites 1406a79c5/1406a7a5e: RCX only, RAX descriptor.
bool Is_Lua_Type_WF(void* value,Word descriptor){if(!value)return false;auto* type=Slot<const luascript::LuaVarTypeInfo*(*)(void*)>(value,4)(value);for(;type;type=type->Parent)if(engine::lua::Type_Matches(type,descriptor))return true;return false;}
}
namespace leaf {
float Spline_Arc_Length_WF(void* raw,float start,float end){return engine::graphics::Cubic_Spline_Arc_Length(*static_cast<engine::graphics::Cubic_Spline*>(raw),engine::graphics::Current_Cubic_Spline_Segment(),start,end);}
REIMPL_REPLACE(0x1402313b0,leaf::Spline_Arc_Length_WF);
void* Any_Static_Collider_Flag_WF(void*,void* script,void* arguments){
 auto& objects=collision::Static_Query_Objects(collision::Static_Query::Nebula);objects.Last=objects.First;
 Collect_Static_Colliders_WA(script,arguments,&objects);bool found=false;
 for(std::uint32_t i=0;i<objects.size();++i)if(static_cast<Collider_WF*>(objects.First[i])->Type->Flag){found=true;break;}
 return luascript::Return_Variable(nullptr,luascript::New_Bool(found));
}
REIMPL_REPLACE(0x1406a4d20,leaf::Any_Static_Collider_Flag_WF);
std::uint64_t Enable_GUI_Component_WF(void*,void* script,void* raw){
    auto* args=static_cast<LuaValue*>(raw);const auto count=args->Children.Last-args->Children.First;
    if(count!=2){Script_Error_VR(script,"GUI_Component_Enable -- invalid number of parameters.  Expected 2, got %d.",count);return 0;}
    auto* text=static_cast<LuaValue*>(args->Children.First[0]);
    if(!Is_Lua_Type_WF(text,0x140a157d0)){Script_Error_VR(script,"GUI_Component_Enable -- invalid type for parameter 1.  Expected string.");return 0;}
    // Signature from call sites 1406a7a24/98/b4/79fe: LuaVar slots 0/1, RCX only.
    Slot<void(*)(void*)>(text,0)(text);
    auto* entry=reimpl::original<ComponentEntry_WF*(*)(const char*)>(0x140347b70)(text->Text.c_str());
    if(!entry || !entry->Component)Script_Error_VR(script,"GUI_Component_Enable -- can't find component from name.");
    else {
        auto* flag=static_cast<LuaValue*>(args->Children.First[1]);
        if(!Is_Lua_Type_WF(flag,0x140a157b0))Script_Error_VR(script,"GUI_Component_Enable -- invalid type for parameter 2.  Expected bool.");
        else {Slot<void(*)(void*)>(flag,0)(flag);
            // Signature from call site 1406a7aa8: RCX component, DL inverted flag, unused return, slot 16.
            Slot<void(*)(void*,std::uint8_t)>(entry->Component,16)(entry->Component,flag->Byte==0);
            Slot<void(*)(void*)>(flag,1)(flag);
        }
    }
    Slot<void(*)(void*)>(text,1)(text);return 0;
}
REIMPL_REPLACE(0x1406a7960,leaf::Enable_GUI_Component_WF);
}

#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct DiagnosticName_WF {void* Vtable;String Name;};
struct DiagnosticValue_WF {void* Vtable;std::uint8_t Pad08[0x10];std::uint8_t Diagnostic[0x10];DiagnosticName_WF* Owner;};
struct DiagnosticNode_WF {DiagnosticNode_WF* Next;DiagnosticNode_WF* Prev;U32 Key;std::uint8_t Pad14[4];DiagnosticValue_WF* Value;};
struct DiagnosticHolder_WF {std::uint8_t Pad[0x48];DiagnosticNode_WF* Head;};
struct DiagnosticSource_WF {std::uint8_t Pad[0x28];DiagnosticHolder_WF* Holder;};
static_assert(offsetof(DiagnosticName_WF,Name)==8 && offsetof(DiagnosticValue_WF,Diagnostic)==0x18 && offsetof(DiagnosticValue_WF,Owner)==0x28);
static_assert(offsetof(DiagnosticNode_WF,Key)==0x10 && offsetof(DiagnosticNode_WF,Value)==0x18 && offsetof(DiagnosticHolder_WF,Head)==0x48 && offsetof(DiagnosticSource_WF,Holder)==0x28);
struct EffectType_WF {std::uint8_t Pad[0xf8];String Name;};
struct EffectObject_WF {std::uint8_t Pad[0x298];EffectType_WF* Type;};
struct EffectPlayer_WF {std::uint8_t Pad[0x28];game_stl::WString Name;};
struct RemovalEffect_WF {std::uint8_t Pad00[0x18];String Name;std::uint8_t Pad38[0x144];std::int32_t Index;};
struct TypeListNode_WF {TypeListNode_WF* Next;TypeListNode_WF* Prev;EffectType_WF* Value;};
struct TypeList_WF {TypeListNode_WF* Head;Word Size;};
struct ObjectKey_WF {std::uint8_t Data[0x20];};
static_assert(offsetof(EffectType_WF,Name)==0xf8 && offsetof(EffectObject_WF,Type)==0x298 && offsetof(EffectPlayer_WF,Name)==0x28 && offsetof(RemovalEffect_WF,Name)==0x18 && offsetof(RemovalEffect_WF,Index)==0x17c && offsetof(TypeListNode_WF,Value)==0x10);
struct CacheNode_WF {CacheNode_WF* Left;CacheNode_WF* Parent;CacheNode_WF* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];U32 Key;std::uint8_t Pad24[4];BaseBindings Value;};
struct CacheTree_WF {CacheNode_WF* Head;Word Size;};
struct CallbackCache_WF {std::uint8_t Pad00[0x88];bool(*Callback)(void*,void*,const double*,U32);std::int32_t Offset;std::uint8_t Pad94[0xc];CacheTree_WF Tree;};
struct BindingNode_WF {BindingNode_WF* Next;BindingNode_WF* Prev;U32 Key;std::uint8_t Pad14[4];void* Value;};
struct TreeLocation_WF {CacheNode_WF* Parent;U32 Left;U32 Padding;};
static_assert(offsetof(CacheNode_WF,Key)==0x20 && offsetof(CacheNode_WF,Value)==0x28 && sizeof(CacheNode_WF)==0x80);
static_assert(offsetof(CallbackCache_WF,Callback)==0x88 && offsetof(CallbackCache_WF,Offset)==0x90 && offsetof(CallbackCache_WF,Tree)==0xa0 && offsetof(BindingNode_WF,Value)==0x18);
CacheNode_WF* Next_Cache_WF(CacheNode_WF* n){if(n->Right->Nil){auto* p=n->Parent;while(!p->Nil && n==p->Right){n=p;p=p->Parent;}return p;}n=n->Right;while(!n->Left->Nil)n=n->Left;return n;}
struct EdgeConversion_WF {void* Vtable;BindingMap Names;BindingMap Values;Word Extra;};
static_assert(offsetof(EdgeConversion_WF,Names)==8 && offsetof(EdgeConversion_WF,Values)==0x48 && offsetof(EdgeConversion_WF,Extra)==0x88 && sizeof(EdgeConversion_WF)==0x90);
void Construct_Enum_Map_WF(BindingMap& map){map.Load=0;map.Flags[0]=0;map.Head=nullptr;map.Size=0;auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x38));head->Next=head;head->Prev=head;map.Head=head;map.Buckets={nullptr,nullptr,nullptr};map.Mask=7;map.Count=8;map.Load=1;leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<Word>(head));}
struct HardpointXML_WF {String Name;U32 CRC;};static_assert(offsetof(HardpointXML_WF,CRC)==0x20);
}
namespace leaf {
void Print_Binding_Diagnostics_WF(void* raw){
    auto* self=static_cast<DiagnosticSource_WF*>(raw);
    void* passHead=self->Holder->Head;
    for(auto* n=self->Holder->Head->Next;n!=self->Holder->Head;n=n->Next){
        // Signature from call site 14064d217: value slot 3, RCX value, AL predicate.
        // RDX initially holds the list sentinel; after the first call it is volatile.
        const bool suppressed=Slot<bool(*)(void*,void*)>(n->Value,3)(n->Value,passHead);passHead=nullptr;if(suppressed)continue;
        auto* diagnostic=n->Value?n->Value->Diagnostic:nullptr;
        void* manager=engine::ai::Get_Diagnostics_Manager();
        Print_Diagnostic_Node_WB(manager,diagnostic);String temporary;void* symbols=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // Signature from call site 14064d2b6: symbols slot 5, RCX/RDX output/R8D key; RAX string.
        auto* text=Slot<String*(*)(void*,String*,U32)>(symbols,5)(symbols,&temporary,n->Key);
        auto* destination=&n->Value->Owner->Name;if(destination!=text)Assign_String_TA(destination,text->c_str(),text->Size);
        Free_String_Buffer_WF(temporary);
    }
}
REIMPL_REPLACE(0x14064d1d0,leaf::Print_Binding_Diagnostics_WF);
bool Remove_Player_Effects_WF(void* raw,void* object,void* player){
    if(!object || !player)return false;auto* self=static_cast<RemovalEffect_WF*>(raw);
    TypeList_WF list;list.Size=0;list.Head=static_cast<TypeListNode_WF*>(game_stl::Game_New(0x18));list.Head->Next=list.Head;list.Head->Prev=list.Head;
    std::int32_t count=0;
    if(Gather_Allowed_Types_VR(self,&list,object))for(auto* n=list.Head->Next;n!=list.Head;n=n->Next){if(!n->Value)continue;
        void* found=Find_First_U64_Value_Slot_CV(player,reinterpret_cast<Word>(n->Value));if(!found)continue;
        ObjectKey_WF key;void* result=Init_Object_Key_From_Name(self,&key,object,0);bool removed=Remove_Matching_Keys_TZ(found,result,&self->Index);Clear_Object_Key_Record(&key);
        if(removed){++count;Debug_Printf("%s has REMOVED its %s effect for object type %s from player %S.\012",static_cast<EffectObject_WF*>(object)->Type->Name.c_str(),self->Name.c_str(),n->Value->Name.c_str(),static_cast<EffectPlayer_WF*>(player)->Name.c_str());}
    }
    list.Head->Prev->Next=nullptr;auto* node=list.Head->Next;while(node){auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}game_stl::Game_Delete(list.Head,0x18);return count>0;
}
REIMPL_REPLACE(0x14070ba40,leaf::Remove_Player_Effects_WF);
bool Cache_Callback_Evaluation_WF(void* raw,void* data,const double* result,U32 key){
    auto* self=static_cast<CallbackCache_WF*>(raw);auto* input=static_cast<Bindings*>(data);
    if(!input->State || (input->First!=input->Last && *input->First!=0xffffffff))return false;
    // Signature from call site 14064d9e0: RCX context plus signed adjustment, RDX input, untouched entry R8 result/R9D key; AL.
    if(!self->Callback(reinterpret_cast<std::uint8_t*>(input->State)+self->Offset,input,result,key))return false;
    engine::ai::Literal_Index::Write mutation(raw);
    auto& tree=self->Tree;auto* candidate=tree.Head;auto* node=tree.Head->Parent;
    while(!node->Nil){if(node->Key>=key){candidate=node;node=node->Left;}else node=node->Right;}
    if(!candidate->Nil && key>=candidate->Key)for(auto* n=candidate;n!=tree.Head && n->Key==key;n=Next_Cache_WF(n))if(Lua_Maps_Equal_VX(&n->Value,input)){std::memcpy(&n->Value.Value,result,8);n->Value.State=*engine::simulation::Synchronizer_Field<U32,0x0>();return true;}
    BaseBindings first;Copy_Parameter_Bindings_QB(&first,input);std::memcpy(&first.Value,result,8);first.State=*engine::simulation::Synchronizer_Field<U32,0x0>();
    BaseBindings second;Copy_Parameter_Bindings_QB(&second,&first);auto* head=tree.Head;
    auto* added=static_cast<CacheNode_WF*>(game_stl::Game_New(0x80));added->Key=key;Copy_Parameter_Bindings_QB(&added->Value,&second);added->Left=added->Parent=added->Right=head;added->Color=added->Nil=0;
    TreeLocation_WF location{tree.Head->Parent,0,0};node=tree.Head->Parent;
    while(!node->Nil){location.Parent=node;if(added->Key<node->Key){node=node->Left;location.Left=1;}else{node=node->Right;location.Left=0;}}
    if(tree.Size==0x1ffffffffffffff)Throw_Vector_Too_Long_RZ();Insert_Tree_Node_QI(&tree,&location,added);Destroy_Perception_Bindings_VT(&second);
    engine::ai::Install_Parameter_Bindings_Table(&first);
    for(auto* n=reinterpret_cast<BindingNode_WF*>(first.Map.Head->Next);n!=reinterpret_cast<BindingNode_WF*>(first.Map.Head);n=n->Next){
        // Signature from call site 14064dbf7: LuaVar slot 5, RCX only, EAX tag.
        if(Slot<U32(*)(void*)>(n->Value,5)(n->Value)==2)Queue_Sole_Reference_UQ(&n->Value,0,0,0);
    }
    engine::ai::Destroy_Parameter_Bindings_Map(&first.Map);return true;
}
REIMPL_REPLACE(0x14064d990,leaf::Cache_Callback_Evaluation_WF);
void* Create_Edge_Annotation_Conversion_WF() {return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Edge_Annotation);}
REIMPL_REPLACE(0x1405e2a60,leaf::Create_Edge_Annotation_Conversion_WF);
void Parse_Hardpoint_XML_WF(void* raw,void* cursor){
 engine::resources::Parse_Hardpoint_Record(*static_cast<engine::resources::Hardpoint_Record*>(raw),cursor);
}
REIMPL_REPLACE(0x1405401d0,leaf::Parse_Hardpoint_XML_WF);
}

#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
namespace {
struct LuaMapNode_WF {LuaMapNode_WF* Left;LuaMapNode_WF* Parent;LuaMapNode_WF* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];void* Key;void* Value;};
struct UserData_WF {void* Value;lua50::lua_State* State;};
struct MarshalValue_WF {void* Vtable;std::uint8_t Pad08[8];union {Word Payload;double Number;std::uint8_t Boolean;String Text;struct {void* Unused;UserData_WF* Cache;} User;LuaMapNode_WF* Head;};};
static_assert(offsetof(MarshalValue_WF,Payload)==0x10 && offsetof(MarshalValue_WF,User.Cache)==0x18 && offsetof(MarshalValue_WF,Text)==0x10);
static_assert(offsetof(LuaMapNode_WF,Nil)==0x19 && offsetof(LuaMapNode_WF,Key)==0x20 && offsetof(LuaMapNode_WF,Value)==0x28 && offsetof(UserData_WF,State)==8);
LuaMapNode_WF* Next_Lua_Map_WF(LuaMapNode_WF* n){if(n->Right->Nil){auto* p=n->Parent;while(!p->Nil && n==p->Right){n=p;p=p->Parent;}return p;}n=n->Right;while(!n->Left->Nil)n=n->Left;return n;}
}
namespace leaf {
void Push_Script_Value_WF(void* raw,void* data){
    auto* state=static_cast<lua50::lua_State*>(raw);auto* value=static_cast<MarshalValue_WF*>(data);
    // Signature from call site 140247716: LuaVar slot 5, RCX, EAX tag.
    switch(Slot<U32(*)(void*)>(value,5)(value)){
    case 1:{lua_newtable(state);auto* head=value->Head;for(auto* n=head->Left;n!=head;n=Next_Lua_Map_WF(n)){void* key=n->Key;void* mapped=n->Value;
        // Signature from call sites 140247771/782/7b2/7c0: LuaVar slots 0/1, only RCX, unused return.
        if(key)Slot<void(*)(void*)>(key,0)(key);if(mapped)Slot<void(*)(void*)>(mapped,0)(mapped);
        engine::lua::With_Reference(key,[&]{engine::lua::With_Reference(mapped,[&]{
        Push_Script_Value_WF(state,key);Push_Script_Value_WF(state,mapped);lua_settable(state,-3);
        });});}break;}
    case 2:Push_Script_Vector_VW(state,value);break;
    case 3:case 7:lua_pushnil(state);break;
    case 4:lua_pushnumber(state,value->Number);break;
    case 5:lua_pushboolean(state,value->Boolean);break;
    case 6:lua_pushlstring(state,value->Text.c_str(),value->Text.Size);break;
    case 8:statics::Push_Tagged_Value<6>(reinterpret_cast<std::uint8_t*>(state),value->Payload);break;
    case 10:statics::Push_Tagged_Value<2>(reinterpret_cast<std::uint8_t*>(state),value->Payload);break;
    case 9:{auto* cache=value->User.Cache;auto* hooks=Lua_Get_File_Hooks(state);if(!hooks || !hooks->reserved_38){lua_pushnil(state);break;}void* script=hooks->reserved_38;
        // Signature from call sites 1402478d6/e6: LuaUserVar slots 13/12, RCX value/RDX script, AL predicate/RAX value.
        if((cache && !same_global_state(cache->State,state)) || !Slot<bool(*)(void*,void*)>(value,13)(value,script)){
            value=Slot<MarshalValue_WF*(*)(void*,void*)>(value,12)(value,script);if(!value){lua_pushnil(state);break;}cache=value->User.Cache;}
        if(cache){petroglyph_push_userdata_data(state,cache);break;}
        cache=static_cast<UserData_WF*>(lua_newuserdata(state,16));if(!cache){lua_settop(state,-3);break;}
        struct Publication {MarshalValue_WF* Value;UserData_WF* Cache;bool Retained,Committed;} publication{value,cache,false,false};
        engine::lua::With_Cleanup(&publication,+[](void* context) noexcept{
            auto* p=static_cast<Publication*>(context);if(p->Committed)return;
            if(p->Value->User.Cache==p->Cache)p->Value->User.Cache=nullptr;p->Cache->Value=nullptr;
            if(p->Retained)reinterpret_cast<RefCountClass*>(p->Value)->Release();
        },[&]{
        value->User.Cache=cache;cache->State=nullptr;cache->Value=value;
        // Signature from call site 14024792f: LuaVar slot 0, RCX value, return unused.
        Slot<void(*)(void*)>(value,0)(value);publication.Retained=true;cache->State=get_main_thread(state);Set_Wrapper_Metatable_KQ(state);publication.Committed=true;
        });break;}
    default:break;
    }
}
REIMPL_REPLACE(0x140247700,leaf::Push_Script_Value_WF);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
namespace {
// InternetPlayerClass record stride and members from 140334660.
struct InternetPlayer_WF {std::uint8_t Pad00[0x70];std::uint8_t Identity[0x24];std::int32_t Faction;std::uint8_t Pad98[0x2c];std::uint8_t BalanceFactions;std::uint8_t Padc5[0x113];};
struct InternetVector_WF {void* Vtable;InternetPlayer_WF* Data;std::int32_t Count;U32 Capacity;};
struct Mutex_WF {HANDLE Handle;const char* Owner;};
struct Broadcaster_WF {std::uint8_t Pad00[0x38];game_stl::WString GameName;std::uint8_t Pad58[0x90];InternetPlayer_WF* Players;std::int32_t Count;std::uint8_t Padf4[0x3c];Mutex_WF Mutex;};
static_assert(offsetof(InternetPlayer_WF,Identity)==0x70 && offsetof(InternetPlayer_WF,Faction)==0x94 && offsetof(InternetPlayer_WF,BalanceFactions)==0xc4 && sizeof(InternetPlayer_WF)==0x1d8);
static_assert(offsetof(InternetVector_WF,Data)==8 && offsetof(InternetVector_WF,Count)==0x10 && offsetof(InternetVector_WF,Capacity)==0x14);
static_assert(offsetof(Broadcaster_WF,GameName)==0x38 && offsetof(Broadcaster_WF,Players)==0xe8 && offsetof(Broadcaster_WF,Count)==0xf0 && offsetof(Broadcaster_WF,Mutex)==0x130 && offsetof(Mutex_WF,Owner)==8);
struct AbilityRecord_WF {void* Object;void* Choices[48];};static_assert(sizeof(AbilityRecord_WF)==0x188);
struct AbilitySelection_WF {std::uint8_t Pad[0xa8];U32 Kind;};
struct AbilityScreen_WF {std::uint8_t Pad00[0xde0];AbilityRecord_WF* Records;std::uint8_t Padde8[0x1378];AbilitySelection_WF* Selection;};
struct AbilityEntry_WF {void* Key;std::uint8_t Pad08[0x140];void* Primary;void* Secondary;};
struct AbilityVector_WF {void* Vtable;void** Data;std::int32_t Count;U32 Capacity;};
static_assert(offsetof(AbilitySelection_WF,Kind)==0xa8 && offsetof(AbilityScreen_WF,Records)==0xde0 && offsetof(AbilityScreen_WF,Selection)==0x2160);
static_assert(offsetof(AbilityEntry_WF,Primary)==0x148 && offsetof(AbilityEntry_WF,Secondary)==0x150 && offsetof(AbilityVector_WF,Count)==0x10 && offsetof(AbilityVector_WF,Capacity)==0x14 && sizeof(AbilityVector_WF)==0x18);
// Signature from call sites 1403eb338/578/5dc/643/652: GUI slot 15, RCX component, DL flag; return ignored.
void Hide_Ability_WF(void* component,std::uint8_t hide){Slot<void(*)(void*,std::uint8_t)>(component,15)(component,hide);}
}
namespace leaf {
std::uint32_t Fix_Faction_Mismatch_WF(void* raw,std::int32_t faction,void* excluded,std::int32_t excludedSlot){
    auto* self=static_cast<Broadcaster_WF*>(raw);const auto factionCount=engine::factions::Primary().Objects.ActiveCount;std::int32_t counts[32]{};
    auto* local=static_cast<InternetPlayer_WF*>(Get_Local_Player_Locked_BQ(self));if(!local)return static_cast<U32>(faction);
    game_stl::WString gameName;void* name=Copy_Construct_WString(&gameName,&self->GameName);auto* source=static_cast<InternetVector_WF*>(Get_Players_In_Game_VT(self,name));
    U32 allocation=source->Capacity;auto capacity=static_cast<std::int32_t>(allocation<<1)>>1;InternetPlayer_WF* players=nullptr;std::int32_t copied=0;
    if(capacity!=0){if(static_cast<std::int32_t>(allocation)<0)players=static_cast<InternetPlayer_WF*>(HeapAlloc(GetProcessHeap(),0,static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*0x1d8));
        else {const auto n=static_cast<Word>(capacity);Word bytes=n>(~Word{0}-8)/0x1d8?~Word{0}:n*0x1d8+8;auto* storage=static_cast<Word*>(reimpl::call<void*>(0x140769c9c,bytes));if(storage){*storage=n;players=reinterpret_cast<InternetPlayer_WF*>(storage+1);for(Word i=0;i<n;++i)Construct_Internet_Player_UB(&players[i]);}}
        allocation&=0x80000000;copied=source->Count;for(std::int32_t i=0;i<copied;++i){Assign_Configuration_TR(&players[i],&source->Data[i]);copied=source->Count;}}
    U32 answer=static_cast<U32>(faction);
    if(faction>=0 && faction<factionCount){if(local->BalanceFactions){auto* mutex=&self->Mutex;
            if(WaitForSingleObject(mutex->Handle,10000)==0)mutex->Owner=reimpl::at<const char>(0x14085eb78);
            else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<const char>(0x14085eb78),mutex->Owner?mutex->Owner:"Unknown");
            for(std::int32_t i=0;i<copied;++i){if(excluded){const auto candidateHash=Hash_Six_Byte_Key_RY(players[i].Identity);const auto excludedHash=Hash_Six_Byte_Key_RY(static_cast<InternetPlayer_WF*>(excluded)->Identity);if(candidateHash==excludedHash)continue;}auto id=players[i].Faction;if(id>=0 && id<factionCount)++counts[id];}
            const auto count=self->Count;for(std::int64_t i=0;i<count;++i)if(i!=excludedSlot){auto id=self->Players[i].Faction;if(id>=0 && id<factionCount)++counts[id];}
            const char* owner=mutex->Owner;mutex->Owner=nullptr;if(!ReleaseMutex(mutex->Handle))Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",owner);
        }
        if(counts[faction]>=4)for(std::int32_t i=0;i<factionCount;++i)if(counts[i]<4){answer=static_cast<U32>(i);break;}
    }
    if(players){if(allocation&0x80000000)HeapFree(GetProcessHeap(),0,players);else Delete_Internet_Player_PC(players,3);}return answer;
}
REIMPL_REPLACE(0x140334660,leaf::Fix_Faction_Mismatch_WF);
void Update_Ability_Buttons_WF(void* raw,void* item,bool hidden){
    auto* self=static_cast<AbilityScreen_WF*>(raw);auto* entry=static_cast<AbilityEntry_WF*>(item);bool matches[8];
    for(int i=0;i<8;++i){void* key=*engine::tutorial::Field<void*>(0x228+static_cast<Word>(i)*8);matches[i]=key && entry->Key==key;if(i<7 && matches[i])hidden=false;}
    if(!matches[7] && hidden){void* components[]{entry->Primary,entry->Secondary};for(void* component:components){Hide_Ability_WF(component,1);Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(~Word{0}),1);Set_Pointer_Slot_RX(component,nullptr,2);}return;}
    std::int32_t id=-1;const char* text=nullptr;void* selected=nullptr;
    const std::int32_t ids[]{5,0,1,9,2,7,8,4};const char* const labels[]{"TEXT_ABILITY_SLOT_SIPHON_CREDITS","TEXT_ABILITY_SLOT_RAID","TEXT_ABILITY_SLOT_SLICE","TEXT_ABILITY_SLOT_BLACK_MARKET","TEXT_ABILITY_SLOT_SABOTAGE","TEXT_ABILITY_SLOT_CORRUPT_PLANET","TEXT_ABILITY_SLOT_REMOVE_CORRUPTION","TEXT_ABILITY_SLOT_NEUTRALIZE_HERO"};
    bool known=false;for(int i=0;i<8;++i)if(matches[i]){id=ids[i];text=labels[i];known=true;break;}
    if(!known){const auto index=static_cast<std::int64_t>(leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(self->Selection),0));auto* record=&self->Records[index];
        AbilityVector_WF local{};engine::modes::Install_Vector_Table(&local,engine::modes::Vector_Kind::Object_Pointers);AbilityVector_WF* objects;void* object=nullptr;
        if(self->Selection->Kind==0x1f2){const auto choice=leaf_c::Root_Slot(reinterpret_cast<leaf_c::ParentSlotNode*>(self->Selection),1);object=record->Choices[choice];Append_Contained_Objects_CF(object,&local,0);objects=&local;}
        else objects=static_cast<AbilityVector_WF*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(record->Object));
        id=static_cast<std::int32_t>(Select_Ability_Command_WC(self,objects,&selected,entry->Key,&text));if(objects->Count!=1 && id!=6)id=-1;
        if(Can_Use_Selection_On_Target_PA(self,object,entry->Key)){id=0;text="TEXT_ABILITY_SLOT_RAID";}
        engine::modes::Install_Vector_Table(&local,engine::modes::Vector_Kind::Object_Pointers);if(local.Data){if(local.Capacity&0x80000000)HeapFree(GetProcessHeap(),0,local.Data);else game_stl::Game_Delete(local.Data,0);}
        if(id==-1){Hide_Ability_WF(entry->Primary,1);Hide_Ability_WF(entry->Secondary,1);return;}
    }
    float color[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,247,170,70,255);
    game_stl::WString localized{};localized.Capacity=7;Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),text,&localized);
    Hide_Ability_WF(entry->Primary,0);
    // Signature from call site 1403eb58f: GUI slot 41, RCX component/RDX WString/R8B 1/R9D 0; unused return.
    Slot<void(*)(void*,void*,std::uint8_t,U32)>(entry->Primary,41)(entry->Primary,&localized,1,0);
    // Signature from call site 1403eb5a3: GUI slot 2, RCX component/RDX four-float color; unused return.
    Slot<void(*)(void*,const float*)>(entry->Primary,2)(entry->Primary,color);
    Set_Pointer_Slot_RX(entry->Primary,reinterpret_cast<void*>(static_cast<std::int64_t>(id)),1);Set_Pointer_Slot_RX(entry->Primary,selected,2);Hide_Ability_WF(entry->Secondary,1);
    game_stl::Tidy(&localized);
}
REIMPL_REPLACE(0x1403eb200,leaf::Update_Ability_Buttons_WF);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65cd80(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Normalize_Same_Sign_Evaluation_WF(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6d9f70(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Group_WF(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Galactic_Player_Callback_669f10(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Maximum_Default_Evaluations_WF(p,in,const_cast<double*>(out)))!=0;}
bool Galactic_Player_Callback_66b3c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Sum_Player_Matching_Evaluations_WF(p,in,const_cast<double*>(out)))!=0;}
}
