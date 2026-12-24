#pragma once
namespace engine::render {
// Settings mode at +0 is retained; bounds occupy +4 through +0x18.
void Min_Max_Of_Two_Points(void* out_box, const void* first, const void* second);
}
