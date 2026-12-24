#include "game/maps/art_source.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/progressbar.hpp"
#include "game/ui/checkbox.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/particle_owner_dispatch.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/draw_text.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/scene_render_settings.hpp"
#include "game/render/render_features.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_state.hpp"
#include "game/net/connection.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_qd.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <emmintrin.h>
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"

namespace {
// Original names unknown except the RTTI classes noted below. Layout evidence:
// the corresponding assigned routine's loads/stores in the original disassembly.
struct SoundDefaults {
    float Volume[4];
    std::uint32_t Zero;
};
static_assert(offsetof(SoundDefaults, Volume) == 0);
static_assert(offsetof(SoundDefaults, Zero) == 0x10);
struct MotionDefaults {
    std::uint32_t State;
    std::uint32_t Flags;
    std::uint8_t Disabled;
    std::uint8_t Pad09[3];
    std::uint32_t Enabled;
    std::uint64_t A;
    std::uint64_t B;
    std::uint32_t C;
    std::uint8_t Pad24[4];
    std::uint64_t D;
    std::uint64_t E;
    std::int32_t Index;
    std::uint8_t Pad3c[4];
    std::uint64_t F;
    std::uint64_t Pair[2];
    std::int32_t X;
    std::int32_t Y;
    std::uint8_t Active;
};
static_assert(offsetof(MotionDefaults, State) == 0);
static_assert(offsetof(MotionDefaults, Flags) == 4);
static_assert(offsetof(MotionDefaults, Disabled) == 8);
static_assert(offsetof(MotionDefaults, Pad09) == 9);
static_assert(offsetof(MotionDefaults, Enabled) == 0xc);
static_assert(offsetof(MotionDefaults, A) == 0x10);
static_assert(offsetof(MotionDefaults, B) == 0x18);
static_assert(offsetof(MotionDefaults, C) == 0x20);
static_assert(offsetof(MotionDefaults, Pad24) == 0x24);
static_assert(offsetof(MotionDefaults, D) == 0x28);
static_assert(offsetof(MotionDefaults, E) == 0x30);
static_assert(offsetof(MotionDefaults, Index) == 0x38);
static_assert(offsetof(MotionDefaults, Pad3c) == 0x3c);
static_assert(offsetof(MotionDefaults, F) == 0x40);
static_assert(offsetof(MotionDefaults, Pair) == 0x48);
static_assert(offsetof(MotionDefaults, X) == 0x58);
static_assert(offsetof(MotionDefaults, Y) == 0x5c);
static_assert(offsetof(MotionDefaults, Active) == 0x60);
struct FlagTarget {
    std::uint8_t Pad[0x28];
    std::uint8_t Enabled;
};
static_assert(offsetof(FlagTarget, Pad) == 0);
static_assert(offsetof(FlagTarget, Enabled) == 0x28);
struct SelectionItem {
    std::uint8_t Pad[0x158];
    FlagTarget* Target;
    std::uint8_t Pad160[0x209];
    std::uint8_t Kind;
};
static_assert(offsetof(SelectionItem, Pad) == 0);
static_assert(offsetof(SelectionItem, Target) == 0x158);
static_assert(offsetof(SelectionItem, Pad160) == 0x160);
static_assert(offsetof(SelectionItem, Kind) == 0x369);
struct Selection {
    std::uint32_t Unused;
    std::int32_t Mode;
    std::uint8_t Pad8[8];
    SelectionItem** Items;
    std::int32_t Count;
};
static_assert(offsetof(Selection, Unused) == 0);
static_assert(offsetof(Selection, Mode) == 4);
static_assert(offsetof(Selection, Pad8) == 8);
static_assert(offsetof(Selection, Items) == 0x10);
static_assert(offsetof(Selection, Count) == 0x18);
struct Mode {
    std::uint8_t Pad[0x18];
    void* Players;
};
static_assert(offsetof(Mode, Pad) == 0);
static_assert(offsetof(Mode, Players) == 0x18);
struct ObjectLink {
    void* Unused;
    ObjectLink* Next;
    std::uint8_t Pad10[8];
    void* ObjectInterface;
};
static_assert(offsetof(ObjectLink, Unused) == 0);
static_assert(offsetof(ObjectLink, Next) == 8);
static_assert(offsetof(ObjectLink, Pad10) == 0x10);
static_assert(offsetof(ObjectLink, ObjectInterface) == 0x18);
struct ObjectList {
    std::uint8_t Pad[8];
    ObjectLink Sentinel;
};
static_assert(offsetof(ObjectList, Pad) == 0);
static_assert(offsetof(ObjectList, Sentinel) == 8);
struct ModelBounds {
    std::uint8_t Pad[0x31];
    std::uint8_t Flags;
    std::uint8_t Pad32[0x126];
    std::uint32_t Min[3];
    std::uint32_t Max[3];
};
static_assert(offsetof(ModelBounds, Pad) == 0);
static_assert(offsetof(ModelBounds, Flags) == 0x31);
static_assert(offsetof(ModelBounds, Pad32) == 0x32);
static_assert(offsetof(ModelBounds, Min) == 0x158);
static_assert(offsetof(ModelBounds, Max) == 0x164);
struct ParticleGroup {
    void* Vtable;
    std::uint8_t Pad8[8];
    void* Vtable10;
    std::uint8_t Pad18[8];
    void* Vtable20;
    std::uint8_t Pad28[0xa8];
    std::uint8_t References[0x18];
    std::int32_t Index;
};
static_assert(offsetof(ParticleGroup, Vtable) == 0);
static_assert(offsetof(ParticleGroup, Pad8) == 8);
static_assert(offsetof(ParticleGroup, Vtable10) == 0x10);
static_assert(offsetof(ParticleGroup, Pad18) == 0x18);
static_assert(offsetof(ParticleGroup, Vtable20) == 0x20);
static_assert(offsetof(ParticleGroup, Pad28) == 0x28);
static_assert(offsetof(ParticleGroup, References) == 0xd0);
static_assert(offsetof(ParticleGroup, Index) == 0xe8);
struct PreviewFlags {
    std::uint8_t Pad[0x20];
    std::uint8_t First;
    std::uint8_t Second;
};
static_assert(offsetof(PreviewFlags, Pad) == 0);
static_assert(offsetof(PreviewFlags, First) == 0x20);
static_assert(offsetof(PreviewFlags, Second) == 0x21);
struct RecordReader {
    std::uint8_t Pad[0x58];
    std::uint64_t VectorVtable;
    void* Data;
};
static_assert(offsetof(RecordReader, Pad) == 0);
static_assert(offsetof(RecordReader, VectorVtable) == 0x58);
static_assert(offsetof(RecordReader, Data) == 0x60);
struct Checkbox {
    std::uint8_t Pad[0x79];
    std::uint8_t Enabled;
    std::uint8_t Pad7a[0x1e];
    std::uint8_t State;
    std::uint8_t Pad99[7];
    std::uint8_t Rect[0x90];
    std::uint8_t Text[0xc8];
    std::uint64_t Tail[4];
};
static_assert(offsetof(Checkbox, Pad) == 0);
static_assert(offsetof(Checkbox, Enabled) == 0x79);
static_assert(offsetof(Checkbox, Pad7a) == 0x7a);
static_assert(offsetof(Checkbox, State) == 0x98);
static_assert(offsetof(Checkbox, Pad99) == 0x99);
static_assert(offsetof(Checkbox, Rect) == 0xa0);
static_assert(offsetof(Checkbox, Text) == 0x130);
static_assert(offsetof(Checkbox, Tail) == 0x1f8);
struct Progressbar {
    std::uint8_t Pad[0x98];
    std::uint32_t State;
    std::uint8_t Pad9c[4];
    std::uint8_t Rect[0x90];
    std::uint8_t Overlay[0x90];
    std::uint64_t Tail[7];
    std::uint8_t Enabled;
};
static_assert(offsetof(Progressbar, Pad) == 0);
static_assert(offsetof(Progressbar, State) == 0x98);
static_assert(offsetof(Progressbar, Pad9c) == 0x9c);
static_assert(offsetof(Progressbar, Rect) == 0xa0);
static_assert(offsetof(Progressbar, Overlay) == 0x130);
static_assert(offsetof(Progressbar, Tail) == 0x1c0);
static_assert(offsetof(Progressbar, Enabled) == 0x1f8);
struct Connections {
    std::uint64_t Vtable;
    void** Items;
    std::int32_t Count;
    std::uint8_t Pad14[4];
    void* Queue;
    std::uint8_t Pad20[0x10];
    void* Current;
};
static_assert(offsetof(Connections, Vtable) == 0);
static_assert(offsetof(Connections, Items) == 8);
static_assert(offsetof(Connections, Count) == 0x10);
static_assert(offsetof(Connections, Pad14) == 0x14);
static_assert(offsetof(Connections, Queue) == 0x18);
static_assert(offsetof(Connections, Pad20) == 0x20);
static_assert(offsetof(Connections, Current) == 0x30);
struct KeyedText {
    std::uint32_t Key;
    std::uint8_t Pad4[4];
    game_stl::String Text;
};
static_assert(offsetof(KeyedText, Key) == 0);
static_assert(offsetof(KeyedText, Pad4) == 4);
static_assert(offsetof(KeyedText, Text) == 8);
struct Population {
    std::uint8_t Pad[0x4c];
    std::int32_t Player;
    std::uint8_t Pad50[0x3b4];
    std::int32_t Count;
};
static_assert(offsetof(Population, Pad) == 0);
static_assert(offsetof(Population, Player) == 0x4c);
static_assert(offsetof(Population, Pad50) == 0x50);
static_assert(offsetof(Population, Count) == 0x404);
struct PlayerState {
    std::uint8_t Pad[0x618];
    std::int32_t State;
};
static_assert(offsetof(PlayerState, Pad) == 0);
static_assert(offsetof(PlayerState, State) == 0x618);
struct PlayerHolder {
    std::uint8_t Pad[0x18];
    PlayerState* Player;
};
static_assert(offsetof(PlayerHolder, Pad) == 0);
static_assert(offsetof(PlayerHolder, Player) == 0x18);
struct PlayerValues {
    std::uint8_t Pad[0x2c];
    std::int32_t Count;
    std::uint8_t Pad30[8];
    PlayerHolder* Holder;
    std::uint8_t Pad40[0x140];
    std::uint8_t Values[1];
};
static_assert(offsetof(PlayerValues, Pad) == 0);
static_assert(offsetof(PlayerValues, Count) == 0x2c);
static_assert(offsetof(PlayerValues, Pad30) == 0x30);
static_assert(offsetof(PlayerValues, Holder) == 0x38);
static_assert(offsetof(PlayerValues, Pad40) == 0x40);
static_assert(offsetof(PlayerValues, Values) == 0x180);
struct EffectObject {
    std::uint8_t Pad[0x2a0];
    void* Model;
    std::uint8_t Pad2a8[0xfa];
    std::uint8_t Flags;
};
static_assert(offsetof(EffectObject, Pad) == 0);
static_assert(offsetof(EffectObject, Model) == 0x2a0);
static_assert(offsetof(EffectObject, Pad2a8) == 0x2a8);
static_assert(offsetof(EffectObject, Flags) == 0x3a2);
struct Effect {
    std::uint8_t Pad[8];
    std::int32_t Kind;
    std::uint8_t Padc[4];
    EffectObject* Object;
};
static_assert(offsetof(Effect, Pad) == 0);
static_assert(offsetof(Effect, Kind) == 8);
static_assert(offsetof(Effect, Padc) == 0xc);
static_assert(offsetof(Effect, Object) == 0x10);
static_assert(sizeof(KeyedText)==0x28);
} // namespace

namespace leaf {

std::int32_t Initialize_Motion_Defaults_QD() {
    return engine::camera::Initialize_Motion_System();
}
REIMPL_REPLACE(0x140017400, leaf::Initialize_Motion_Defaults_QD);

void Reset_Mode_Selection_QD() {
    auto& selection=*engine::ui::HUD_Field<Selection,0x928>();
    if(selection.Mode==2 && selection.Count>0) {
        auto* item=selection.Items[0];
        if(item && item->Kind!=0xff && item->Target) item->Target->Enabled=0;
    }
    Reset_Owned_Buffer(&selection);
    Release_Object_860_When_State_One(engine::ui::HUD_Field<void,0x0>());
    Release_Mode_Selection_PT(engine::ui::HUD_Field<void,0x0>());
    // Flag zero prevents the callback and makes its extra registers unused.
    Invoke_Callback_If_Flagged(engine::ui::Command_Bar_At<void,0x140b27f60>(),0,0,0);
}
REIMPL_REPLACE(0x140037c30, leaf::Reset_Mode_Selection_QD);

bool Has_Inactive_Local_Object_QD() {
    const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    auto* list=reinterpret_cast<ObjectList*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(mode->Players),id));
    if(list) for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
        // The stored pointer is the interface subobject at object +0x18.
        struct InterfaceObject { std::uint8_t Prefix[0x18]; std::uint8_t Interface[1]; };
        static_assert(offsetof(InterfaceObject,Interface)==0x18);
        auto* object=node->ObjectInterface ? reinterpret_cast<InterfaceObject*>(static_cast<std::uint8_t*>(node->ObjectInterface)-offsetof(InterfaceObject,Interface)) : nullptr;
        if(!GameObject_Has_Active_Locomotion_PF(object)) return true;
    }
    return false;
}
REIMPL_REPLACE(0x14003afe0, leaf::Has_Inactive_Local_Object_QD);

void Swap_Inspection_Records_QD(void* first, void* second) {
    alignas(16) std::uint8_t temporary[0x1b0]; // original frame: rsp+20 .. rsp+1d0
    Move_Inspection_Record_OK(temporary,first);
    Move_Inspect_Record_OW(first,second);
    Move_Inspect_Record_OW(second,temporary);
    Destroy_Inspection_Record_OK(temporary);
}
REIMPL_REPLACE(0x14010dff0, leaf::Swap_Inspection_Records_QD);

std::uintptr_t Set_Model_Bounds_QD(void* self, const std::uint32_t* minimum, const std::uint32_t* maximum) {
    auto* model=static_cast<ModelBounds*>(self);
    model->Min[0]=minimum[0]; model->Min[1]=minimum[1]; model->Min[2]=minimum[2];
    model->Max[0]=maximum[0]; model->Max[1]=maximum[1];
    const auto z=maximum[2]; model->Flags|=4; model->Max[2]=z;
    return alHModel_Update_Bounds_PH(self);
}
REIMPL_REPLACE(0x14012db90, leaf::Set_Model_Bounds_QD);





void* Destroy_Particle_Group_QD(void* self) {
    // RTTI alParticleGroup, including its two secondary base vtables.
    auto* group=static_cast<ParticleGroup*>(self);
    engine::graphics::Install_Particle_Group_Tables(self);
    
    
    alParticleGroup_Clear_PA(self,1);
    group->Index=-1;
    Tidy_Reference_Vector_MC(group->References);
    return Destroy_Al_Renderable_LK(self);
}
REIMPL_REPLACE(0x1401710c0, leaf::Destroy_Particle_Group_QD);

float Adjust_Timer_Nesting_QD(std::uint8_t enter) {
    return engine::graphics::Adjust_Display_Timer(enter);
}

std::uint64_t Update_Preview_Back_Buffer_QD(void* self) {
    auto* flags=static_cast<PreviewFlags*>(self);
    const bool first=engine::graphics::Render_Features().Distortion!=0 && flags->First!=0;
    const bool second=engine::graphics::Render_Features().Bloom!=0 && flags->Second!=0;
    if(!first && !second) return 0;
    const auto copied=Copy_Render_Target_To_Back_Buffer_PY(*engine::graphics::Postprocess_Field<void*,engine::graphics::Postprocess_Slot::Scene>(),0);
    if(!first) return copied;
    const auto active=engine::graphics::Render_Features().Bypass_Distortion;
    if(active) return active;
    using Forward=std::uint64_t(*)(std::int32_t,void*,std::int32_t,std::int32_t,float,std::int32_t);
    return reimpl::original<Forward>(0x140178010)(0,nullptr,1,0x8080ff,1.0f,0);
}
REIMPL_REPLACE(0x140183990, leaf::Update_Preview_Back_Buffer_QD);
// Retain the reviewed implementation without a duplicate hook.

std::uintptr_t Set_Render_Color_QD(const float* color) {
 return engine::graphics::Set_Scene_Fog_Color(color);
}

bool Read_Aligned_Records_QD(void* self, void* source) {
    auto* stream=static_cast<ChunkReaderClass*>(source);
    const auto length=static_cast<std::int32_t>(stream->Cur_Chunk_Length());
    const auto count=static_cast<std::uint32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(length))>>4);
    auto* owner=static_cast<RecordReader*>(self);
    Resize_Records16_PH(&owner->VectorVtable,count,1,1);
    return stream->Read(owner->Data,static_cast<std::int32_t>(count<<4),nullptr);
}
REIMPL_REPLACE(0x14019eed0, leaf::Read_Aligned_Records_QD);

std::uint32_t Create_Texture_From_Media_QD(void* device, const char* filename, void* output, std::uint32_t usage) {
    char path[0x110]; // original rsp+70 .. rsp+180
    const auto found=static_cast<std::uint32_t>(Find_DirectX_Media_File_OH(path,0x104,filename));
    if(static_cast<std::int32_t>(found)<0) return found;
    using Create=std::uint32_t(*)(void*,const char*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t,void*,void*,void*);
    return reimpl::original<Create>(0x1407a883f)(device,path,0xffffffffu,0xffffffffu,0xffffffffu,0,usage,1,0x70004,0x70004,0,nullptr,nullptr,output);
}
REIMPL_REPLACE(0x1401aa1b0, leaf::Create_Texture_From_Media_QD);

std::uint32_t Copy_Art_Maps_QD(const void* source, const void* destination) {
    return engine::maps::Copy_Art_Directory(static_cast<const game_stl::String*>(source)->c_str(),static_cast<const game_stl::String*>(destination)->c_str()).Succeeded()?1u:0u;
}
REIMPL_REPLACE(0x1401bd210, leaf::Copy_Art_Maps_QD);

void* Construct_Checkbox_QD(void* self){return engine::ui::Construct_Checkbox(self);}
REIMPL_REPLACE(0x1401f0590, leaf::Construct_Checkbox_QD);

void* Construct_Progressbar_QD(void* self){return engine::ui::Construct_Progressbar(self);}
REIMPL_REPLACE(0x1401f2250, leaf::Construct_Progressbar_QD);

// Entry implemented by game/net/connection_manager.cpp.


void Move_Keyed_Text_Range_QD(void* owner, void* begin, void* end, void* destination) {
    auto* first=static_cast<KeyedText*>(begin); auto* last=static_cast<KeyedText*>(end);
    auto* out=static_cast<KeyedText*>(destination);
    while(first!=last) {
        out->Key=first->Key;
        out->Text.Pointer=nullptr; out->Text.Size=0; out->Text.Capacity=0;
        // Keep the two separate 16-byte reads/stores, including alias behavior.
        std::memmove(&out->Text,&first->Text,16);
        std::memmove(&out->Text.Size,&first->Text.Size,16);
        first->Text.Size=0; first->Text.Capacity=15; first->Text.Buffer[0]=0;
        ++first; ++out;
    }
    // The third register is allocator context and is unused by the empty range.
    (void)owner; Destroy_Keyed_Text_Range_LT(out,out);
}
REIMPL_REPLACE(0x1402506a0, leaf::Move_Keyed_Text_Range_QD);

void Tidy_Reference_Lists_QD(void* self) {
    auto* vector=static_cast<game_stl::Vector<game_stl::List>*>(self);
    if(!vector->First) return;
    Destroy_Reference_List_Range_MC(vector->First,vector->Last);
    const auto bytes=(reinterpret_cast<std::uintptr_t>(vector->End)-reinterpret_cast<std::uintptr_t>(vector->First))&~std::uint64_t{15};
    game_stl::Deallocate_Bytes(vector->First,bytes);
    vector->First=nullptr; vector->Last=nullptr; vector->End=nullptr;
}
REIMPL_REPLACE(0x140259f90, leaf::Tidy_Reference_Lists_QD);

std::int32_t Update_Player_Population_QD(void* self) {
    auto* player=static_cast<Population*>(self);
    if(!*engine::modes::Manager_Field<Mode*,0x38>()) player->Count=0;
    // Preserve the original null-manager fall-through (it still dereferences it).
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    const auto count=Count_Player_Population_OW(mode->Players,player->Player);
    player->Count=count; return count;
}
REIMPL_REPLACE(0x140289010, leaf::Update_Player_Population_QD);

std::uintptr_t Set_Local_Player_Values_QD(void* self, std::uint8_t detail) {
    auto* object=static_cast<PlayerValues*>(self);
    if(!*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>()) return 0; // entry RAX unspecified
    auto* holder=object->Holder; if(!holder) return 0;
    if(object->Count<=0) return reinterpret_cast<std::uintptr_t>(holder);
    auto* player=holder->Player;
    if(player->State!=0) return reinterpret_cast<std::uintptr_t>(player);
    return Set_Player_Values_PU(object->Values,2,detail);

}
REIMPL_REPLACE(0x14028c600, leaf::Set_Local_Player_Values_QD);

float Effect_Visibility_QD(void* unused, void* effect) {
    (void)unused;
    auto* entry=static_cast<Effect*>(effect); if(!entry) return 0.0f;
    auto* object=entry->Object;
    if(object && entry->Kind==3) {
        if(object->Flags&1) return 0.0f;
        if(object->Model && ::leaf::Target48_Flag30_Or_True_J_Entry(object->Model)==1) return 0.0f;
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        if(mode) {
            if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())!=0) {
                if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())!=1 || *engine::camera::Motion_Field<std::int32_t,0x37c>()==4) return 1.0f;
            }
            const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if(Check_Mode_Grid_Points_PC(mode,player,entry->Object,0)) return 0.0f;
        }
    }
    return 1.0f;
}
REIMPL_REPLACE(0x1402d4b00, leaf::Effect_Visibility_QD);

} // namespace leaf
