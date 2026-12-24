#pragma once
// Leaf group leaf_it: entry points this group calls that live in another
// group's anonymous namespace (the one-line appends are listed in REPORT.txt).
#include <cstdint>

namespace leaf {
bool Shutdown_Speech_Conversation_IT(std::uint16_t* flag);

bool Map_Find_Value_By_Source_Key_Entry(void* self, void* source, void** out);  // 0x140662a60
void* Construct_ServicedAI_Object(void* self, void* argument);  // 0x14064c250

// Entry points of this group's own functions that other groups call.
void Reset_String_Vector_Record(void* self);  // 0x140344190
bool Find_Table_Entry(void* first, void* second, void* holder, std::uint8_t use_first_table);  // 0x1404e1dc0
void* Construct_AIExecutionSystem(void* self, void* context);  // 0x140524ce0

}  // namespace leaf
