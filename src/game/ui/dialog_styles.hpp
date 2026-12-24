#pragma once
#include "dialog_storage.hpp"
#include "game/foundation/string_hash_lookup.hpp"
namespace engine::ui {
struct Dialog_Id_Styles {Dialog_Id_Styles* Next;Dialog_Id_Styles* Previous;std::int32_t Key;std::uint32_t Padding;Dialog_Style Records[18];};
struct Dialog_Name_Style {foundation::String_Hash_Node Node;Dialog_Style Value;};
struct Dialog_Id_Bucket {Dialog_Id_Styles* First;Dialog_Id_Styles* Last;};
struct Dialog_Id_Map_View {
 std::uint32_t Policy;float MaximumLoad;Dialog_Id_Styles* Head;std::uint64_t Count;
 Dialog_Id_Bucket* Buckets;Dialog_Id_Bucket* End;Dialog_Id_Bucket* Capacity;
 std::uint64_t Mask,BucketCount;
};
// Retains the full manager offsets while other manager services still need
// original storage. All results are borrowed; caller supplies a valid index0..17.
struct Dialog_Style_View {std::uint8_t Padding[0xbf8];Dialog_Style Defaults[18];Dialog_Id_Map_View Ids;foundation::String_Hash_View Names;};
static_assert(sizeof(Dialog_Id_Styles)==0x648 && sizeof(Dialog_Name_Style)==0x88);
static_assert(offsetof(Dialog_Id_Styles,Records)==0x18 && offsetof(Dialog_Name_Style,Value)==0x30);
static_assert(offsetof(Dialog_Style_View,Defaults)==0xbf8 && offsetof(Dialog_Style_View,Ids)==0x1228 && offsetof(Dialog_Style_View,Names)==0x1268);
}
