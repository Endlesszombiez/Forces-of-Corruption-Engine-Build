#include "game/modes/terrain_grid.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/xml/document.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include <stdexcept>
#include "game/core/debug.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/console/commands.hpp"
#include "game/input/ime_state.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
// Leaf group abs. Original names are unknown except for RTTI class names.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_aaz/leaf_api_aaz.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_abl/leaf_api_abl.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_mq/leaf_api_mq.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <xmmintrin.h>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
#define FIELD_ABS(T, F, O) static_assert(offsetof(T, F) == O)
template<class Fn> Fn Slot_ABS(void* receiver, std::size_t slot) {
    return (*static_cast<Fn**>(receiver))[slot];
}
I32 Truncate_ABS(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }

// RetreatCoordinatorClass: 140340080 resets storage, then writes +18/+20.
struct Retreat_ABS { std::uint8_t Pad00[0x18]; I32 State; std::uint8_t Pad1c[4]; I32 Owner; };
FIELD_ABS(Retreat_ABS, State, 0x18); FIELD_ABS(Retreat_ABS, Owner, 0x20);
// LandModeClass fields used by its update and terrain-overlay methods.
struct Land_Mode_ABS {
    std::uint8_t Pad00[0x18]; void* Registry;
    std::uint8_t Pad20[0x70]; void* Camera;
    std::uint8_t Pad98[0x160]; I32 Follow;
    std::uint8_t Pad1fc[0x134]; void* Transition; void* Terrain; I32 TerrainState;
};
FIELD_ABS(Land_Mode_ABS, Registry, 0x18); FIELD_ABS(Land_Mode_ABS, Camera, 0x90);
FIELD_ABS(Land_Mode_ABS, Follow, 0x1f8); FIELD_ABS(Land_Mode_ABS, Transition, 0x330);
FIELD_ABS(Land_Mode_ABS, Terrain, 0x338); FIELD_ABS(Land_Mode_ABS, TerrainState, 0x340);
struct Mode_Global_ABS { std::uint8_t Pad00[0x18]; void* Registry; };
FIELD_ABS(Mode_Global_ABS, Registry, 0x18);
struct Position_ABS { std::uint8_t Pad00[0x78]; float X, Y; };
FIELD_ABS(Position_ABS, X, 0x78); FIELD_ABS(Position_ABS, Y, 0x7c);
struct Identified_ABS { std::uint8_t Pad00[0x18]; std::uint8_t Link; std::uint8_t Pad19[0x37]; I32 Id; };
FIELD_ABS(Identified_ABS, Link, 0x18); FIELD_ABS(Identified_ABS, Id, 0x50);
struct Camera_Node_ABS { std::uint8_t Pad00[8]; Camera_Node_ABS* Next; std::uint8_t Pad10[8]; void* ObjectLink; };
FIELD_ABS(Camera_Node_ABS, Next, 8); FIELD_ABS(Camera_Node_ABS, ObjectLink, 0x18);
struct Camera_List_ABS { std::uint8_t Pad00[0x10]; Camera_Node_ABS* First; std::uint8_t Pad18[0x18]; I32 Count; std::uint8_t Pad34[4]; I32 Index; std::uint8_t Pad3c[4]; Camera_Node_ABS* Current; };
FIELD_ABS(Camera_List_ABS, First, 0x10); FIELD_ABS(Camera_List_ABS, Count, 0x30);
FIELD_ABS(Camera_List_ABS, Index, 0x38); FIELD_ABS(Camera_List_ABS, Current, 0x40);
// LandLocationPerceptualEvaluatorClass and its source's packed-cell list.
struct Cell_Node_ABS { Cell_Node_ABS* Next; Cell_Node_ABS* Prev; U32 PackedCell; };
FIELD_ABS(Cell_Node_ABS, Next, 0); FIELD_ABS(Cell_Node_ABS, PackedCell, 0x10);
struct Location_Source_ABS { std::uint8_t Pad00[0x58]; Cell_Node_ABS* Head; std::uint8_t Pad60[0x30]; std::uint8_t Hash[0x40]; };
FIELD_ABS(Location_Source_ABS, Head, 0x58); FIELD_ABS(Location_Source_ABS, Hash, 0x90);
struct Land_Location_ABS { std::uint8_t Pad00[0xb0]; std::uint8_t Hash[0x40]; };
FIELD_ABS(Land_Location_ABS, Hash, 0xb0);

// XML cursor allocation is 0x58 bytes; only these members are initialized here.
struct Xml_Cursor_ABS { void* Current; void* Root; game_stl::String Filename; void* Buffer; std::uint8_t Pad38[0x20]; };
FIELD_ABS(Xml_Cursor_ABS, Current, 0); FIELD_ABS(Xml_Cursor_ABS, Root, 8);
FIELD_ABS(Xml_Cursor_ABS, Filename, 0x10); FIELD_ABS(Xml_Cursor_ABS, Buffer, 0x30);
static_assert(sizeof(Xml_Cursor_ABS) == 0x58);
struct Type_ABS {
    void** Vtable; std::uint8_t Pad08[0x60]; std::uint8_t Parsed;
    std::uint8_t Pad69[0xb3]; U32 Key; std::uint8_t Pad120[0x40]; game_stl::String Filename;
    std::uint8_t Pad180[0x14bc]; U32 Checksum; std::uint8_t Pad1640[0x7e8]; void* Parent;
};
FIELD_ABS(Type_ABS, Parsed, 0x68); FIELD_ABS(Type_ABS, Key, 0x11c);
FIELD_ABS(Type_ABS, Filename, 0x160); FIELD_ABS(Type_ABS, Checksum, 0x163c); FIELD_ABS(Type_ABS, Parent, 0x1e28);
struct Tree_Node_ABS {
    Tree_Node_ABS* Left; Tree_Node_ABS* Parent; Tree_Node_ABS* Right;
    std::uint8_t Color, Nil; std::uint8_t Pad1a[6]; U32 Key; std::uint8_t Pad24[4]; Type_ABS* Value;
};
FIELD_ABS(Tree_Node_ABS, Left, 0); FIELD_ABS(Tree_Node_ABS, Parent, 8); FIELD_ABS(Tree_Node_ABS, Right, 0x10);
FIELD_ABS(Tree_Node_ABS, Color, 0x18); FIELD_ABS(Tree_Node_ABS, Nil, 0x19); FIELD_ABS(Tree_Node_ABS, Key, 0x20); FIELD_ABS(Tree_Node_ABS, Value, 0x28);
static_assert(sizeof(Tree_Node_ABS) == 0x30);
struct Tree_ABS { Tree_Node_ABS* Head; U64 Size; };
FIELD_ABS(Tree_ABS, Head, 0); FIELD_ABS(Tree_ABS, Size, 8);
struct Pointer_Vector_ABS { void** Vtable; Type_ABS** Items; I32 Count, CapacityFlags; };
FIELD_ABS(Pointer_Vector_ABS, Items, 8); FIELD_ABS(Pointer_Vector_ABS, Count, 0x10); FIELD_ABS(Pointer_Vector_ABS, CapacityFlags, 0x14);
struct Database_ABS { std::uint8_t Pad00[0x28]; Pointer_Vector_ABS Types; Tree_ABS ByKey; };
FIELD_ABS(Database_ABS, Types, 0x28); FIELD_ABS(Database_ABS, ByKey, 0x40);
void Destroy_Cursor_ABS(Xml_Cursor_ABS* cursor) {
    if (!cursor) return;
    if (cursor->Root) leaf::Delete_XML_Node_VN(cursor->Root, 1);
    if (cursor->Buffer) game_stl::Game_Delete(cursor->Buffer, 0); // rule 8: size is ignored.
    game_stl::Tidy(&cursor->Filename);
    game_stl::Game_Delete(cursor, 0x58);
}

// Console command object and console storage, from 14007e040's loads.
struct Command_ABS { void** Vtable; game_stl::String Name; };
FIELD_ABS(Command_ABS, Name, 8);
struct Console_ABS {
    std::uint8_t Pad00[0x30]; Command_ABS** First; Command_ABS** Last;
    std::uint8_t Pad40[8]; game_stl::WString Input;
    std::uint8_t Pad68[0x1c]; std::uint8_t Editing;
    std::uint8_t Pad85[0xf]; U32 Columns;
};
FIELD_ABS(Console_ABS, First, 0x30); FIELD_ABS(Console_ABS, Last, 0x38);
FIELD_ABS(Console_ABS, Input, 0x48); FIELD_ABS(Console_ABS, Editing, 0x84); FIELD_ABS(Console_ABS, Columns, 0x94);

// Edit gadget fields and embedded renderer/vector storage, as addressed by 1401f7a30.
struct Layout_Parent_ABS { std::uint8_t Pad00[0xb8]; float X, Y; };
FIELD_ABS(Layout_Parent_ABS, X, 0xb8); FIELD_ABS(Layout_Parent_ABS, Y, 0xbc);
struct Font_Owner_ABS { std::uint8_t Pad00[0x20]; void* Font; };
FIELD_ABS(Font_Owner_ABS, Font, 0x20);
struct Renderer_ABS { void** Vtable; std::uint8_t Storage[0x38]; };
static_assert(sizeof(Renderer_ABS) == 0x40);
struct Edit_ABS {
    std::uint8_t Pad00[0x44]; float X, Y, Width, Height;
    std::uint8_t Pad54[0x2c]; Layout_Parent_ABS* Parent;
    std::uint8_t Pad88[0x30]; Font_Owner_ABS* FontOwner;
    std::uint8_t Padc0[0x14]; float Color[4];
    std::uint8_t Pade4[0x15c]; Renderer_ABS Selection;
    float Border; std::uint8_t Pad284[0x14]; std::uint8_t Text[0x28];
    std::uint8_t Pad2c0; std::uint8_t Disabled; std::uint8_t Pad2c2[2]; U32 Cursor;
    std::uint8_t Pad2c8[8]; U32 Start; std::uint8_t Pad2d4[4]; Renderer_ABS Caret;
    std::uint8_t Pad318[0x40]; Renderer_ABS Composition;
    Renderer_ABS Highlight;
    std::uint8_t DrawItems[0x18], CompositionItems[0x18], TextItems[0x18];
};
FIELD_ABS(Edit_ABS, X, 0x44); FIELD_ABS(Edit_ABS, Y, 0x48); FIELD_ABS(Edit_ABS, Width, 0x4c); FIELD_ABS(Edit_ABS, Height, 0x50);
FIELD_ABS(Edit_ABS, Parent, 0x80); FIELD_ABS(Edit_ABS, FontOwner, 0xb8); FIELD_ABS(Edit_ABS, Color, 0xd4);
FIELD_ABS(Edit_ABS, Selection, 0x240); FIELD_ABS(Edit_ABS, Border, 0x280); FIELD_ABS(Edit_ABS, Text, 0x298);
FIELD_ABS(Edit_ABS, Disabled, 0x2c1); FIELD_ABS(Edit_ABS, Cursor, 0x2c4); FIELD_ABS(Edit_ABS, Start, 0x2d0);
FIELD_ABS(Edit_ABS, Caret, 0x2d8); FIELD_ABS(Edit_ABS, Composition, 0x358); FIELD_ABS(Edit_ABS, Highlight, 0x398);
FIELD_ABS(Edit_ABS, DrawItems, 0x3d8); FIELD_ABS(Edit_ABS, CompositionItems, 0x3f0); FIELD_ABS(Edit_ABS, TextItems, 0x408);
struct Rect_ABS { float X, Y, Width, Height; };
FIELD_ABS(Rect_ABS, X, 0); FIELD_ABS(Rect_ABS, Y, 4); FIELD_ABS(Rect_ABS, Width, 8); FIELD_ABS(Rect_ABS, Height, 12);
static_assert(sizeof(Rect_ABS) == 16);
} // namespace

namespace leaf {
// RetreatCoordinatorClass slot 3; rule 15: only a void callee's residual RAX.
void Reset_Retreat_Owner_ABS(void* self, I32 owner) {
    auto* state = static_cast<Retreat_ABS*>(self);
    Reset_State_Storage_PG(self);
    state->State = 0;
    state->Owner = owner;
}
REIMPL_REPLACE(0x140340080, leaf::Reset_Retreat_Owner_ABS);

// LandModeClass slot 57. Assignment ruling / rule 15: both tails are void.
void Set_Land_Terrain_Overlay_ABS(void* self, std::uint8_t enabled, std::uintptr_t /*pass_r8*/, std::uintptr_t /*pass_r9*/) {
    auto* mode = static_cast<Land_Mode_ABS*>(self);
    if (!enabled) {
        mode->TerrainState = 0;
        Set_Terrain_Cell_Storage_Enabled(mode->Terrain, 0);
        return;
    }
    Set_Terrain_Overlay_Mode_RL(self, 5);
    // Signature from call site 1403bc79f: RCX=self; RDX/R8/R9 are volatile
    // after 1403bb870, so pass zero for those positions (rules 6/9).
    Slot_ABS<void(*)(void*, std::uintptr_t, std::uintptr_t, std::uintptr_t)>(self, 53)(self, 0, 0, 0);
}
REIMPL_REPLACE(0x1403bc760, leaf::Set_Land_Terrain_Overlay_ABS);

// LandLocationPerceptualEvaluatorClass slot 13; rule 15: residual RAX only.
void Set_Land_Location_Source_ABS(void* self, void* source) {
    reimpl::original<void(*)(void*, const void*)>(0x140730470)(self, source);
    if (!source) return;
    auto* input = static_cast<Location_Source_ABS*>(source);
    auto* output = static_cast<Land_Location_ABS*>(self);
    for (auto* node = input->Head->Next; node != input->Head; node = node->Next) {
        float position[4]; // Original rsp+20..30 local; final dword is unwritten padding.
        position[0] = static_cast<float>(node->PackedCell & 0xffff) * engine::modes::Terrain_Grid().Cell_Width;
        position[1] = static_cast<float>(node->PackedCell >> 16) * engine::modes::Terrain_Grid().Cell_Height;
        position[2] = 0.0f;
        I32 x, y;
        reimpl::original<bool(*)(void*, const float*, I32*, I32*)>(0x140654210)(*engine::modes::Tactical_Perception_Grid_Field<void*>(), position, &x, &y);
        Mark_Visible_Cell_CY(self, static_cast<U32>(x), static_cast<U32>(y));
    }
    if (static_cast<void*>(input->Hash) != static_cast<void*>(output->Hash)) Assign_Dword_Flag_Hash_MD(input->Hash, output->Hash);
}
REIMPL_REPLACE(0x1406d65d0, leaf::Set_Land_Location_Source_ABS);

// LandModeClass slot 23; rule 15 and assignment ruling: update returns void.
void Update_Land_Camera_ABS(void* self, float delta) {
    auto* mode = static_cast<Land_Mode_ABS*>(self);
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) {
        Set_Transition_State2_UB(mode->Transition, 1);
        Update_Camera_Transition_ZX(mode->Transition, delta);
        Apply_Tactical_Camera_RP(mode->Transition, mode->Camera);
        Sample_And_Apply_Camera_ZN(engine::camera::Motion_Field<void,0x0>(), mode->Camera);
    } else {
        if (mode->Follow != -1) {
            auto* object = static_cast<Position_ABS*>(collision::Find_Object_By_Id(mode->Registry, static_cast<U32>(mode->Follow)));
            bool found = false;
            if (object) {
                I32 player = Current_Pointer_Field_4C(::players::Primary_Field<void>());
                auto* registry = static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mode_Global_ABS*,0x38>())->Registry);
                auto* list = reinterpret_cast<Camera_List_ABS*>(leaf_c::Entry72_At(registry, player));
                if (list && list->Count > 0) {
                    if (list->Index == -1) { list->Index = 0; list->Current = list->Current->Next; }
                    else if (list->Index != 0) { list->Current = list->First; list->Index = 0; }
                    void* link = list->Current->ObjectLink;
                    auto* target = link ? reinterpret_cast<Identified_ABS*>(static_cast<std::uint8_t*>(link) - offsetof(Identified_ABS, Link)) : nullptr;
                    if (target && target->Id == mode->Follow) {
                        float position[2] = {object->X, object->Y};
                        reimpl::original<void(*)(void*, const float*)>(0x1402d03d0)(mode->Transition, position);
                        found = true;
                    }
                }
            }
            if (!found) { *engine::camera::Motion_Field<std::uint8_t,0x349>() = 0; mode->Follow = -1; }
        }
        Update_Modal_Effects_XN(engine::ui::Modal_State(), delta);
        Update_Camera_Transition_ZX(mode->Transition, delta);
        Apply_Tactical_Camera_RP(mode->Transition, mode->Camera);
    }
    Update_Mode_Components_YF(self, delta);
}
REIMPL_REPLACE(0x1403bad20, leaf::Update_Land_Camera_ABS);

bool Load_Game_Object_Database_ABS(void* self,const void* filename,std::uint8_t reload,std::uint8_t reparse) {
    auto* database=static_cast<Database_ABS*>(self);const auto& name=*static_cast<const game_stl::String*>(filename);
    Debug_Printf("Creating game objects from game object database file %s\n",name.c_str());
    struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}} doc;
    char path[128]=R"(.\Data\XML\)";std::strcpy(path+std::strlen(path),name.c_str());
    if(static_cast<I32>(engine_xml::Load(doc.Value,path,true))<0){Debug_Printf("Error: Can't create objects from game object database file %s\n",path);return false;}
    do {
        if(reload||reparse){
            std::string attribute;if(engine_xml::Lookup(&doc.Value,"Name",&attribute)){
                struct Text{game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} referenced;
                Assign_String_TA(&referenced.Value,attribute.data(),attribute.size());
                if(reload)Reload_Changed_Type_ABM(self,&referenced.Value,&doc.Value);
                else if(void* type=Find_Name_Record_BX(self,referenced.Value.c_str()))Reparse_Referenced_Type_AAZ(self,type,&doc.Value);
            }
        }else{
            // New owned storage starts clear so partially initialized members can
            // unwind if ABL fails before all its sentinels/registrations exist.
            struct Type_Owner{Type_ABS* Value;~Type_Owner(){if(Value){Destroy_Game_Object_Type_ZC(Value);foundation::Deallocate(Value);}}} type_owner{static_cast<Type_ABS*>(foundation::Allocate(0x2950))};
            std::memset(type_owner.Value,0,0x2950);
            auto* type=static_cast<Type_ABS*>(Construct_Game_Object_Type_ABL(type_owner.Value,&doc.Value,static_cast<U32>(database->Types.Count)));
            type->Checksum=Checksum_XML_Subtree_VN(type,&doc.Value,0);
            if(&type->Filename!=&name)Assign_String_TA(&type->Filename,name.c_str(),name.Size);
            if(!type->Parent)type->Parsed=1;else Reparse_Referenced_Type_AAZ(self,type,&doc.Value);
            auto* head=database->ByKey.Head;auto* node=head->Parent;auto* candidate=head;
            struct Location{Tree_Node_ABS* Parent;U32 Left,Padding;} location{node,0,0};
            while(!node->Nil){location.Parent=node;if(node->Key>=type->Key){candidate=node;node=node->Left;location.Left=1;}else{node=node->Right;location.Left=0;}}
            struct Node_Owner{Tree_Node_ABS* Value=nullptr;~Node_Owner(){foundation::Deallocate(Value);}} staged;
            if(candidate->Nil||type->Key<candidate->Key){
                if(database->ByKey.Size==0x555555555555555)throw std::length_error("Type directory too long");
                staged.Value=static_cast<Tree_Node_ABS*>(foundation::Allocate(0x30));auto* fresh=staged.Value;
                fresh->Key=type->Key;fresh->Value=type;fresh->Left=fresh->Parent=fresh->Right=head;fresh->Color=fresh->Nil=0;
            }
            const auto count=database->Types.Count;const auto capacity=static_cast<I32>(static_cast<U32>(database->Types.CapacityFlags)*2)>>1;
            if(count>=capacity){const auto growth=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(&database->Types,static_cast<U32>(capacity+growth),0,1);}
            // The original adds twice but releases once at shutdown. The owned
            // vector takes one reference; its tree borrows the first CRC match.
            Slot_ABS<void(*)(void*)>(type,0)(type);
            database->Types.Items[count]=type;++database->Types.Count;type_owner.Value=nullptr;
            if(staged.Value){Insert_Tree_Node_QI(&database->ByKey,&location,staged.Value);staged.Value=nullptr;}
        }
    }while(Xml_Cursor_Next_Sibling(&doc.Value)==0);
    return true;
}
REIMPL_REPLACE(0x140408290, leaf::Load_Game_Object_Database_ABS);

U32 Execute_Console_Command_ABS(void* self, const char* text) {
 return engine::console::Execute_Command(self,text);
}
REIMPL_REPLACE(0x14007e040, leaf::Execute_Console_Command_ABS);
} // namespace leaf

namespace leaf {
void Layout_Edit_Renderers_ABS(void* self) {
    auto* edit = static_cast<Edit_ABS*>(self);
    if (!edit->Parent) return;
    *engine::ime::State_Alias<void*>(engine::ime::Shared_State().Composition.Text.DeviceContext) = edit->FontOwner ? edit->FontOwner->Font : nullptr;
    const float horizontal = static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float vertical = static_cast<float>(Read_Second_Of_Zeroed_Pair());
    Destroy_Secondary_Render_Vector_Items_CU(self, edit->DrawItems);
    Destroy_Secondary_Render_Vector_Items_CU(self, edit->CompositionItems);
    Destroy_Secondary_Render_Vector_Items_CU(self, edit->TextItems);
    U32 cursorPixel, startPixel;
    Forward_To_Global_Hook_KW_Entry(edit->Text, edit->Cursor, 0, &cursorPixel);
    Forward_To_Global_Hook_KW_Entry(edit->Text, edit->Start, 0, &startPixel);
    const float baseX = ((edit->Border + edit->X) + edit->Parent->X) * horizontal;
    const float baseY = ((edit->Border + edit->Y) + edit->Parent->Y) * vertical;
    const float twiceBorder = edit->Border + edit->Border;
    const float innerWidth = (edit->Width - twiceBorder) * horizontal;
    Rect_ABS rect;
    rect.X = (static_cast<float>(static_cast<I32>(cursorPixel)) + baseX) - static_cast<float>(static_cast<I32>(startPixel));
    rect.Y = baseY; rect.Width = 0; rect.Height = (edit->Height - twiceBorder) * vertical;
    Measure_Wide_Text_Prefix_UF(self, *engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition), &rect, -1);
    float x = rect.X, y = rect.Y;
    const float lineHeight = rect.Height;
    const float right = innerWidth + baseX;
    if (rect.Width + x > right) {
        y = y + lineHeight;
        rect.X = baseX; x = baseX; rect.Y = y;
    }
    *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.X) = x;
    *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.Y) = y;
    float savedColor[4]; Copy_Float4(savedColor, edit->Color);
    const wchar_t* text = *engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition);
    I32 remaining = *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Composition.Text.Length);
    I32 count, complete;
    Query_Hook_Progress_CK(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), static_cast<U32>(Truncate_ABS(right - x)), &count, &complete);
    if (remaining < count) count = remaining;
    const float one = (1.0f); // verified .rdata 1.0f.
    const float two = (2.0f); // verified .rdata 2.0f.
    while (count != 0) {
        Measure_Wide_Text_Prefix_UF(self, text, &rect, count);
        const auto mode = static_cast<std::uint16_t>(Get_Global_Low_Ten_Bits_RZ());
        const float measuredHeight = rect.Height;
        const float measuredY = rect.Y;
        if (mode == 0x12) {
            const float inverseY = one / vertical;
            const float inverseX = one / horizontal;
            // Signatures from call sites 1401f7d5e/1401f7d81:
            // RCX=embedded renderer; XMM1/XMM2=two float coordinates.
            Slot_ABS<void(*)(void*, float, float)>(&edit->Highlight, 4)(&edit->Highlight, rect.Width * inverseX, measuredHeight * inverseY);
            Slot_ABS<void(*)(void*, float, float)>(&edit->Highlight, 2)(&edit->Highlight, rect.X * inverseX, measuredY * inverseY);
        } else Create_Draw_Primitive_MQ(self, edit->DrawItems, &rect.X, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Inactive_Background));
        float secondary[4], color[4];
        auto* secondaryPointer = Copy_Float4(secondary, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Highlight));
        auto* colorPointer = Copy_Float4(color, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Text));
        Append_Positioned_Text_UJ(self, edit->TextItems, text, &rect.X, colorPointer, secondaryPointer, count);
        remaining = static_cast<I32>(static_cast<U32>(remaining) - static_cast<U32>(count));
        text += count;
        if (remaining <= 0) break;
        rect.X = baseX;
        rect.Y = measuredY + measuredHeight;
        Query_Hook_Progress_CK(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), static_cast<U32>(Truncate_ABS(innerWidth)), &count, &complete);
        if (remaining < count) count = remaining;
    }
    float caretX = 0, caretY = 0, caretWidth = 0, caretHeight = 0;
    text = *engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition);
    auto* attributes = engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Input.Attributes);
    I32 lineStart = 0;
    *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause) = -1;
    while (*text != 0) {
        U32 characterPixel, characterEnd;
        auto index = static_cast<U32>((reinterpret_cast<std::intptr_t>(text) - reinterpret_cast<std::intptr_t>(*engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition))) >> 1);
        Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), index, 0, &characterPixel);
        index = static_cast<U32>((reinterpret_cast<std::intptr_t>(text) - reinterpret_cast<std::intptr_t>(*engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition))) >> 1);
        Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), index, 1, &characterEnd);
        if (static_cast<float>(static_cast<I32>(characterEnd - static_cast<U32>(lineStart))) > right - x) {
            y = y + lineHeight;
            x = baseX;
            index = static_cast<U32>((reinterpret_cast<std::intptr_t>(text) - reinterpret_cast<std::intptr_t>(*engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition))) >> 1);
            Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), index, 0, reinterpret_cast<U32*>(&lineStart));
        }
        index = static_cast<U32>((reinterpret_cast<std::intptr_t>(text) - reinterpret_cast<std::intptr_t>(*engine::ime::State_Alias<const wchar_t*>(engine::ime::Shared_State().Composition))) >> 1);
        if (*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Input) == index) {
            caretX = ((static_cast<float>(static_cast<I32>(characterPixel)) + x) - static_cast<float>(lineStart)) - one;
            caretY = y; caretWidth = two; caretHeight = lineHeight;
            *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.X) = caretX;
            *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.Y) = y;
        }
        if (*attributes == 1) {
            rect.X = (static_cast<float>(static_cast<I32>(characterPixel)) + x) - static_cast<float>(lineStart);
            rect.Width = static_cast<float>(static_cast<I32>(characterEnd - static_cast<U32>(lineStart)));
            rect.Y = y; rect.Height = lineHeight;
            if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Highlight_Composition)) {
                Create_Draw_Primitive_MQ(self, edit->DrawItems, &rect.X, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Active_Background));
            }
            rect.X = ((x + static_cast<float>(static_cast<I32>(characterPixel))) - static_cast<float>(lineStart)) + static_cast<float>(static_cast<I32>(characterPixel));
            if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Highlight_Composition)) {
                float secondary[4], color[4];
                auto* secondaryPointer = Copy_Float4(secondary, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Active_Text));
                auto* colorPointer = Copy_Float4(color, engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Edit_Active_Text));
                Append_Positioned_Text_UJ(self, edit->TextItems, text, &rect.X, colorPointer, secondaryPointer, -1);
            }
            if (*engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause) == -1) {
                *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause) = static_cast<I32>(attributes - engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Input.Attributes));
            }
        } else if (*attributes == 3 && *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause) == -1) {
            *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input.Clause) = static_cast<I32>(attributes - engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Input.Attributes));
        }
        ++text; ++attributes;
    }
    const I32 cursor = *engine::ime::State_Alias<I32>(engine::ime::Shared_State().Input);
    if (static_cast<U32>(cursor) == *engine::ime::State_Alias<U32>(engine::ime::Shared_State().Composition.Text.Length)) {
        U32 endPixel;
        Forward_To_Global_Hook_KW_Entry(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), static_cast<U32>(cursor), 0, &endPixel);
        caretY = y;
        caretHeight = lineHeight;
        caretWidth = engine::ime::Shared_State().Caret_Pixels; // writable global, read each time.
        caretX = static_cast<float>(static_cast<I32>(endPixel - static_cast<U32>(lineStart) - 1)) + x;
        *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.X) = caretX;
        *engine::ime::State_Alias<float>(engine::ime::Shared_State().Composition.Y) = y;
    }
    const float inverseY = one / vertical;
    const float inverseX = one / horizontal;
    caretHeight = caretHeight * inverseY;
    caretWidth = caretWidth * inverseX;
    caretX = caretX * inverseX;
    caretY = caretY * inverseY;
    // Assignment RULING at 1401f8199: slot +0x20 takes RCX, XMM1,
    // XMM2. EDX's cursor was consumed by 1401f80ca; it is not an argument.
    Slot_ABS<void(*)(void*, float, float)>(&edit->Caret, 4)(&edit->Caret, caretWidth, caretHeight);
    // Signatures from call sites 1401f81b2/1401f81ca/1401f81e3:
    // RCX=embedded renderer; XMM1/XMM2=size or position; no integer args.
    Slot_ABS<void(*)(void*, float, float)>(&edit->Caret, 2)(&edit->Caret, caretX, caretY);
    Slot_ABS<void(*)(void*, float, float)>(&edit->Selection, 4)(&edit->Selection, caretWidth, caretHeight);
    Slot_ABS<void(*)(void*, float, float)>(&edit->Selection, 2)(&edit->Selection, caretX, caretY);
    Propagate_Object_Color_TD(self, edit->Disabled == 0);
    Update_IME_Selection_NQ(self);
    if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Visible)) Layout_Edit_Text_UU(self, 1);
    else if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidates.Visible)) Layout_Edit_Text_UU(self, 0);
    else {
        Destroy_Secondary_Render_Vector_Items_CU(self, edit->CompositionItems);
        float color[4];
        auto* colorPointer = engine::graphics::Color_Constructor<float*(*)(float*, I32, I32, I32, I32)>(color, 0, 0, 0, 0);
        // Signature from call site 1401f82a5: RCX=composition renderer,
        // RDX=color returned by 1401f93e0; all remaining args volatile.
        Slot_ABS<void(*)(void*, const float*)>(&edit->Composition, 5)(&edit->Composition, colorPointer);
        tiny::Do_Nothing(); // 0x1401f9440: trivial color destructor.
    }
    tiny::Do_Nothing(); // 0x1401f9440: trivial color destructor.
}
REIMPL_REPLACE(0x1401f7a30, leaf::Layout_Edit_Renderers_ABS);
} // namespace leaf
