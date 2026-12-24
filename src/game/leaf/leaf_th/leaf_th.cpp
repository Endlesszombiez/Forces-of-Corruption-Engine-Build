#include "game/modes/terrain_grid.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/foundation/string_case.hpp"
#include "game/players/index_lookup.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <stdexcept>
#include <algorithm>
#include "game/ui/editbox.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/renderable_mesh.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/model_access.hpp"
#include "game/render/texture_cache.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include <cmath>
#include <cstring>

namespace {
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using I32 = std::int32_t;
using Byte = std::uint8_t;
// SpecialAbilityManagerClass; fields and vtables from 0x14037b4e0.
struct AbilityManager_TH {
    void* Vtable; Byte Pad08[8]; U64 Active; U64 Pending; Byte Enabled; Byte Pad21[7];
    game_stl::Vector<Byte> Records;
};
static_assert(offsetof(AbilityManager_TH, Active)==0x10);
static_assert(offsetof(AbilityManager_TH, Pending)==0x18);
static_assert(offsetof(AbilityManager_TH, Enabled)==0x20);
static_assert(offsetof(AbilityManager_TH, Records)==0x28);
// Texture record storage, exact 0x90 stride in 0x1401e72f0.
struct TextureRecord_TH { Byte Data[0x90]; };
struct FileTextureOwner_TH {
    Byte Pad00[0x160]; game_stl::Vector<TextureRecord_TH> Textures;
    Byte Pad178[0xc8]; TextureRecord_TH Primary;
};
static_assert(offsetof(FileTextureOwner_TH, Textures)==0x160);
static_assert(offsetof(FileTextureOwner_TH, Primary)==0x240);
// Vertex stream ring manager at 0x140a6fe70, from 0x140180310.
struct NameSource_TH { Byte Pad00[0x38]; void* Source; };
static_assert(offsetof(NameSource_TH, Source)==0x38);
struct HashOwner_TH { Byte Pad00[0x50]; Byte Table[8]; void* Sentinel; };
static_assert(offsetof(HashOwner_TH, Table)==0x50);
static_assert(offsetof(HashOwner_TH, Sentinel)==0x58);
struct HashResult_TH { void* First; void* Node; };
struct HashNode_TH { Byte Pad00[0x30]; U64 Value; };
static_assert(offsetof(HashNode_TH, Value)==0x30);
struct UnitType_TH { Byte Pad00[0x1688]; U32 Id; };
static_assert(offsetof(UnitType_TH, Id)==0x1688);
struct Unit_TH { Byte Pad00[0x110]; void* Link; Byte Pad118[0x180]; UnitType_TH* Type; };
static_assert(offsetof(Unit_TH, Link)==0x110);
static_assert(offsetof(Unit_TH, Type)==0x298);
struct UnitHolder_TH { Byte Pad00[0x60]; Unit_TH* Unit; };
static_assert(offsetof(UnitHolder_TH, Unit)==0x60);
struct UnitArray_TH { Byte Pad00[0x78]; game_stl::Vector<UnitHolder_TH*> Units; };
static_assert(offsetof(UnitArray_TH, Units)==0x78);
struct EffectRecord_TH { Byte Prefix[0x10]; leaf_h::RecordKey Key; };
static_assert(sizeof(EffectRecord_TH)==0x30);
static_assert(offsetof(EffectRecord_TH, Key)==0x10);
struct EffectOwner_TH { Byte Pad00[0xb8]; void* Effects; };
static_assert(offsetof(EffectOwner_TH, Effects)==0xb8);
struct EffectTable_TH { Byte Pad00[0xa0]; Byte Table[1]; };
static_assert(offsetof(EffectTable_TH, Table)==0xa0);
struct NameResolver_TH {
    Byte Pad00[0x1d0]; Byte NamesA[0x10]; Byte NamesB[0x10]; Byte NamesC[0x10]; Byte NamesD[0x10];
    Byte Pad210[0x13d8]; game_stl::Vector<game_stl::String> Names; game_stl::Vector<void*> Objects;
    Byte Pad1618[0x10138]; game_stl::String Lookup; void* Found;
    Byte Pad11778[0x7b8]; Byte NamesE[0x10]; Byte NamesF[0x10];
    Byte Pad11f50[0xf0]; Byte NamesG[0x10]; Byte Pad12050[0x48]; Byte NamesH[0x10];
};
static_assert(offsetof(NameResolver_TH, NamesA)==0x1d0);
static_assert(offsetof(NameResolver_TH, NamesB)==0x1e0);
static_assert(offsetof(NameResolver_TH, NamesC)==0x1f0);
static_assert(offsetof(NameResolver_TH, NamesD)==0x200);
static_assert(offsetof(NameResolver_TH, Names)==0x15e8);
static_assert(offsetof(NameResolver_TH, Objects)==0x1600);
static_assert(offsetof(NameResolver_TH, Lookup)==0x11750);
static_assert(offsetof(NameResolver_TH, Found)==0x11770);
static_assert(offsetof(NameResolver_TH, NamesE)==0x11f30);
static_assert(offsetof(NameResolver_TH, NamesF)==0x11f40);
static_assert(offsetof(NameResolver_TH, NamesG)==0x12040);
static_assert(offsetof(NameResolver_TH, NamesH)==0x12098);
struct RibbonPoint_TH { float X,Y,Z; U32 Rest[8]; };
static_assert(sizeof(RibbonPoint_TH)==0x2c);
struct Ribbon_TH {
    Byte Pad00[0x74]; float Length; Byte Pad78[0x20]; game_stl::Vector<RibbonPoint_TH> Points;
    game_stl::Vector<U32> Directions; game_stl::Vector<U32> Distances; game_stl::Vector<Byte> Flags;
};
static_assert(offsetof(Ribbon_TH, Length)==0x74);
static_assert(offsetof(Ribbon_TH, Points)==0x98);
static_assert(offsetof(Ribbon_TH, Directions)==0xb0);
static_assert(offsetof(Ribbon_TH, Distances)==0xc8);
static_assert(offsetof(Ribbon_TH, Flags)==0xe0);
}
namespace leaf {
void* Delete_Special_Ability_Manager_TH(void* self, U32 flags) {
    Destroy_Ability_Manager_TX(self);
    if(flags&1) game_stl::Game_Delete(self,0x40);
    return self;
}
REIMPL_REPLACE(0x14037b4e0,leaf::Delete_Special_Ability_Manager_TH);
void* Release_File_Textures_TH(void* self) {return engine::ui::Reset_Editbox(self);}
REIMPL_REPLACE(0x1401e72f0,leaf::Release_File_Textures_TH);
void Lock_Vertex_Ring_TH(I32 count,I32* index) {
    engine::graphics::Lock_Primitive_Vertex_24(count,index);
}
void Copy_Target_Name_TH(void* self,void* output) {
    void* source=static_cast<NameSource_TH*>(self)->Source;
    if(!source) { Assign_String_TA(output,"NULL",4); return; }
    game_stl::String temporary;
    // Signature from call site 0x14060eaa7: rcx receiver, rdx 0x20-byte string result.
    using Fn=game_stl::String*(*)(void*,game_stl::String*);
    auto* result=(*static_cast<Fn**>(source))[10](source,&temporary);
    auto* target=static_cast<game_stl::String*>(output);
    if(target!=result) { game_stl::Tidy(target); std::memcpy(target,result,0x20); game_stl::Construct_Empty(result); }
    if(temporary.Capacity>=16) game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
}
REIMPL_REPLACE(0x14060ea70,leaf::Copy_Target_Name_TH);
U64 Find_Name_Value_TH(void* self,const char* name) {
    auto* s=static_cast<HashOwner_TH*>(self);
    game_stl::String key{}; game_stl::Construct_Empty(&key);
    Assign_String_TA(&key,name,std::strlen(name));
    U64 hash=0xcbf29ce484222325;
    for(U64 i=0;i<key.Size;++i) hash=(hash^static_cast<Byte>(key.c_str()[i]))*0x100000001b3;
    const U32 masked=static_cast<U32>(hash)&0x7fffffff;
    I32 mixed=static_cast<I32>((masked%0x1f31d)*0x41a7-(masked/0x1f31d)*0xb14);
    if(mixed<0) mixed=static_cast<I32>(static_cast<U32>(mixed)+0x7fffffff);
    HashResult_TH result;
    auto* found=static_cast<HashResult_TH*>(Find_String_Hash_Position_KO(s->Table,&result,&key,static_cast<U64>(static_cast<std::int64_t>(mixed))));
    void* node=found->Node; if(!node) node=s->Sentinel;
    U64 value=node==s->Sentinel?0:static_cast<HashNode_TH*>(node)->Value;
    if(key.Capacity>=16) game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    return value;
}
REIMPL_REPLACE(0x140144600,leaf::Find_Name_Value_TH);
U32 Intersect_Unit_Movement_Masks_TH(void* self) {
    auto* s=static_cast<UnitArray_TH*>(self); U32 mask=0xffffffff;
    if(s->Units.Last!=s->Units.First) {
        U32 i=0;
        do {
            auto* holder=s->Units.First[i];
            Unit_TH* unit=holder?holder->Unit:nullptr;
            if(unit && unit->Link) unit=static_cast<Unit_TH*>(Get_First_Node_Link(unit->Link));
            if(unit) {
                void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
                mask &= Find_I32_Value_By_Key_JL(*manager,unit->Type->Id);
            }
            ++i;
        } while(i<s->Units.size());
    }
    return mask;
}
REIMPL_REPLACE(0x1406ebc60,leaf::Intersect_Unit_Movement_Masks_TH);
bool Remove_Matching_Object_Effects_TH(void* self,void* name,void* object) {
    // Signature from call site 0x14070e15b: entry rcx/rdx/r8 remain defined; AL tested.
    using EnabledFn=bool(*)(void*,void*,void*);
    if(!(*static_cast<EnabledFn**>(self))[5](self,name,object)) return false;
    auto* owner=static_cast<EffectOwner_TH*>(object);
    if(!owner->Effects) return false;
    leaf_h::RecordKey key;
    auto* wanted=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&key,name,0));
    I32 kind=14;
    auto* records=static_cast<game_stl::Vector<EffectRecord_TH>*>(Tree_Vector_Value_TA(static_cast<EffectTable_TH*>(owner->Effects)->Table,&kind));
    I32 removed=0;
    auto* current=records->First;
    while(current!=records->Last) {
        if(leaf_h::Record_Key_Equal(&current->Key,wanted)) {
            auto* next=current+1;
            while(next!=records->Last) { std::memcpy(next-1,next,sizeof(*next)); ++next; }
            Clear_Object_Key_Record(&(records->Last-1)->Key);
            --records->Last; ++removed;
        } else ++current;
    }
    Clear_Object_Key_Record(&key);
    Remove_Named_Object_Effect(self,name,object,0);
    return removed>0;
}
REIMPL_REPLACE(0x14070e140,leaf::Remove_Matching_Object_Effects_TH);
namespace {
thread_local bool Resolving_Constant_Names=false;
struct Constant_Name_Operation {
    Constant_Name_Operation() {
        if(Resolving_Constant_Names) throw std::logic_error("Constant name resolution is already active");
        Resolving_Constant_Names=true;
    }
    ~Constant_Name_Operation() { Resolving_Constant_Names=false; }
};
struct Constant_Name_Key {
    game_stl::String Value{};
    Constant_Name_Key() { game_stl::Construct_Empty(&Value); }
    ~Constant_Name_Key() { game_stl::Tidy(&Value); }
};
}
void Resolve_Type_Names_TH(void* self) {
    Constant_Name_Operation operation;
    auto* s=static_cast<NameResolver_TH*>(self);
    if(foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category)) {
        s->Objects.Last=s->Objects.First;
        U32 count=static_cast<U32>(s->Names.size());
        for(U32 i=0;i<count;++i) {
            void* value=nullptr; Byte status;
            {
                Constant_Name_Key key;
                const char* name=s->Names.First[i].c_str(); Assign_String_TA(&key.Value,name,std::strlen(name));
                void* manager=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
                // Recovered slot4 parses a uint64 mask; its bits occupy the qword output vector.
                using Fn=Byte(*)(void*,const game_stl::String*,void**);
                status=(*static_cast<Fn**>(manager))[4](manager,&key.Value,&value);
            }
            if(status==1) {
                if(s->Objects.Last!=s->Objects.End) *s->Objects.Last++=value;
                else Insert_Qword_SV(&s->Objects,s->Objects.Last,&value);
            }
        }
    }
    s->Found=s->Lookup.Size?Find_Named_Element_Entry((&engine::factions::Primary()),&s->Lookup):nullptr;
    Resolve_Name_Unless_None(s->NamesA); Resolve_Name_Unless_None(s->NamesB);
    Resolve_Name_Unless_None(s->NamesC); Resolve_Name_Unless_None(s->NamesD);
    Resolve_Name_Unless_None(s->NamesE); Resolve_Name_Unless_None(s->NamesF);
    Resolve_Name_Unless_None(s->NamesG); Resolve_Name_Unless_None(s->NamesH);
}
REIMPL_REPLACE(0x1402c79d0,leaf::Resolve_Type_Names_TH);
void Append_Ribbon_Point_TH(void* self,const void* point) {engine::graphics::Append_Dynamic_Terrain_Track_Record(*static_cast<engine::graphics::Terrain_Ribbon*>(self),point);}
REIMPL_REPLACE(0x14015cbb0,leaf::Append_Ribbon_Point_TH);
}

#include "game/io/dynamic_vector.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
namespace {
struct Point_TH { float X,Y,Z; };
struct CampaignView_TH {
    Byte Pad00[0xde0]; void* Panels; I32 PanelCount; Byte Paddec[0x1d4]; void* Camera;
    Byte Padfc8[0x40]; float Width,Height; Byte Pad1010[0x111c]; Point_TH Mouse;
    Byte Pad2138[0x28]; void* Selected; DynamicVectorClass<void*> Selection;
    float DragX,DragY; std::uint16_t DragFlags; Byte Pad218a[6]; void* DragA; void* DragB;
    Byte Pad21a0[0x6b0]; void(*Click)(Point_TH*); void(*Complete)(Byte);
};
static_assert(offsetof(CampaignView_TH, Panels)==0xde0);
static_assert(offsetof(CampaignView_TH, PanelCount)==0xde8);
static_assert(offsetof(CampaignView_TH, Camera)==0xfc0);
static_assert(offsetof(CampaignView_TH, Width)==0x1008);
static_assert(offsetof(CampaignView_TH, Height)==0x100c);
static_assert(offsetof(CampaignView_TH, Mouse)==0x212c);
static_assert(offsetof(CampaignView_TH, Selected)==0x2160);
static_assert(offsetof(CampaignView_TH, Selection)==0x2168);
static_assert(offsetof(CampaignView_TH, DragX)==0x2180);
static_assert(offsetof(CampaignView_TH, DragY)==0x2184);
static_assert(offsetof(CampaignView_TH, DragFlags)==0x2188);
static_assert(offsetof(CampaignView_TH, DragA)==0x2190);
static_assert(offsetof(CampaignView_TH, DragB)==0x2198);
static_assert(offsetof(CampaignView_TH, Click)==0x2850);
static_assert(offsetof(CampaignView_TH, Complete)==0x2858);
struct CampaignMode_TH { void* Vtable; Byte Pad08[0x10]; void* Objects; Byte Pad20[0x70]; void* Camera; };
static_assert(offsetof(CampaignMode_TH, Objects)==0x18);
static_assert(offsetof(CampaignMode_TH, Camera)==0x90);
struct SelectionControl_TH { Byte Pad00[0xc0]; Byte Flags; };
static_assert(offsetof(SelectionControl_TH, Flags)==0xc0);
I32 Mode_TH(void* mode) {
    // Signature from call sites 0x1402ea3c7/40f/4e9: only rcx is defined, EAX tested.
    using Fn=I32(*)(void*); return (*static_cast<Fn**>(mode))[28](mode);
}
struct Bounds_TH { Byte Pad00[8]; float X,Y; Byte Pad10[4]; float Width,Height; Byte Pad1c[0x14]; float Scale; };
static_assert(offsetof(Bounds_TH, X)==8);
static_assert(offsetof(Bounds_TH, Y)==0xc);
static_assert(offsetof(Bounds_TH, Width)==0x14);
static_assert(offsetof(Bounds_TH, Height)==0x18);
static_assert(offsetof(Bounds_TH, Scale)==0x30);
struct ImageBounds_TH { Byte Pad00[8]; leaf_f::CachedPairOwner** Image; float X,Y; Byte Pad18[0x28]; float Scale; };
static_assert(offsetof(ImageBounds_TH, Image)==8);
static_assert(offsetof(ImageBounds_TH, X)==0x10);
static_assert(offsetof(ImageBounds_TH, Y)==0x14);
static_assert(offsetof(ImageBounds_TH, Scale)==0x40);
struct PanelType_TH { Byte Pad00[0x2c9]; Byte Expanded; };
static_assert(offsetof(PanelType_TH, Expanded)==0x2c9);
struct PanelObject_TH { Byte Pad00[0xb8]; PanelType_TH* Type; };
static_assert(offsetof(PanelObject_TH, Type)==0xb8);
// Campaign panel record, 0x188 stride; controls named by their observed record offsets.
struct CampaignPanel_TH {
    PanelObject_TH* Object; void* Presence[3]; void* Primary[3]; Byte Pad38[0x10];
    void* Image48; Byte Pad50[8]; void* Control58; void* Row60[5];
    void* Control88; void* Control90; void* Row98[9]; void* ControlE0; Byte PadE8[8];
    void* ControlF0; void* ControlF8; void* Control100; void* Control108; void* Control110; void* Control118;
    void* Control120; Byte Pad128[8]; void* Control130; Byte Pad138[8]; void* Control140;
    void* Alternate148[2]; Byte Pad158[8]; void* Control160; void* Control168; void* Image170; void* Control178; Byte Pad180[8];
};
static_assert(sizeof(CampaignPanel_TH)==0x188);
static_assert(offsetof(CampaignPanel_TH, Object)==0);
static_assert(offsetof(CampaignPanel_TH, Presence)==8);
static_assert(offsetof(CampaignPanel_TH, Primary)==0x20);
static_assert(offsetof(CampaignPanel_TH, Image48)==0x48);
static_assert(offsetof(CampaignPanel_TH, Control58)==0x58);
static_assert(offsetof(CampaignPanel_TH, Row60)==0x60);
static_assert(offsetof(CampaignPanel_TH, Control88)==0x88);
static_assert(offsetof(CampaignPanel_TH, Control90)==0x90);
static_assert(offsetof(CampaignPanel_TH, Row98)==0x98);
static_assert(offsetof(CampaignPanel_TH, ControlE0)==0xe0);
static_assert(offsetof(CampaignPanel_TH, ControlF0)==0xf0);
static_assert(offsetof(CampaignPanel_TH, ControlF8)==0xf8);
static_assert(offsetof(CampaignPanel_TH, Control100)==0x100);
static_assert(offsetof(CampaignPanel_TH, Control108)==0x108);
static_assert(offsetof(CampaignPanel_TH, Control110)==0x110);
static_assert(offsetof(CampaignPanel_TH, Control118)==0x118);
static_assert(offsetof(CampaignPanel_TH, Control120)==0x120);
static_assert(offsetof(CampaignPanel_TH, Control130)==0x130);
static_assert(offsetof(CampaignPanel_TH, Control140)==0x140);
static_assert(offsetof(CampaignPanel_TH, Alternate148)==0x148);
static_assert(offsetof(CampaignPanel_TH, Control160)==0x160);
static_assert(offsetof(CampaignPanel_TH, Control168)==0x168);
static_assert(offsetof(CampaignPanel_TH, Image170)==0x170);
static_assert(offsetof(CampaignPanel_TH, Control178)==0x178);
bool Hidden_TH(void* control) {
    // Optional planet controls (FoC corruption image and icon) have no hit bounds in EaW.
    return !control || leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(control));
}
bool Contains_Bounds_TH(const Bounds_TH* b,const Point_TH& p) {
    if(b->Width==0.0f || b->Height==0.0f) return false;
    float half=(b->Width/2.0f)*b->Scale;
    if(b->X-half>p.X || p.X>half+b->X) return false;
    half=(b->Height/2.0f)*b->Scale;
    return !(b->Y-half>p.Y || p.Y>half+b->Y); // JA rejects only ordered greater, NaNs pass.
}
bool Hit_Control_TH(void* control,const Point_TH& p,bool alternate=false) {
    // Signature from call sites 0x1403cd6cb, 0x1403cd829 and peers: rcx only; RAX dereferenced.
    using Fn=Bounds_TH*(*)(void*);
    return Contains_Bounds_TH((*static_cast<Fn**>(control))[alternate?77:76](control),p);
}
bool Hit_Image_TH(void* control,const Point_TH& p) {
    // Signature from call sites 0x1403ce542/603: rcx receiver and DL=1, RAX dereferenced.
    using Fn=ImageBounds_TH*(*)(void*,Byte);
    auto* b=(*static_cast<Fn**>(control))[78](control,1);
    float width=0; I32 height=0;
    if(*b->Image) {
        width=static_cast<float>(leaf_f::Get_Cached_Value_18(*b->Image));
        if(*b->Image) height=leaf_f::Get_Cached_Value_1C(*b->Image);
    }
    const float h=static_cast<float>(height);
    if(width==0.0f || h==0.0f) return false;
    const float dx=(width/2.0f)*b->Scale,dy=(h/2.0f)*b->Scale;
    return !(b->X-dx>p.X || p.X>dx+b->X || b->Y-dy>p.Y || p.Y>dy+b->Y);
}
}
namespace leaf {
void Complete_Drag_Selection_TH(void* self) {
    auto* s=static_cast<CampaignView_TH*>(self);
    const float top=(s->DragY>s->Mouse.Y?s->DragY:s->Mouse.Y)/s->Height;
    const float right=(s->DragX>s->Mouse.X?s->DragX:s->Mouse.X)/s->Width;
    const float bottom=(s->DragY<s->Mouse.Y?s->DragY:s->Mouse.Y)/s->Height;
    const float left=(s->DragX<s->Mouse.X?s->DragX:s->Mouse.X)/s->Width;
    float position[2]{};
    Unselect_Campaign_Components_TE(s);
    for(I32 index=0x60;index<=0xe0;++index) {
        auto* control=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
        if(!control || !statics::Record_Bit_Or_Zero<0x3e0,1>(static_cast<const Byte*>(control)) || Hidden_TH(control) || (static_cast<SelectionControl_TH*>(control)->Flags&4)) continue;
        if(!leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),0)) continue;
        // Signature from call site 0x1403de233: rcx receiver, rdx output (0x10 bytes before the next stack local).
        alignas(16) Byte point[0x10]; using PointFn=void*(*)(void*,void*);
        void* result=(*static_cast<PointFn**>(control))[10](control,point);
        Project_World_Point_BW(s->Camera,result,&position[0],&position[1],nullptr);
        if(!(position[0]>=left && right>=position[0] && top>=position[1] && position[1]>=bottom)) continue;
        const char* name=Text_CStr_Or_Null_Entry(control);
        Debug_Printf("Drag selection adding %s\012",name);
        // Signature from call site 0x1403de2a7: only rcx defined; return unused.
        using SelectFn=void(*)(void*); (*static_cast<SelectFn**>(control))[18](control);
        auto& v=s->Selection;
        if(v.ActiveCount>=v.VectorMax) {
            I32 growth=v.VectorMax/10; if(growth<10) growth=10;
            Resize_Pointer_Vector_BV(&v,static_cast<U32>(growth+v.VectorMax),0,1);
        }
        v.Vector[v.ActiveCount]=control; ++v.ActiveCount;
    }
    s->DragFlags=0;
    // Signature from call sites 0x1403de35b/378: rcx receiver, EDX=1; deleting destructor slot 0.
    using DeleteFn=void*(*)(void*,U32);
    if(s->DragA) { (*static_cast<DeleteFn**>(s->DragA))[0](s->DragA,1); s->DragA=nullptr; }
    if(s->DragB) { (*static_cast<DeleteFn**>(s->DragB))[0](s->DragB,1); s->DragB=nullptr; }
}
REIMPL_REPLACE(0x1403de120,leaf::Complete_Drag_Selection_TH);
void Place_Selected_Campaign_Object_TH(void* self) {
    auto* s=static_cast<CampaignView_TH*>(self); Point_TH point{};
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    I32 kind=mode?Mode_TH(mode):*engine::modes::Manager_Field<I32,0x1c>();
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if(kind==1) { Screen_Terrain_Point_TA(mode,static_cast<I32>(s->Mouse.X),static_cast<I32>(s->Mouse.Y),&point.X); }
    else {
        kind=mode?Mode_TH(mode):*engine::modes::Manager_Field<I32,0x1c>();
        mode=*engine::modes::Manager_Field<void*,0x38>();
        if(kind==2) {
            Point_TH origin,direction;
            Camera_Pixel_Ray_RY(static_cast<CampaignMode_TH*>(mode)->Camera,static_cast<I32>(s->Mouse.X),static_cast<I32>(s->Mouse.Y),&origin.X,&direction.X);
            point.X=(((origin.X+direction.X)-origin.X)/((origin.Z+direction.Z)-origin.Z))*(0.0f-origin.Z)+origin.X;
            point.Y=(((origin.Y+direction.Y)-origin.Y)/((origin.Z+direction.Z)-origin.Z))*(0.0f-origin.Z)+origin.Y;
        }
    }
    mode=*engine::modes::Manager_Field<void*,0x38>();
    if(Mode_TH(mode)==0) return;
    // Capture slot before the intervening direct calls, as at 0x1402ea516.
    // Signature from call site 0x1402ea544: rcx mode, EDX player, R8 point, R9 object, two byte flags on stack; AL tested.
    using PlaceFn=bool(*)(void*,I32,const Point_TH*,U64,Byte,Byte);
    PlaceFn place=(*static_cast<PlaceFn**>(mode))[80];
    U64 object=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Selected),0);
    I32 player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(place(mode,player,&point,object,0,1)) {
        object=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(s->Selected),0);
        player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        auto* current=*engine::modes::Manager_Field<CampaignMode_TH*,0x38>();
        if(Has_Population_Headroom_PE(current->Objects,player,reinterpret_cast<void*>(object)) && s->Click) s->Click(&s->Mouse);
    }
    // Signature from call site 0x1402ea5b7: CL=1, no other defined argument registers.
    if(s->Complete) s->Complete(1);
}
REIMPL_REPLACE(0x1402ea380,leaf::Place_Selected_Campaign_Object_TH);
void* Hit_Campaign_Panels_TH(void* self,const float* mouse) {
    auto* s=static_cast<CampaignView_TH*>(self); Point_TH origin; Point_TH direction;
    Camera_Pixel_Ray_RY(s->Camera,static_cast<I32>(mouse[0]),static_cast<I32>(mouse[1]),&origin.X,&direction.X);
    void* fallback=nullptr;
    for(I32 i=0;i<s->PanelCount;++i) {
        auto* panel=static_cast<CampaignPanel_TH*>(s->Panels)+i;
        if(!panel || !panel->Object || !panel->Object->Type) continue;
        if(!panel->Object->Type->Expanded) {
            if(!Hidden_TH(panel->Control178) && Hit_Control_TH(panel->Control178,origin)) return panel->Control178;
            continue;
        }
        for(int j=0;j<3;++j) {
            void* c=panel->Primary[j]; if(!c || Hidden_TH(c)) continue;
            c=panel->Primary[j];
            // Primary bounds are always fetched before the presence flag is checked.
            using Fn=Bounds_TH*(*)(void*); auto* bounds=(*static_cast<Fn**>(c))[76](c);
            if(panel->Presence[j] && Contains_Bounds_TH(bounds,origin) && s->Selected!=panel->Primary[j]) return panel->Primary[j];
            if(Hit_Control_TH(panel->Primary[j],origin,true) && s->Selected!=panel->Primary[j]) return panel->Primary[j];
        }
        for(int j=0;j<2;++j) { void* c=panel->Alternate148[j]; if(!Hidden_TH(c) && Hit_Control_TH(panel->Alternate148[j],origin,true)) return panel->Alternate148[j]; }
        void* c=panel->Control130;
        if(!Hidden_TH(c)) {
            if(Hit_Control_TH(panel->Control130,origin) && s->Selected!=panel->Control130) return panel->Control130;
            if(Hit_Control_TH(panel->Control130,origin,true) && s->Selected!=panel->Control130) return panel->Control130;
        }
        void* CampaignPanel_TH::* controls[]={&CampaignPanel_TH::ControlF0,&CampaignPanel_TH::ControlF8,&CampaignPanel_TH::Control100,&CampaignPanel_TH::Control108,&CampaignPanel_TH::Control110,&CampaignPanel_TH::Control118,&CampaignPanel_TH::Control58,&CampaignPanel_TH::Control88,&CampaignPanel_TH::Control90,&CampaignPanel_TH::ControlE0,&CampaignPanel_TH::Control160,&CampaignPanel_TH::Control168,&CampaignPanel_TH::Control120,&CampaignPanel_TH::Control140,&CampaignPanel_TH::Control178};
        for(auto member:controls) { void* control=panel->*member; if(!Hidden_TH(control) && Hit_Control_TH(panel->*member,origin)) return panel->*member; }
        for(int j=0;j<5;++j) { c=panel->Row60[j]; if(!Hidden_TH(c) && Hit_Control_TH(panel->Row60[j],origin)) return panel->Row60[j]; }
        for(int j=0;j<9;++j) { c=panel->Row98[j]; if(!Hidden_TH(c) && Hit_Control_TH(panel->Row98[j],origin)) return panel->Row98[j]; }
        if(!Hidden_TH(panel->Image170) && Hit_Image_TH(panel->Image170,origin)) return panel->Image170;
        if(!Hidden_TH(panel->Image48) && Hit_Image_TH(panel->Image48,origin)) fallback=panel->Image48;
    }
    return fallback;
}
REIMPL_REPLACE(0x1403cd5f0,leaf::Hit_Campaign_Panels_TH);
}
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
namespace {
struct StoryParameters_TH { Byte Pad00[0x360]; void* Player; U32 Event; U32 Pad36c; void* Type; };
static_assert(offsetof(StoryParameters_TH, Player)==0x360);
static_assert(offsetof(StoryParameters_TH, Event)==0x368);
static_assert(offsetof(StoryParameters_TH, Type)==0x370);
struct PathSettings_TH { Byte Pad00[0x146]; Byte GridAligned; };
static_assert(offsetof(PathSettings_TH, GridAligned)==0x146);
struct FactionType_TH { Byte Pad00[0x20a8]; Byte Active; };
static_assert(offsetof(FactionType_TH, Active)==0x20a8);
struct Player_TH { Byte Pad00[0x4c]; I32 Id; Byte Pad50[0x18]; FactionType_TH* Faction; };
static_assert(offsetof(Player_TH, Id)==0x4c);
static_assert(offsetof(Player_TH, Faction)==0x68);
struct LinkedUnit_TH { Byte Pad00[0x58]; I32 Id; Byte Pad5c[0x23c]; void* Type; Byte Pad2a0[0x100]; Byte Flags; };
static_assert(offsetof(LinkedUnit_TH, Id)==0x58);
static_assert(offsetof(LinkedUnit_TH, Type)==0x298);
static_assert(offsetof(LinkedUnit_TH, Flags)==0x3a0);
struct ObjectLink_TH { void* Unknown; ObjectLink_TH* Next; void* Unknown10; void* Member; };
static_assert(offsetof(ObjectLink_TH, Next)==8);
static_assert(offsetof(ObjectLink_TH, Member)==0x18);
struct UnitList_TH { Byte Pad00[8]; ObjectLink_TH Sentinel; Byte Pad28[0x20]; };
static_assert(sizeof(UnitList_TH)==0x48);
static_assert(offsetof(UnitList_TH, Sentinel)==8);
struct UnitSearch_TH {
    Byte Pad00[0x38]; UnitList_TH All; Byte Pad80[0x48]; UnitList_TH* Players;
    Byte PadD0[0x380]; DynamicVectorClass<LinkedUnit_TH*> Candidates;
};
static_assert(offsetof(UnitSearch_TH, All)==0x38);
static_assert(offsetof(UnitSearch_TH, Players)==0xc8);
static_assert(offsetof(UnitSearch_TH, Candidates)==0x450);
I32 Player_Count_TH() { return static_cast<I32>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3); }
}
namespace leaf {
std::uintptr_t Set_Story_Target_Parameter_TH(void* self,I32 kind,void* input) {
    auto* s=static_cast<StoryParameters_TH*>(self); auto** strings=static_cast<game_stl::String**>(input);
    if(kind==0) {
        game_stl::String key{}; game_stl::Construct_Empty(&key);
        void* faction=engine::lua::With_Cleanup(&key,engine::lua::Tidy_String,[&]{
            Assign_String_TA(&key,(*strings)->c_str(),std::strlen((*strings)->c_str()));
            return Find_Named_Element_Entry(&engine::factions::Primary(),&key);
        });
        if(!faction) return Story_Log_Printf_NL("ERROR! STORY MODE - Unable to find faction %s\015\012",(*strings)->c_str());
        s->Player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction);
        if(s->Player) return reinterpret_cast<std::uintptr_t>(s->Player);
        return Story_Log_Printf_NL("ERROR!  STORY MODE - Unable to find plater of faction %s\015\012",(*strings)->c_str());
    }
    if(kind==1) {
        const char* name=(*strings)->c_str(); U32 hash=0;
        if(name) {
            hash=crc32_bytes_Entry(name,static_cast<U32>(std::strlen(name)),0);
            auto* head=*engine::story::Name_Registry_As<leaf_h::HashNode*>(); auto* found=head; auto* node=head->Parent_8;
            while(!node->IsNil_19) { if(node->Key_1c<hash) node=node->Right_10; else { found=node; node=node->Left_0; } }
            if(!found->IsNil_19 && found->Key_1c<=hash && found!=head) { s->Event=found->Value_20; return hash; }
        }
        s->Event=0; return hash;
    }
    if(kind==2) {
        s->Type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(*strings));
        if(!s->Type) return Story_Log_Printf_NL("ERROR!  STORY MODE - Unable to find object type %s\015\012",(*strings)->c_str());
        return reinterpret_cast<std::uintptr_t>(s->Type);
    }
    return 0;
}
REIMPL_REPLACE(0x140463c90,leaf::Set_Story_Target_Parameter_TH);
void* Find_Compatible_Allied_Unit_TH(void* self,void* key,I32 player,void* excluded) {
    auto* s=static_cast<UnitSearch_TH*>(self);
    auto* selected=::players::Native_Index_Lookup<Player_TH*(*)(void*,I32)>()(::players::Primary_Field<void>(),player);
    if(!selected || !selected->Faction) return nullptr;
    auto* faction=selected->Faction;
    for(I32 i=0;i<Player_Count_TH();++i) {
        auto* other=::players::Native_Index_Lookup<Player_TH*(*)(void*,I32)>()(::players::Primary_Field<void>(),i);
        if(!other || !Flag_Table_Is_Clear_For_Entry(selected,other) || !other->Faction || !other->Faction->Active) continue;
        s->Candidates.ActiveCount=0;
        auto* list=other->Id==-1?&s->All:s->Players+other->Id;
        auto* end=&list->Sentinel;
        for(auto* node=end->Next;node!=end;node=node->Next) {
            auto* unit=node->Member?reinterpret_cast<LinkedUnit_TH*>(static_cast<Byte*>(node->Member)-0x18):nullptr;
            if(unit->Id==-1) continue;
            auto& v=s->Candidates;
            if(v.ActiveCount>=v.VectorMax) { I32 growth=v.VectorMax/10; if(growth<10) growth=10; Resize_Pointer_Vector_BV(&v,static_cast<U32>(growth+v.VectorMax),0,1); }
            v.Vector[v.ActiveCount]=unit; ++v.ActiveCount;
            if(v.ActiveCount>=0x7fffffff) break;
        }
        for(I32 j=0;j<s->Candidates.ActiveCount;++j) {
            auto* unit=s->Candidates.Vector[j];
            if(unit && unit!=excluded && !(unit->Flags&0x42) && !(unit->Flags&0x80) && Has_Mode_Pair_Key_SV(unit->Type,faction,key)) return unit;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402a8920,leaf::Find_Compatible_Allied_Unit_TH);
void Simplify_Path_Points_TH(void* self,void* points,void* output) {
    auto* s=static_cast<PathSettings_TH*>(self); auto* in=static_cast<game_stl::Vector<Point_TH>*>(points);
    auto* out=static_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(output);
    U32 i=0;
    if(in->size()==0) return;
    do {
        const U64 start=i;
        Point_TH first=in->First[i]; U32 zero[3]{}; leaf_h::Record52 temporary;
        auto* record=leaf_h::Construct_Record52(&temporary,reinterpret_cast<const U32*>(&first),zero);
        if(out->Last==out->End) Insert_Record52_SZ(out,out->Last,record);
        else { leaf_h::ToolTipInfo_Assign(out->Last,reinterpret_cast<const leaf_h::ToolTipInfo*>(record)); ++out->Last; }
        U32 j=static_cast<U32>(in->size()-1); bool jumped=false;
        while(j>i) {
            Point_TH last=in->First[j]; bool check=true;
            if(s->GridAligned) {
                I32 x=static_cast<I32>(((last.X-first.X)+engine::modes::Terrain_Grid().Offset_X) / engine::modes::Terrain_Grid().Cell_Width);
                I32 y=static_cast<I32>(((last.Y-first.Y)+engine::modes::Terrain_Grid().Offset_Y) / engine::modes::Terrain_Grid().Cell_Height);
                U32 ax=x<0?0-static_cast<U32>(x):static_cast<U32>(x),ay=y<0?0-static_cast<U32>(y):static_cast<U32>(y);
                check=x==0 || y==0 || ax==ay;
            }
            if(check && Check_Offset_Path_Edges_PP(s,&first.X,&last.X) && Segment_Has_Path_Clearance_CM(s,&first.X,&last.X)) { i=j; jumped=true; break; }
            --j;
        }
        if(!jumped) { if(start==in->size()-1) return; ++i; }
    } while(i<in->size());
}
REIMPL_REPLACE(0x1405a49c0,leaf::Simplify_Path_Points_TH);
}
#include <windows.h>
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
namespace {
HANDLE Process_Heap_TH() { return (*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Allocate_TH(U64 bytes) { return (*reimpl::at<decltype(&HeapAlloc)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_TH(),0,bytes); }
void* Heap_Reallocate_TH(void* data,U64 bytes) { return (*reimpl::at<decltype(&HeapReAlloc)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_TH(),0,data,bytes); }
void Heap_Free_TH(void* data) { (*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_TH(),0,data); }
U64 Array_Allocation_Bytes_TH(U64 count,U64 stride) {
    if(count>(~U64{0}-8)/stride) return ~U64{0};
    return count*stride+8;
}
template<class T,class Construct> T* Construct_Array_TH(I32 count,Construct construct) {
    U64 n=static_cast<U64>(static_cast<std::int64_t>(count));
    auto* cookie=static_cast<U64*>(reimpl::original<void*(*)(U64)>(0x140769c9c)(Array_Allocation_Bytes_TH(n,sizeof(T))));
    if(!cookie) return nullptr;
    *cookie=n; auto* data=reinterpret_cast<T*>(cookie+1);
    for(U64 i=0;i<n;++i) construct(data+i);
    return data;
}
template<class T,class Destroy> void Destroy_Array_TH(T* data,Destroy destroy) {
    if(!data) return;
    U64 n=reinterpret_cast<U64*>(data)[-1];
    for(U64 i=n;i!=0;--i) destroy(data+i-1);
    reimpl::original<void(*)(void*,U64)>(0x140769ca4)(reinterpret_cast<U64*>(data)-1,n*sizeof(T)+8);
}
struct WeatherRecord_TH { game_stl::String Name,Value; U32 A,B,C; Byte Pad4c[4]; };
static_assert(sizeof(WeatherRecord_TH)==0x50);
static_assert(offsetof(WeatherRecord_TH, Name)==0);
static_assert(offsetof(WeatherRecord_TH, Value)==0x20);
static_assert(offsetof(WeatherRecord_TH, A)==0x40);
static_assert(offsetof(WeatherRecord_TH, B)==0x44);
static_assert(offsetof(WeatherRecord_TH, C)==0x48);
struct RegisteredPair_TH { void* Object; U64 Id; };
static_assert(sizeof(RegisteredPair_TH)==0x10);
struct RegistryRecord_TH { RegisteredPair_TH A,B,C; game_stl::String Name; U64 Value; };
static_assert(sizeof(RegistryRecord_TH)==0x58);
static_assert(offsetof(RegistryRecord_TH, A)==0);
static_assert(offsetof(RegistryRecord_TH, B)==0x10);
static_assert(offsetof(RegistryRecord_TH, C)==0x20);
static_assert(offsetof(RegistryRecord_TH, Name)==0x30);
static_assert(offsetof(RegistryRecord_TH, Value)==0x50);
struct LuaDescriptor_TH { void* Vtable; LuaDescriptor_TH* Next; };
static_assert(offsetof(LuaDescriptor_TH, Next)==8);
struct LuaTable_TH { Byte Pad00[0x10]; game_stl::Vector<void*> Values; };
static_assert(offsetof(LuaTable_TH, Values)==0x10);
struct LuaNumber_TH { Byte Pad00[0x10]; double Value; };
static_assert(offsetof(LuaNumber_TH, Value)==0x10);
struct LuaText_TH { Byte Pad00[0x10]; game_stl::String Text; };
static_assert(offsetof(LuaText_TH, Text)==0x10);
struct ContrastSettings_TH { Byte Pad00[0x60]; Byte Table[0x40]; float Min,Max; };
static_assert(offsetof(ContrastSettings_TH, Table)==0x60);
static_assert(offsetof(ContrastSettings_TH, Min)==0xa0);
static_assert(offsetof(ContrastSettings_TH, Max)==0xa4);
// Signatures from call sites 0x14066f103/10b/141 and all repeated casts:
// reference slots 0/1 take only rcx, slot 4 returns a descriptor chain in RAX.
void Lua_AddRef_TH(void* p) { using Fn=void(*)(void*); (*static_cast<Fn**>(p))[0](p); }
void Lua_Release_TH(void* p) { using Fn=void(*)(void*); (*static_cast<Fn**>(p))[1](p); }
void* Lua_Cast_Release_TH(void* p,std::uintptr_t type) {
    if(!p) return nullptr;
    Lua_AddRef_TH(p);
    using Fn=LuaDescriptor_TH*(*)(void*);
    auto* node=(*static_cast<Fn**>(p))[4](p); void* result=nullptr;
    for(;node;node=node->Next) if(engine::lua::Type_Matches(node,type)) { Lua_AddRef_TH(p); result=p; break; }
    Lua_Release_TH(p); return result;
}
struct MeshPair_TH { void* Mesh; void* Material; };
static_assert(sizeof(MeshPair_TH)==0x10);
struct RenderableMesh_TH {
    void* Vtable; Byte Pad08[8]; void* ListenerVtable; Byte Pad18[8]; void* OtherVtable; Byte Pad28[0xa0];
    game_stl::String Name; DynamicVectorClass<MeshPair_TH> Submeshes; U32 Bounds[6]; U32 FlagsA,FlagsB;
};
static_assert(offsetof(RenderableMesh_TH,Vtable)==0);
static_assert(offsetof(RenderableMesh_TH,ListenerVtable)==0x10);
static_assert(offsetof(RenderableMesh_TH,OtherVtable)==0x20);
static_assert(offsetof(RenderableMesh_TH,Name)==0xc8);
static_assert(offsetof(RenderableMesh_TH,Submeshes)==0xe8);
static_assert(offsetof(RenderableMesh_TH,Bounds)==0x100);
static_assert(offsetof(RenderableMesh_TH,FlagsA)==0x118);
static_assert(offsetof(RenderableMesh_TH,FlagsB)==0x11c);
// Reference slots on mesh pairs: signature from call sites 0x14014c04e onward, rcx only.
void Replace_Reference_TH(void*& dest,void* const& src) {
    if(dest!=src) { if(dest) Lua_Release_TH(dest); dest=src; if(dest) Lua_AddRef_TH(dest); }
}
struct QueueNode_TH { void* Vtable; Byte Pad08[8]; QueueNode_TH* Next; QueueNode_TH* Prev; };
static_assert(offsetof(QueueNode_TH,Next)==0x10);
static_assert(offsetof(QueueNode_TH,Prev)==0x18);
struct QueueList_TH { QueueNode_TH* Head; QueueNode_TH* Tail; I32 Count; U32 Pad14; };
static_assert(sizeof(QueueList_TH)==0x18);
static_assert(offsetof(QueueList_TH,Head)==0);
static_assert(offsetof(QueueList_TH,Tail)==8);
static_assert(offsetof(QueueList_TH,Count)==0x10);
struct QueueOwner_TH {
    Byte Pad00[0x28]; QueueList_TH A,B; DynamicVectorClass<void*> Arrays[4];
    U32 Count; Byte Enabled,FlagA,FlagB,Padbf; game_stl::String Name;
    Byte Pade0[0x20]; game_stl::String Name2; Byte Pad120[8]; game_stl::String Name3;
};
static_assert(offsetof(QueueOwner_TH,A)==0x28);
static_assert(offsetof(QueueOwner_TH,B)==0x40);
static_assert(offsetof(QueueOwner_TH,Arrays)==0x58);
static_assert(offsetof(QueueOwner_TH,Count)==0xb8);
static_assert(offsetof(QueueOwner_TH,Enabled)==0xbc);
static_assert(offsetof(QueueOwner_TH,FlagA)==0xbd);
static_assert(offsetof(QueueOwner_TH,FlagB)==0xbe);
static_assert(offsetof(QueueOwner_TH,Name)==0xc0);
static_assert(offsetof(QueueOwner_TH,Name2)==0x100);
static_assert(offsetof(QueueOwner_TH,Name3)==0x128);
void Unlink_Queue_Head_TH(QueueList_TH& list) {
    auto* old=list.Head; if(!old) return;
    auto* cursor=old;
    if(old->Next) { old->Next->Prev=nullptr; cursor=list.Head; }
    list.Head=cursor->Next; if(!list.Head) list.Tail=nullptr;
    old->Next=nullptr; old->Prev=nullptr; --list.Count;
}
}
namespace leaf {
void Resize_Weather_Records_TH(void* self,U32 requested,Byte activate,Byte preserve) {
    audio::Resize_Weather_Audio_Vector(self,0x24,requested,activate,preserve);
}
REIMPL_REPLACE(0x140324910,leaf::Resize_Weather_Records_TH);
void Resize_Registry_Records_TH(void* self,U32 requested,Byte activate,Byte preserve) {
    auto* v=static_cast<DynamicVectorClass<RegistryRecord_TH>*>(self);
    if(requested>0x7fffffffu)throw std::length_error("Invalid triple registry capacity");
    const auto n=static_cast<I32>(requested);
    if(!requested){Clear_Registry_Record58_Vector_OJ(v);return;}
    const auto bytes=static_cast<std::size_t>(requested)*sizeof(RegistryRecord_TH);
    if(v->IsAllocated) {
        auto* data=static_cast<RegistryRecord_TH*>(v->Vector?HeapReAlloc(GetProcessHeap(),0,v->Vector,bytes):HeapAlloc(GetProcessHeap(),0,bytes));
        if(!data)throw std::bad_alloc();
        const bool had=v->Vector!=nullptr;v->Vector=data;v->VectorMax=n;v->ActiveCount=activate?n:(had?std::min(v->ActiveCount,n):0);return;
    }
    auto* cookie=static_cast<U64*>(foundation::Allocate(bytes+8));*cookie=requested;
    auto* data=reinterpret_cast<RegistryRecord_TH*>(cookie+1);I32 constructed=0;
    try {
        for(;constructed<n;++constructed) {
            auto* p=data+constructed;Clear_Pair16_Base(&p->A);Clear_Pair16_Base(&p->B);Clear_Pair16_Base(&p->C);
            Construct_Speech_Event_Reference_CG(&p->Name);
        }
        if(preserve&&v->Vector)for(I32 i=0;i<std::min(n,static_cast<I32>(v->VectorMax));++i)Assign_Triple_Name_TX(data+i,v->Vector+i);
    }catch(...) {
        while(constructed) {
            auto* p=data+--constructed;Unregister_From_Registry_C_And_Clear_String(&p->Name);
            Release_Owned_Pointer_Base(&p->C.Object);Release_Owned_Pointer_Base(&p->B.Object);Release_Owned_Pointer_Base(&p->A.Object);
        }
        foundation::Deallocate(cookie);throw;
    }
    const auto active=v->Vector?std::min(v->ActiveCount,n):0;
    Clear_Registry_Record58_Vector_OJ(v);
    v->Vector=data;v->VectorMax=n;v->ActiveCount=activate?n:active;
}
REIMPL_REPLACE(0x14033f280,leaf::Resize_Registry_Records_TH);
void Parse_Contrast_Settings_TH(void* self,void* input) {
 auto* s=static_cast<ContrastSettings_TH*>(self);double minimum=0,maximum=0;
 if(engine::ai::Read_Contrast_Settings(s->Table,input,&minimum,&maximum)){s->Min=static_cast<float>(minimum);s->Max=static_cast<float>(maximum);}
}
REIMPL_REPLACE(0x14066f0c0,leaf::Parse_Contrast_Settings_TH);
void* Copy_Renderable_Mesh_TH(void* self,const void* source){return engine::graphics::Copy_Renderable_Mesh(self,source);}
std::uintptr_t Clear_Queue_Owner_TH(void* self) {
    return events::Clear_Scheduled_Queue(self);
}
// Registration lives in events/scheduled_queue.cpp.
}
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
namespace {
struct PacketNode_TH { PacketNode_TH* Next; PacketNode_TH* Previous; void* Packet; };
struct PacketReference_TH { Byte Pad00[0x60]; void* Vtable; };
static_assert(offsetof(PacketReference_TH,Vtable)==0x60);
struct PacketHandler_TH {
    Byte Pad00[0x88]; PacketNode_TH* Head; U64 Count; void* Transport; std::uint16_t State;
    Byte PadA2[6]; Byte CriticalSection[0x28]; void* Mutex; const char* Owner;
};
static_assert(offsetof(PacketHandler_TH,Head)==0x88);
static_assert(offsetof(PacketHandler_TH,Count)==0x90);
static_assert(offsetof(PacketHandler_TH,Transport)==0x98);
static_assert(offsetof(PacketHandler_TH,State)==0xa0);
static_assert(offsetof(PacketHandler_TH,CriticalSection)==0xa8);
static_assert(offsetof(PacketHandler_TH,Mutex)==0xd0);
static_assert(offsetof(PacketHandler_TH,Owner)==0xd8);
void Lock_Packet_Handler_TH(PacketHandler_TH* s,const char* name) {
    if((*reimpl::at<U32(*)(void*,U32)>(reimpl::Import::KERNEL32_WaitForSingleObject))(s->Mutex,10000)==0) s->Owner=name;
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",name,s->Owner?s->Owner:"Unknown");
}
void Unlock_Packet_Handler_TH(PacketHandler_TH* s) {
    auto* owner=s->Owner; s->Owner=nullptr;
    if(!(*reimpl::at<I32(*)(void*)>(reimpl::Import::KERNEL32_ReleaseMutex))(s->Mutex)) {
        U32 error=(*reimpl::at<U32(*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
}
}
namespace leaf {
void Prepend_Story_Summary_TH(const char* name,U32 chapter,const void* a,const void* tag,void* value,Byte flagA,Byte flagB) {
    engine::story::Prepend_Dialog_Record(name,static_cast<I32>(chapter),static_cast<const game_stl::String*>(a),
        static_cast<const game_stl::String*>(tag),value,flagA,flagB);
    engine::story::Story_Summary_Frame()=*engine::simulation::Synchronizer_Field<U32,0x0>();
    const auto& first=engine::story::Dialog_Records_State().Data[0];
    Debug_Printf("\012++++ Adding story summary %s, chapter %d, tag %s\012\012",first.Text.c_str(),first.ID,first.Animation.c_str());
}
REIMPL_REPLACE(0x14047dc70,leaf::Prepend_Story_Summary_TH);
}
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/string_vector_storage.hpp"
namespace {
struct NamedFlag_TH { void* Type; game_stl::String Name; U32 Hash; Byte Flag; Byte Pad2D[3]; };
static_assert(sizeof(NamedFlag_TH)==0x30);
static_assert(offsetof(NamedFlag_TH,Name)==8);
static_assert(offsetof(NamedFlag_TH,Hash)==0x28);
static_assert(offsetof(NamedFlag_TH,Flag)==0x2c);
struct NamedTypeEntry_TH { Byte Pad00[0x18]; game_stl::String Name; };
static_assert(offsetof(NamedTypeEntry_TH,Name)==0x18);
struct NamedType_TH { Byte Pad00[0x1a98]; game_stl::Vector<NamedTypeEntry_TH*> Names; };
static_assert(offsetof(NamedType_TH,Names)==0x1a98);
void Lowercase_TH(game_stl::String& text) {
    char* p=const_cast<char*>(text.c_str()); auto* end=p+text.Size;
    for(;p!=end;++p) *p=static_cast<char>(foundation::Lowercase_Character(static_cast<signed char>(*p)));
}
struct WatchedNode_TH { WatchedNode_TH* Next; WatchedNode_TH* Previous; game_stl::String Name; };
struct WatchedFile_TH { game_stl::String Path; U64 Timestamp; Byte Pad28[8]; };
static_assert(sizeof(WatchedFile_TH)==0x30);
static_assert(offsetof(WatchedFile_TH,Timestamp)==0x20);
struct FileWatcher_TH { Byte CriticalSection[0x28]; Byte Pad28[0x28]; WatchedNode_TH* Head; Byte Pad58[0x10]; U64* Timestamps; Byte Pad70[8]; game_stl::Vector<WatchedFile_TH> Files; };
static_assert(offsetof(FileWatcher_TH,Head)==0x50);
static_assert(offsetof(FileWatcher_TH,Timestamps)==0x68);
static_assert(offsetof(FileWatcher_TH,Files)==0x78);
void Append_Changed_Name_TH(DynamicVectorClass<game_stl::String>* out,const game_stl::String* source) {
    if(out->ActiveCount>=out->VectorMax) {
        I32 growth=out->VectorMax/10; if(growth<10) growth=10;
        foundation::set_string_vector_capacity(reinterpret_cast<DynamicVectorClass<std::string>*>(out),out->VectorMax+growth,false,true);
    }
    auto* dest=out->Vector+out->ActiveCount++;
    if(dest!=source) leaf::Assign_String_TA(dest,source->c_str(),source->Size);
}
}
namespace leaf {
bool Set_Named_Type_Flag_TH(void* self,void* type,const void* name,Byte flag) {
    auto* v=static_cast<game_stl::Vector<NamedFlag_TH>*>(self); NamedFlag_TH* found;
    Find_Named_Record_KZ(self,&found,type,name);
    if(found!=v->Last) { if(found->Flag==flag) return false; found->Flag=flag; return true; }
    NamedFlag_TH record{}; record.Type=type; game_stl::Construct_Empty(&record.Name);
    auto* source=static_cast<const game_stl::String*>(name);
    Assign_String_TA(&record.Name,source->c_str(),source->Size); record.Flag=flag; Lowercase_TH(record.Name);
    record.Hash=crc32_bytes_Entry(record.Name.c_str(),static_cast<U32>(record.Name.Size),0);
    auto* t=static_cast<NamedType_TH*>(type);
    for(auto** p=t->Names.First;p!=t->Names.Last;++p) {
        if(!*p) continue;
        game_stl::String text{}; game_stl::Construct_Empty(&text);
        const char* c=(*p)->Name.c_str(); Assign_String_TA(&text,c,std::strlen(c)); Lowercase_TH(text);
        bool equal=text.Size==record.Name.Size && std::memcmp(text.c_str(),record.Name.c_str(),text.Size)==0;
        game_stl::Tidy(&text);
        if(equal) {
            if(v->Last==v->End) Insert_Named_Record_SI(v,v->Last,&record);
            else { auto* dest=v->Last; game_stl::Construct_Empty(&dest->Name); dest->Type=record.Type; Copy_String_Construct(&dest->Name,&record.Name); dest->Hash=record.Hash; dest->Flag=record.Flag; ++v->Last; }
            game_stl::Tidy(&record.Name); return true;
        }
    }
    game_stl::Tidy(&record.Name); return false;
}
REIMPL_REPLACE(0x1404c62d0,leaf::Set_Named_Type_Flag_TH);
U32 Collect_Changed_Files_TH(void* self,void* output) {
    auto* s=static_cast<FileWatcher_TH*>(self); auto* out=static_cast<DynamicVectorClass<game_stl::String>*>(output);
    (*reimpl::at<void(*)(void*)>(reimpl::Import::KERNEL32_EnterCriticalSection))(s->CriticalSection);
    bool changed=false; U64 index=0;
    for(auto* node=s->Head->Next;node!=s->Head;node=node->Next,++index) {
        char path[128]{}; std::memcpy(path,".\\Data\\XML\\\000",12);
        std::strcpy(path+std::strlen(path),node->Name.c_str());
        FileClass file(path);
        if(file.FileClass::Open(0,false)) {
            U64 date=file.FileClass::Get_Date_Time(); file.FileClass::Close();
            if(date!=s->Timestamps[index]) { Append_Changed_Name_TH(out,&node->Name); changed=true; }
        }
    }
    for(I32 i=0;i<static_cast<I32>(s->Files.size());++i) {
        FileClass file(s->Files.First[i].Path.c_str());
        if(file.FileClass::Open(0,false)) {
            U64 date=file.FileClass::Get_Date_Time(); file.FileClass::Close();
            if(date!=s->Files.First[i].Timestamp) {
                const char* c=reimpl::original<const char*(*)(const char*,I32)>(0x14076c894)(s->Files.First[i].Path.c_str(),0x5c);
                game_stl::String text{}; game_stl::Construct_Empty(&text); Assign_String_TA(&text,c,std::strlen(c));
                Append_Changed_Name_TH(out,&text); game_stl::Tidy(&text); changed=true;
            }
        }
    }
    (*reimpl::at<void(*)(void*)>(reimpl::Import::KERNEL32_LeaveCriticalSection))(s->CriticalSection);
    return static_cast<U32>(changed);
}
REIMPL_REPLACE(0x1404077c0,leaf::Collect_Changed_Files_TH);
}
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include <intrin.h>
namespace {
// Native visibility-grid collection moved to game/visibility/grid.cpp.
struct ClipPolygon_TH { game_stl::Vector<Point_TH> Positions,Normals; };
static_assert(offsetof(ClipPolygon_TH,Normals)==0x18);
struct ThreadEpoch_TH { Byte Pad00[0xd4]; I32 Epoch; };
static_assert(offsetof(ThreadEpoch_TH,Epoch)==0xd4);
void Initialize_Clip_Scratch_TH(std::uintptr_t vectorVA,std::uintptr_t guardVA,std::uintptr_t exitVA) {
    auto** tls=reinterpret_cast<ThreadEpoch_TH**>(__readgsqword(0x58));
    auto* guard=reimpl::at<I32>(guardVA);
    if(*guard>tls[*reimpl::at<U32>(0x140b3b9a0)]->Epoch) {
        reimpl::original<void(*)(I32*)>(0x14076a054)(guard);
        if(*guard==-1) {
            auto* v=reimpl::at<game_stl::Vector<Point_TH>>(vectorVA); v->First=nullptr; v->Last=nullptr; v->End=nullptr;
            auto* data=static_cast<Point_TH*>(game_stl::Game_New(0x180)); v->First=data; v->End=data+32; v->Last=data+32;
            reimpl::original<I32(*)(void*)>(0x140769ee4)(reimpl::at<void>(exitVA));
            reimpl::original<void(*)(I32*)>(0x140769ff4)(guard);
        }
    }
}
void Append_Clip_Point_TH(game_stl::Vector<Point_TH>& v,const Point_TH* p) {
    if(v.Last==v.End) leaf::Insert_Triple_Vector_TB(&v,v.Last,p);
    else { v.Last->X=p->X; v.Last->Y=p->Y; v.Last->Z=p->Z; ++v.Last; }
}
}
namespace leaf {

void Clip_Polygon_Plane_TH(void* self,const float* plane) {
    Initialize_Clip_Scratch_TH(0x140a62748,0x140a62760,0x1407eb210);
    Initialize_Clip_Scratch_TH(0x140a62768,0x140a62780,0x1407eb180);
    auto* s=static_cast<ClipPolygon_TH*>(self); I32 count=static_cast<I32>(s->Positions.size());
    auto* positions=reimpl::at<game_stl::Vector<Point_TH>>(0x140a62748);
    auto* normals=reimpl::at<game_stl::Vector<Point_TH>>(0x140a62768);
    Resize_Uninitialized_Triples_SV(positions,static_cast<U64>(static_cast<std::int64_t>(count)));
    Resize_Uninitialized_Triples_SV(normals,static_cast<U64>(static_cast<std::int64_t>(count)));
    for(I32 i=0;i<count;++i) { positions->First[i]=s->Positions.First[i]; normals->First[i]=s->Normals.First[i]; }
    Resize_Uninitialized_Triples_SV(&s->Positions,0); Resize_Uninitialized_Triples_SV(&s->Normals,0);
    for(I32 i=0;i<count;++i) {
        I32 next=(i+1)%count;
        float px=plane[0],py=plane[1],pz=plane[2],w=plane[3];
        Point_TH a=positions->First[i], b=positions->First[next];
        float da=(px*a.X+py*a.Y)+a.Z*pz-w, db=(px*b.X+py*b.Y)+b.Z*pz-w;
        // COMISS/SETB also considers unordered distances inside.
        bool inA=!(da>=0.0f),inB=!(db>=0.0f);
        if(inA && inB) { Append_Clip_Point_TH(s->Positions,&positions->First[next]); Append_Clip_Point_TH(s->Normals,&normals->First[next]); continue; }
        if(inA==inB) continue;
        float denominator=((b.Y-a.Y)*py+(b.X-a.X)*px)+(b.Z-a.Z)*pz;
        float t=0;
        // JB selects zero for both small and unordered denominators (.rdata 0x140815de4).
        if(std::fabs(denominator)>=0.0001f) t=(((py*w-a.Y)*py+(px*w-a.X)*px)+(w*pz-a.Z)*pz)/denominator;
        float inverse=1.0f-t; Point_TH intersection;
        if(inA) intersection={inverse*a.X+b.X*t,inverse*a.Y+b.Y*t,inverse*a.Z+b.Z*t};
        else intersection={b.X*t+a.X*inverse,b.Y*t+a.Y*inverse,b.Z*t+a.Z*inverse};
        Append_Clip_Point_TH(s->Positions,&intersection);
        if(!inA) Append_Clip_Point_TH(s->Positions,&positions->First[next]);
        Point_TH na=normals->First[i], nb=normals->First[next];
        Point_TH normal{(nb.X-na.X)*t+na.X,(nb.Y-na.Y)*t+na.Y,(nb.Z-na.Z)*t+na.Z};
        float length=std::sqrt((normal.Y*normal.Y+normal.X*normal.X)+normal.Z*normal.Z);
        if(length>0) { float reciprocal=1.0f/length; normal.X*=reciprocal; normal.Y*=reciprocal; normal.Z*=reciprocal; }
        Append_Clip_Point_TH(s->Normals,&normal);
        if(!inA) Append_Clip_Point_TH(s->Normals,&normals->First[next]);
    }
}
REIMPL_REPLACE(0x140152d60,leaf::Clip_Polygon_Plane_TH);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
namespace {
struct ResourceDescriptor_TH { void* Name; ResourceDescriptor_TH* Parent; };
static_assert(offsetof(ResourceDescriptor_TH,Parent)==8);
struct ResourceReference_TH { void* Vtable; I32 References; };
static_assert(offsetof(ResourceReference_TH,References)==8);
struct ResourceWrapper_TH { ResourceReference_TH* Object; };
struct ChildResource_TH { Byte Pad00[0xf0]; ResourceWrapper_TH* Wrapper; };
static_assert(offsetof(ChildResource_TH,Wrapper)==0xf0);
struct ResourceNode_TH { ResourceNode_TH* Next; ResourceNode_TH* Previous; game_stl::String Name; ResourceReference_TH* Resource; };
static_assert(offsetof(ResourceNode_TH,Name)==0x10);
static_assert(offsetof(ResourceNode_TH,Resource)==0x30);
struct ResourceCollection_TH {
    void* Vtable; DynamicVectorClass<void*> Resources; Byte Pad20[0x30];
    void* HashVtable; ResourceNode_TH* Head; Byte Pad60[0x30]; Byte Pending[1];
};
static_assert(offsetof(ResourceCollection_TH,Resources)==8);
static_assert(offsetof(ResourceCollection_TH,HashVtable)==0x50);
static_assert(offsetof(ResourceCollection_TH,Head)==0x58);
static_assert(offsetof(ResourceCollection_TH,Pending)==0x90);
bool Resource_Is_TH(void* object,std::uintptr_t descriptor) {
    if(!object) return false;
    // Signature from call sites 0x140143a06/0x140143ab9: slot 4, RCX receiver, full RAX descriptor chain.
    using GetType=ResourceDescriptor_TH*(*)(void*);
    for(auto* d=(*static_cast<GetType**>(object))[4](object);d;d=d->Parent) if(d==(descriptor==0x140a12370?engine::graphics::Hierarchy_Type<ResourceDescriptor_TH>():(descriptor==0x140a12540?engine::graphics::Mesh_Type<ResourceDescriptor_TH>():reimpl::at<ResourceDescriptor_TH>(descriptor)))) return true;
    return false;
}
struct ResourcePair_TH { game_stl::String Name; void* Resource; };
static_assert(offsetof(ResourcePair_TH,Resource)==0x20);
}
namespace leaf {
void Compact_Resource_Collection_TH(void* self) {
    auto* s=static_cast<ResourceCollection_TH*>(self);
    engine::graphics::Driver_Texture_Reloads(self).Clear();
    I32 capacity=s->Resources.ActiveCount>0?s->Resources.ActiveCount:0,count=0;
    void** data=capacity?static_cast<void**>(reimpl::original<void*(*)(U64)>(0x140769c9c)(static_cast<U64>(capacity)*8)):nullptr;
    for(I32 i=0;i<s->Resources.ActiveCount;++i) {
        void* object=s->Resources.Vector[i]; bool discard=false;
        if(Resource_Is_TH(object,0x140a12370) && static_cast<I32>(engine::graphics::Hierarchy_Count_As<std::int64_t>(object))>0) {
            void* child=Pair16_Value_At(object,0);
            if(Resource_Is_TH(child,0x140a12540)) {
                auto* wrapper=static_cast<ChildResource_TH*>(child)->Wrapper;
                discard=wrapper->Object && wrapper->Object->References==1;
            }
        }
        if(discard) {
            // Signature from call site 0x140143b14: slot 1, RCX current resource only; return unused.
            if(s->Resources.Vector[i]) { Lua_Release_TH(s->Resources.Vector[i]); s->Resources.Vector[i]=nullptr; }
            continue;
        }
        // Capture this source slot before allocation, as R12 does at 0x140143a26.
        void** slot=s->Resources.Vector+i;
        if(count>=capacity) {
            I32 growth=capacity/10; if(growth<10) growth=10; I32 next=capacity+growth;
            void** fresh=static_cast<void**>(reimpl::original<void*(*)(U64)>(0x140769c9c)(static_cast<U64>(next)*8));
            if(data) { for(I32 j=0;j<capacity && j<next;++j) fresh[j]=data[j]; game_stl::Game_Delete(data,0); if(count>next) count=next; }
            else count=0;
            data=fresh; capacity=next;
        }
        data[count++]=*slot;
    }
    Reset_Pointer_Vector_Storage_CE(&s->Resources);
    if(s->Resources.VectorMax<count) Resize_Reference_Vector_BV(&s->Resources,static_cast<U32>(count),0,1);
    for(I32 i=0;i<count;++i) {
        if(s->Resources.ActiveCount>=s->Resources.VectorMax) { I32 growth=s->Resources.VectorMax/10; if(growth<10) growth=10; Resize_Reference_Vector_BV(&s->Resources,static_cast<U32>(s->Resources.VectorMax+growth),0,1); }
        s->Resources.Vector[s->Resources.ActiveCount]=data[i]; ++s->Resources.ActiveCount;
    }
    engine::graphics::Driver_Texture_Cache(self).Compact();
    if(data) game_stl::Game_Delete(data,0);
}
REIMPL_REPLACE(0x140143960,leaf::Compact_Resource_Collection_TH);
}
