#include "game/render/model_names.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <cmath>
#include "game/ui/component_lifetime.hpp"
#include "game/ui/component_tables.hpp"
#include "game/render/laser_kite.hpp"
#include "game/render/laser_beam.hpp"
#include "game/render/model_class.hpp"
#include <memory>
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/foundation/path.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/render/model_animations.hpp"
#include "game/render/type_asset_storage.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/render/texture_references.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/model_access.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/atlas_index.hpp"
// Original names unknown; model asset loading and GUI component construction.
#include "core/hook.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace leaf_f {void Set_Flag_Bit7(FlagOwner*,std::uint8_t);}
namespace {
using String_YP = game_stl::String;
// Engine type descriptor chain, returned by alRenderable slot 4.
struct Type_Link_YP { void* Id; Type_Link_YP* Parent; };
static_assert(offsetof(Type_Link_YP, Id)==0);
static_assert(offsetof(Type_Link_YP, Parent)==8);
template<class Fn> Fn Slot_YP(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Reference-counted assets: signature from call sites (e.g. 140375d45,
// 140375d5a); RCX alone is defined, RDX is either vtable scratch or volatile.
void Add_Ref_YP(void* object) { Slot_YP<void(*)(void*)>(object,0)(object); }
void Release_YP(void* object) { Slot_YP<void(*)(void*)>(object,1)(object); }
void Assign_Ref_YP(void*& destination, void* value) {
    if(destination!=value) {
        if(destination) Release_YP(destination);
        destination=value;
        if(value) Add_Ref_YP(value);
    }
}
void Clear_Ref_YP(void*& value) { if(value) { Release_YP(value); value=nullptr; } }
// The original copies bytes including the terminator; do not impose a bound.
void Copy_Text_YP(char* destination,const char* source) {
    do { *destination++=*source; } while(*source++);
}
void Model_Path_YP(char* destination,const String_YP& name) {
    Copy_Text_YP(destination,engine::graphics::model_names::Prefix);
    char* end=destination;
    while(*end) ++end;
    Copy_Text_YP(end,name.c_str());
}
struct Bounds_YP { float Minimum[3]; float Maximum[3]; };
static_assert(sizeof(Bounds_YP)==0x18);
struct Dword_Vector_YP {
    void* Vtable; std::int32_t* Data; std::int32_t Count; std::uint32_t Capacity;
};
static_assert(sizeof(Dword_Vector_YP)==0x18);
static_assert(offsetof(Dword_Vector_YP,Vtable)==0);
static_assert(offsetof(Dword_Vector_YP,Data)==8);
static_assert(offsetof(Dword_Vector_YP,Count)==0x10);
static_assert(offsetof(Dword_Vector_YP,Capacity)==0x14);
using Raw_Dwords_YP=engine::graphics::Type_Bone_Indices;
struct Variant_Name_YP { std::int32_t Id; std::uint32_t Padding; String_YP Name; };
static_assert(sizeof(Variant_Name_YP)==0x28);
static_assert(offsetof(Variant_Name_YP,Id)==0);
static_assert(offsetof(Variant_Name_YP,Name)==8);
struct Attachment_YP {
    std::uint8_t Pad00[0x60]; String_YP Model; String_YP Bone;
    std::uint8_t PadA0[0x20]; String_YP HiddenBone;
};
static_assert(offsetof(Attachment_YP,Model)==0x60);
static_assert(offsetof(Attachment_YP,Bone)==0x80);
static_assert(offsetof(Attachment_YP,HiddenBone)==0xc0);
struct Asset_Type_YP;
struct Replacement_YP { std::uintptr_t Key; Asset_Type_YP* Type; };
static_assert(sizeof(Replacement_YP)==0x10);
static_assert(offsetof(Replacement_YP,Type)==8);
// GameObjectTypeClass asset-related fields, as read by 140375380.
struct Asset_Type_YP {
    std::uint8_t Pad00[0x11]; std::uint8_t Special;
    std::uint8_t Pad12[9]; std::uint8_t Crusher;
    std::uint8_t Pad1C[0x15]; std::uint8_t Loaded0,Loaded1,Loaded2,AttachmentsLoaded;
    std::uint8_t Pad35[0xc3]; String_YP Name;
    std::uint8_t Pad118[0x68]; String_YP Model0,Model0Secondary,Model0Alternate,Model1,Model2;
    game_stl::Vector<Variant_Name_YP> Variants;
    std::int32_t VariantId; std::int32_t Primitive;
    std::uint8_t Pad240[8]; String_YP Animation1,Animation2;
    void* Render0; void* Render0Secondary; void* Render0Alternate;
    void* Render1; void* Render2; void* Alternate1; void* Alternate2;
    engine::graphics::Texture_References AttachmentModels;
    game_stl::Vector<Bounds_YP> CrusherBounds;
    std::uint8_t Pad2F0[0x164]; float Color[4]; float Size1,Size2; float TextureScale[2];
    std::uint8_t Pad474[0x2ec]; void* Flags;
    std::uint8_t Pad768[0x158]; Asset_Type_YP* Recursive2;
    std::uint8_t Pad8C8[0x458]; Replacement_YP* Replacements;
    std::int32_t ReplacementCount;
    std::uint8_t PadD2C[0x10c]; Attachment_YP** Attachments; std::int32_t AttachmentCount;
    std::uint8_t PadE44[0xc]; String_YP* BoneNames; std::int32_t BoneCount;
    std::uint8_t PadE5C[4]; Dword_Vector_YP BoneIndices;
    std::uint8_t PadE78[0x1500]; String_YP* MoreBoneNames; std::int32_t MoreBoneCount;
    std::uint8_t Pad2384[0xc]; Raw_Dwords_YP MoreBoneIndices;
    Dword_Vector_YP* AlternateIndices; std::int32_t AlternateCount;
};
static_assert(offsetof(Asset_Type_YP,Special)==0x11);
static_assert(offsetof(Asset_Type_YP,Crusher)==0x1b);
static_assert(offsetof(Asset_Type_YP,Loaded0)==0x31);
static_assert(offsetof(Asset_Type_YP,Loaded1)==0x32);
static_assert(offsetof(Asset_Type_YP,Loaded2)==0x33);
static_assert(offsetof(Asset_Type_YP,AttachmentsLoaded)==0x34);
static_assert(offsetof(Asset_Type_YP,Name)==0xf8);
static_assert(offsetof(Asset_Type_YP,Model0)==0x180);
static_assert(offsetof(Asset_Type_YP,Model0Secondary)==0x1a0);
static_assert(offsetof(Asset_Type_YP,Model0Alternate)==0x1c0);
static_assert(offsetof(Asset_Type_YP,Model1)==0x1e0);
static_assert(offsetof(Asset_Type_YP,Model2)==0x200);
static_assert(offsetof(Asset_Type_YP,Variants)==0x220);
static_assert(offsetof(Asset_Type_YP,VariantId)==0x238);
static_assert(offsetof(Asset_Type_YP,Primitive)==0x23c);
static_assert(offsetof(Asset_Type_YP,Animation1)==0x248);
static_assert(offsetof(Asset_Type_YP,Animation2)==0x268);
static_assert(offsetof(Asset_Type_YP,Render0)==0x288);
static_assert(offsetof(Asset_Type_YP,Render0Secondary)==0x290);
static_assert(offsetof(Asset_Type_YP,Render0Alternate)==0x298);
static_assert(offsetof(Asset_Type_YP,Render1)==0x2a0);
static_assert(offsetof(Asset_Type_YP,Render2)==0x2a8);
static_assert(offsetof(Asset_Type_YP,Alternate1)==0x2b0);
static_assert(offsetof(Asset_Type_YP,Alternate2)==0x2b8);
static_assert(offsetof(Asset_Type_YP,AttachmentModels)==0x2c0);
static_assert(offsetof(Asset_Type_YP,CrusherBounds)==0x2d8);
static_assert(offsetof(Asset_Type_YP,Color)==0x454);
static_assert(offsetof(Asset_Type_YP,Size1)==0x464);
static_assert(offsetof(Asset_Type_YP,Size2)==0x468);
static_assert(offsetof(Asset_Type_YP,TextureScale)==0x46c);
static_assert(offsetof(Asset_Type_YP,Flags)==0x760);
static_assert(offsetof(Asset_Type_YP,Recursive2)==0x8c0);
static_assert(offsetof(Asset_Type_YP,Replacements)==0xd20);
static_assert(offsetof(Asset_Type_YP,ReplacementCount)==0xd28);
static_assert(offsetof(Asset_Type_YP,Attachments)==0xe38);
static_assert(offsetof(Asset_Type_YP,AttachmentCount)==0xe40);
static_assert(offsetof(Asset_Type_YP,BoneNames)==0xe50);
static_assert(offsetof(Asset_Type_YP,BoneCount)==0xe58);
static_assert(offsetof(Asset_Type_YP,BoneIndices)==0xe60);
static_assert(offsetof(Asset_Type_YP,MoreBoneNames)==0x2378);
static_assert(offsetof(Asset_Type_YP,MoreBoneCount)==0x2380);
static_assert(offsetof(Asset_Type_YP,MoreBoneIndices)==0x2390);
static_assert(offsetof(Asset_Type_YP,AlternateIndices)==0x23a0);
static_assert(offsetof(Asset_Type_YP,AlternateCount)==0x23a8);
// Shell owner definition used by the constructor and component factory.
struct Component_Type_YP {
    String_YP Name; std::uint8_t Pad20[0x130]; String_YP Model;
    std::uint8_t Pad170[0x130]; String_YP ComponentName;
    std::uint8_t Pad2C0[0x38]; std::uint32_t SelectionSize[2];
    std::uint8_t Pad300[0xe0]; std::uint8_t Flags0,Flags1,Flags2;
    std::uint8_t Pad3E3[2]; std::uint8_t SceneFlags;
};
struct Component_YP {
    void* Vtable; std::uint8_t Pad08[0x40]; void* First; void* Second;
    std::uint8_t Pad58[0x28]; Component_Type_YP* Owner;
    std::uint8_t Pad88[0x10]; void* Context;
    std::uint8_t PadA0[4]; std::int32_t Kind; std::uint32_t Value;
    std::uint8_t PadAC[0x14]; std::uint8_t Flags;
    std::uint8_t PadC1[7]; void* Model; std::uint8_t Hidden;
};
struct Selection_State_YP {
    std::uint64_t A,B,C,D,E; std::uint32_t F,Limit;
    float Scale; std::uint32_t Zero; std::uint32_t G;
    std::uint8_t Pad3C[4]; std::uint64_t H; std::uint8_t Enabled;
    std::uint8_t Pad49[7];
};
static_assert(sizeof(Selection_State_YP)==0x50);
struct Select_Component_YP {
    std::uint8_t Base[0xc8]; Selection_State_YP First,Second;
    std::uint32_t Size[2]; std::uint64_t Tail;
};
struct Special_Model_YP { std::uint8_t Pad00[0x2c8]; std::uint8_t Alternate; };
struct Model_Object_YP { std::uint8_t Pad00[0xb8]; Special_Model_YP* Model; };
struct Node_YP { std::uint8_t Pad00[0x30]; std::uint8_t Flags; };
struct Type_Flags_YP { std::uint32_t Unused; std::uint8_t Flags; };
struct Mode_Manager_YP { void* Vtable; std::int32_t Id; };
static_assert(offsetof(Component_Type_YP,Name)==0x0);
static_assert(offsetof(Component_Type_YP,Model)==0x150);
static_assert(offsetof(Component_Type_YP,ComponentName)==0x2a0);
static_assert(offsetof(Component_Type_YP,SelectionSize)==0x2f8);
static_assert(offsetof(Component_Type_YP,Flags0)==0x3e0);
static_assert(offsetof(Component_Type_YP,Flags1)==0x3e1);
static_assert(offsetof(Component_Type_YP,Flags2)==0x3e2);
static_assert(offsetof(Component_Type_YP,SceneFlags)==0x3e5);
static_assert(offsetof(Component_YP,Vtable)==0x0);
static_assert(offsetof(Component_YP,First)==0x48);
static_assert(offsetof(Component_YP,Second)==0x50);
static_assert(offsetof(Component_YP,Owner)==0x80);
static_assert(offsetof(Component_YP,Context)==0x98);
static_assert(offsetof(Component_YP,Kind)==0xa4);
static_assert(offsetof(Component_YP,Value)==0xa8);
static_assert(offsetof(Component_YP,Flags)==0xc0);
static_assert(offsetof(Component_YP,Model)==0xc8);
static_assert(offsetof(Component_YP,Hidden)==0xd0);
static_assert(offsetof(Selection_State_YP,A)==0x0);
static_assert(offsetof(Selection_State_YP,B)==0x8);
static_assert(offsetof(Selection_State_YP,C)==0x10);
static_assert(offsetof(Selection_State_YP,D)==0x18);
static_assert(offsetof(Selection_State_YP,E)==0x20);
static_assert(offsetof(Selection_State_YP,F)==0x28);
static_assert(offsetof(Selection_State_YP,Limit)==0x2c);
static_assert(offsetof(Selection_State_YP,Scale)==0x30);
static_assert(offsetof(Selection_State_YP,Zero)==0x34);
static_assert(offsetof(Selection_State_YP,G)==0x38);
static_assert(offsetof(Selection_State_YP,H)==0x40);
static_assert(offsetof(Selection_State_YP,Enabled)==0x48);
static_assert(offsetof(Select_Component_YP,First)==0xc8);
static_assert(offsetof(Select_Component_YP,Second)==0x118);
static_assert(offsetof(Select_Component_YP,Size)==0x168);
static_assert(offsetof(Select_Component_YP,Tail)==0x170);
static_assert(offsetof(Model_Object_YP,Model)==0xb8);
static_assert(offsetof(Special_Model_YP,Alternate)==0x2c8);
static_assert(offsetof(Node_YP,Flags)==0x30);
static_assert(offsetof(Type_Flags_YP,Flags)==0x4);
static_assert(offsetof(Mode_Manager_YP,Vtable)==0x0);
static_assert(offsetof(Mode_Manager_YP,Id)==0x8);
std::int32_t Current_Mode_YP(void* manager, std::int32_t incoming, void* third) {
    if(!manager) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
    // signature from call site 140372a23: RCX receiver, EDX incoming -1,
    // R8 untouched third parameter. 1403753c1 has the same two first args.
    return Slot_YP<std::int32_t(*)(void*,std::int32_t,void*)>(manager,28)(manager,incoming,third);
}
void Append_Index_YP(Dword_Vector_YP* vector,std::int32_t index) {
    const auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
    if(vector->Count>=capacity) {
        const auto growth=std::max(capacity/10,10);
        foundation::set_dword_vector_capacity(vector,static_cast<std::uint32_t>(capacity+growth),0,1);
    }
    vector->Data[vector->Count]=index;
    ++vector->Count;
}
} // namespace

namespace engine::graphics {
std::uint32_t Release_Type_Models(const foundation::Type_Directory_Storage& directory) {
    // Follow Destroy_Game_Object_Type_ZC's release order. Keep the directory,
    // definitions and attachment storage alive for the remaining callbacks.
    // Each slot holds its own reference, even if several share a model.
    std::uint32_t released=0;
    auto clear=[&](void*& slot) {
        if(slot) { Clear_Ref_YP(slot); ++released; }
    };
    const auto& entries=directory.Types;
    for(int i=0;i<entries.Count;++i) {
        auto* type=static_cast<Asset_Type_YP*>(static_cast<void**>(entries.Data)[i]);
        if(!type)continue;
        const auto& models=type->AttachmentModels;
        if(models.Data && !(models.Flags&0x80000000u)) {
            for(int j=models.Count;j>0;--j)clear(models.Data[j-1]);
        }
        clear(type->Alternate2);
        clear(type->Alternate1);
        clear(type->Render2);
        clear(type->Render1);
        clear(type->Render0Alternate);
        clear(type->Render0Secondary);
        clear(type->Render0);
        type->Loaded0=type->Loaded1=type->Loaded2=type->AttachmentsLoaded=0;
    }
    return released;
}
}

namespace leaf {

void* Construct_Shell_Component_YP(void* self,void* owner) {
    auto* component=static_cast<Component_YP*>(self);
    Construct_Base_Component_UA(self,owner);
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Shell); // ShellComponentClass.
    component->Model=nullptr; component->Hidden=0;
    char path[336];
    if(component->Owner && component->Owner->Model.Size && component->Owner->Model.c_str()) {
        Format_Narrow_Unbounded_Flagged_IY(path,"data/art/models/%s",component->Owner->Model.c_str());
        if(void* model=Load_Model_Animations_YP(path,nullptr)) {
            Assign_Ref_YP(component->Model,model);
            std::uint8_t alternate=0,overlay=0;
            if(component->Owner) { alternate=(component->Owner->SceneFlags>>5)&1; overlay=(component->Owner->SceneFlags>>6)&1; }
            Add_To_Selected_Scene_MF(engine::ui::Command_Bar(),component->Model,alternate,overlay);
            void* hierarchy=game::Get_Hierarchy_Model(component->Model);
            const auto count=engine::graphics::Hierarchy_Name_Count(hierarchy);
            const char* name=component->Owner && component->Owner->Name.Size?component->Owner->Name.c_str():nullptr;
            Debug_Printf("#\012#\012#\012#\012#\012#\012----- %s -----\012",name);
            for(std::int32_t i=0;i<count;++i) {
                auto* text=engine::graphics::Hierarchy_Name(hierarchy,i);
                Debug_Printf("%2.2d %s\012",i,text);
            }
            if(component->Model) {
                float x=0,y=0,sx=1,sy=1;
                if(component->Owner) {
                    auto flags=component->Owner->Flags1;
                    if(flags&0x20) x=*engine::ui::Command_Bar_Field<float,0x101c>();
                    if(flags&0x40) y=*engine::ui::Command_Bar_Field<float,0x1020>();
                    if(flags&0x80) sx=*engine::ui::Command_Bar_Field<float,0x1028>();
                    if(component->Owner->Flags2&1) sy=*engine::ui::Command_Bar_Field<float,0x102c>();
                }
                x=std::floor(x);
                x=x+0.5f;
                y=std::floor(y);
                y=y+0.5f;
                float matrix[12]={sx,sy*0.0f,0,x,sx*0.0f,sy,0,y,sx*0.0f,sy*0.0f,1,0};
                // ModelClass slot 5, implementation 140265fb0, forwards the
                // matrix in RDX to alRenderable slot 11 (14012c6a0 /
                // 14013f7c0). These read RCX and RDX, no XMM arguments.
                Slot_YP<std::uintptr_t(*)(void*,const float*)>(component->Model,5)(component->Model,matrix);
                std::uint8_t visible=component->Hidden?0:component->Owner?((component->Owner->Flags2>>1)&1):1;
                leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(component->Model),visible);
            }
        }
    }
    if(!atlas::Command_Bar_Texture_As<void>()) {
        Format_Narrow_Unbounded_Flagged_IY(path,"%s.tga","MT_CommandBar");
        void* texture=Load_Texture_Wrapper_BT(path,1,0);
        struct Texture_Guard {void* Value;explicit Texture_Guard(void* p):Value(p){if(Value)Add_Ref_YP(Value);}~Texture_Guard(){if(Value)Release_YP(Value);}} pendingTexture(texture);
        Format_Narrow_Unbounded_Flagged_IY(path,"data/art/textures/%s.mtd","MT_CommandBar");
        struct Name_Guard {String_YP Value{};Name_Guard(){Value.Capacity=15;}~Name_Guard(){game_stl::Tidy(&Value);}} pendingName;
        auto& name=pendingName.Value;
        Assign_String_TA(&name,path,std::strlen(path));
        Load_Atlas_Index_TP(atlas::Command_Bar_As<void>(),&name);
        // Publish the texture only after atlas staging has completed.
        Assign_Ref_YP(atlas::Command_Bar_Texture_As<void>(),texture);
    }
    const std::uint8_t hidden=component->Owner?((component->Owner->Flags0>>5)&1):1;
    if(component->Model && component->Hidden!=hidden) {
        component->Hidden=hidden; Set_Flag_Pair(component->Model,hidden);
        leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(component->Model),hidden^1);
        component->Flags&=0xfd; component->Flags|=static_cast<std::uint8_t>(hidden*2);
    }
    return self;
}
REIMPL_REPLACE(0x140349570,leaf::Construct_Shell_Component_YP);

void* Create_Component_YP(void* owner) {
    auto* type=static_cast<Component_Type_YP*>(owner);
    const char* source=type->ComponentName.c_str();
    auto* text=static_cast<char*>(game_stl::Game_New(std::strlen(source)+1));
    struct Text_Guard {char* Text;~Text_Guard(){game_stl::Game_Delete(Text,0);}} text_guard{text};
    Copy_Text_YP(text,source);
    foundation::Uppercase(text);
    const char* names[]={"SHELL","ICON","BUTTON","TEXT","TEXTBUTTON","MODEL","BAR",nullptr};
    std::int32_t index=0;
    for(;index<8;++index) if(names[index] && std::strcmp(text,names[index])==0) break;
    // Native final name is null; unknown kinds remain absent rather than dereferencing it.
    if(index==8) return nullptr;
    constexpr std::size_t sizes[]={0xd8,0x278,0x600,0x180,0x7e8,0xd0,0x300,0x178};
    void* memory=game_stl::Game_New(sizes[index]);
    // Constructors preserve unused flag bits. Zero unpublished storage so every
    // owning field is also safe if an earlier constructor stage throws.
    std::memset(memory,0,sizes[index]);
    engine::ui::Install_Component_Table(memory,engine::ui::Component_Kind::Base);
    Component_YP* result=nullptr;
    try {
    // Jump table 14034b764 has eight image-relative dwords, mapping in
    // order to 14034b4cc, 4f9, 528, 557, 586, 5b5, 60a, 639.
    switch(index) {
    case 0:
        result=static_cast<Component_YP*>(Construct_Shell_Component_YP(memory,owner));
        break;
    case 1:
        result=static_cast<Component_YP*>(Construct_Icon_Component_UP(memory,owner));
        break;
    case 2:
        result=static_cast<Component_YP*>(Construct_Button_Component_UY(memory,owner));
        break;
    case 3:
        result=static_cast<Component_YP*>(Construct_Text_Component_WD(memory,owner));
        break;
    case 4:
        result=static_cast<Component_YP*>(Construct_Text_Button_WB(memory,owner));
        break;
    case 5:
        {
            result=static_cast<Component_YP*>(memory);
            Construct_Base_Component_UA(memory,owner);
            result->Model=nullptr;
            engine::ui::Install_Component_Table(memory,engine::ui::Component_Kind::Model); // ModelComponentClass.
        }
        break;
    case 6:
        result=static_cast<Component_YP*>(Construct_Bar_Component_UI(memory,owner));
        break;
    case 7:
        {
            result=static_cast<Component_YP*>(memory);
            Construct_Base_Component_UA(memory,owner);
            engine::ui::Install_Component_Table(memory,engine::ui::Component_Kind::Select); // SelectComponentClass.
            auto* selection=static_cast<Select_Component_YP*>(memory);
            auto initialize=[](Selection_State_YP& state) {
                state.B=0;state.C=0;state.D=0;state.A=0;state.E=0;
                state.F=0;state.Limit=100;state.Scale=1.0f;state.Zero=0;
                state.G=0;state.H=0;state.Enabled=1;
            };
            initialize(selection->First); initialize(selection->Second);
            selection->Size[0]=0;selection->Size[1]=0;selection->Tail=0;
            // As in 14034b727, a null owner leads to a null dereference.
            const auto* dimensions=result->Owner?result->Owner->SelectionSize:nullptr;
            selection->Size[0]=dimensions[0]; selection->Size[1]=dimensions[1];
        }
        break;
    }
    } catch(...) {engine::ui::Destroy_Component(memory,sizes[index]);throw;}
    result->Kind=index;
    return result;
}
REIMPL_REPLACE(0x14034b3e0,leaf::Create_Component_YP);

void* Clone_Component_YP(void* self,std::uint8_t enabled,void* first,void* second) {
    auto* source=static_cast<Component_YP*>(self);
    auto* result=static_cast<Component_YP*>(Create_Component_YP(source->Owner));
    // signature from call sites 14034b38d / 14034b39a: RCX new component,
    // EDX zero / zero-extended enabled. Slots 1 and 15 return no used value.
    Slot_YP<void(*)(void*,std::uint32_t)>(result,1)(result,0);
    Slot_YP<void(*)(void*,std::uint32_t)>(result,15)(result,enabled);
    result->First=first; result->Second=second;
    result->Context=source->Context; result->Value=source->Value;
    return result;
}
REIMPL_REPLACE(0x14034b350,leaf::Clone_Component_YP);

void Load_Type_Assets_YP(void* self,std::int32_t mode) {
    auto* type=static_cast<Asset_Type_YP*>(self);
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    if(mode==-1) {
        // signature from call site 1403753c1: RCX manager, EDX -1;
        // slot 28 returns EAX. Other argument registers are not inputs here.
        mode=manager?Slot_YP<std::int32_t(*)(void*,std::int32_t)>(manager,28)(manager,mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        manager=*engine::modes::Manager_Field<void*,0x38>();
        if(mode==-1) return;
    }
    if(!*engine::modes::Manager_Field<std::uint8_t,0xb0>() && type->Special==1) return;
    void* retained=nullptr;
    struct Retained_Model {
        void*& Value;
        ~Retained_Model() { if(Value) Release_YP(Value); }
    } retained_model{retained};
    char path[272];
    auto load_path=[&](const String_YP& name,const char* animation) {
        Model_Path_YP(path,name); return Load_Model_Animations_YP(path,animation);
    };
    if(mode==0 && !type->Loaded0) {
        if(type->Model0.Size) Assign_Ref_YP(type->Render0,load_path(type->Model0,nullptr));
        else Clear_Ref_YP(type->Render0);
        if(type->Model0Secondary.Size) Assign_Ref_YP(type->Render0Secondary,load_path(type->Model0Secondary,nullptr));
        else Clear_Ref_YP(type->Render0Secondary);
        if(type->Model0Alternate.Size) Assign_Ref_YP(type->Render0Alternate,load_path(type->Model0Alternate,nullptr));
        else Clear_Ref_YP(type->Render0Alternate);
        type->Loaded0=1;
    } else if((mode==1 && !type->Loaded1) || (mode==2 && !type->Loaded2)) {
        void*& render=mode==1?type->Render1:type->Render2;
        void*& alternate=mode==1?type->Alternate1:type->Alternate2;
        String_YP& model=mode==1?type->Model1:type->Model2;
        String_YP& animation=mode==1?type->Animation1:type->Animation2;
        if(type->Primitive==0) {
            if(!model.Size) { Clear_Ref_YP(render); Clear_Ref_YP(alternate); }
            else {
                std::int32_t id=-1;
                if(mode==1 && manager) id=static_cast<Mode_Manager_YP*>(manager)->Id;
                const bool needs_load=mode==2 || !render || type->Variants.Last-type->Variants.First==0 || id!=type->VariantId;
                if(needs_load) {
                    const String_YP* selected=&model;
                    if(mode==1) {
                        auto* shared=&engine::graphics::Type_Model_Variant_Name();
                        if(shared!=&model) Assign_String_TA(shared,model.c_str(),model.Size);
                        const auto count=static_cast<std::int32_t>(type->Variants.Last-type->Variants.First);
                        for(std::int32_t i=0;i<count;++i) {
                            if(type->Variants.First[i].Id==id) {
                                auto* name=&type->Variants.First[i].Name;
                                if(name!=shared) Assign_String_TA(shared,name->c_str(),name->Size);
                                break;
                            }
                        }
                        type->VariantId=id; selected=shared;
                    }
                    Assign_Ref_YP(render,load_path(*selected,animation.Size?animation.c_str():nullptr));
                    retained=render; if(retained) Add_Ref_YP(retained);
                    auto* other=static_cast<Asset_Type_YP*>(Select_Id_Choice_KR(self,1,-1,0));
                    if(other) {
                        auto& other_model=mode==1?other->Model1:other->Model2;
                        if(other_model.Size) Assign_Ref_YP(alternate,load_path(other_model,nullptr));
                    }
                    if(mode==2 && Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1 && type->Recursive2)
                        Load_Type_Assets_YP(type->Recursive2,2);
                }
            }
        } else if(type->Primitive==1 || type->Primitive==2) {
            const bool colored=type->Primitive==2;
            void* primitive=nullptr;
            if(void* memory=game_stl::Game_New(colored?0x178:0x190)) {
                float texture_scale[2]={type->TextureScale[0],type->TextureScale[1]};
                std::unique_ptr<void,decltype(&foundation::Deallocate)> allocation(memory,foundation::Deallocate);
                if(colored) primitive=::new(memory)engine::graphics::Laser_Kite(type->Size1,type->Size2,texture_scale);
                else primitive=::new(memory)engine::graphics::Laser_Beam(type->Size1,type->Size2,texture_scale);
                allocation.release();
            }
            if(colored) {
                float color[6]; // rsp+20..37: the copied Float4 is at its start.
                auto* copied=Copy_Float4(color,type->Color);
                static_cast<engine::graphics::Laser_Kite*>(primitive)->Set_Color(copied);
            }
            void* wrapper=nullptr;
            wrapper=engine::graphics::Construct_Model_From_Renderable(primitive);
            Assign_Ref_YP(render,wrapper);
            retained=render; if(retained) Add_Ref_YP(retained);
        }
        if(mode==1) type->Loaded1=static_cast<std::uint8_t>(type->Variants.Last-type->Variants.First==0);
        else type->Loaded2=1;
    }
    if(retained) {
        if(!type->AttachmentsLoaded) {
            const auto count=static_cast<std::int64_t>(type->AttachmentCount);
            for(std::int64_t i=0;i<count;++i) {
                auto* attachment=type->Attachments[i];
                void* hierarchy=game::Get_Hierarchy_Model(retained);
                if(attachment->Model.Size>0) {
                    auto** destinations=type->AttachmentModels.Data;
                    void* model=load_path(attachment->Model,nullptr);
                    Assign_Ref_YP(destinations[i],model);
                    if(type->AttachmentModels.Data[i]) {
                        const auto index=Find_Owner_String_Index_RW(hierarchy,attachment->Bone.c_str());
                        if(index>=0) {
                            void* object=static_cast<game::ModelHierarchyOwner*>(type->AttachmentModels.Data[i])->Model;
                            Attach_Indexed_Object_UA(hierarchy,object,index);
                        }
                    }
                }
                if(attachment->HiddenBone.Size>0) {
                    const auto index=Find_Resource_Name_Index_BS(hierarchy,attachment->HiddenBone.c_str());
                    auto* node=static_cast<Node_YP*>(Pair16_Value_At(hierarchy,static_cast<std::int32_t>(index)));
                    if(node) node->Flags|=1;
                }
            }
            type->AttachmentsLoaded=1;
        }
        foundation::free_dynamic_vector_storage(&type->BoneIndices);
        for(std::int32_t i=0;i<type->BoneCount;++i) {
            const char* name=type->BoneNames[i].c_str();
            void* hierarchy=game::Get_Hierarchy_Model(retained);
            const auto index=Find_Owner_String_Index_RW(hierarchy,name);
            if(index>=0) Append_Index_YP(&type->BoneIndices,index);
        }
        engine::graphics::Release_Type_Bone_Indices(type->MoreBoneIndices);
        for(std::int32_t i=0;i<type->MoreBoneCount;++i) {
            const char* name=type->MoreBoneNames[i].c_str();
            void* hierarchy=game::Get_Hierarchy_Model(retained);
            const auto index=Find_Owner_String_Index_RW(hierarchy,name);
            if(index>=0) engine::graphics::Append_Type_Bone_Index(type->MoreBoneIndices,index);
        }
        if(type->AlternateCount!=0) {
            void* hierarchy=game::Get_Hierarchy_Model(retained);
            const auto count=Max_Object_Field_C4(hierarchy);
            if(count>0) {
                auto bytes=static_cast<std::uint64_t>(count)*0x18+8;
                auto* allocation=static_cast<std::uint64_t*>(foundation::Allocate(bytes));
                Dword_Vector_YP* vectors=nullptr;
                if(allocation) {
                    *allocation=static_cast<std::uint64_t>(count);
                    vectors=reinterpret_cast<Dword_Vector_YP*>(allocation+1);
                    for(std::int32_t i=0;i<count;++i) {
                        engine::modes::Install_Vector_Table(&vectors[i],engine::modes::Vector_Kind::Indices);
                        vectors[i].Data=nullptr; vectors[i].Count=0; vectors[i].Capacity=0;
                    }
                }
                // A mode/variant reload replaces this owned array. Keep the old
                // array alive until replacement allocation/initialization succeeds.
                if(auto* previous=type->AlternateIndices) {
                    auto* cookie=reinterpret_cast<std::uint64_t*>(previous)-1;
                    if(*cookie) Slot_YP<void*(*)(void*,std::uint32_t)>(previous,0)(previous,3);
                    else foundation::Deallocate(cookie);
                }
                type->AlternateIndices=vectors;
                char name[144];
                for(std::int32_t alternate=0;alternate<count;++alternate) {
                    for(std::int32_t i=0;i<type->AlternateCount;++i) {
                        const char* format=(i<10?engine::graphics::model_names::Alternate_Small:engine::graphics::model_names::Alternate);
                        Format_Narrow_Unbounded_Flagged_IY(name,format,i,alternate);
                        void* model_hierarchy=game::Get_Hierarchy_Model(retained);
                        const auto index=Find_Owner_String_Index_RW(model_hierarchy,name);
                        Append_Index_YP(&type->AlternateIndices[alternate],index);
                    }
                }
            }
        }
        Set_Model_Item_Flags_UU(retained,engine::graphics::model_names::Stealth,1);
        Set_Model_Item_Flags_UU(retained,engine::graphics::model_names::Buildup,1);
        Set_Model_Item_Flags_UU(retained,engine::graphics::model_names::Charged,1);
        if((static_cast<Type_Flags_YP*>(type->Flags)->Flags&0x40) && mode==1 && type->Crusher) {
            game_stl::Vector<std::int32_t> indices{nullptr,nullptr,nullptr};
            void* hierarchy=game::Get_Hierarchy_Model(retained);
            const auto count=static_cast<std::int32_t>(Find_Matching_Item_Indices_TX(hierarchy,engine::graphics::model_names::Crusher,&indices));
            for(std::int64_t i=0;i<count;++i) {
                const auto index=indices.First[i];
                void* model_hierarchy=game::Get_Hierarchy_Model(retained);
                void* node=Pair16_Value_At(model_hierarchy,index);
                if(node) {
                    Bounds_YP bounds;
                    // signature from call site 14037673f: RCX node and RDX
                    // 24-byte output, R8 is vtable scratch; slot 10 output.
                    Slot_YP<void(*)(void*,Bounds_YP*)>(node,10)(node,&bounds);
                    auto* position=type->CrusherBounds.Last;
                    if(position==type->CrusherBounds.End) Insert_Six_Words_SH(&type->CrusherBounds,position,&bounds);
                    else { *position=bounds; type->CrusherBounds.Last=position+1; }
                    auto* box=type->CrusherBounds.First+i;
                    float width=(box->Maximum[1]+box->Minimum[1])-(box->Minimum[1]-box->Maximum[1]);
                    const auto width_result=foundation::Absolute(static_cast<double>(width));
                    box=type->CrusherBounds.First+i;
                    float length=(box->Maximum[0]+box->Minimum[0])-(box->Minimum[0]-box->Maximum[0]);
                    const auto length_result=foundation::Absolute(static_cast<double>(length));
                    Debug_Printf("%s: Crusher width = %.2f, length = %.2f\012",type->Name.c_str(),static_cast<double>(static_cast<float>(length_result)),static_cast<double>(static_cast<float>(width_result)));
                }
            }
            if(indices.First) game_stl::Deallocate_Bytes(indices.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(indices.End)-reinterpret_cast<std::uintptr_t>(indices.First))&~3ull);
        }
    }
    for(std::int32_t i=0;i<type->ReplacementCount;++i) {
        auto* other=type->Replacements[i].Type;
        if(other && other!=type) {
            Debug_Printf("%s: Loading additional assets for TSW replacement object type %s\012",type->Name.c_str(),other->Name.c_str());
            Load_Type_Assets_YP(other,mode);
        }
    }
}
REIMPL_REPLACE(0x140375380,leaf::Load_Type_Assets_YP);

void* Get_Type_Model_YP(void* self,std::int32_t mode,void* object) {
    auto* type=static_cast<Asset_Type_YP*>(self);
    if(mode==-1) {
        mode=Current_Mode_YP(*engine::modes::Manager_Field<void*,0x38>(),mode,object);
        if(mode==-1) return nullptr;
    }
    Load_Type_Assets_YP(self,mode);
    if(mode==0) {
        auto* instance=static_cast<Model_Object_YP*>(object);
        if(instance && instance->Model && instance->Model->Alternate==1) return type->Render0Alternate;
        return type->Render0;
    }
    if(mode==1) return type->Render1;
    if(mode==2) return type->Render2;
    return nullptr;
}
REIMPL_REPLACE(0x1403729f0,leaf::Get_Type_Model_YP);
} // namespace leaf
