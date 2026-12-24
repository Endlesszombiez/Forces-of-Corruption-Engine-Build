#pragma once
namespace leaf {
// Record: float at +0, signed flag index at +4. Owner holds flags at +0x370.
bool Flag_Clear_And_Value_Positive_Entry(void* record,void* owner);
}
