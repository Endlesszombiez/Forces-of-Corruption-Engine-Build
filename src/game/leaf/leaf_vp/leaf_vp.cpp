#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/crt_random.hpp"
#include "game/foundation/byte_compare.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/weather_system.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/render/trade_routes.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/terrain_patch.hpp"
#include "game/xml/document.hpp"
// Leaf group vp: self-recursive routines whose other callees are recovered.
// Original names are unknown; the names describe the behaviour. Each
// routine calls its own replacement for the recursive call. See REPORT.txt.
#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_ob/leaf_api_ob.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

class GameObjectClass;

namespace {

using String = game_stl::String;

std::string* Std_VP(String* text) { return reinterpret_cast<std::string*>(text); }

// The inlined empty std::string the parsers construct: first qword of the
// buffer, size 0, capacity 15.
void Construct_Zeroed_VP(String* text) {
    text->Pointer = nullptr;
    text->Size = 0;
    text->Capacity = 0xf;
}

// ---- sort partition result -------------------------------------------------
template <typename T>
struct Partition_Pair_VP {
    T* First;
    T* Last;
};
static_assert(sizeof(Partition_Pair_VP<void*>) == 0x10);

// ---- 0x1404818c0: std::_Tree node ---------------------------------------
// std::_Tree node (0x30 bytes) whose value at +0x28 is a reference-counted
// object released through its vtable slot 1.
struct Tree_Node30_VP {
    Tree_Node30_VP* Left;
    Tree_Node30_VP* Parent;
    Tree_Node30_VP* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
    std::uint8_t Pad1A[0xe];
    void* Object;
};
static_assert(offsetof(Tree_Node30_VP, IsNil) == 0x19);
static_assert(offsetof(Tree_Node30_VP, Object) == 0x28);

// ---- 0x1402c3f50: 12-byte records keyed by the float at +0 -------------------
struct Float_Key_Triple_VP {
    float Key;
    std::uint32_t Value04;
    std::uint32_t Value08;
};
static_assert(sizeof(Float_Key_Triple_VP) == 12);

// ---- 0x1401a3390: triangle bounding-box tree -------------------------------
// Tree node (0x50 bytes, operator new): parent, split axis (-1 at
// construction), box center/extent, the triangle indices of a leaf and the
// two children.
struct Triangle_Tree_Node_VP {
    Triangle_Tree_Node_VP* Parent;
    std::int32_t Axis;
    float Center[3];
    float Extent[3];
    std::uint32_t Unset24;
    game_stl::Vector<std::int32_t> Triangles;
    Triangle_Tree_Node_VP* Low;
    Triangle_Tree_Node_VP* High;
};
static_assert(offsetof(Triangle_Tree_Node_VP, Axis) == 8);
static_assert(offsetof(Triangle_Tree_Node_VP, Center) == 0xc);
static_assert(offsetof(Triangle_Tree_Node_VP, Extent) == 0x18);
static_assert(offsetof(Triangle_Tree_Node_VP, Triangles) == 0x28);
static_assert(offsetof(Triangle_Tree_Node_VP, Low) == 0x40);
static_assert(offsetof(Triangle_Tree_Node_VP, High) == 0x48);
static_assert(sizeof(Triangle_Tree_Node_VP) == 0x50);

// The split candidate 0x1401a3cd0 fills (0x70 bytes in the original frame):
// axis and plane, cost, low and high boxes (min/max), low/high index lists.
struct Triangle_Split_VP {
    std::int32_t Axis;
    float Plane;
    float Cost;
    float LowMin[3];
    float LowMax[3];
    float HighMin[3];
    float HighMax[3];
    std::uint32_t Pad3C;
    game_stl::Vector<std::int32_t> Low;
    game_stl::Vector<std::int32_t> High;
};
static_assert(offsetof(Triangle_Split_VP, Cost) == 8);
static_assert(offsetof(Triangle_Split_VP, LowMin) == 0xc);
static_assert(offsetof(Triangle_Split_VP, HighMax) == 0x30);
static_assert(offsetof(Triangle_Split_VP, Low) == 0x40);
static_assert(offsetof(Triangle_Split_VP, High) == 0x58);
static_assert(sizeof(Triangle_Split_VP) == 0x70);

struct Triangle_VP {
    std::int32_t Index[3];
};
static_assert(sizeof(Triangle_VP) == 12);

struct Vertex_VP {
    float Position[3];
};
static_assert(sizeof(Vertex_VP) == 12);

// Vertex and triangle arrays: only the element pointer at +0 is read.
template <typename T>
struct Array_VP {
    T* Data;
};

// ---- 0x1401b7c30: height bounds tree ---------------------------------------
// Owner: heightmap at +0, cell origin at +0x30/+0x34, per-node (center,
// half-height) pairs at +0xc8.
struct Height_Pair_VP {
    float Center;
    float HalfHeight;
};
static_assert(sizeof(Height_Pair_VP) == 8);

struct Height_Owner_VP {
    void* Heightmap;
    std::uint8_t Pad08[0x28];
    std::int32_t OriginX;
    std::int32_t OriginY;
    std::uint8_t Pad38[0x90];
    Height_Pair_VP* Bounds;
};
static_assert(offsetof(Height_Owner_VP, OriginX) == 0x30);
static_assert(offsetof(Height_Owner_VP, OriginY) == 0x34);
static_assert(offsetof(Height_Owner_VP, Bounds) == 0xc8);

// Node: bounds index at +0, cell (or -1 for an inner node) at +4/+8, the
// two children at +0x30/+0x38.
struct Height_Node_VP {
    std::int32_t Slot;
    std::int32_t CellX;
    std::int32_t CellY;
    std::uint8_t Pad0C[0x24];
    Height_Node_VP* First;
    Height_Node_VP* Second;
};
static_assert(offsetof(Height_Node_VP, CellX) == 4);
static_assert(offsetof(Height_Node_VP, CellY) == 8);
static_assert(offsetof(Height_Node_VP, First) == 0x30);
static_assert(offsetof(Height_Node_VP, Second) == 0x38);

// ---- 0x14023a6b0: XMLDatabase parser ---------------------------------------
// Parser state: file name, cursor and end of the text, line and column.
struct Xml_Parser_VP {
    std::uint8_t Pad00[0x10];
    String FileName;
    std::uint8_t Pad30[8];
    char* Cursor;
    char* End;
    std::int32_t Line;
    std::int32_t Column;
};
static_assert(offsetof(Xml_Parser_VP, FileName) == 0x10);
static_assert(offsetof(Xml_Parser_VP, Cursor) == 0x38);
static_assert(offsetof(Xml_Parser_VP, End) == 0x40);
static_assert(offsetof(Xml_Parser_VP, Line) == 0x48);
static_assert(offsetof(Xml_Parser_VP, Column) == 0x4c);

// XMLDatabase::XMLNodeClass (0x50 bytes): attribute vector vtable
// 0x14084ea68 (DynamicVectorClass<XMLAttributeClass>), child vector vtable
// 0x14084ea78 (DynamicVectorClass<XMLNodeClass*>).
struct Xml_Node_VP {
    Xml_Node_VP* Parent;
    std::int32_t Index;
    std::uint32_t Pad0C;
    char* Name;
    std::uint64_t Unknown18;
    DynamicVectorClass<std::uint8_t> Attributes;
    DynamicVectorClass<Xml_Node_VP*> Children;
};
static_assert(offsetof(Xml_Node_VP, Index) == 8);
static_assert(offsetof(Xml_Node_VP, Name) == 0x10);
static_assert(offsetof(Xml_Node_VP, Attributes) == 0x20);
static_assert(offsetof(Xml_Node_VP, Children) == 0x38);
static_assert(sizeof(Xml_Node_VP) == 0x50);

// ---- database entry parsers --------------------------------------------------
// WeatherSystemClass (0x140469480): the selected entry at +8, five 0xd0-byte
// weather entries at +0x10, the selected index at +0x43c.
struct Int_Float_Node_VP {
    Int_Float_Node_VP* Left;
    Int_Float_Node_VP* Parent;
    Int_Float_Node_VP* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
    std::uint8_t Pad1A[2];
    std::int32_t Key;
    float Value;
    std::uint32_t Pad24;
};
static_assert(offsetof(Int_Float_Node_VP, IsNil) == 0x19);
static_assert(offsetof(Int_Float_Node_VP, Key) == 0x1c);
static_assert(offsetof(Int_Float_Node_VP, Value) == 0x20);
static_assert(sizeof(Int_Float_Node_VP) == 0x28);

struct Int_Float_Map_VP {
    Int_Float_Node_VP* Head;
    std::uint64_t Size;
};
static_assert(sizeof(Int_Float_Map_VP) == 0x10);

// The insert position std::_Tree::_Insert_node (0x14004fe80) takes.
struct Tree_Location_VP {
    void* Parent;
    std::uint32_t IsLeft;
    std::uint32_t Pad0C;
};
static_assert(sizeof(Tree_Location_VP) == 0x10);

struct Weather_Entry_VP {
    Int_Float_Map_VP Accuracy;
    Int_Float_Map_VP Speed;
    Int_Float_Map_VP Sight;
    String Icon;
    String Display;
    String ClassText;
    String Description;
    String Objective;
};
static_assert(offsetof(Weather_Entry_VP, Speed) == 0x10);
static_assert(offsetof(Weather_Entry_VP, Sight) == 0x20);
static_assert(offsetof(Weather_Entry_VP, Icon) == 0x30);
static_assert(offsetof(Weather_Entry_VP, Display) == 0x50);
static_assert(offsetof(Weather_Entry_VP, ClassText) == 0x70);
static_assert(offsetof(Weather_Entry_VP, Description) == 0x90);
static_assert(offsetof(Weather_Entry_VP, Objective) == 0xb0);
static_assert(sizeof(Weather_Entry_VP) == 0xd0);

struct Weather_System_VP {
    std::uint8_t Pad00[8];
    Weather_Entry_VP* Current;
    Weather_Entry_VP Entries[5];
    std::uint8_t Pad420[0x1c];
    std::int32_t CurrentIndex;
};
static_assert(offsetof(Weather_System_VP, Current) == 8);
static_assert(offsetof(Weather_System_VP, Entries) == 0x10);
static_assert(offsetof(Weather_System_VP, CurrentIndex) == 0x43c);

// TradeRouteLineClass (0x1405c2a10): six 0x90-byte per-faction settings
// (the first dword is the settings index), then the line name at +0x360.
struct Trade_Route_Settings_VP {
    std::int32_t Index;
    std::uint8_t Pad04[0x8c];
};
static_assert(sizeof(Trade_Route_Settings_VP) == 0x90);

struct Trade_Route_Line_VP {
    Trade_Route_Settings_VP Settings[6];
    String Name;
};
static_assert(offsetof(Trade_Route_Line_VP, Name) == 0x360);

// ---- 0x140616540: GameObjectClass fields ------------------------------------
// GameObjectClass: two bytes of the Unknown330 block (0xff when unused): +0x337
// marks a transport, +0x336 a container.
struct Game_Object_VP {
    std::uint8_t Pad00[0x336];
    std::uint8_t Byte336;
    std::uint8_t Byte337;
};
static_assert(offsetof(Game_Object_VP, Byte336) == 0x336);
static_assert(offsetof(Game_Object_VP, Byte337) == 0x337);

// ---- 0x1405f36c0: LuaMap node ------------------------------------------------
struct Lua_Map_Node_VP {
    Lua_Map_Node_VP* Left;
    Lua_Map_Node_VP* Parent;
    Lua_Map_Node_VP* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
    std::uint8_t Pad1A[6];
    luascript::LuaVar* Key;
    luascript::LuaVar* Value;
};
static_assert(offsetof(Lua_Map_Node_VP, IsNil) == 0x19);
static_assert(offsetof(Lua_Map_Node_VP, Key) == 0x20);
static_assert(offsetof(Lua_Map_Node_VP, Value) == 0x28);

// ---- shared XML database helpers ---------------------------------------------
// The uppercasing step the database parsers inline: a value shorter than
// 0x400 bytes is copied to the 0x400-byte stack buffer, uppercased with the
// game's _strupr (0x14077fe18) and assigned back (0x140022730).
void Uppercase_Through_Buffer_VP(String* text, char* buffer) {
    if (text->Size >= 0x400) return;
    const char* source = text->c_str();
    std::size_t i = 0;
    for (;;) {
        const char c = source[i];
        buffer[i] = c;
        ++i;
        if (c == 0) break;
    }
    foundation::Uppercase(buffer);
    leaf::Assign_String_TA(text, buffer, std::strlen(buffer));
}

// Value "TBD" (size 3): the parsers warn and clear the value.
bool Is_Tbd_VP(const String* value) {
    if (value->Size != 3) return false;
    const char* text = value->c_str();
    return text[0] == 'T' && text[1] == 'B' && text[2] == 'D';
}

void Clear_Value_VP(String* value) {
    value->Size = 0;
    (value->Capacity >= 0x10 ? value->Pointer : value->Buffer)[0] = 0;
}

// 0x140239e70 XmlCursor_Has_Children (leaf_b, no header declaration).
bool Xml_Has_Children_VP(void* cursor) { return engine_xml::Has_Children(cursor); }

// The child descent the parsers inline: when the node has children and the
// cursor enters the first one (result neither negative nor 1), the depth
// counter is raised around the recursive parse and the cursor returns to the
// parent. Returns the depth counter as read afterwards.
template <typename Recurse>
std::int32_t Descend_Children_VP(void* node, std::uintptr_t depth_va, Recurse recurse) {
    auto& depth = *reimpl::at<std::int32_t>(depth_va);
    if (Xml_Has_Children_VP(node)) {
        const auto entered = static_cast<std::int32_t>(leaf::Xml_Cursor_Enter_First_Child_KS_Entry(node));
        if (entered >= 0 && entered != 1) {
            ++depth;
            recurse();
            leaf::Xml_Cursor_Exit_To_Parent_KS_Entry(node);
            return --depth;
        }
    }
    return depth;
}

// ---- 0x1406d76d0 / 0x1406e26b0: Lua value printer -----------------------------
using Print_Self_VP = void (*)(void*, std::int32_t, void*);

// ": " as the original builds it inline (first buffer qword cleared, then
// the two characters, size 2, capacity 15).
void Construct_Separator_VP(String* text) {
    text->Pointer = nullptr;
    text->Buffer[0] = ':';
    text->Buffer[1] = ' ';
    text->Capacity = 0xf;
    text->Size = 2;
    text->Buffer[2] = 0;
}

game_stl::String* Token_Name_VP(String* out, std::int32_t token) {
    // EnumConversionClass<int> at 0x140b310a8 (created by 0x14046ea70);
    // slot 5 builds the token's name.
    auto* names = *reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    return names->Enum_To_String(out, token);
}

// Prints "<token name>: <formatted text>" through the AI diagnostics
// console; buffer_va is the routine's static sprintf buffer.
void Print_Formatted_VP(std::int32_t token, char* buffer) {
    String text;
    Construct_Zeroed_VP(&text);
    leaf::Assign_String_TA(&text, buffer, std::strlen(buffer));
    String separator;
    Construct_Separator_VP(&separator);
    String name;
    String* token_name = Token_Name_VP(&name, token);
    String prefix;
    leaf::Concatenate_Moved_Strings_SV(&prefix, 0, token_name, &separator);
    String line;
    leaf::Concatenate_Moved_Strings_SV(&line, 0, &prefix, &text);
    leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(), &line);
    game_stl::Tidy(&line);
    game_stl::Tidy(&prefix);
    game_stl::Tidy(&name);
    game_stl::Tidy(&separator);
    game_stl::Tidy(&text);
}

void Print_Lua_Value_VP(void* self, std::int32_t token, void* value, std::uintptr_t buffer_va, Print_Self_VP recurse) {
    auto* var = static_cast<luascript::LuaVar*>(value);
    const int type = var->Get_Var_Type();
    if (type == luascript::LUAVAR_TABLE) {
        auto* table = static_cast<luascript::LuaTable*>(var);
        luascript::Add_Ref(var);
        for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < table->Value.size(); ++i) {
            luascript::LuaVar* entry = table->Value.First[i];
            if (entry != nullptr) recurse(self, token, entry);
        }
        luascript::Release(var);
        return;
    }
    if (type == luascript::LUAVAR_NUMBER) {
        char* buffer = reimpl::at<char>(buffer_va);
        // "%f" at 0x140803a5c.
        leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%f",
                                                  static_cast<luascript::LuaNumber*>(var)->Value);
        Print_Formatted_VP(token, buffer);
        return;
    }
    if (type == luascript::LUAVAR_STRING) {
        String separator;
        Construct_Separator_VP(&separator);
        String name;
        String* token_name = Token_Name_VP(&name, token);
        String prefix;
        leaf::Concatenate_Moved_Strings_SV(&prefix, 0, token_name, &separator);
        // Inlined prefix.append(value).
        const String& appended = static_cast<luascript::LuaString*>(var)->Value;
        const char* source = appended.c_str();
        const std::uint64_t count = appended.Size;
        String* result;
        if (count <= prefix.Capacity - prefix.Size) {
            const std::uint64_t old_size = prefix.Size;
            prefix.Size = old_size + count;
            char* data = (prefix.Capacity >= 0x10 ? prefix.Pointer : prefix.Buffer) + old_size;
            std::memmove(data, source, count);
            data[count] = 0;
            result = &prefix;
        } else {
            result = static_cast<String*>(leaf::Grow_String_Append_SW(&prefix, count, 0, source, count));
        }
        // Move-construct the line from the result.
        String line;
        std::memcpy(&line, result, sizeof(String));
        result->Size = 0;
        result->Capacity = 0xf;
        result->Buffer[0] = 0;
        leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(), &line);
        game_stl::Tidy(&line);
        game_stl::Tidy(&prefix);
        game_stl::Tidy(&name);
        game_stl::Tidy(&separator);
        return;
    }
    if (type == luascript::LUAVAR_VOID_POINTER) {
        char* buffer = reimpl::at<char>(buffer_va);
        // "%d" at 0x140802468 with the pointer's low dword.
        const auto low = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(static_cast<luascript::LuaPointer*>(var)->Value));
        leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, "%d", low);
        Print_Formatted_VP(token, buffer);
    }
}

}  // namespace

namespace leaf {

// ---- 0x1400db150 ---------------------------------------------------------------
// std::_Sort_unchecked over wide-name pointers. The predicate is an empty
// functor passed by value (r9b); partition 0x1400da980, insertion sort
// 0x1400da4c0, make-heap 0x1400da6b0 and heap sift 0x1400daf30 do not read it.
void Sort_Wide_Name_Pointers_VP(void** first, void** last, std::int64_t ideal, std::uint8_t predicate) {
    while (last - first > 32) {
        if (ideal <= 0) {
            Make_Wide_Name_Heap_KU(first, last);
            if (last - first >= 2) {
                void** back = last - 1;
                do {
                    void* value = *back;
                    *back = *first;
                    Sift_Wide_Name_Heap_KU(first, 0, static_cast<std::uint64_t>(back - first), &value);
                    --back;
                } while ((back + 1) - first >= 2);
            }
            return;
        }
        Partition_Pair_VP<void*> middle;
        Partition_Wide_Names_LH(&middle, first, last, predicate);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.First - first < last - middle.Last) {
            Sort_Wide_Name_Pointers_VP(first, middle.First, ideal, predicate);
            first = middle.Last;
        } else {
            Sort_Wide_Name_Pointers_VP(middle.Last, last, ideal, predicate);
            last = middle.First;
        }
    }
    // 0x1400da4c0 (leaf_jt, no header declaration).
    reimpl::original<void** (*)(void**, void**)>(0x1400da4c0)(first, last);
}
REIMPL_REPLACE(0x1400db150, leaf::Sort_Wide_Name_Pointers_VP);

// ---- 0x140175b20 ---------------------------------------------------------------
// std::_Sort_unchecked over reference-counted alParticles pointers (partition
// 0x1401753c0, insertion sort 0x140174f60, make-heap 0x140175110, heap
// adjust 0x140175960). The heap pop copies the back element with AddRef /
// Release (alParticles slots 0/1, 0x1401f92b0 / 0x1401f92c0: this only,
// uint32 count in eax) and releases the copy it took, as loaded.
void Sort_Particle_Pointers_VP(void** first, void** last, std::int64_t ideal, std::uint8_t predicate) {
    using Ref_Fn = std::uint32_t (*)(void*);
    const auto add_ref = [](void* object) { (*static_cast<Ref_Fn* const*>(object))[0](object); };
    const auto release = [](void* object) { (*static_cast<Ref_Fn* const*>(object))[1](object); };
    while (last - first > 32) {
        if (ideal <= 0) {
            Make_Particles_Heap_OG(first, last);
            if (last - first >= 2) {
                void** back = last - 1;
                do {
                    void* const value = *back;
                    void* held = value;
                    void* current = value;
                    if (value != nullptr) {
                        add_ref(value);
                        current = *back;
                    }
                    void* front = *first;
                    if (current != front) {
                        if (current != nullptr) {
                            release(current);
                            front = *first;
                        }
                        *back = front;
                        if (front != nullptr) add_ref(front);
                    }
                    Adjust_Particle_Heap_OB(first, 0, static_cast<std::uint64_t>(back - first), &held);
                    if (value != nullptr) release(value);
                    --back;
                } while ((back + 1) - first >= 2);
            }
            return;
        }
        Partition_Pair_VP<void*> middle;
        Partition_Particles_OC(&middle, first, last, predicate);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.First - first < last - middle.Last) {
            Sort_Particle_Pointers_VP(first, middle.First, ideal, predicate);
            first = middle.Last;
        } else {
            Sort_Particle_Pointers_VP(middle.Last, last, ideal, predicate);
            last = middle.First;
        }
    }
    Insertion_Sort_Particles_OG(first, last);
}
REIMPL_REPLACE(0x140175b20, leaf::Sort_Particle_Pointers_VP);

// ---- 0x1401a3390 ---------------------------------------------------------------
// Builds a triangle bounding-box tree node: copies the box, then tries up to
// 30 split points (the box center first, then centroids of random triangles,
// game rand 0x1407825f4) on each axis through 0x1401a3cd0 and keeps the
// cheapest. With a split the node gets two children (built recursively from
// the split's boxes and index lists); otherwise it keeps the index list.
void Build_Triangle_Tree_VP(void* node_raw, void* vertices_raw, void* triangles_raw, const float* box, void* indices_raw) {
    auto* node = static_cast<Triangle_Tree_Node_VP*>(node_raw);
    auto* vertices = static_cast<Array_VP<Vertex_VP>*>(vertices_raw);
    auto* triangles = static_cast<Array_VP<Triangle_VP>*>(triangles_raw);
    auto* indices = static_cast<game_stl::Vector<std::int32_t>*>(indices_raw);
    node->Center[0] = box[0];
    node->Center[1] = box[1];
    node->Center[2] = box[2];
    node->Extent[0] = box[3];
    node->Extent[1] = box[4];
    node->Extent[2] = box[5];

    constexpr float kHuge = 1.0e18f;  // 0x5d5e0b6b
    const auto construct_split = [&](Triangle_Split_VP* split) {
        split->Axis = 0;
        split->Plane = 0.0f;
        split->Cost = kHuge;
        split->Low = {};
        split->High = {};
        const auto count = static_cast<std::int64_t>(static_cast<std::int32_t>(indices->size()));
        if (count != 0) {
            if (static_cast<std::uint64_t>(count) > 0x3fffffffffffffffull) Throw_Container_Length_RX();
            Reallocate_Exactly_Dwords_JK(&split->Low, static_cast<std::uint64_t>(count));
        }
        if (static_cast<std::uint64_t>(count) > split->High.capacity()) {
            if (static_cast<std::uint64_t>(count) > 0x3fffffffffffffffull) Throw_Container_Length_RX();
            Reallocate_Exactly_Dwords_JK(&split->High, static_cast<std::uint64_t>(count));
        }
        if (split->Low.size() != 0) split->Low.Last = split->Low.First;
        if (split->High.size() != 0) split->High.Last = split->High.First;
        // Constants 0x14081bf40 / 0x14081bf30: empty boxes.
        for (int i = 0; i < 3; ++i) {
            split->LowMin[i] = kHuge;
            split->LowMax[i] = -kHuge;
            split->HighMin[i] = kHuge;
            split->HighMax[i] = -kHuge;
        }
    };
    Triangle_Split_VP best;
    construct_split(&best);
    Triangle_Split_VP trial;
    construct_split(&trial);

    std::uint32_t found = 0;
    const std::uint64_t count = indices->size();
    if (count > 2) {
        const std::uint32_t tries = count < 0x1e ? static_cast<std::uint32_t>(count) : 0x1eu;
        for (std::uint32_t attempt = 0; attempt < tries; ++attempt) {
            float point[3];
            if (attempt == 0) {
                point[0] = node->Center[0];
                point[1] = node->Center[1];
                point[2] = node->Center[2];
            } else {
                const std::uint64_t size = indices->size();
                const auto random = static_cast<std::int64_t>(foundation::Crt_Random());
                const std::int32_t triangle = indices->First[static_cast<std::uint64_t>(random) % size];
                const Triangle_VP& corners = triangles->Data[triangle];
                const float* a = vertices->Data[corners.Index[0]].Position;
                const float* b = vertices->Data[corners.Index[1]].Position;
                const float* c = vertices->Data[corners.Index[2]].Position;
                constexpr float kThird = 0.33333334f;  // 0x14081bf24
                point[0] = ((a[0] + b[0]) + c[0]) * kThird;
                point[1] = ((b[1] + a[1]) + c[1]) * kThird;
                point[2] = ((b[2] + a[2]) + c[2]) * kThird;
            }
            for (std::int32_t axis = 0; axis < 3; ++axis) {
                trial.Axis = axis;
                trial.Plane = point[axis];
                Partition_Triangle_Indices_TL(node, vertices, triangles, indices, &trial);
                if (!(trial.Cost >= best.Cost)) {
                    best.Axis = trial.Axis;
                    best.Plane = trial.Plane;
                    best.Cost = trial.Cost;
                    std::memcpy(best.LowMin, trial.LowMin, 12 * sizeof(float));
                    // Inlined vector assignment of the two index lists.
                    const auto assign = [](game_stl::Vector<std::int32_t>* target, const game_stl::Vector<std::int32_t>& source) {
                        const std::uint64_t needed = source.size();
                        if (needed > target->capacity()) Discard_And_Grow_Dwords_ST(target, needed);
                        const auto bytes = static_cast<std::size_t>(reinterpret_cast<const std::uint8_t*>(source.Last) -
                                                                    reinterpret_cast<const std::uint8_t*>(source.First));
                        std::memmove(target->First, source.First, bytes);
                        target->Last = reinterpret_cast<std::int32_t*>(reinterpret_cast<std::uint8_t*>(target->First) + bytes);
                    };
                    assign(&best.Low, trial.Low);
                    assign(&best.High, trial.High);
                    found = 1;
                }
            }
        }
    }

    if (found != 0) {
        constexpr float kHalf = 0.5f;  // 0x1408007c0
        // Child construction: the original zeroes the box, then runs the
        // inlined box constructor on the zeroed fields (|extent.y|, |extent.z|,
        // then every extent * 0.5).
        const auto new_child = [&]() -> Triangle_Tree_Node_VP* {
            auto* child = static_cast<Triangle_Tree_Node_VP*>(game_stl::Game_New(sizeof(Triangle_Tree_Node_VP)));
            if (child == nullptr) return nullptr;
            child->Extent[1] = 0.0f;
            child->Extent[2] = 0.0f;
            child->Center[2] = 0.0f;
            child->Extent[0] = 0.0f;
            child->Parent = node;
            child->Axis = -1;
            child->Triangles = {};
            child->Low = nullptr;
            child->High = nullptr;
            child->Center[0] = 0.0f;
            child->Center[1] = 0.0f;
            child->Extent[1] = std::fabs(child->Extent[1]);
            child->Extent[2] = std::fabs(child->Extent[2]);
            child->Extent[0] = child->Extent[0] * kHalf;
            child->Extent[1] = child->Extent[1] * kHalf;
            child->Extent[2] = child->Extent[2] * kHalf;
            return child;
        };
        const auto child_box = [&](const float* minimum, const float* maximum, float* out) {
            out[0] = (maximum[0] + minimum[0]) * kHalf;
            out[1] = (maximum[1] + minimum[1]) * kHalf;
            out[2] = (maximum[2] + minimum[2]) * kHalf;
            out[3] = std::fabs(maximum[0] - minimum[0]) * kHalf;
            out[4] = std::fabs(maximum[1] - minimum[1]) * kHalf;
            out[5] = std::fabs(maximum[2] - minimum[2]) * kHalf;
        };
        float box_out[6];
        Triangle_Tree_Node_VP* low = new_child();
        node->Low = low;
        child_box(best.LowMin, best.LowMax, box_out);
        Build_Triangle_Tree_VP(low, vertices, triangles, box_out, &best.Low);
        Triangle_Tree_Node_VP* high = new_child();
        node->High = high;
        child_box(best.HighMin, best.HighMax, box_out);
        Build_Triangle_Tree_VP(high, vertices, triangles, box_out, &best.High);
    } else {
        Assign_Dword_Vector_UB(&node->Triangles, indices);
    }

    const auto free_list = [](game_stl::Vector<std::int32_t>* list) {
        if (list->First != nullptr) game_stl::Free_Storage(list);
    };
    free_list(&trial.High);
    free_list(&trial.Low);
    free_list(&best.High);
    if (best.Low.First != nullptr) game_stl::Deallocate_Bytes(best.Low.First, best.Low.capacity() * sizeof(std::int32_t));
}
REIMPL_REPLACE(0x1401a3390, leaf::Build_Triangle_Tree_VP);

// ---- 0x1401b7c30 ---------------------------------------------------------------
// Updates the (center, half-height) bounds of a height tree: children first
// (+0x38, then +0x30). A leaf (cell x != -1) samples the four heightmap
// corners of its cell; an inner node merges its children's ranges. The
// min/max updates keep the original's comparison order and NaN branches.
void Update_Height_Bounds_VP(void* self_raw, void* node_raw) {
    engine::graphics::Update_Terrain_Node_Height_Bounds(self_raw,node_raw);
}

// ---- 0x14023a6b0 ---------------------------------------------------------------
// XMLDatabase element parser: reads the element name, its attributes
// (0x14023a180) and text (0x14023a4b0), then child elements (recursively,
// appended to the node's child vector) until the matching end tag. Returns
// 0, 0x80640003 (syntax error) or 0x80640008 (end of file / cursor error),
// or a callee's error code.
std::uint32_t Parse_Xml_Element_VP(void* parser_raw, void* node_raw) {
    auto* parser = static_cast<Xml_Parser_VP*>(parser_raw);
    auto* node = static_cast<Xml_Node_VP*>(node_raw);
    constexpr std::uint32_t kSyntaxError = 0x80640003u;
    constexpr std::uint32_t kEndOfFile = 0x80640008u;
    const auto file = [&]() { return parser->FileName.c_str(); };
    const auto end_of_file = [&]() -> std::uint32_t {
        Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012", file(), parser->Line, parser->Column);
        return kEndOfFile;
    };
    const auto is_space = [](char c) {
        return static_cast<std::uint8_t>(c) <= 0x20 && ((0x100002600ull >> static_cast<std::uint8_t>(c)) & 1) != 0;
    };

    node->Name = parser->Cursor;
    char* cursor = parser->Cursor;
    for (;;) {
        const char c = *cursor;
        if (is_space(c) || c == '/' || c == '>' || c == '=') break;
        if (cursor >= parser->End) return end_of_file();
        ++parser->Column;
        ++cursor;
        parser->Cursor = cursor;
    }
    if (cursor >= parser->End) return end_of_file();
    std::uint8_t terminator = static_cast<std::uint8_t>(*cursor);
    *cursor = 0;
    ++parser->Cursor;
    char* after = parser->Cursor;
    if (terminator == '/') {
        if (*after == '>') {
            if (after >= parser->End) return kEndOfFile;
            ++parser->Column;
            parser->Cursor = after + 1;
            return 0;
        }
        Debug_Printf("XML parse error: file %s, line %d, col %d - Illegal character \"/\" found in element entry or incomplete element end tag: />\012", file(), parser->Line, parser->Column);
        return kSyntaxError;
    }
    if (terminator != '>') {
        const std::uint32_t result = Parse_Xml_Attributes_SK(parser, node);
        if (result != 0) return result;
        if (*parser->Cursor == '/') {
            if (!Advance_Xml_Cursor(parser)) return kEndOfFile;
            if (*parser->Cursor == '>') {
                if (Advance_Xml_Cursor(parser)) return 0;
                return kEndOfFile;
            }
        } else if (!Advance_Xml_Cursor(parser)) {
            return kEndOfFile;
        }
    }
    {
        const std::uint32_t result = Parse_Xml_Text_TT(parser, node, &terminator);
        if (result != 0) return result;
    }
    std::uint8_t pending = terminator;
    for (;;) {
        if (parser->Cursor >= parser->End) return end_of_file();
        bool reached_end = false;
        for (;;) {
            char* scan = parser->Cursor;
            char* const end = parser->End;
            if (scan >= end) {
                reached_end = true;
                break;
            }
            for (;;) {
                const char c = *scan;
                if (!is_space(c)) break;
                if (scan >= end) {
                    // Unexpected end of file while looking for the end tag.
                    Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012", file(), parser->Line, parser->Column);
                    Debug_Printf("XML parse error: file %s, line %d, col %d - Unexpected end of file while looking for end tag.\012", file(), parser->Line, parser->Column);
                    return kSyntaxError;
                }
                if (c == '\n') {
                    ++parser->Line;
                    ++scan;
                    parser->Column = 0;
                } else {
                    ++parser->Column;
                    ++scan;
                }
                parser->Cursor = scan;
            }
            if (scan >= end) {
                Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012", file(), parser->Line, parser->Column);
                Debug_Printf("XML parse error: file %s, line %d, col %d - Unexpected end of file while looking for end tag.\012", file(), parser->Line, parser->Column);
                return kSyntaxError;
            }
            char* step = scan;
            if (pending != '<' && *parser->Cursor != '<') {
                // Character data between elements: skip to the next '<'.
                Debug_Printf("XML parse error: file %s, line %d, col %d - The game parser doesn't allow character data to be mixed in with child xml, all char data (value) must be first!\012", file(), parser->Line, parser->Column);
                step = parser->Cursor;
                char* const limit = parser->End;
                for (;;) {
                    const char c = *step;
                    if (c == '<') {
                        if (step < limit) {
                            if (c == '\n') {
                                ++parser->Line;
                                parser->Column = 0;
                            } else {
                                ++parser->Column;
                            }
                            ++step;
                            parser->Cursor = step;
                        }
                        break;
                    }
                    if (step >= limit) break;
                    if (c == '\n') {
                        ++parser->Line;
                        ++step;
                        parser->Column = 0;
                    } else {
                        ++parser->Column;
                        ++step;
                    }
                    parser->Cursor = step;
                }
            } else if (step < end) {
                if (*step == '\n') {
                    ++parser->Line;
                    parser->Column = 0;
                } else {
                    ++parser->Column;
                }
                ++step;
                parser->Cursor = step;
            }
            pending = 0;
            terminator = 0;
            // "!--" at 0x140855540.
            if (std::strncmp(parser->Cursor, "!--", 3) != 0) break;
            const std::uint32_t result = Skip_Xml_Comment_SV(parser);
            if (result != 0) return result;
        }
        if (reached_end) {
            Debug_Printf("xml parse error: file %s, line %d, col %d - unexpected end of file.\012", file(), parser->Line, parser->Column);
        }
        if (*parser->Cursor == '/') break;
        // A child element.
        auto* child = static_cast<Xml_Node_VP*>(game_stl::Game_New(sizeof(Xml_Node_VP)));
        if (child != nullptr) {
            child->Parent = node;
            child->Index = node->Children.ActiveCount;
            child->Name = nullptr;
            child->Unknown18 = 0;
            reimpl::use_original_vtable(&child->Attributes, 0x14084ea68);
            child->Attributes.Vector = nullptr;
            child->Attributes.ActiveCount = 0;
            child->Attributes.VectorMax = 0;
            child->Attributes.IsAllocated = 0;
            reimpl::use_original_vtable(&child->Children, 0x14084ea78);
            child->Children.Vector = nullptr;
            child->Children.ActiveCount = 0;
            child->Children.VectorMax = 0;
            child->Children.IsAllocated = 0;
        }
        const std::int32_t capacity = node->Children.VectorMax;
        if (node->Children.ActiveCount >= capacity) {
            std::int32_t growth = capacity / 10;
            if (growth < 10) growth = 10;
            Resize_Pointer_Vector_BV(&node->Children, static_cast<std::uint32_t>(growth + capacity), 0, 1);
        }
        node->Children.Vector[node->Children.ActiveCount] = child;
        ++node->Children.ActiveCount;
        const std::uint32_t result = Parse_Xml_Element_VP(parser, child);
        if (result != 0) return result;
    }
    // End tag.
    if (!Advance_Xml_Cursor(parser)) return kEndOfFile;
    char* closing = parser->Cursor;
    if (!Scan_XML_Token_End_TD(parser, &terminator)) return kSyntaxError;
    if (terminator != '>') {
        if (!Skip_Xml_Whitespace_CU(parser)) return kSyntaxError;
        if (*parser->Cursor != '>') {
            Debug_Printf("XML parse error: file %s, line %d, col %d - Couldn't find a \">\" at the end of the end-element marker.\012", file(), parser->Line, parser->Column);
            return kSyntaxError;
        }
        if (!Advance_Xml_Cursor(parser)) return kEndOfFile;
    }
    const char* name = node->Name;
    if (std::strcmp(name, closing) == 0) return 0;
    Debug_Printf("XML parse error: file %s, line %d, col %d - The start tag (%s) doesn't match the end tag (%s)\012", file(), parser->Line, parser->Column, name, closing);
    return kSyntaxError;
}
REIMPL_REPLACE(0x14023a6b0, leaf::Parse_Xml_Element_VP);

// ---- 0x1402998c0 ---------------------------------------------------------------
// std::_Sort_unchecked<T**, bool (*)(const T*, const T*)> (symbol
// REFMINIPDB2; the instantiation is shared by many pointer sorts). Partition
// 0x140298e80; insertion and heap sort are inlined around the callback.
void Sort_Pointers_By_Callback_VP(void** first, void** last, std::int64_t ideal, bool (*predicate)(const void*, const void*)) {
    while (last - first > 32) {
        if (ideal <= 0) {
            const std::int64_t count = last - first;
            std::int64_t top = count >> 1;
            if (top > 0) {
                const std::int64_t bottom = (count - 1) >> 1;
                do {
                    void* const value = first[top - 1];
                    --top;
                    std::int64_t hole = top;
                    std::int64_t index = top;
                    while (index < bottom) {
                        index = 2 * index + 2;
                        if (predicate(first[index], first[index - 1])) --index;
                        first[hole] = first[index];
                        hole = index;
                    }
                    if (index == bottom && (count & 1) == 0) {
                        first[hole] = first[count - 1];
                        hole = count - 1;
                    }
                    while (top < hole) {
                        const std::int64_t parent = (hole - 1) >> 1;
                        if (!predicate(first[parent], value)) break;
                        first[hole] = first[parent];
                        hole = parent;
                    }
                    first[hole] = value;
                } while (top > 0);
            }
            if (count < 2) return;
            void** back = last - 1;
            do {
                void* const front = *first;
                const std::int64_t length = back - first;
                void* const value = *back;
                *back = front;
                std::int64_t hole = 0;
                std::int64_t index = 0;
                const std::int64_t bottom = (length - 1) >> 1;
                while (index < bottom) {
                    index = 2 * index + 2;
                    if (predicate(first[index], first[index - 1])) --index;
                    first[hole] = first[index];
                    hole = index;
                }
                if (index == bottom && (length & 1) == 0) {
                    first[hole] = first[length - 1];
                    hole = length - 1;
                }
                while (0 < hole) {
                    const std::int64_t parent = (hole - 1) >> 1;
                    if (!predicate(first[parent], value)) break;
                    first[hole] = first[parent];
                    hole = parent;
                }
                --back;
                first[hole] = value;
            } while ((back + 1) - first >= 2);
            return;
        }
        Partition_Pair_VP<void*> middle;
        Partition_Pointer_Callback_PQ(reinterpret_cast<void***>(&middle), first, last,
                                      reinterpret_cast<std::uintptr_t (*)(const void*, const void*)>(predicate));
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.First - first < last - middle.Last) {
            Sort_Pointers_By_Callback_VP(first, middle.First, ideal, predicate);
            first = middle.Last;
        } else {
            Sort_Pointers_By_Callback_VP(middle.Last, last, ideal, predicate);
            last = middle.First;
        }
    }
    if (first == last) return;
    for (void** it = first + 1; it != last; ++it) {
        void* const value = *it;
        if (predicate(value, *first)) {
            std::memmove(first + 1, first, static_cast<std::size_t>(reinterpret_cast<std::uint8_t*>(it) - reinterpret_cast<std::uint8_t*>(first)));
            *first = value;
        } else {
            void** hole = it;
            void** previous = it - 1;
            while (predicate(value, *previous)) {
                *hole = *previous;
                hole = previous;
                --previous;
            }
            *hole = value;
        }
    }
}
REIMPL_REPLACE(0x1402998c0, leaf::Sort_Pointers_By_Callback_VP);

// ---- 0x1402c3f50 ---------------------------------------------------------------
// std::_Sort_unchecked over 12-byte records ascending by the float at +0
// (partition 0x1402c3670, heap adjust 0x1402c3b00). Insertion sort and
// make-heap are inlined; comparisons are ordered (NaN never "less").
void Sort_Float_Key_Triples_VP(void* first_raw, void* last_raw, std::int64_t ideal, std::uint8_t predicate) {
    auto* first = static_cast<Float_Key_Triple_VP*>(first_raw);
    auto* last = static_cast<Float_Key_Triple_VP*>(last_raw);
    // 0x1402c3b00 (leaf_iq, no header declaration); the predicate byte the
    // original also stores is not read.
    using Adjust_Fn = void (*)(void*, std::int64_t, std::uint64_t, const void*);
    while (last - first > 32) {
        if (ideal <= 0) {
            const std::int64_t count = last - first;
            std::int64_t top = count >> 1;
            if (top > 0) {
                const std::int64_t bottom = (count - 1) >> 1;
                do {
                    const Float_Key_Triple_VP value = first[top - 1];
                    --top;
                    std::int64_t hole = top;
                    std::int64_t index = top;
                    while (index < bottom) {
                        std::int64_t child = 2 * index + 1;
                        if (!(first[child].Key > first[child + 1].Key)) ++child;
                        first[hole] = first[child];
                        hole = child;
                        index = child;
                    }
                    if (hole == bottom && (count & 1) == 0) {
                        first[hole] = first[count - 1];
                        hole = count - 1;
                    }
                    while (top < hole) {
                        const std::int64_t parent = (hole - 1) >> 1;
                        if (!(value.Key > first[parent].Key)) break;
                        first[hole] = first[parent];
                        hole = parent;
                    }
                    first[hole] = value;
                } while (top > 0);
            }
            if (count < 2) return;
            std::int64_t length = count;
            Float_Key_Triple_VP* back = last - 1;
            for (;;) {
                const std::int64_t bottom = back - first;
                if (length >= 2) {
                    Float_Key_Triple_VP value = *back;
                    *back = *first;
                    reimpl::original<Adjust_Fn>(0x1402c3b00)(first, 0, static_cast<std::uint64_t>(bottom), &value);
                }
                --back;
                if (bottom < 2) break;
                length = bottom;
            }
            return;
        }
        Partition_Pair_VP<Float_Key_Triple_VP> middle;
        Partition_Float_Triples_LR(&middle, first, last, predicate);
        ideal = (ideal >> 1) + (ideal >> 2);
        if (middle.First - first < last - middle.Last) {
            Sort_Float_Key_Triples_VP(first, middle.First, ideal, predicate);
            first = middle.Last;
        } else {
            Sort_Float_Key_Triples_VP(middle.Last, last, ideal, predicate);
            last = middle.First;
        }
    }
    if (first == last) return;
    for (Float_Key_Triple_VP* it = first + 1; it != last; ++it) {
        const Float_Key_Triple_VP value = *it;
        if (first->Key > value.Key) {
            std::memmove(first + 1, first, static_cast<std::size_t>(reinterpret_cast<std::uint8_t*>(it) - reinterpret_cast<std::uint8_t*>(first)));
            *first = value;
        } else {
            Float_Key_Triple_VP* hole = it;
            Float_Key_Triple_VP* previous = it - 1;
            while (previous->Key > value.Key) {
                *hole = *previous;
                hole = previous;
                --previous;
            }
            *hole = value;
        }
    }
}
REIMPL_REPLACE(0x1402c3f50, leaf::Sort_Float_Key_Triples_VP);

// ---- 0x140323f60 ---------------------------------------------------------------
// WeatherAudioManagerClass::Parse_Database_Entry: walks the sibling entries
// under the cursor; each name/value pair goes through the script-binding
// dispatcher 0x14051a190 (a "TBD" value only warns), children recursively.
void Parse_Weather_Audio_Entry_VP(void* self, void* node) {
    audio::Parse_Weather_Audio(*static_cast<audio::Weather_Audio_Manager*>(self),node);
}
REIMPL_REPLACE(0x140323f60, leaf::Parse_Weather_Audio_Entry_VP);

// ---- 0x140469480 ---------------------------------------------------------------
// WeatherSystemClass::Parse_Database_Entry. At depth 0 the "name" attribute
// selects the weather entry (CLEAR, RAIN, SNOW, SANDSTORM, ASH; anything else
// sets the index to -1 and stops). Each child then fills a modifier map
// (keyed through the enum table at 0x140b31058 or the weapon category
// 0x140469280) or one of the entry's text fields. Ends with index 0.
void Parse_Weather_System_Entry_VP(void* self_raw, void* node) {engine::graphics::Parse_Weather_Modifier(*static_cast<engine::graphics::Weather_Modifier_System*>(self_raw),node);}
REIMPL_REPLACE(0x140469480, leaf::Parse_Weather_System_Entry_VP);

// ---- 0x1404818c0 ---------------------------------------------------------------
// std::_Tree::_Erase_tree for 0x30-byte nodes whose value at +0x28 is a
// reference-counted object: right subtrees recursively, then along the left,
// releasing each value (its vtable slot 1, signature from call site
// 0x140481911: only rcx) and freeing the node.
void Erase_Tree_Releasing_Values_VP(void* tree, void* allocator, void* node_raw) {
    auto* node = static_cast<Tree_Node30_VP*>(node_raw);
    while (node->IsNil == 0) {
        Erase_Tree_Releasing_Values_VP(tree, allocator, node->Right);
        Tree_Node30_VP* const erased = node;
        node = node->Left;
        void* object = erased->Object;
        if (object != nullptr) {
            using Release_Fn = void (*)(void*);
            (*static_cast<Release_Fn* const*>(object))[1](object);
        }
        game_stl::Game_Delete(erased, sizeof(Tree_Node30_VP));
    }
}
REIMPL_REPLACE(0x1404818c0, leaf::Erase_Tree_Releasing_Values_VP);

// ---- 0x1405c2a10 ---------------------------------------------------------------
// TradeRouteLineClass::Parse_Database_Entry. At depth 0 the "Name" attribute
// becomes the line's name and the current settings are cleared. A
// SETTINGS_FOR_FACTION child selects the settings by its "Name" attribute
// (ENEMY 0, ALLY 1, GOOD 3, EVIL 4, CORRUPT 5, otherwise 2); other children
// go through the dispatcher 0x14051a0f0 for the current settings.
void Parse_Trade_Route_Line_Entry_VP(void* self_raw, void* node) {
    engine::graphics::Parse_Trade_Line(self_raw,node);
}
REIMPL_REPLACE(0x1405c2a10, leaf::Parse_Trade_Route_Line_Entry_VP);

// ---- 0x1405eb7d0 / 0x140607260 -------------------------------------------------
// Parse_Database_Entry of two FX/profile classes whose `this` is the entry's
// name string. At depth 0 the uppercased "name" attribute is assigned to it;
// each child's uppercased name/value then goes through the class's
// dispatcher (a "TBD" value only warns), children recursively. The
// unprocessed-entry warning's second argument is the name string
// (0x1405eb7d0) or the value (0x140607260).
template <typename Dispatch, typename Recurse>
void Parse_Named_Entry_VP(void* self, void* node, std::uintptr_t depth_va, std::uintptr_t tbd_va, std::uintptr_t unprocessed_va,
                          bool warn_with_value, Dispatch dispatch, Recurse recurse) {
    if (node == nullptr) return;
    auto* target = static_cast<String*>(self);
    char buffer[0x400];
    if (*reimpl::at<std::int32_t>(depth_va) == 0) {
        String attribute;
        Construct_Zeroed_VP(&attribute);
        Lookup_Text_Attribute_BP(node, reimpl::at<const char>(0x14081db3c), &attribute);  // "name"
        Uppercase_Through_Buffer_VP(&attribute, buffer);
        if (target != &attribute) Assign_String_TA(target, attribute.c_str(), attribute.Size);
        if (attribute.Capacity >= 0x10) game_stl::Deallocate_Bytes(attribute.Pointer, attribute.Capacity + 1);
    }
    for (;;) {
        String name;
        Construct_Zeroed_VP(&name);
        Xml_Cursor_Get_Name(node, Std_VP(&name));
        Uppercase_Through_Buffer_VP(&name, buffer);
        String value;
        Construct_Zeroed_VP(&value);
        Xml_Cursor_Get_Text(node, Std_VP(&value));
        Uppercase_Through_Buffer_VP(&value, buffer);
        if (value.Size != 0) {
            if (Is_Tbd_VP(&value)) {
                Debug_Printf(reimpl::at<const char>(tbd_va), name.c_str());
                Clear_Value_VP(&value);
            } else if ((dispatch(&name, &value) & 0xff) == 0) {
                Debug_Printf(reimpl::at<const char>(unprocessed_va), name.c_str(),
                             warn_with_value ? value.c_str() : target->c_str());
            }
        }
        const std::int32_t depth = Descend_Children_VP(node, depth_va, recurse);
        if (depth <= 0) {
            game_stl::Tidy(&value);
            game_stl::Tidy(&name);
            return;
        }
        const std::uint32_t done = Xml_Cursor_Next_Sibling(node);
        game_stl::Tidy(&value);
        game_stl::Tidy(&name);
        if (done != 0) return;
    }
}




// ---- 0x1405f36c0 ---------------------------------------------------------------
// Deep equality of two SmartPtr<LuaVar> (pointers to the held LuaVar*). Values
// of different types are equal only through a LuaUserVar's slot 9 (Is_Equal,
// LuaUserVar 0x14024ab20: this, other; bool in al). Maps and tables compare
// element-wise, numbers with ==, strings bytewise, others by value.
bool Lua_Values_Equal_VP(void* left_raw, void* right_raw) {
    auto** right_slot = static_cast<luascript::LuaVar**>(right_raw);
    luascript::LuaVar* left = *static_cast<luascript::LuaVar**>(left_raw);
    luascript::LuaVar* right = *right_slot;
    using Is_Equal_Fn = bool (*)(luascript::LuaVar*, luascript::LuaVar*);
    const auto is_equal = [](luascript::LuaVar* self, luascript::LuaVar* other) {
        return (*reinterpret_cast<Is_Equal_Fn* const*>(self))[9](self, other);
    };
    const int left_type = left->Get_Var_Type();
    const int right_type = right->Get_Var_Type();
    if (left_type != right_type) {
        if (left->Get_Var_Type() == luascript::LUAVAR_USERVAR) return is_equal(left, *right_slot);
        if ((*right_slot)->Get_Var_Type() == luascript::LUAVAR_USERVAR) return is_equal(*right_slot, left);
        return false;
    }
    switch (left->Get_Var_Type()) {
    case luascript::LUAVAR_MAP: {
        auto* left_map = static_cast<luascript::LuaMap*>(left);
        auto* right_map = static_cast<luascript::LuaMap*>(*right_slot);
        if (left_map->Size != right_map->Size) return false;
        auto* const head = static_cast<Lua_Map_Node_VP*>(left_map->Head);
        Lua_Map_Node_VP* a = head->Left;
        Lua_Map_Node_VP* b = static_cast<Lua_Map_Node_VP*>(right_map->Head)->Left;
        while (a != head) {
            if (!Lua_Values_Equal_VP(&a->Key, &b->Key)) return false;
            if (!Lua_Values_Equal_VP(&a->Value, &b->Value)) return false;
            a = reinterpret_cast<Lua_Map_Node_VP*>(statics::Tree_Next(reinterpret_cast<statics::TreeNodeLayout*>(a)));
            b = reinterpret_cast<Lua_Map_Node_VP*>(statics::Tree_Next(reinterpret_cast<statics::TreeNodeLayout*>(b)));
        }
        return true;
    }
    case luascript::LUAVAR_TABLE: {
        auto* left_table = static_cast<luascript::LuaTable*>(left);
        auto* right_table = static_cast<luascript::LuaTable*>(*right_slot);
        luascript::LuaVar** a = left_table->Value.First;
        luascript::LuaVar** const end = left_table->Value.Last;
        luascript::LuaVar** b = right_table->Value.First;
        if (right_table->Value.size() != left_table->Value.size()) return false;
        for (; a != end; ++a, ++b) {
            if (!Lua_Values_Equal_VP(a, b)) return false;
        }
        return true;
    }
    case luascript::LUAVAR_NUMBER:
        return static_cast<luascript::LuaNumber*>(left)->Value == static_cast<luascript::LuaNumber*>(*right_slot)->Value;
    case luascript::LUAVAR_BOOL:
        return static_cast<luascript::LuaBool*>(left)->Value == static_cast<luascript::LuaBool*>(*right_slot)->Value;
    case luascript::LUAVAR_STRING: {
        const String& b = static_cast<luascript::LuaString*>(*right_slot)->Value;
        const String& a = static_cast<luascript::LuaString*>(left)->Value;
        if (a.Size != b.Size) return false;
        // 0x14076c5d0 (byte comparison, no header declaration).
        return foundation::Compare_Byte_Spans(a.c_str(), b.c_str(), a.Size) == 0;
    }
    case luascript::LUAVAR_USERVAR:
        return is_equal(left, *right_slot);
    default:
        return static_cast<luascript::LuaPointer*>(left)->Value == static_cast<luascript::LuaPointer*>(*right_slot)->Value;
    }
}
REIMPL_REPLACE(0x1405f36c0, leaf::Lua_Values_Equal_VP);

// ---- 0x140616540 ---------------------------------------------------------------
// Collects the objects a game object stands for into the pointer vector:
// a transport (+0x337 != 0xff) recurses into its carried objects and stops at
// the first hit; a container (+0x336 != 0xff) recurses into its contained
// objects (0x1403965f0 into a temporary DynamicVectorClass<GameObjectClass*>)
// and ORs the results; a plain object is added when its type flags allow.
bool Collect_Contained_Objects_VP(void* self, void* object_raw, void* output_raw) {
    auto* object = static_cast<Game_Object_VP*>(object_raw);
    auto* output = static_cast<game_stl::Vector<void*>*>(output_raw);
    if (object == nullptr) return false;
    if (object->Byte337 != 0xff) {
        GameObjectVectorClass* carried = gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object));
        if (carried == nullptr) return false;
        for (std::int32_t i = 0; i < carried->ActiveCount; ++i) {
            if (Collect_Contained_Objects_VP(self, carried->Vector[i], output)) return true;
        }
        return false;
    }
    if (object->Byte336 == 0xff) {
        if (!gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(object))) return false;
        void* value = object;
        if (output->Last != output->End) {
            *output->Last = value;
            ++output->Last;
        } else {
            Insert_Qword_Vector_TB(output, output->Last, reinterpret_cast<const std::uint64_t*>(&value));
        }
        return true;
    }
    foundation::OwnedTrivialVector<void*> contained;
    Append_Contained_Objects_CF(object, contained.Storage(), 0);
    bool any = false;
    for (std::int32_t i = 0; i < contained.Count(); ++i) {
        if (Collect_Contained_Objects_VP(self, contained[i], output)) any = true;
    }
    return any;
}
REIMPL_REPLACE(0x140616540, leaf::Collect_Contained_Objects_VP);

// ---- 0x1406d76d0 / 0x1406e26b0 -------------------------------------------------
// Print a Lua value to the AI diagnostics console as "<token name>: <value>"
// (tables print each element, recursively, under the same token). The two
// copies differ only in their static sprintf buffer.
void Print_Lua_Value_A_VP(void* self, std::int32_t token, void* value) {
    Print_Lua_Value_VP(self, token, value, 0x140b3a9b0, &Print_Lua_Value_A_VP);
}
REIMPL_REPLACE(0x1406d76d0, leaf::Print_Lua_Value_A_VP);

void Print_Lua_Value_B_VP(void* self, std::int32_t token, void* value) {
    Print_Lua_Value_VP(self, token, value, 0x140b3acf0, &Print_Lua_Value_B_VP);
}
REIMPL_REPLACE(0x1406e26b0, leaf::Print_Lua_Value_B_VP);

}  // namespace leaf
