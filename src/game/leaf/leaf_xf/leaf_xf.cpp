#include "game/application/content_title.hpp"
#include "game/render/game_scene.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/ui/named_category_count.hpp"
#include <cmath>
#include "game/statics/static_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/collision/collision_common.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/ability_factories.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/config/production.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
// Ability-factory name registrations; original function name unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xf/leaf_api_xf.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstring>
#include <xmmintrin.h>

namespace leaf {
void Register_Ability_Factories_XF() {
 engine::modes::Register_Ability_Factories();
}
REIMPL_REPLACE(0x14068b500, leaf::Register_Ability_Factories_XF);
} // namespace leaf

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cstddef>
#include <string>
#include <windows.h>

namespace {
struct Planet_Object_XF;
struct Planet_Type_XF;
// Behavior owner read by 14011ad00 and 14011b7c4.
struct Planet_Behavior_XF {
    std::uint8_t Pad0[0x28];
    Planet_Object_XF* Owner;
};
static_assert(offsetof(Planet_Behavior_XF, Owner) == 0x28);
// GameObjectTypeClass fields used by 140119830.
struct Planet_Type_XF {
    std::uint8_t Pad0[0x120];
    game_stl::String InternalName;
    game_stl::WString DisplayName;
    std::uint8_t Pad160[0x14e8];
    std::uint64_t CategoryMask;
    std::uint8_t Pad1650[0x1d0];
    game_stl::String Icon;
    std::uint8_t Pad1840[0x90];
    game_stl::String PlanetWeaponIcon;
    std::uint8_t Pad18f0[0x830];
    std::int32_t PopulationCapacity;
    std::uint8_t Pad2124[0x10c];
    game_stl::String PlanetAbilityIcon;
};
static_assert(offsetof(Planet_Type_XF, InternalName) == 0x120);
static_assert(offsetof(Planet_Type_XF, DisplayName) == 0x140);
static_assert(offsetof(Planet_Type_XF, CategoryMask) == 0x1648);
static_assert(offsetof(Planet_Type_XF, Icon) == 0x1820);
static_assert(offsetof(Planet_Type_XF, PlanetWeaponIcon) == 0x18d0);
static_assert(offsetof(Planet_Type_XF, PopulationCapacity) == 0x2120);
static_assert(offsetof(Planet_Type_XF, PlanetAbilityIcon) == 0x2230);
// Planet data object at GameObjectClass+0xb8; count/pointer pairs from the loops.
struct Planet_Data_XF {
    std::uint8_t Pad0[0x28];
    void* Heroes;
    std::int32_t HeroCount;
    std::uint8_t Pad34[0x94];
    Planet_Object_XF** SpaceObjects;
    std::int32_t SpaceCount;
    std::uint8_t Padd4[0xc];
    Planet_Object_XF** GroundObjects;
    std::int32_t GroundCount;
    std::uint8_t Padec[0x44];
    std::int32_t GroundLevel;
    std::uint8_t Pad134[0x14];
    std::int32_t SpaceLevel;
    std::uint8_t Pad14c[0xc];
    Planet_Object_XF** GroundStructures;
    std::int32_t GroundStructureCount;
    std::uint8_t Pad164[0xc];
    Planet_Object_XF** SpaceStructures;
    std::int32_t SpaceStructureCount;
    std::uint8_t Pad17c[0xbc];
    std::int32_t MaxSpaceLevel;
};
static_assert(offsetof(Planet_Data_XF, Heroes) == 0x28);
static_assert(offsetof(Planet_Data_XF, HeroCount) == 0x30);
static_assert(offsetof(Planet_Data_XF, SpaceObjects) == 0xc8);
static_assert(offsetof(Planet_Data_XF, SpaceCount) == 0xd0);
static_assert(offsetof(Planet_Data_XF, GroundObjects) == 0xe0);
static_assert(offsetof(Planet_Data_XF, GroundCount) == 0xe8);
static_assert(offsetof(Planet_Data_XF, GroundLevel) == 0x130);
static_assert(offsetof(Planet_Data_XF, SpaceLevel) == 0x148);
static_assert(offsetof(Planet_Data_XF, GroundStructures) == 0x158);
static_assert(offsetof(Planet_Data_XF, GroundStructureCount) == 0x160);
static_assert(offsetof(Planet_Data_XF, SpaceStructures) == 0x170);
static_assert(offsetof(Planet_Data_XF, SpaceStructureCount) == 0x178);
static_assert(offsetof(Planet_Data_XF, MaxSpaceLevel) == 0x238);
// GameObjectClass; behavior slot 2 is Get_Behavior.
struct Planet_Object_XF {
    void** VTable;
    std::uint8_t Pad8[0xb0];
    Planet_Data_XF* Planet;
    std::uint8_t Padc0[0x1d8];
    Planet_Type_XF* Type;
    void* Model;
    std::uint8_t Pad2a8[0x8e];
    std::int8_t TeamIndex;
    std::int8_t TransportIndex;
};
static_assert(offsetof(Planet_Object_XF, VTable) == 0x0);
static_assert(offsetof(Planet_Object_XF, Planet) == 0xb8);
static_assert(offsetof(Planet_Object_XF, Type) == 0x298);
static_assert(offsetof(Planet_Object_XF, Model) == 0x2a0);
static_assert(offsetof(Planet_Object_XF, TeamIndex) == 0x336);
static_assert(offsetof(Planet_Object_XF, TransportIndex) == 0x337);
// Hierarchy model returned by 1402648b0; preview flag at +0xc4.
struct Hierarchy_Model_XF {
    std::uint8_t Pad0[0xc4];
    std::int32_t PreviewFlag;
};
static_assert(offsetof(Hierarchy_Model_XF, PreviewFlag) == 0xc4);

const std::string* Narrow_XF(const game_stl::String* text) { return reinterpret_cast<const std::string*>(text); }
void Free_Name_XF(game_stl::String& text) {
    if (text.Capacity >= 16) game_stl::Deallocate_Bytes(text.Pointer, text.Capacity + 1);
}
void Free_Wide_XF(game_stl::WString& text) {
    if (text.Capacity >= 8) game_stl::Deallocate_Bytes(text.Pointer, (text.Capacity + 1) * 2);
}
void Empty_Wide_XF(game_stl::WString& text) { text.Pointer = nullptr; text.Size = 0; text.Capacity = 7; }
void Format_Key_XF(game_stl::String& key, std::uintptr_t format, std::int32_t index) {
    leaf::Format_String_UA(&key, reimpl::at<const char>(format), index);
}
void* Dialog_XF() { return engine::ui::Primary_GUI_Field<void,0>(); }
std::int32_t Dialog_Id_XF() { return *reimpl::at<std::int32_t>(0x140a12230); }
void Show_XF(game_stl::String& key, std::uint8_t visible) {
    leaf::Set_Gadget_Visible_NY(Dialog_XF(), Dialog_Id_XF(), Narrow_XF(&key), visible);
}
void Reveal_XF(game_stl::String& key) {
    engine::ui::Clear_Named_Custom_Image_Border_Color(Dialog_XF(),Dialog_Id_XF(),&key);
}
void Clear_Image_XF(game_stl::String& key) {
    engine::ui::Clear_Named_Custom_Image_Tint(Dialog_XF(),Dialog_Id_XF(),&key);
}
void Set_Text_XF(game_stl::String& key, game_stl::WString& value, bool copy_key = true) {
    game_stl::WString copy;
    Empty_Wide_XF(copy);
    leaf::Assign_Wide_Text_TC(&copy,value.c_str(),std::wcslen(value.c_str()));
    if (copy_key) {
        game_stl::String name;
        game_stl::Construct_Empty(&name);
        leaf::Assign_String_TA(&name,key.c_str(),std::strlen(key.c_str()));
        leaf::Set_Gadget_Text_NY(Dialog_XF(),Dialog_Id_XF(),Narrow_XF(&name),&copy);
        game_stl::Tidy(&name);
    } else {
        leaf::Set_Gadget_Text_NY(Dialog_XF(),Dialog_Id_XF(),Narrow_XF(&key),&copy);
    }
    Free_Wide_XF(copy);
}
void Image_XF(game_stl::String& key,const game_stl::String* image,bool bytes,int destroy_image=0) {
    float color[4];
    if(bytes) engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    else engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1.0f,1.0f,1.0f,1.0f);
    leaf::Set_Gadget_Image_By_Name_BS(Dialog_XF(),Dialog_Id_XF(),Narrow_XF(&key),Narrow_XF(image),color,2,1);
    if(destroy_image==1) game_stl::Tidy(const_cast<game_stl::String*>(image));
    if(destroy_image==2) leaf::Tidy_String_Member_Entry(const_cast<game_stl::String*>(image));

}
void* Behavior_XF(Planet_Object_XF* object,std::uint32_t kind) {
    // GameObjectClass slot 2; rcx=object, edx=behavior kind.
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->VTable[2])(object,kind);
}
void Ref_XF(void* object,std::size_t slot) {
    // signature from call site: 14011b970/14011be80 et al.; only rcx is defined.
    auto fn=(*reinterpret_cast<void(**const*)(void*)>(object))[slot];
    fn(object);
}
void Add_Type_XF(game_stl::Vector<Planet_Type_XF*>& types,Planet_Type_XF* value) {
    if(types.Last==types.End) leaf::Insert_Qword_SV(&types,types.Last,&value);
    else *types.Last++=value;
}
bool Special_Type_XF(Planet_Object_XF* object) {
    return ::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object));
}
struct Category_Counts_XF { std::uint64_t Masks[6]; std::int32_t Counts[6]{}; };
void Count_Type_XF(Category_Counts_XF& counts,Planet_Type_XF* type,bool ground_only) {
    const int end=ground_only?2:6;
    for(int i=0;i<end;++i) if((counts.Masks[i]&type->CategoryMask)!=0) ++counts.Counts[i];
}
void Count_Transport_XF(Planet_Object_XF* object,Category_Counts_XF& counts,game_stl::Vector<Planet_Type_XF*>& special) {
    if(object->TransportIndex==-1) return;
    auto* objects=static_cast<DynamicVectorClass<Planet_Object_XF*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
    if(!objects) return;
    for(std::int32_t i=0;i<objects->ActiveCount;++i) {
        Planet_Object_XF* child=objects->Vector[i];
        Planet_Type_XF* type=child->Type;
        Count_Type_XF(counts,type,true);
        if(Special_Type_XF(child)) Add_Type_XF(special,type);
    }
}
void Collect_Planet_Counts_XF(Planet_Data_XF* planet,Category_Counts_XF& counts,game_stl::Vector<Planet_Type_XF*>& special) {
    for(std::int32_t i=0;i<planet->GroundCount;++i) Count_Transport_XF(planet->GroundObjects[i],counts,special);
    for(std::int32_t i=0;i<planet->SpaceCount;++i) {
        Planet_Object_XF* object=planet->SpaceObjects[i];
        Count_Transport_XF(object,counts,special);
        if(object->TeamIndex!=-1) {
            DynamicVectorClass<Planet_Object_XF*> children{};
            children.VTable=reimpl::at<void>(0x140800488);
            leaf::Append_Contained_Objects_CF(object,&children,1);
            for(std::int32_t j=0;j<children.ActiveCount;++j) {
                auto* child=children.Vector[j];
                auto* type=child->Type;
                Count_Type_XF(counts,type,false);
                if(Special_Type_XF(child)) Add_Type_XF(special,type);
            }
            children.VTable=reimpl::at<void>(0x140800488);
            if(children.Vector) {
                if(children.IsAllocated) {
                    auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                    (*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,children.Vector);
                } else game_stl::Game_Delete(children.Vector,0);
            }
        }
        Planet_Type_XF* type=object->Type;
        // The carrier itself contributes only to space categories.
        for(int j=2;j<6;++j) if((counts.Masks[j]&type->CategoryMask)!=0) ++counts.Counts[j];
        if(Special_Type_XF(object)) Add_Type_XF(special,type);
    }
}
void Recharge_Indicator_XF(game_stl::String& key,game_stl::WString& text,Planet_Type_XF* type,float ratio,
                           std::int32_t index,std::uintptr_t icon_format,std::uintptr_t text_format,bool ground) {
    Format_Key_XF(key,icon_format,index);
    if(!type) {
        Clear_Image_XF(key); Show_XF(key,0);
        Format_Key_XF(key,text_format,index); Show_XF(key,0);
        return;
    }
    game_stl::String icon;
    leaf::Copy_String_Construct(&icon,&type->Icon);
    Image_XF(key,&icon,true,2);
    if(ground) { Show_XF(key,1); Reveal_XF(key); }
    else { Reveal_XF(key); Show_XF(key,1); }
    Format_Key_XF(key,text_format,index);
    leaf::Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140804ed0),static_cast<std::int32_t>(ratio*100.0f));
    Set_Text_XF(key,text); Show_XF(key,1);
}
} // namespace

namespace {
void Render_Planet_Preview_XF(Planet_Object_XF* object,game_stl::String& key,std::int32_t index) {
    void* memory=game_stl::Game_New(0x140);
    void* scene=memory?leaf::Construct_Rts_Scene_US(memory):nullptr;
    if(scene) Ref_XF(scene,0);
    // ModelClass slot 4, implementation 140264150: clone with rcx=model, edx=0.
    void* model=(*reinterpret_cast<void*(**const*)(void*,std::uint32_t)>(object->Model))[4](object->Model,0);
    if(model) Ref_XF(model,0);
    leaf::Set_Model_Animation_State_RO(model,0,0,1,0.0f,0.0f,0.0f,0);
    static_cast<Hierarchy_Model_XF*>(game::Get_Hierarchy_Model(model))->PreviewFlag=1;
    memory=game_stl::Game_New(0x48);
    void* camera=memory?leaf::Construct_Camera_BT(memory):nullptr;
    if(camera) Ref_XF(camera,0);
    // ModelClass slot 7 (140264a60) returns the 0x30-byte transform.
    auto* original=(*reinterpret_cast<const float*(**const*)(void*)>(model))[7](model);
    float matrix[12]; std::memcpy(matrix,original,sizeof(matrix));
    float angle=3.1415927410125732f*2.0f;
    angle=angle/360.0f;
    angle=angle*150.0f;
    float sine=foundation::Sine(angle);
    float cosine=foundation::Cosine(angle);
    for(int row=0;row<3;++row) {
        float a=matrix[row*4], b=matrix[row*4+1];
        matrix[row*4]=a*cosine+b*sine;
        matrix[row*4+1]=b*cosine-a*sine;
    }
    float position[3]={matrix[3],matrix[7],matrix[11]};
    // ModelClass slot 5, 140265fb0 -> alRenderable slot 11 (14013f7c0,
    // 14012c6a0). These implementations consume the matrix in rdx; xmm1/2
    // hold arithmetic temporaries, rather than additional arguments.
    (*reinterpret_cast<void(**const*)(void*,const float*)>(model))[5](model,matrix);
    float eye[3]={position[0]+0.0f,position[1]+35.5f,position[2]+15.0f};
    leaf::Translate_Camera_Local_BT(camera,eye);
    // Original local at rbp+0xc0 has 0xa8 bytes before the saved registers.
    float look_at[42];
    leaf::Look_At_Matrix_CH(look_at,eye,position,0.0f);
    leaf::Copy_Block48_LS_Entry(camera,reinterpret_cast<const std::uint32_t*>(look_at));
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,0,0.5f,-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,1,0.0f,-1);
    engine::graphics::Set_Game_Scene_Light_Intensity(scene,2,0.0f,-1);
    float ambient[3]={0.05f,0.05f,0.07f};
    engine::graphics::Set_Game_Scene_Ambient(scene,ambient,-1);
    float yaw=3.1415927410125732f*2.0f;
    float pitch=yaw;
    yaw=yaw/360.0f; pitch=pitch/360.0f;
    yaw=yaw*-30.0f; pitch=pitch*45.0f;
    leaf::Set_Light_Direction_Angles_BW(scene,0,yaw,pitch,-1);
    // signature from call site, 14011bd24 / 14011bd30: rcx=scene,
    // rdx=camera/model; earlier volatile registers have no defined arguments.
    (*reinterpret_cast<void(**const*)(void*,void*)>(scene))[8](scene,camera);
    (*reinterpret_cast<void(**const*)(void*,void*)>(scene))[5](scene,model);
    auto rendered=reimpl::original<std::uint64_t(*)(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uint8_t)>(0x14013ce10)(
        *reimpl::at<std::uintptr_t>(0x140a62550),*reimpl::at<std::uintptr_t>(0x140a62388),1,1,1);
    if(static_cast<std::uint8_t>(rendered)!=0) {
        // signature from call site 14011bd85: rcx=scene, edx=0.
        (*reinterpret_cast<void(**const*)(void*,std::uint32_t)>(scene))[10](scene,0);
        reimpl::original<std::uintptr_t(*)()>(0x14013ce40)();
        void* target=reimpl::original<void*(*)(void*)>(0x14013d250)(*reimpl::at<void*>(0x140a62550));
        void* resource=leaf::Copy_Texture_For_Format_PS(target,0);
        memory=game_stl::Game_New(0x20);
        void* texture=memory?leaf::TextureClass_Construct_OZ(memory,resource):nullptr;
        if(texture) Ref_XF(texture,0);
        Format_Key_XF(key,0x140816650,index);
        float color[4];
        engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
        engine::ui::Set_Named_Custom_Image(Dialog_XF(),Dialog_Id_XF(),&key,texture,color,1,1);

        Reveal_XF(key);
        engine::ui::Set_Named_Custom_Image_Scrolling(Dialog_XF(),Dialog_Id_XF(),&key,1);
        if(texture) Ref_XF(texture,1);
    }
    Ref_XF(scene,1);
    if(camera) Ref_XF(camera,1);
    Ref_XF(model,1);
}
} // namespace

namespace leaf {
void Update_Planet_Panel_XF(void* self,std::int32_t index) {
    auto* object=static_cast<Planet_Object_XF*>(self);
    Planet_Data_XF* planet=object->Planet;
    Planet_Type_XF* type=object->Type;
    auto* behavior=static_cast<Planet_Behavior_XF*>(Behavior_XF(object,3));
    game_stl::WString text;
    Empty_Wide_XF(text);
    game_stl::String key;
    game_stl::Construct_Empty(&key);
    if(&text!=&type->DisplayName) Assign_Wide_Text_TC(&text,type->DisplayName.c_str(),type->DisplayName.Size);
    Format_Key_XF(key,0x140816620,index); Set_Text_XF(key,text,false);
    Format_Key_XF(key,0x140816638,index); Set_Text_XF(key,text);
    const std::uintptr_t icon_keys[]={0x140816680,0x1408166b8,0x1408166e0,0x140816708};
    const std::uintptr_t icon_names[]={0x1408167b8,0x1408167d8,0x1408167f8,0x140816818};
    const std::uint64_t icon_lengths[]={26,24,28,29};
    for(int i=0;i<4;++i) {
        Format_Key_XF(key,icon_keys[i],index);
        game_stl::String icon;
        icon.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
        icon.Size=icon_lengths[i]; icon.Capacity=0x1f;
        std::memcpy(icon.Pointer,reimpl::at<const char>(icon_names[i]),icon.Size);
        icon.Pointer[icon.Size]=0;
        Image_XF(key,&icon,false); Free_Name_XF(icon); Reveal_XF(key);
    }
    Format_Key_XF(key,0x140816690,index);
    game_stl::String icon;
    Copy_String_Construct(&icon,&type->PlanetWeaponIcon);
    Image_XF(key,&icon,false,1); Reveal_XF(key);
    Format_Key_XF(key,0x140805c60,index);
    Image_XF(key,&type->PlanetAbilityIcon,false); Reveal_XF(key);
    const std::uint32_t max_ground=Count_230_Capped_At_5(planet);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140815660),planet->GroundLevel,max_ground);
    Format_Key_XF(key,0x1408166c8,index); Set_Text_XF(key,text);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140815660),planet->SpaceLevel,planet->MaxSpaceLevel);
    Format_Key_XF(key,0x1408166a0,index); Set_Text_XF(key,text);
    Category_Counts_XF counts;
    const std::uintptr_t category_names[]={0,0x140816838,0x140816840,0x140816848,0x140816850,0x140816860};
    for(int i=0;i<6;++i) {
        game_stl::String name;
        if(i==0) {
            name.Size=8; name.Capacity=15;
            std::memcpy(name.Buffer,"Infantry",9);
        } else {
            game_stl::Construct_Empty(&name);
            const char* value=reimpl::at<const char>(category_names[i]);
            Assign_String_TA(&name,value,std::strlen(value));
        }
        void* table=*reimpl::at<void*>(0x140b31020);
        // signature from call site 14011a351 and subsequent slot-1 calls:
        // rcx=conversion, rdx=name, r8=8-byte category mask output.
        (*reinterpret_cast<void(**const*)(void*,const void*,std::uint64_t*)>(table))[1](table,&name,&counts.Masks[i]);
        Free_Name_XF(name);
    }
    game_stl::Vector<Planet_Type_XF*> special{};
    Collect_Planet_Counts_XF(planet,counts,special);
    Format_Key_XF(key,0x1408166f0,index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),counts.Counts[2]+counts.Counts[3]+counts.Counts[4]+counts.Counts[5]);
    Set_Text_XF(key,text);
    Format_Key_XF(key,0x140816718,index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),counts.Counts[0]+counts.Counts[1]); Set_Text_XF(key,text);
    float income=reimpl::original<float(*)(void*,void*)>(0x1403f9610)(behavior,behavior->Owner);
    Format_Key_XF(key,0x140816668,index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816868),static_cast<double>(income));
    Set_Text_XF(key,text);
    void* recharge=Behavior_XF(object,6);
    float ground_ratio,space_ratio;
    auto* ground=static_cast<Planet_Type_XF*>(Get_First_Recharge_Entry_BU(recharge,object,0,&ground_ratio,nullptr,nullptr));
    auto* space=static_cast<Planet_Type_XF*>(Get_First_Recharge_Entry_BU(recharge,object,1,&space_ratio,nullptr,nullptr));
    Recharge_Indicator_XF(key,text,ground,ground?ground_ratio:0.0f,index,0x140816740,0x140816768,true);
    Recharge_Indicator_XF(key,text,space,space?space_ratio:0.0f,index,0x140816730,0x140816750,false);
    const std::int32_t hero_count=planet->HeroCount;
    if(hero_count!=0) {
        for(std::int32_t i=0;i<8;++i) {
            Format_String_UA(&key,"IDC_HERO%d_ICON%d",index,i);
            game_stl::String tooltip;
            game_stl::Construct_Empty(&tooltip);
            Assign_String_TA(&tooltip,"",0);
            bool set_tooltip=true;
            if(i<hero_count) {
                auto* hero=reimpl::original<Planet_Type_XF*(*)(void*,std::int32_t)>(0x1404b80b0)(planet,i);
                if(hero) {
                    Show_XF(key,1);
                    game_stl::String hero_icon;
                    Copy_String_Construct(&hero_icon,&hero->Icon);
                    Image_XF(key,&hero_icon,true,2); Reveal_XF(key);
                    game_stl::String name;
                    Copy_String_Construct(&name,&hero->InternalName);
                    Assign_String_TA(&tooltip,name.c_str(),name.Size);
                    Tidy_String_Member_Entry(&name);
                } else { Clear_Image_XF(key); Show_XF(key,0); set_tooltip=false; }
            } else { Clear_Image_XF(key); Show_XF(key,0); }
            if(set_tooltip) engine::ui::Set_Named_Custom_Image_Name(Dialog_XF(),Dialog_Id_XF(),&key,&tooltip);
            Free_Name_XF(tooltip);
        }
    }
    std::int32_t population=object->Type->PopulationCapacity;
    for(std::int32_t i=0;i<planet->GroundStructureCount;++i) population+=planet->GroundStructures[i]->Type->PopulationCapacity;
    for(std::int32_t i=0;i<planet->SpaceStructureCount;++i) population+=planet->SpaceStructures[i]->Type->PopulationCapacity;
    auto* base_type=static_cast<Planet_Type_XF*>(tiny::Planetary_Type_Through_Object(behavior,behavior->Owner));
    if(base_type) population+=base_type->PopulationCapacity;
    Format_Key_XF(key,0x1408183c0,index);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1407ffa20),population);
    Show_XF(key,1); Set_Text_XF(key,text);
    Render_Planet_Preview_XF(object,key,index);
    if(special.First) game_stl::Deallocate_Bytes(special.First,static_cast<std::uint64_t>(special.End-special.First)*8);
    game_stl::Tidy(&key);
    Free_Wide_XF(text);
}
REIMPL_REPLACE(0x140119830,leaf::Update_Planet_Panel_XF);
} // namespace leaf

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"

namespace {
struct Tactical_Object_XF;
struct Selection_Node_XF;
// GameObjectTypeClass fields from tactical update 14031b590.
struct Tactical_Type_XF {
    std::uint8_t Pad0[0x13];
    std::uint8_t CampaignOnly;
    std::uint8_t Pad14[0x8];
    std::uint8_t SpecialOnly;
    std::uint8_t Pad1d[0xb];
    std::uint8_t SingleObject;
    std::uint8_t Pad29[0x70f];
    game_stl::String* ScriptNames;
    std::int32_t ScriptCount;
    std::uint8_t Pad744[0x2ec];
    std::int32_t ProductionCategory;
    std::uint8_t Pada34[0xdec];
    game_stl::String Icon;
};
static_assert(offsetof(Tactical_Type_XF, CampaignOnly) == 0x13);
static_assert(offsetof(Tactical_Type_XF, SpecialOnly) == 0x1c);
static_assert(offsetof(Tactical_Type_XF, SingleObject) == 0x28);
static_assert(offsetof(Tactical_Type_XF, ScriptNames) == 0x738);
static_assert(offsetof(Tactical_Type_XF, ScriptCount) == 0x740);
static_assert(offsetof(Tactical_Type_XF, ProductionCategory) == 0xa30);
static_assert(offsetof(Tactical_Type_XF, Icon) == 0x1820);
// Queue at GameObjectClass+0xf8.
struct Tactical_Queue_XF {
    std::uint8_t Pad0[0x20];
    Tactical_Object_XF** Objects;
    std::int32_t Count;
};
static_assert(offsetof(Tactical_Queue_XF, Objects)==0x20);
static_assert(offsetof(Tactical_Queue_XF, Count) == 0x28);
// Optional component at object+0x210; kind 7 gets temporary list membership.
struct Tactical_Component_XF {
    std::uint8_t Pad0[0x8];
    std::int32_t Kind;
};
static_assert(offsetof(Tactical_Component_XF, Kind) == 0x8);
// GameObjectClass fields read by tactical buttons; membership subobject is +0x18.
struct Tactical_Object_XF {
    void** VTable;
    std::uint8_t Pad8[0x10];
    std::uint8_t Membership[8];
    std::uint8_t Pad20[0xd0];
    void* AbilityState;
    Tactical_Queue_XF* Queue;
    std::uint8_t Pad100[0x10];
    void* LinkedOwner;
    std::uint8_t Pad118[0xf8];
    Tactical_Component_XF* Component;
    std::uint8_t Pad218[0x98];
    Tactical_Object_XF* ParentObject;
    std::uint8_t Pad2b8[0x82];
    std::int8_t FilteredIndex;
    std::uint8_t Pad33b[0x7];
    std::int8_t RechargeIndex;
    std::uint8_t Pad343[0x5];
    std::int8_t ProductionIndex;
    std::uint8_t Pad349[0x12];
    std::int8_t TacticalBuildIndex;
    std::uint8_t Pad35c[0x1c];
    std::int8_t AbilityIndex;
    std::uint8_t Pad379[0x27];
    std::uint8_t SelectionFlags;
    std::uint8_t Pad3a1[0x6];
    std::uint8_t SpecialAbility;
};
static_assert(offsetof(Tactical_Object_XF, VTable) == 0x0);
static_assert(offsetof(Tactical_Object_XF, Membership) == 0x18);
static_assert(offsetof(Tactical_Object_XF, AbilityState) == 0xf0);
static_assert(offsetof(Tactical_Object_XF, Queue) == 0xf8);
static_assert(offsetof(Tactical_Object_XF, LinkedOwner) == 0x110);
static_assert(offsetof(Tactical_Object_XF, Component) == 0x210);
static_assert(offsetof(Tactical_Object_XF, ParentObject) == 0x2b0);
static_assert(offsetof(Tactical_Object_XF, FilteredIndex) == 0x33a);
static_assert(offsetof(Tactical_Object_XF, RechargeIndex) == 0x342);
static_assert(offsetof(Tactical_Object_XF, ProductionIndex) == 0x348);
static_assert(offsetof(Tactical_Object_XF, TacticalBuildIndex) == 0x35b);
static_assert(offsetof(Tactical_Object_XF, AbilityIndex) == 0x378);
static_assert(offsetof(Tactical_Object_XF, SelectionFlags) == 0x3a0);
static_assert(offsetof(Tactical_Object_XF, SpecialAbility) == 0x3a7);
// Intrusive list node: next +8, object membership pointer +0x18.
struct Selection_Node_XF {
    Selection_Node_XF* Previous;
    Selection_Node_XF* Next;
    std::uint8_t Pad10[0x8];
    void* Membership;
};
static_assert(offsetof(Selection_Node_XF, Previous) == 0x0);
static_assert(offsetof(Selection_Node_XF, Next) == 0x8);
static_assert(offsetof(Selection_Node_XF, Membership) == 0x18);
// Player selection list and tracker returned by 1402ad080.
struct Selection_List_XF {
    std::uint8_t Pad0[0x8];
    Selection_Node_XF Sentinel;
    std::uint8_t Pad28[0x8];
    std::int32_t Count;
    std::uint8_t Pad34[0x4];
    std::int32_t CursorIndex;
    std::uint8_t Pad3c[0x4];
    Selection_Node_XF* Cursor;
};
static_assert(offsetof(Selection_List_XF, Sentinel) == 0x8);
static_assert(offsetof(Selection_List_XF, Count) == 0x30);
static_assert(offsetof(Selection_List_XF, CursorIndex) == 0x38);
static_assert(offsetof(Selection_List_XF, Cursor) == 0x40);
static_assert(sizeof(Selection_List_XF) == 0x48);
// Current player from 140294a40. This owns the faction and tactical production queue.
struct Tactical_Player_XF {
    std::uint8_t Pad0[0x68];
    void* Faction;
    std::uint8_t Pad70[0x330];
    void* ProductionTracker;
    std::uint8_t Pad3a8[0xa4];
    std::int32_t Ability41Count;
};
static_assert(offsetof(Tactical_Player_XF, Faction) == 0x68);
static_assert(offsetof(Tactical_Player_XF, ProductionTracker) == 0x3a0);
static_assert(offsetof(Tactical_Player_XF, Ability41Count) == 0x44c);
// Global singleton 140b15418; slot 28 returns game mode.
struct Tactical_Singleton_XF {
    void** VTable;
    std::uint8_t Pad8[0x10];
    void* Selections;
};
static_assert(offsetof(Tactical_Singleton_XF, VTable) == 0x0);
static_assert(offsetof(Tactical_Singleton_XF, Selections) == 0x18);
// Tactical panel: 77 adjacent 0x18-byte ability vectors in each bank.
struct Tactical_Panel_XF {
    std::uint8_t Pad0[0x10f4];
    float PreviewPosition[3];
    std::uint8_t Pad1100[0x88];
    DynamicVectorClass<Tactical_Object_XF*> Primary[77];
    DynamicVectorClass<Tactical_Object_XF*> Secondary[77];
    std::uint8_t Pad1ff8[0x44];
    std::int32_t NonemptyGroups;
    std::uint8_t Pad2040[0x1];
    std::uint8_t ReservedButtons;
    std::uint8_t BuildMode;
    std::uint8_t Pad2043[0x5];
    Tactical_Object_XF* BuildObject;
    std::uint8_t Pad2050[0x40];
    std::int32_t SelectedPrimary;
    std::int32_t SelectedSecondary;
    Tactical_Object_XF* SelectedObject;
    std::uint8_t Pad20a0[0xc];
    std::uint8_t RestoreSelected;
    std::uint8_t Pad20ad[0x65b];
    game_stl::String PrimaryPlayerKey;
    game_stl::String SecondaryPlayerKey;
    std::uint8_t Pad2748[0x58];
    void* PreviewModel;
    std::uint8_t Pad27a8[0x33d];
    std::uint8_t AlternateMode;
    std::uint8_t Pad2ae6[0xa];
    std::uint8_t SpecialMode;
};
static_assert(offsetof(Tactical_Panel_XF, PreviewPosition) == 0x10f4);
static_assert(offsetof(Tactical_Panel_XF, Primary) == 0x1188);
static_assert(offsetof(Tactical_Panel_XF, Secondary) == 0x18c0);
static_assert(offsetof(Tactical_Panel_XF, NonemptyGroups) == 0x203c);
static_assert(offsetof(Tactical_Panel_XF, ReservedButtons) == 0x2041);
static_assert(offsetof(Tactical_Panel_XF, BuildMode) == 0x2042);
static_assert(offsetof(Tactical_Panel_XF, BuildObject) == 0x2048);
static_assert(offsetof(Tactical_Panel_XF, SelectedPrimary) == 0x2090);
static_assert(offsetof(Tactical_Panel_XF, SelectedSecondary) == 0x2094);
static_assert(offsetof(Tactical_Panel_XF, SelectedObject) == 0x2098);
static_assert(offsetof(Tactical_Panel_XF, RestoreSelected) == 0x20ac);
static_assert(offsetof(Tactical_Panel_XF, PrimaryPlayerKey) == 0x2708);
static_assert(offsetof(Tactical_Panel_XF, SecondaryPlayerKey) == 0x2728);
static_assert(offsetof(Tactical_Panel_XF, PreviewModel) == 0x27a0);
static_assert(offsetof(Tactical_Panel_XF, AlternateMode) == 0x2ae5);
static_assert(offsetof(Tactical_Panel_XF, SpecialMode) == 0x2af0);
// StackStruct: stride 0x38 from 14031c7a0 and grouping helper 1402de9f0.
struct Ability_Group_XF {
    std::int32_t Ability;
    std::uint8_t Pad4[0x4];
    void* Type;
    void* ObjectsVTable;
    Tactical_Object_XF** Objects;
    std::int32_t ObjectCount;
    std::uint32_t CapacityFlags;
    std::int32_t ButtonCount;
    std::int32_t State;
    std::uint8_t Collapsed;
};
static_assert(offsetof(Ability_Group_XF, Ability) == 0x0);
static_assert(offsetof(Ability_Group_XF, Type) == 0x8);
static_assert(offsetof(Ability_Group_XF, ObjectsVTable) == 0x10);
static_assert(offsetof(Ability_Group_XF, Objects) == 0x18);
static_assert(offsetof(Ability_Group_XF, ObjectCount) == 0x20);
static_assert(offsetof(Ability_Group_XF, CapacityFlags) == 0x24);
static_assert(offsetof(Ability_Group_XF, ButtonCount) == 0x28);
static_assert(offsetof(Ability_Group_XF, State) == 0x2c);
static_assert(offsetof(Ability_Group_XF, Collapsed) == 0x30);
static_assert(sizeof(Ability_Group_XF)==0x38);
// MSVC tree node, allocation 0x30; type pointer key and dword count.
struct Type_Count_Node_XF {
    Type_Count_Node_XF* Left;
    Type_Count_Node_XF* Parent;
    Type_Count_Node_XF* Right;
    std::uint8_t Color;
    std::uint8_t Nil;
    std::uint8_t Pad1a[0x6];
    std::uintptr_t Key;
    std::int32_t Count;
};
static_assert(offsetof(Type_Count_Node_XF, Left) == 0x0);
static_assert(offsetof(Type_Count_Node_XF, Parent) == 0x8);
static_assert(offsetof(Type_Count_Node_XF, Right) == 0x10);
static_assert(offsetof(Type_Count_Node_XF, Color) == 0x18);
static_assert(offsetof(Type_Count_Node_XF, Nil) == 0x19);
static_assert(offsetof(Type_Count_Node_XF, Key) == 0x20);
static_assert(offsetof(Type_Count_Node_XF, Count) == 0x28);

struct Type_Count_Tree_XF { Type_Count_Node_XF* Head; std::uint64_t Size; };
static_assert(sizeof(Type_Count_Tree_XF)==16);
struct Tree_Position_XF { Type_Count_Node_XF* Parent; std::uint32_t Side; std::uint32_t Padding; };
static_assert(offsetof(Tree_Position_XF,Parent)==0);
static_assert(offsetof(Tree_Position_XF,Side)==8);
Tactical_Object_XF* Selection_Object_XF(Selection_Node_XF* node) {
    return node->Membership?reinterpret_cast<Tactical_Object_XF*>(static_cast<std::uint8_t*>(node->Membership)-0x18):nullptr;
}
Tactical_Player_XF* Current_Player_XF() { return static_cast<Tactical_Player_XF*>(leaf::Current_Pointer(::players::Primary_Field<void>())); }
Tactical_Type_XF* Effective_Type_XF(Tactical_Object_XF* object) {
    return static_cast<Tactical_Type_XF*>(leaf::GameObject_Get_Effective_Type_OV(object));
}
std::int32_t Button_Count_XF(std::int32_t id) {
    return Owned_Named_Category_Count(id);
}
void* Button_XF(std::int32_t id) {
    return engine::ui::Named_Binding(id);
}
// GUI slot calls use rule 6 where no shared class declaration is available.
// signature from call site: rcx=widget; edx/dl=flag at 14031cb04 et al.
template <class Flag>
void Widget_Flag_XF(void* widget,std::size_t slot,Flag flag) {
    (*reinterpret_cast<void(**const*)(void*,Flag)>(widget))[slot](widget,flag);
}
void Widget_Text_XF(void* widget,void* text,std::uint8_t flag,std::uint32_t last) {
    // signature from call site 14031ccbc: rcx=widget, rdx=text, r8b=1, r9d=0.
    (*reinterpret_cast<void(**const*)(void*,void*,std::uint8_t,std::uint32_t)>(widget))[41](widget,text,flag,last);
}
void Widget_Pointer_XF(void* widget,std::size_t slot,void* pointer) {
    // signature from call site 14031cb69 et al.: rcx=widget, rdx=pointer.
    (*reinterpret_cast<void(**const*)(void*,void*)>(widget))[slot](widget,pointer);
}
void* Tactical_Behavior_XF(Tactical_Object_XF* object,std::uint32_t kind) {
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->VTable[2])(object,kind);
}
std::int32_t Type_Ability_XF(void* type,std::int32_t which) {
    return static_cast<std::int32_t>(collision::Type_Behavior_Index(type,static_cast<std::int32_t>(which)));
}
bool Ability_State_Test_XF(void* state,std::uintptr_t address) {
    // Both private state predicates use rcx only and return AL.
    if(address==0x140380bb0) return ::leaf::Ratio_104_Below_Limit_Entry(state);
    return ::leaf::Ratio_110_At_Most_Limit_Entry(state);
}
bool Registry_Ability_Test_XF(std::uintptr_t address,std::int32_t ability) {
    if(address==0x14043fa50) return engine::ability::Flag28(engine::ability::Table_As<void>(),ability);
    if(address==0x14043fa30) return engine::ability::Flag2c(engine::ability::Table_As<void>(),ability);
    return engine::ability::Flag2a(engine::ability::Table_As<void>(),ability);
}
std::int32_t Filter_Ability_XF(Tactical_Object_XF* object,void* type,std::int32_t which) {
    if(object->SpecialAbility) return 76;
    std::int32_t ability=Type_Ability_XF(type,which);
    if(!ability) return 0;
    void* state=object->AbilityState;
    if(state && leaf::Has_Unit_Ability_VO(object,ability) &&
       ((Ability_State_Test_XF(state,0x140380bb0) && Registry_Ability_Test_XF(0x14043fa50,ability)) ||
        (Ability_State_Test_XF(state,0x140380b10) && Registry_Ability_Test_XF(0x14043fa30,ability)))) ability=0;
    else if(ability==1 && state && (leaf::Ratio_108_Below_Limit(state)||leaf::Ratio_100_Below_Limit(state))) ability=0;
    if(!leaf::Object_Owner_Permitted_NF(object,ability)) return 0;
    if(ability==65 && Current_Player_XF()->Ability41Count<1) return 0;
    return ability;
}
void Increment_Type_Count_XF(Type_Count_Tree_XF& tree,void* type) {
    const auto key=reinterpret_cast<std::uintptr_t>(type);
    auto* node=tree.Head->Parent;
    auto* lower=tree.Head;
    while(!node->Nil) {
        if(node->Key<key) node=node->Right;
        else { lower=node; node=node->Left; }
    }
    if(!lower->Nil && !(key<lower->Key)) { ++lower->Count; return; }
    Tree_Position_XF position{tree.Head->Parent,0,0};
    node=tree.Head->Parent; lower=tree.Head;
    while(!node->Nil) {
        position.Parent=node;
        if(node->Key<key) { position.Side=0; node=node->Right; }
        else { position.Side=1; lower=node; node=node->Left; }
    }
    if(lower->Nil || key<lower->Key) {
        if(tree.Size==0x555555555555555ull) leaf::Throw_Vector_Too_Long_RZ();
        auto* added=static_cast<Type_Count_Node_XF*>(game_stl::Game_New(0x30));
        added->Key=key; added->Count=0;
        added->Left=added->Parent=added->Right=tree.Head;
        added->Color=0; added->Nil=0;
        lower=static_cast<Type_Count_Node_XF*>(leaf::Insert_Tree_Node_QI(&tree,&position,added));
    }
    lower->Count=1;
}
std::int32_t Ability_Button_State_XF(Tactical_Object_XF* object,std::int32_t ability) {
    void* type=Effective_Type_XF(object);
    if(!type || !leaf::Has_Unit_Ability_VO(object,ability)) return 0;
    void* behavior=nullptr;
    bool use_behavior=false;
    if(object->AbilityIndex!=-1 &&
       (Registry_Ability_Test_XF(0x14043fa90,ability)||object->ProductionIndex==-1)) {
        behavior=Tactical_Behavior_XF(object,70); use_behavior=true;
    } else {
        void* production=Tactical_Behavior_XF(object,22);
        if(production && object->LinkedOwner) {
            auto* linked=static_cast<Tactical_Object_XF*>(leaf::Get_First_Node_Link(object->LinkedOwner));
            if(linked->AbilityIndex!=-1) { behavior=Tactical_Behavior_XF(linked,70); use_behavior=true; }
        }
    }
    if(use_behavior && behavior && !leaf::Slot_Value_Nonpositive(behavior,ability)) {
        leaf::Ability_Recharge_Fraction_Remaining(behavior,ability); return 3;
    }
    if(!leaf::Can_Perform_Object_Action_VN(object,ability,0,1)) return 4;
    bool enabled=leaf::Is_Unit_Ability_Enabled_VU(object,ability,1);
    leaf::Is_Ability_Available_VR(object,ability);
    return enabled?2:1;
}
void Append_Ability_Object_XF(DynamicVectorClass<Tactical_Object_XF*>& vector,Tactical_Object_XF* object) {
    if(vector.VectorMax<=vector.ActiveCount) {
        std::int32_t step=vector.VectorMax/10;
        if(step<10) step=10;
        leaf::Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(vector.VectorMax+step),0,1);
    }
    vector.Vector[vector.ActiveCount]=object;
    ++vector.ActiveCount;
}
std::uint32_t Gather_Ability_Groups_XF(Tactical_Panel_XF* panel,Selection_List_XF* list,
                                     DynamicVectorClass<Ability_Group_XF>& groups,Type_Count_Tree_XF& counts) {
    std::uint32_t total=0;
    auto* end=&list->Sentinel;
    for(auto* node=end->Next;node!=end;node=node->Next) {
        auto* object=Selection_Object_XF(node);
        if(!object) continue;
        auto* type=Effective_Type_XF(object);
        if(!type) continue;
        bool include;
        if(object->ProductionIndex==-1) {
            if(object->ParentObject && object->ParentObject->ProductionIndex!=-1 && Effective_Type_XF(object->ParentObject)->SingleObject) continue;
            include=true;
        } else include=type->SingleObject!=0;
        if(object->FilteredIndex!=-1 || !include) continue;
        void* key=Effective_Type_XF(object);
        std::int32_t ability=Filter_Ability_XF(object,key,0);
        std::int32_t state=ability?Ability_Button_State_XF(object,ability):0;
        ++total;
        Append_Ability_Object_XF(panel->Primary[ability],object);
        Append_Ability_Object_XF(panel->Secondary[ability],object);
        leaf::Add_Object_Record_PK(panel,&groups,static_cast<std::uint32_t>(ability),key,object,state);
        Increment_Type_Count_XF(counts,key);
        void* second_type=Effective_Type_XF(object);
        std::int32_t second=Filter_Ability_XF(object,second_type,1);
        if(second) Append_Ability_Object_XF(panel->Secondary[second],object);
    }
    return total;
}
} // namespace

namespace {
void Production_Build_Mode_XF(Tactical_Panel_XF* panel,Tactical_Object_XF* object) {
    panel->BuildMode=1; panel->BuildObject=object;
    if(!object) { leaf::Update_Production_Icons_TF(); return; }
    auto* owner=Current_Player_XF();
    void* faction=owner->Faction;
    auto* type=Effective_Type_XF(object);
    std::int32_t available=Button_Count_XF(0x109);
    const auto count=static_cast<std::int32_t>(leaf::Production_Option_Count_BW(type,faction));
    std::int32_t next=panel->AlternateMode||panel->SpecialMode?0x10b:0x109;
    std::int32_t lookup=next;
    std::int32_t displayed=0;
    for(std::int32_t i=0;i<count && displayed<available;++i) {
        auto* option=static_cast<Tactical_Type_XF*>(leaf::Production_Option_At_BW(type,faction,i));
        if(!option) continue;
        const auto flags=*engine::modes::Manager_Field<std::uint32_t,0xdc>();
        if(option->CampaignOnly==1 && !(flags&1)) continue;
        if(option->SpecialOnly==1 && !(flags&4)) continue;
        if(!leaf::Can_Build_Type_VY(owner,option)) continue;
        bool enabled=leaf::Can_Build_Type_WS(owner,option,0,nullptr,nullptr);
        std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        auto* singleton=*engine::modes::Manager_Field<Tactical_Singleton_XF*,0x38>();
        if(singleton) {
            // signature from call site 14031bfae: rcx=singleton, returns eax.
            mode=reinterpret_cast<std::int32_t(*)(void*)>(singleton->VTable[28])(singleton);
        }
        if(mode==1) {
            void* behavior=Tactical_Behavior_XF(object,69);
            if(behavior && tiny::Dword_Field_Equals<0x3c,0>(behavior)) enabled=false;
        }
        auto* queue=owner->ProductionTracker;
        const bool allowed=queue && reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x140497510)(
            queue,option->ProductionCategory)<engine::config::Current_Production_Configuration().Queue_Limit;
        void* button=Button_XF(lookup);
        if(!button) break;
        Widget_Pointer_XF(button,72,nullptr);
        Widget_Text_XF(button,nullptr,1,0);
        leaf::Update_Object_Button_WO(panel,option,&next,static_cast<std::uint8_t>(enabled),*engine::config::Game_Constants_Field<std::int32_t,0x121f0>()+0x108,1,static_cast<std::uint8_t>(allowed));
        ++displayed;
        lookup=next;
    }
    leaf::Update_Production_Icons_TF();
}
std::uint32_t Collapse_Ability_Groups_XF(Tactical_Panel_XF* panel,DynamicVectorClass<Ability_Group_XF>& groups,
                                       std::uint32_t total,std::int32_t available) {
    panel->NonemptyGroups=0;
    for(int i=0;i<77;++i) {
        const auto count=panel->Primary[i].ActiveCount;
        if(count&1) ++total;
        if(count>0) ++panel->NonemptyGroups;
    }
    while(available<static_cast<std::int32_t>(total)) {
        if(groups.ActiveCount<1) break;
        Ability_Group_XF* largest=nullptr;
        std::int32_t count=1;
        const auto size=groups.ActiveCount;
        for(std::int32_t i=0;i<size;++i) {
            auto* group=&groups.Vector[i];
            if(count<group->ButtonCount && !group->Collapsed) { largest=group; count=group->ButtonCount; }
        }
        if(!largest) break;
        largest->Collapsed=1;
        total+=static_cast<std::uint32_t>(1-count);
    }
    return total;
}
std::int32_t Update_Group_Button_XF(Tactical_Panel_XF* panel,Ability_Group_XF* group,std::int64_t item,
                            std::int32_t ability,std::int32_t slot,bool temporary_members,
                            float& first_height,float& second_height) {
    Tactical_Object_XF* object=group->Objects[item];
    void* type=group->Type;
    const auto secondary=static_cast<std::int32_t>(leaf::Get_Usable_Unit_Ability_VX(panel,object,&type,1));
    void* button=Button_XF(slot+0x109);
    void* primary_widget=Button_XF(slot+0x139);
    void* secondary_widget=Button_XF(slot+0x169);
    Widget_Flag_XF(button,15,0u);
    Widget_Flag_XF(button,16,0u);
    game_stl::String icon;
    leaf::Copy_String_Construct(&icon,&static_cast<Tactical_Type_XF*>(type)->Icon);
    const char* image=icon.Size?icon.c_str():reimpl::at<const char>(0x140800888);
    // signature from call site 14031cb52: rcx=button, rdx=image text.
    (*reinterpret_cast<void(**const*)(void*,const char*)>(button))[22](button,image);
    // The vtable is captured before the direct accessor, as at 14031cb58.
    auto* table=*static_cast<void***>(button);
    void* property=reimpl::original<void*(*)(void*)>(0x14034c030)(button);
    reinterpret_cast<void(*)(void*,void*)>(table[72])(button,property);
    leaf::Set_Pointer_Slot_RX(button,object,0);
    leaf::Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(ability)),1);
    leaf::Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(secondary)),2);
    float color[4];
    engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    if(temporary_members && (!object->Queue||object->Queue->Count==0))
        engine::graphics::Set_Color_From_Bytes(color,230,230,40,255);
    Widget_Pointer_XF(button,2,color);
    bool restricted=leaf::Has_Restricted_Unit_VU(panel,object);
    if(restricted) {
        table=*static_cast<void***>(button);
        property=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14034c3f0)(button,0);
        reinterpret_cast<void(*)(void*,void*)>(table[26])(button,property);
    } else Widget_Pointer_XF(button,26,nullptr);
    // signature from call site 14031cc58/14031cd09: edx=displayed count.
    const auto count=group->Collapsed?group->ButtonCount:1;
    (*reinterpret_cast<void(**const*)(void*,std::int32_t)>(button))[61](button,count);
    if(group->Collapsed) {
        // Buffer at rbp+0x30 has 0x68 bytes before the next local; formatter
        // receives a six-wide-character bound, matching 14031cc72.
        wchar_t buffer[52];
        leaf::Format_Wide_Counted_IY(buffer,6,L"x%d",group->ButtonCount);
        game_stl::WString label;
        Empty_Wide_XF(label);
        leaf::Assign_Wide_Text_TC(&label,buffer,std::wcslen(buffer));
        Widget_Text_XF(button,&label,1,0);
        Free_Wide_XF(label);
    } else Widget_Text_XF(button,nullptr,1,0);
    float first=leaf::Update_Ability_Button_WO(panel,button,object,ability,0);
    float second=leaf::Update_Ability_Button_WO(panel,button,object,secondary,1);
    if(!(second>second_height)) second=second_height;
    if(!(first>first_height)) first=first_height;
    first_height=first; second_height=second;
    Widget_Text_XF(button,nullptr,0,0);
    if(!group->Collapsed) {
        bool show_recharge=false;
        float progress;
        float recharge=0.0f;
        if(object->ProductionIndex==-1) {
            progress=leaf::Get_Clamped_Progress_BW(object);
            if(object->RechargeIndex!=-1) {
                recharge=leaf::Clamped_Ratio_Of_Child_Value_Entry(object);
                void* state=object->AbilityState;
                if(state) {
                    if(leaf::Ratio_100_Below_Limit(state)) recharge=0.0f;
                    if(leaf::Ratio_108_Below_Limit(state)) recharge=0.0f;
                }
                show_recharge=true;
            }
        } else progress=leaf::Mean_Aggregate_Value_CA(Tactical_Behavior_XF(object,22));
        const auto steps=reimpl::original<std::int32_t(*)(void*)>(0x14034c440)(primary_widget);
        float value=std::ceil(static_cast<float>(steps)*progress);
        Widget_Flag_XF(primary_widget,15,0u);
        leaf::Change_Selection_Index_CQ(primary_widget,_mm_cvttss_si32(_mm_set_ss(value)));
        if(show_recharge) { Widget_Flag_XF(secondary_widget,15,0u); leaf::Set_Component_Progress_CB(secondary_widget,recharge); }
    } else {
        Widget_Flag_XF(primary_widget,15,std::uint8_t{1});
        Widget_Flag_XF(secondary_widget,15,std::uint8_t{1});
    }

    Free_Name_XF(icon);
    return secondary;
}
void Render_Ability_Groups_XF(Tactical_Panel_XF* panel,DynamicVectorClass<Ability_Group_XF>& groups,
                              std::int32_t available,std::uint32_t& slot,bool temporary_members) {
    for(std::int32_t ability=0;ability<77;++ability) {
        std::int32_t last_secondary=0;
        if(available<=static_cast<std::int32_t>(slot)) break;
        bool any=false,primary_enabled=true,secondary_enabled=true;
        float first_height=0.0f,second_height=0.0f;
        const std::int32_t first_row=static_cast<std::int32_t>(slot)/2;
        for(std::int32_t i=0;i<groups.ActiveCount;++i) {
            if(available<=static_cast<std::int32_t>(slot)) break;
            Ability_Group_XF* group=&groups.Vector[i];
            if(group->Ability!=ability) continue;
            const auto count=group->ButtonCount;
            for(std::int64_t j=0;j<count;++j) {
                auto* object=group->Objects[j];
                void* type=object?Effective_Type_XF(object):nullptr;
                last_secondary=Filter_Ability_XF(object,type,1);
                if(!leaf::Is_Ability_Available_VR(object,ability)) primary_enabled=false;
                if(!leaf::Is_Ability_Available_VR(object,last_secondary)) secondary_enabled=false;
                if(!primary_enabled&&!secondary_enabled) break;
            }
            const std::int64_t displayed=group->Collapsed?1:count;
            for(std::int64_t j=0;j<displayed;++j) {
                last_secondary=Update_Group_Button_XF(panel,group,j,ability,static_cast<std::int32_t>(slot),temporary_members,first_height,second_height);
                ++slot; any=true;
                if(available<=static_cast<std::int32_t>(slot)) break;
            }
        }
        if(any) {
            const std::int32_t last_row=static_cast<std::int32_t>(slot-1)/2;
            for(std::int32_t row=first_row;row<=last_row;++row) {
                void* widget=Button_XF(row+0x199);
                if(!widget)continue; // Optional decorative border, independent of the ability button.
                std::uint8_t frame=first_row==last_row?0:row==first_row?1:row==last_row?3:2;
                auto* table=*static_cast<void***>(widget);
                void* image=static_cast<void*>(const_cast<char*>(statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), frame)));
                // signature from call site 14031cfb2: rcx=widget, rdx=image,
                // r8d=0; slot 20 has an additional flag argument.
                reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(table[20])(widget,image,0);
                Widget_Flag_XF(widget,15,0u);
            }
            leaf::Update_Ability_Buttons_WS(panel,last_row+first_row,ability,static_cast<std::uint32_t>(last_secondary),first_height,second_height,static_cast<std::uint8_t>(primary_enabled),static_cast<std::uint8_t>(secondary_enabled));
        }
        if(slot&1) {
            void* button=Button_XF(static_cast<std::int32_t>(slot)+0x109);
            void* progress=Button_XF(static_cast<std::int32_t>(slot)+0x139);
            leaf::Set_Pointer_Slot_RX(button,nullptr,0);
            Widget_Flag_XF(button,15,std::uint8_t{1});
            // signature from call site 14031d056: rcx=button, xmm1=1.0f,
            // r8d=0. rdx holds the vtable address as scratch, per rule 6.
            (*reinterpret_cast<void(**const*)(void*,float,std::uint32_t)>(button))[30](button,1.0f,0);
            Widget_Flag_XF(progress,15,std::uint8_t{1});
            ++slot;
        }
    }
}
} // namespace

namespace leaf {
void Update_Tactical_Selection_XF(void* self) {
    auto* panel=static_cast<Tactical_Panel_XF*>(self);
    std::int32_t available=Button_Count_XF(0x109);
    Button_Count_XF(0x139);
    std::uint32_t slot=0;
    leaf::Hide_Panel_Widgets_TB(panel);
    if(panel->ReservedButtons||panel->AlternateMode||panel->SpecialMode) { available-=2; slot=2; }
    const auto id=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* singleton=*engine::modes::Manager_Field<Tactical_Singleton_XF*,0x38>();
    auto* list=static_cast<Selection_List_XF*>(static_cast<void*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(singleton->Selections),id)));
    bool temporary_members=false;
    if(list->Count==1) {
        if(list->CursorIndex==-1) { list->CursorIndex=0; list->Cursor=list->Cursor->Next; }
        else if(list->CursorIndex!=0) { list->CursorIndex=0; list->Cursor=list->Sentinel.Next; }
        auto* object=Selection_Object_XF(list->Cursor);
        auto* queue=object->Queue;
        if(queue) for(std::int32_t i=0;i<queue->Count;++i) {
            auto* child=queue->Objects[i];
            if(child&&child->Component&&child->Component->Kind==7) {
                if(leaf::Attach_Intrusive_Membership_BP(list,&child->Membership,1)==1) Ref_XF(child,0);
                temporary_members=true;
            }
        }
    }
    void* widget=Button_XF(0xe1);
    void* matched=leaf::Find_Named_Element_Entry((&engine::factions::Primary()),&panel->SecondaryPlayerKey);
    bool translated=false;
    if(matched==Current_Player_XF()->Faction) Widget_Flag_XF(widget,96,0u);
    else {
        matched=leaf::Find_Named_Element_Entry((&engine::factions::Primary()),&panel->PrimaryPlayerKey);
        if(matched==Current_Player_XF()->Faction) Widget_Flag_XF(widget,96,1u);
        else {
            Widget_Flag_XF(widget,96,2u);
            void* target=*engine::tutorial::Field<void*>(0xd8);
            if(!engine::application::Base_Title()&&target&&leaf::Target_Field_2f4_Not_Minus_One(target)) {
                leaf::Set_Flag_Pair(panel->PreviewModel,0);
                float transform[12]={1,0,0,panel->PreviewPosition[0],0,1,0,panel->PreviewPosition[1],0,0,1,panel->PreviewPosition[2]};
                // ModelClass slot 5, 140265fb0: matrix argument in rdx.
                (*reinterpret_cast<void(**const*)(void*,const float*)>(panel->PreviewModel))[5](panel->PreviewModel,transform);
                translated=true;
            }
        }
    }
    if(!translated&&!engine::application::Base_Title()) leaf::Set_Flag_Pair(panel->PreviewModel,1);
    void* player=Current_Player_XF()->Faction;
    auto* end=&list->Sentinel;
    for(auto* node=end->Next;node!=end;node=node->Next) {
        auto* object=Selection_Object_XF(node);
        if(object->SelectionFlags&0x42) continue;
        auto* type=object?Effective_Type_XF(object):nullptr;
        bool blocked=object->TacticalBuildIndex!=-1;
        if(!blocked) for(std::int32_t i=0;i<type->ScriptCount;++i) {
            if(_stricmp(type->ScriptNames[i].c_str(),"TACTICAL_BUILD_OBJECTS")==0) { blocked=true; break; }
        }
        if(type&&leaf::Production_Option_Count_BW(type,player)>0&&!blocked) {
            if(!temporary_members) { Production_Build_Mode_XF(panel,object); return; }
            break;
        }
    }
    panel->BuildMode=0; panel->BuildObject=nullptr;
    leaf::Update_Production_Icons_TF();
    Type_Count_Tree_XF counts;
    counts.Size=0;
    counts.Head=static_cast<Type_Count_Node_XF*>(game_stl::Game_New(0x30));
    counts.Head->Left=counts.Head->Parent=counts.Head->Right=counts.Head;
    counts.Head->Color=counts.Head->Nil=1;
    DynamicVectorClass<Ability_Group_XF> groups{};
    leaf::Install_Ability_Group_Vector_Table_OQ(&groups);
    for(std::int32_t i=0;i<77;++i) { panel->Primary[i].ActiveCount=0; panel->Secondary[i].ActiveCount=0; }
    const auto total=Gather_Ability_Groups_XF(panel,list,groups,counts);
    Collapse_Ability_Groups_XF(panel,groups,total,available);
    Render_Ability_Groups_XF(panel,groups,available,slot,temporary_members);
    if(panel->RestoreSelected) {
        auto restore=[&](std::int32_t ability) {
            auto& vector=panel->Secondary[ability];
            if(vector.Vector) for(std::int32_t i=0;i<vector.ActiveCount;++i) if(vector.Vector[i]==panel->SelectedObject) return;
            leaf::Dynamic_Vector_Add_Pointer(&vector,&panel->SelectedObject);
        };
        restore(panel->SelectedPrimary);
        if(panel->SelectedSecondary) restore(panel->SelectedSecondary);
    }
    if(temporary_members) for(auto* node=end->Next;node!=end;) {
        auto* object=Selection_Object_XF(node);
        node=node->Next;
        if(object&&object->Component&&object->Component->Kind==7)
            if(leaf::Detach_Intrusive_Membership_BP(list,&object->Membership)) Ref_XF(object,1);
    }
    leaf::Destroy_Ability_Group_Vector_OQ(&groups);
    auto* node=counts.Head->Parent;
    while(!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(&counts,&counts,node->Right);
        auto* next=node->Left;
        game_stl::Game_Delete(node,0x30);
        node=next;
    }
    game_stl::Game_Delete(counts.Head,0x30);
}
} // namespace leaf
REIMPL_REPLACE(0x14031b590, leaf::Update_Tactical_Selection_XF);
