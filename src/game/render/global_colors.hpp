#pragma once
#include <cstddef>
#include <cstdint>

namespace engine::graphics {
// Distinct mutable colors retain distinct storage even when defaults match.
enum class Global_Color : std::size_t {
    Health_Disabled, // recovered storage 0x140a61770
    Health_Low, // recovered storage 0x140a617a8
    Health_Unavailable, // recovered storage 0x140a617b8
    Tactical_Border, // recovered storage 0x140a617c8
    Tactical_Fill, // recovered storage 0x140a61780
    List_Text, // recovered storage 0x140a61bd0
    Dialog_Text, // recovered storage 0x140a62348
    Gadget_Shade, // recovered storage 0x140a7bb28
    Frame_Primary, // recovered storage 0x140a7bb08
    Edit_Background, // recovered storage 0x140a7bbc0
    Edit_Selected_Secondary, // recovered storage 0x140a7bbf0
    Edit_Selected_Primary, // recovered storage 0x140a7bba0
    Edit_Normal_Secondary, // recovered storage 0x140a7bb60
    Edit_Normal_Primary, // recovered storage 0x140a7bb50
    Edit_Inactive_Background, // recovered storage 0x140a7bbd0
    Edit_Highlight, // recovered storage 0x140a7bb90
    Edit_Active_Text, // recovered storage 0x140a7bb70
    Edit_Text, // recovered storage 0x140a7bb80
    Edit_Primary, // recovered storage 0x140a7bbb0
    Edit_Active_Background, // recovered storage 0x140a7bbe0
    Notification_Text, // recovered storage 0x140b2c230
    Overlay_Shade, // recovered storage 0x140b2ee90
    Overlay_Secondary, // recovered storage 0x140b2f240
    Health_High, // recovered storage 0x140a61790
    Health_Medium, // recovered storage 0x140a617d8
    Selection_Pale, // recovered storage 0x140a617e8
    Frame_Clear, // recovered storage 0x140a61ad0
    List_Background, // recovered storage 0x140a61be0
    Frame_Secondary, // recovered storage 0x140a7bb18
    Tooltip_Background, // recovered storage 0x140b2ed50
    Tooltip_Border, // recovered storage 0x140b2ed40
    Tooltip_Text, // recovered storage 0x140b2ed60
    Overlay_Half_Alpha, // recovered storage 0x140b2ef78
    Tutorial_Text, // recovered storage 0x140a62310
    Count
};
// Initialized on first use; stable addresses for the lifetime of the engine.
float* Global_Color_Data(Global_Color color);
// Compatibility with recovered CRT initializer entries: initializes owned state,
// returns success and never registers a trivial float destructor with the game CRT.
std::int32_t Initialize_Global_Colors();
float* Health_Color_For_Factor(float factor);
void Set_Tutorial_Color_From_Bytes(void* source);
void Set_Tactical_Selection_Colors(const float* color);
}
