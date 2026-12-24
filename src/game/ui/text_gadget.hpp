#pragma once
#include "gadget.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::ui {
struct Text_Gadget {
 Gadget Base;DynamicVectorClass<void*> Draws;std::uint8_t RenderEnabled,Paddingb1[7];game_stl::WString Cached;
};
static_assert(sizeof(Text_Gadget)==0xd8 && offsetof(Text_Gadget,Draws)==0x98);
static_assert(offsetof(Text_Gadget,RenderEnabled)==0xb0 && offsetof(Text_Gadget,Cached)==0xb8);
void** Text_Gadget_Table();
void* Construct_Text_Gadget(void*);
void Destroy_Text_Gadget(void*);
void* Delete_Text_Gadget(void*,std::uint32_t);
void* Clone_Text_Gadget(void*);
void* Clear_Text_Gadget(void*);
void Set_Text_Gadget_Opacity(void*,float);
void Set_Text_Gadget_Color(void*,const void*);
void Refresh_Text_Gadget_Colors(void*);
void Reset_Text_Gadget_Colors(void*);
void Set_Text_Gadget_Render_Enabled(void*,std::uint8_t);
void Set_Text_Gadget_Text(void*,const void*);
// Rebuild stages cache, drawables and scene capacity before replacing old lines.
// Allocation failure retains old cache/draws; scene capacity may have grown.
void Rebuild_Text_Gadget(void*,const void*,const float*,const float*);
}
namespace leaf_dq {
void GUIGadgetTextClass_Set_Byte_B0_Then_Slot18(void*,std::uint8_t);
void GUIGadgetTextClass_Lookup_Then_Slot18(void*,std::uint64_t);
}
