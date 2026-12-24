#include "game/ui/campaign_score.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/cycle_log.hpp"
#include "game/render/scene_render_settings.hpp"
#include "game/render/render_state.hpp"
// Leaf group iz: skipped routines of earlier rounds whose callees are all
// recovered now. Original names are unknown for most of them; the names here
// describe the behaviour (see ASSIGNMENT.txt and REPORT.txt for the skips).

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_iz/leaf_api_iz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <xmmintrin.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace {

// Dialog event as the dialog dispatcher passes it: an int32 kind (0 = close
// style event, 1 = named control) and the control name as a game std::string.
struct Dialog_Event_IZ {
    std::int32_t Mode_00;
    std::uint8_t pad_04[4];
    game_stl::String Name_08;
};
static_assert(sizeof(Dialog_Event_IZ) == 0x28);
static_assert(offsetof(Dialog_Event_IZ, Name_08) == 0x8);

// Named control check: the name has exactly `length` characters and memcmp
// with the text returns 0 (the original compares the size first).
bool Event_Name_Equals(const Dialog_Event_IZ* event, const char* text, std::uint64_t length) {
    if (event->Name_08.Size != length) return false;
    return foundation::Compare_Byte_Spans( event->Name_08.c_str(), text, length) == 0;
}

} // namespace

namespace leaf {
// ---- 0x140093fc0: quit dialog button event ---------------------------------
// Runs only while the dialog entry 0x140a111c8 exists in the owner list. Mode 0
// closes the dialog; mode 1 closes it when the control is IDC_QUIT_BUTTON. The
// result is not used by the dispatcher (the only indirect call through the
// dialog entry's callback slot found, 0x1401c1380, ignores it).
void Quit_Button_Event_IZ(void* event) {
    if (!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Campaign_Score().Dialog)) return;
    auto* ev = static_cast<Dialog_Event_IZ*>(event);
    if (ev->Mode_00 != 0) {
        if (ev->Mode_00 != 1) return;
        if (!Event_Name_Equals(ev, "IDC_QUIT_BUTTON", 0xf)) return;
    }
    leaf::Close_Dialog_And_Return_To_Menu();
}
REIMPL_REPLACE(0x140093fc0, leaf::Quit_Button_Event_IZ);
} // namespace leaf

namespace {

// ---- 0x14009da90: clear the global vector of 0x30-byte records -------------
// Record: std::wstring at +0, a 16-byte member at +0x20 with an empty
// destructor (tiny::Do_Nothing). Elements are destroyed in order and the end
// pointer is reset to the begin pointer; the storage is kept.
using Record30_IZ=engine::ui::Cycle_Log_Line;
static_assert(sizeof(Record30_IZ)==0x30);
static_assert(offsetof(Record30_IZ,Color)==0x20);
void Clear_Global_Record30_Vector_IZ() {engine::ui::Clear_Cycle_Log();}
REIMPL_REPLACE(0x14009da90, Clear_Global_Record30_Vector_IZ);

// ---- 0x14009f250: destroy the 0x30-byte records in [first, last) -----------
// rcx is not read; the arguments arrive in rdx and r8.
void Destroy_Record30_Range_IZ(std::uintptr_t, Record30_IZ* first, Record30_IZ* last) {
    for (Record30_IZ* record = first; record != last; ++record) {
        tiny::Do_Nothing();
        leaf::Tidy_WString_Member_Entry(&record->Text);
    }
}
REIMPL_REPLACE(0x14009f250, Destroy_Record30_Range_IZ);

// ---- 0x1400baec0: license dialog cancel-button event -----------------------
// Mode 0 (or mode 1 with IDC_LICENSE_AGREE_CANCEL_BUTTON) clears the pending
// license-dialog entry when the dialog flag is set. Result not used (see the
// quit button event above).
void License_Cancel_Event_IZ(void* event) {
    auto* ev = static_cast<Dialog_Event_IZ*>(event);
    if (ev->Mode_00 != 0) {
        if (ev->Mode_00 != 1) return;
        if (!Event_Name_Equals(ev, reimpl::at<const char>(0x140815350), 0x1f)) return;
    }
    if (*reimpl::at<bool>(0x140a61f5c) == false) return;
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a117f8), true);
    *reimpl::at<bool>(0x140a61f5c) = false;
    *reimpl::at<std::int32_t>(0x140a117f8) = -1;
}
REIMPL_REPLACE(0x1400baec0, License_Cancel_Event_IZ);

// ---- 0x1400e9390: std::_Tree iterator increment ----------------------------
// MSVC tree node: left, parent, right, colour, isnil at +0x19. The iterator is
// one node pointer; the result is written back and the iterator is returned.
struct Tree_Node_IZ {
    Tree_Node_IZ* Left_00;
    Tree_Node_IZ* Parent_08;
    Tree_Node_IZ* Right_10;
    std::uint8_t Colour_18;
    std::uint8_t IsNil_19;
    std::uint8_t pad_1a[6];
};
static_assert(sizeof(Tree_Node_IZ) == 0x20);
static_assert(offsetof(Tree_Node_IZ, IsNil_19) == 0x19);

Tree_Node_IZ** Tree_Iterator_Increment_IZ(Tree_Node_IZ** iterator) {
    Tree_Node_IZ* node = *iterator;
    Tree_Node_IZ* right = node->Right_10;
    if (right->IsNil_19 == 0) {
        // Leftmost node of the right subtree.
        Tree_Node_IZ* result = right;
        Tree_Node_IZ* walk = right->Left_00;
        while (walk->IsNil_19 == 0) {
            result = walk;
            walk = walk->Left_00;
        }
        *iterator = result;
        return iterator;
    }
    // Climb until coming from a left child.
    Tree_Node_IZ* child = node;
    Tree_Node_IZ* parent = node->Parent_08;
    while (parent->IsNil_19 == 0 && child == parent->Right_10) {
        child = parent;
        parent = parent->Parent_08;
    }
    *iterator = parent;
    return iterator;
}
REIMPL_REPLACE(0x1400e9390, Tree_Iterator_Increment_IZ);

// ---- 0x140106ad0: set the flag of control IDC_SLICE_LIST ------------------
// The 14-character name is built from three immediates in the original
// (8 + 4 + 2 bytes) that come from consecutive .rdata bytes at 0x140817768.
void Set_Slice_List_Flag_IZ() {
    std::string name(reimpl::at<const char>(0x140817768), 14);
    statics::Dialog_Control_Action_Flag<0x1401cdd60>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),
                                                     *reimpl::at<std::int32_t>(0x140a121f0), &name, true);
}
REIMPL_REPLACE(0x140106ad0, Set_Slice_List_Flag_IZ);

// ---- 0x140124980: back-button dialog event ---------------------------------
// Mode 0 releases the pending registration (same steps as the template
// instance behind 0x140124940); mode 1 with IDC_BACK_BUTTON runs that template
// as a tail jump.
void Back_Button_Event_IZ(void* event) {
    if (!leaf::Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a122f0))) return;
    auto* ev = static_cast<Dialog_Event_IZ*>(event);
    if (ev->Mode_00 == 0) {
        if (*reimpl::at<bool>(0x140a6261a) == false) return;
        leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a122f0), true);
        *reimpl::at<std::int32_t>(0x140a122f0) = -1;
        *reimpl::at<bool>(0x140a6261a) = false;
        return;
    }
    if (ev->Mode_00 != 1) return;
    if (!Event_Name_Equals(ev, reimpl::at<const char>(0x1408159a8), 0xf)) return;
    statics::Release_Global_Registration<0x140a6261a, 0x140a78510, 0x140a122f0, 0x1401c1d20>();
}
REIMPL_REPLACE(0x140124980, Back_Button_Event_IZ);

// ---- 0x1401359f0: store a scaled height word into the grid ------------------
// Out-of-range x or y returns. Otherwise height = Heightmap(x, y) + offset,
// divided by the scale at +0xa4, truncated to int32 (cvttss2si) and stored as
// the low word of the 4-byte cell at index width * y + x.
struct Height_Grid_IZ {
    std::uint8_t pad_00[0x10];
    std::int32_t Width_10;
    std::int32_t Height_14;
    std::uint8_t pad_18[0x8];
    std::uint8_t* Cells_20;
    std::uint8_t pad_28[0x7c];
    float Scale_a4;
};
static_assert(offsetof(Height_Grid_IZ, Width_10) == 0x10);
static_assert(offsetof(Height_Grid_IZ, Cells_20) == 0x20);
static_assert(offsetof(Height_Grid_IZ, Scale_a4) == 0xa4);

void Store_Scaled_Height_Word_IZ(void* self, std::int32_t x, std::int32_t y, float offset) {
    if (x < 0) return;
    auto* grid = static_cast<Height_Grid_IZ*>(self);
    if (x >= grid->Width_10) return;
    if (y < 0) return;
    if (y >= grid->Height_14) return;
    const float height = leaf::Heightmap_Height_Clamped_CB(self, x, y);
    const std::int32_t index = grid->Width_10 * y + x;
    const float scaled = (height + offset) / grid->Scale_a4;
    const std::int32_t truncated = _mm_cvtt_ss2si(_mm_set_ss(scaled));
    // Each cell is 4 bytes; only the low word is written.
    *reinterpret_cast<std::uint16_t*>(grid->Cells_20 + static_cast<std::int64_t>(index) * 4) =
        static_cast<std::uint16_t>(truncated);
}
REIMPL_REPLACE(0x1401359f0, Store_Scaled_Height_Word_IZ);

// ---- 0x140138820: initialise a membership object ----------------------------
// Fields: the kind copied from *source, zeroed words, two -1 indices, and an
// intrusive membership list at +0x20 that is emptied (Take_First_Membership)
// before +0x68 is copied to +0x70. Returns the object. Class name unknown.
struct Membership_Object_IZ {
    std::int32_t Kind_00;
    std::int32_t Zero_04;
    std::int32_t Zero_08;
    std::int32_t Index_0c;
    std::int32_t Zero_10;
    std::int32_t Index_14;
    std::int32_t Zero_18;
    std::uint8_t pad_1c[4];
    std::uint8_t Membership_List_20[0x48];
    void* Field_68;
    void* Field_70;
};
static_assert(offsetof(Membership_Object_IZ, Membership_List_20) == 0x20);
static_assert(offsetof(Membership_Object_IZ, Field_68) == 0x68);
static_assert(offsetof(Membership_Object_IZ, Field_70) == 0x70);

Membership_Object_IZ* Init_Membership_Object_IZ(Membership_Object_IZ* self, const std::int32_t* source) {
    self->Kind_00 = *source;
    self->Zero_04 = 0;  // qword store of 0 covers +4 and +8
    self->Zero_08 = 0;
    self->Index_0c = -1;
    self->Zero_10 = 0;
    self->Index_14 = -1;
    self->Zero_18 = 0;
    while (statics::List_First_Or_Null<0x8, 0x10>(self->Membership_List_20) != nullptr) {
        void* taken = nullptr;
        leaf::Take_First_Membership(self->Membership_List_20, &taken);
    }
    self->Field_70 = self->Field_68;
    return self;
}
REIMPL_REPLACE(0x140138820, Init_Membership_Object_IZ);

// ---- 0x140144c90: deleting destructor of a 0x38-byte object ----------------
// Tidies the std::string at +0x10, then frees the object with the sized
// operator delete. rcx is not read; the object arrives in rdx.
struct Named_Object_IZ {
    std::uint8_t pad_00[0x10];
    game_stl::String Name_10;
    std::uint8_t pad_30[0x8];
};
static_assert(sizeof(Named_Object_IZ) == 0x38);
static_assert(offsetof(Named_Object_IZ, Name_10) == 0x10);

void Free_Named_Object_IZ(std::uintptr_t, Named_Object_IZ* self) {
    game_stl::Tidy(&self->Name_10);
    game_stl::Game_Delete(self, 0x38);
}
REIMPL_REPLACE(0x140144c90, Free_Named_Object_IZ);

// ---- 0x140153850: replace the storage of a 16-bit vector -------------------
// Frees the old block (its byte size is (end - first) rounded down to an even
// count), then sets first = data, last = data + count, end = data + capacity.
std::uint16_t* Assign_Word_Vector_Storage_IZ(game_stl::Vector<std::uint16_t>* self, std::uint16_t* data, std::uint64_t count,
                                   std::uint64_t capacity) {
    std::uint16_t* first = self->First;
    if (first != nullptr) {
        const std::int64_t bytes = ((reinterpret_cast<std::intptr_t>(self->End) -
                                     reinterpret_cast<std::intptr_t>(first)) >>
                                    1) *
                                   2;
        game_stl::Deallocate_Bytes(first, static_cast<std::uint64_t>(bytes));
    }
    self->First = data;
    self->Last = data + count;
    self->End = data + capacity;
    return self->End;  // rax holds the new end at the ret
}
REIMPL_REPLACE(0x140153850, Assign_Word_Vector_Storage_IZ);

// ---- 0x140196b20: set two range-scale globals and render states ------------
// With d = a - b: globals get b, a, 1 / d and (-1 / d) * b (single precision).
// Render state 0x24 is set to a, then 0x25 to the stored b, and the second
// call's result is returned (tail jump).
std::int32_t Set_Range_Scale_And_Render_State_IZ(float a, float b) {
 return engine::graphics::Set_Scene_Fog_Range(a,b);
}

}  // namespace
namespace leaf { void Free_Named_Object_IZ_Entry(void* /*list*/, void* node) { Free_Named_Object_IZ(0, static_cast<Named_Object_IZ*>(node)); } }  // 0x140144c90
namespace leaf { std::uint16_t* Assign_Word_Vector_Storage_IZ_Entry(void* self, std::uint16_t* data, std::uint64_t count, std::uint64_t capacity) { return Assign_Word_Vector_Storage_IZ(static_cast<game_stl::Vector<std::uint16_t>*>(self), data, count, capacity); } }  // 0x140153850
