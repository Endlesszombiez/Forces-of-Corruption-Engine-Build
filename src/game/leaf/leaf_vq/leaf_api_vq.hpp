#pragma once
// Leaf group vq: entry points of this group's routines (self-recursive parsers, sorts and
// tree walks). Object parameters are untyped; the definitions cast them to their layouts.
#include <cstdint>

namespace leaf {
// GUIGadgetListboxClass scalar deleting destructor (vtable 0x14084ed68 slot 0).
void* Delete_Gui_Gadget_Listbox_VQ(void* self, std::uint32_t flags); // 0x1401cb360

// std::_Sort_unchecked instantiations.
void Sort_Ascending_Key_Pairs_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred); // 0x14016eb70
void Sort_Descending_Key_Pairs_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred); // 0x14016e1c0
void Sort_Descending_Second_Floats_VQ(void* first, void* last, std::int64_t ideal, std::uint8_t pred); // 0x1405aabf0
void Sort_Instantiated_Goals_VQ(void** first, void** last, std::int64_t ideal, bool (*compare)(void**, void**)); // 0x140720eb0

// Region tree query.
bool Region_Tree_Overlaps_VQ(void* node, const float* rect, float fraction, std::int32_t skip_a, std::int32_t skip_b); // 0x1406b1b20

// XML database entry parsers (Parse_Database_Entry walks).
void Parse_Audio_Constants_Entries_VQ(void* self, void* cursor); // 0x140445450
void Parse_Command_Bar_Component_Entries_VQ(void* self, void* cursor); // 0x14034d5a0
void Parse_Bink_Movie_Entries_VQ(void* self, void* cursor); // 0x1405dbf90
void Parse_Lightning_Type_Entries_VQ(void* self, void* cursor); // 0x140481eb0
void Parse_Music_Event_Entries_VQ(void* self, void* cursor); // 0x140521c40
void Parse_Command_Bar_Group_Entries_VQ(void* self, void* cursor); // 0x14045c5d0
void Parse_Graphic_Detail_Entries_VQ(void* self, void* cursor); // 0x140606780
void Parse_Surface_Fx_Entries_VQ(void* self, void* cursor); // 0x1405ed430

// GUI index slot assignment.
std::int32_t Assign_Gui_Slot_VQ(void* self, void* object, std::int32_t kind, std::int32_t slot, std::uint8_t no_retry); // 0x1403cb630

// Script value printers (console dump of a value tree).
void Print_Script_Value_A_VQ(void* self, std::uint32_t key, void* value); // 0x1406dd5b0
void Print_Script_Value_B_VQ(void* self, std::uint32_t key, void* value); // 0x1406e0f90
}  // namespace leaf
