#pragma once
#include "game/render/texture_rect.hpp"
#include <memory>
namespace engine::ui {
#pragma pack(push,4)
struct Dialog_Style {
 game_stl::WString Name;void* Font;std::uint32_t Height;float Foreground[4],Background[4];
 std::uint8_t Flag4c,Flag4d,Padding4e[2];float Scale;std::uint32_t Value54;
};
struct Dialog {
 std::int32_t Id;std::uint8_t Padding04[4];game_stl::String Name;game_stl::WString Title;
 std::uint32_t Rectangle[4];Dialog_Style Style;void* Owner;float X,Y,Width,Height;
 game_stl::List Children;void* Active;std::uint8_t Closed,PaddingE1[7];void* Callback;
 std::uint16_t Flags;std::uint8_t FlagF2,PaddingF3[5];game_stl::ListNode* Cursor;
 float Scale;std::uint32_t Position;std::uint8_t Dirty,Padding109[3];
 std::uint64_t BoundsA,BoundsB;std::uint8_t Padding11c[4];
 graphics::Texture_Rect* RectFirst;graphics::Texture_Rect* RectLast;graphics::Texture_Rect* RectEnd;
 float Fade;std::uint8_t Enabled,Padding13d[3];
};
#pragma pack(pop)
static_assert(sizeof(Dialog_Style)==0x58 && offsetof(Dialog_Style,Scale)==0x50);
static_assert(sizeof(Dialog)==0x140 && offsetof(Dialog,Style)==0x58 && offsetof(Dialog,Owner)==0xb0);
static_assert(offsetof(Dialog,Children)==0xc8 && offsetof(Dialog,Closed)==0xe0 && offsetof(Dialog,Cursor)==0xf8);
static_assert(offsetof(Dialog,BoundsA)==0x10c && offsetof(Dialog,RectFirst)==0x120 && offsetof(Dialog,Enabled)==0x13c);
#pragma pack(push,4)
struct Dialog_Close_Message {
 std::int32_t Type=0x13;std::uint32_t Padding=0;game_stl::String Text{};
 std::uint8_t Flag=0,Padding29[3]{};std::uint64_t First=0,Second=0;
 std::uint32_t Padding3c=0;game_stl::WString Wide{};std::uint64_t Tail[2]{};
};
#pragma pack(pop)
static_assert(sizeof(Dialog_Close_Message)==0x70 && offsetof(Dialog_Close_Message,Wide)==0x40);
void Delete_Dialog(Dialog*);
void Delete_Dialog_And_Notify(Dialog*);
using Dialog_Owner=std::unique_ptr<Dialog,decltype(&Delete_Dialog)>;
// Zeroed owned allocation; releases storage if sentinel construction throws.
Dialog_Owner Create_Dialog(void* manager);
// Borrowed font; only the style name owns storage. Self-assignment is supported.
void* Assign_Dialog_Style(void* destination,const void* source);
// Manager ABI is retained while held functions still use its original location.
// Results are borrowed; close flags exclude lookup without destroying storage.
void* Find_Open_Dialog(void* manager,const void* name);
// IDs retain their raw 32 bits; results borrow the first non-closed matching dialog.
void* Find_Visible_Dialog_By_Id(void* manager,std::uint32_t id);
void Close_All_Dialogs(void* manager);
// Signed ABI view of the native creator;ID and position retain all32 bits.
std::int32_t Create_Named_Dialog_Signed(void*,const void*,void*,std::int32_t,std::uint8_t,float,std::uint8_t);
}
