#include "game/ui/campaign_score.hpp"
#include "game/ui/story_summary.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <stdexcept>
#include "game/modes/manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/texture_cache.hpp"
// Ready-retry leaf group ku. Original routine names are unknown except RTTI names.
#include "leaf_api_ku.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <string>
#include <vector>

std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);
namespace collision { void* Find_Object_By_Id(void* registry, std::uint32_t id); }

namespace {
using game_stl::String;
using game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
const std::string* Text(const String* s) { return reinterpret_cast<const std::string*>(s); }
const std::wstring* Text(const WString* s) { return reinterpret_cast<const std::wstring*>(s); }

// MSVC unordered container: list links, bucket vector and bucket mask/count.
template<class Key> struct HashNode { HashNode* Next; HashNode* Prev; Key Value; };
template<class Key> struct Bucket { HashNode<Key>* First; HashNode<Key>* Last; };
template<class Key> struct HashTable {
    float MaxLoad; std::uint32_t Pad04;
    HashNode<Key>* Head; std::uint64_t Size;
    Vector<HashNode<Key>*> Buckets;
    std::uint64_t Mask; std::uint64_t Count;
};
static_assert(offsetof(HashNode<std::int32_t>, Value) == 0x10);
static_assert(offsetof(HashNode<String>, Value) == 0x10);
static_assert(offsetof(HashTable<String>, Head) == 8);
static_assert(offsetof(HashTable<String>, Buckets) == 0x18);
static_assert(offsetof(HashTable<String>, Mask) == 0x30);
static_assert(offsetof(HashTable<String>, Count) == 0x38);
static_assert(sizeof(Bucket<String>) == 0x10);

// Preserve the six writes of the inlined list splice, including aliasing order.
template<class K> void Splice(HashNode<K>* node, HashNode<K>* next, HashNode<K>* before) {
    auto* old_prev = node->Prev;
    old_prev->Next = next;
    auto* last = next->Prev;
    last->Next = before;
    auto* before_prev = before->Prev;
    before_prev->Next = node;
    before->Prev = last;
    next->Prev = old_prev;
    node->Prev = before_prev;
}
std::uint64_t Bucket_Count(std::uint64_t requested) {
    if (requested > (std::uint64_t{1} << 59)) {
        throw std::length_error("invalid hash bucket count");
    }
    const auto bits = std::bit_width((requested - 1) | std::uint64_t{1});
    return std::uint64_t{1} << (bits & 63);
}

// Internet player records: 0x1d8 stride; member destruction is recovered in ko.
struct InternetPlayer { std::uint8_t Storage[0x1d8]; };
static_assert(sizeof(InternetPlayer) == 0x1d8);

// Team membership extraction: game+0x18 registry, object+0xb8 team list.
struct Game { std::uint8_t Pad00[0x18]; void* Registry; };
struct Selection { std::uint32_t ObjectId; std::int32_t Team; std::int32_t OtherTeam; };
struct TeamItem { std::uint8_t Pad00[0x50]; std::int32_t Id; std::uint32_t Pad54; std::int32_t Team; };
struct TeamList { std::uint8_t Pad00[0xc8]; TeamItem** Items; std::int32_t Count; };
struct TeamObject { std::uint8_t Pad00[0xb8]; TeamList* Teams; };
struct DwordVector { void* Vtable; std::int32_t* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Game, Registry) == 0x18);
static_assert(offsetof(Selection, Team) == 4 && offsetof(Selection, OtherTeam) == 8);
static_assert(offsetof(TeamItem, Id) == 0x50 && offsetof(TeamItem, Team) == 0x58);
static_assert(offsetof(TeamList, Items) == 0xc8 && offsetof(TeamList, Count) == 0xd0);
static_assert(offsetof(TeamObject, Teams) == 0xb8);
static_assert(offsetof(DwordVector, Data) == 8 && offsetof(DwordVector, Count) == 0x10 && offsetof(DwordVector, Capacity) == 0x14);
void Append_Id(DwordVector* v, std::int32_t value) {
    const auto capacity = static_cast<std::int32_t>(v->Capacity << 1) >> 1;
    if (v->Count >= capacity) {
        const auto extra = capacity / 10;
        foundation::set_dword_vector_capacity(v, static_cast<std::uint32_t>(capacity + (extra < 10 ? 10 : extra)), 0, 1);
    }
    v->Data[v->Count] = value;
    ++v->Count;
}

void Destroy_Lines(Vector<WString>* lines) {
    if (lines->First) {
        auto* end = lines->Last;
        for (auto* line = lines->First; line != end; ++line) game_stl::Tidy(line);
        game_stl::Free_Storage(lines);
    }
}
void Populate_Lines(String* name, WString* value, const std::int32_t& dialog) {
    Vector<WString> lines{};
    auto* manager = engine::ui::Primary_GUI_Field<std::uint8_t,0>();
    statics::Dialog_Control_Action_Flag<0x1401cdd60>(manager, dialog, Text(name), false);
    leaf::Wrap_Gadget_Text_By_Name_BS(manager, dialog, Text(name), Text(value), reinterpret_cast<std::vector<std::wstring>*>(&lines));
    if (lines.Last - lines.First != 0) {
        std::uint32_t i = 0;
        do {
            auto* line = lines.First + i;
            void* first = engine::graphics::Palette_Color(1);
            void* second = engine::graphics::Palette_Color(1);
            leaf::Dispatch_Named_Dialog_Entry_Thunk(manager, dialog, Text(name), line, i, second, first, 0, 0, 1, 0);
            ++i;
        } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(lines.Last - lines.First));
    }
    statics::Dialog_Control_Action<0x1401d1690>(manager, dialog, Text(name));
    statics::Dialog_Control_Action<0x1401ce3e0>(manager, dialog, Text(name));
    Destroy_Lines(&lines);
    game_stl::Tidy(name);
    leaf::Tidy_WString_Member_Entry(value);
}

// Server-browser record fields tested by the filter; assignment copies 0x108.
struct ServerRecord {
    std::uint8_t Pad00[0xbc]; std::int32_t Ping; std::int32_t Type;
    std::uint8_t PadC4[8]; std::int32_t Players; std::uint8_t PadD0[0x38];
};
struct ServerList { void* Vtable; ServerRecord* Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(offsetof(ServerRecord, Ping) == 0xbc && offsetof(ServerRecord, Type) == 0xc0 && offsetof(ServerRecord, Players) == 0xcc);
static_assert(sizeof(ServerRecord) == 0x108);
static_assert(offsetof(ServerList, Data) == 8 && offsetof(ServerList, Count) == 0x10 && offsetof(ServerList, Flags) == 0x14);

// GameObjectClass+0x298 type record, whose wide display name lives at +0x140.
struct NamedType { std::uint8_t Pad00[0x140]; WString Name; };
struct NamedObject { std::uint8_t Pad00[0x298]; NamedType* Type; };
static_assert(offsetof(NamedType, Name) == 0x140);
static_assert(offsetof(NamedObject, Type) == 0x298);
int Compare_Names(NamedObject* left, NamedObject* right) {
    const auto& a = left->Type->Name;
    const auto& b = right->Type->Name;
    const auto* ap = a.c_str();
    const auto* bp = b.c_str();
    const auto n = a.Size < b.Size ? a.Size : b.Size;
    for (std::uint64_t i = 0; i < n; ++i) {
        if (ap[i] != bp[i]) return ap[i] < bp[i] ? -1 : 1;
    }
    return a.Size < b.Size ? -1 : (a.Size > b.Size ? 1 : 0);
}
NamedObject* Sift_Name_Heap(NamedObject** data, std::int64_t hole, std::uint64_t count, NamedObject** value) {
    const auto top = hole;
    const auto middle = static_cast<std::int64_t>(count - 1) >> 1;
    while (hole < middle) {
        const auto child = hole * 2 + (Compare_Names(data[hole * 2 + 2], data[hole * 2 + 1]) < 0 ? 1 : 2);
        data[hole] = data[child];
        hole = child;
    }
    if (hole == middle && (count & 1) == 0) {
        data[hole] = data[count - 1];
        hole = static_cast<std::int64_t>(count - 1);
    }
    while (top < hole) {
        const auto parent = (hole - 1) >> 1;
        auto* parent_value = data[parent];
        if (Compare_Names(parent_value, *value) >= 0) break;
        data[hole] = parent_value;
        hole = parent;
    }
    auto* result = *value;
    data[hole] = result;
    return result;
}

String Inline_Name(const char* name, std::uint64_t length) {
    String result;
    std::memcpy(result.Buffer, name, static_cast<std::size_t>(length + 1));
    result.Size = length;
    result.Capacity = 15;
    return result;
}
void Append_Story_Line(WString* line) {
    auto name = Inline_Name("IDC_STORY_RECAP", 15);
    auto* counter = &engine::ui::Story_Summary().Lines;
    const auto index = *counter;
    *counter = index + 1;
    leaf::Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Story_Summary().Dialog, Text(&name), line, index,
        engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Dialog_Text), engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Dialog_Text), 0, 0, 1, 0);
    game_stl::Tidy(&name);
}
} // namespace

namespace leaf {
void Rehash_Integer_Table_KU(void* self, std::uint64_t requested) {
    auto* table = static_cast<HashTable<std::int32_t>*>(self);
    auto* head = table->Head;
    const auto count = Bucket_Count(requested);
    Assign_Qword_Storage_KO(&table->Buckets, count * 2, reinterpret_cast<std::uintptr_t>(head));
    table->Mask = count - 1;
    table->Count = count;
    auto* node = table->Head->Next;
    while (node != head) {
        const auto key = node->Value;
        auto* next = node->Next;
        const auto x = (static_cast<std::uint32_t>(key) ^ 0xdeadbeefu) & 0x7fffffffu;
        auto hash = static_cast<std::int32_t>((x % 127773u) * 16807u - (x / 127773u) * 2836u);
        if (hash < 0) hash += 0x7fffffff;
        auto* bucket = reinterpret_cast<Bucket<std::int32_t>*>(table->Buckets.First) + (static_cast<std::uint64_t>(hash) & table->Mask);
        if (bucket->First == head) {
            bucket->First = node; bucket->Last = node;
        } else {
            auto* position = bucket->Last;
            if (key >= position->Value) {
                position = position->Next;
                if (position != node) Splice(node, next, position);
                bucket->Last = node;
            } else {
                while (bucket->First != position) {
                    position = position->Prev;
                    if (key >= position->Value) break;
                }
                if (key < position->Value) {
                    Splice(node, next, position);
                    bucket->First = node;
                } else {
                    Splice(node, next, position->Next);
                }
            }
        }
        node = next;
    }
}
REIMPL_REPLACE(0x140048860, leaf::Rehash_Integer_Table_KU);




std::uint32_t Collect_Team_Ids_KU() {
    auto* selection = static_cast<Selection*>(Get_Item_470_If_Count_Positive_Entry((*engine::modes::Manager_Field<Game*,0x38>())->Registry));
    auto* object = static_cast<TeamObject*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game*,0x38>())->Registry, selection->ObjectId));
    const auto team = selection->Team;
    auto other = selection->OtherTeam;
    auto* list = object->Teams;
    const auto count = static_cast<std::int64_t>(list->Count);
    for (std::int64_t i = 0; i < count; ++i) {
        const auto candidate = list->Items[i]->Team;
        if (candidate != team) { other = candidate; break; }
    }
    auto* primary = reimpl::at<DwordVector>(0x140a11000);
    auto* secondary = reimpl::at<DwordVector>(0x140a11018);
    primary->Count = 0; secondary->Count = 0;
    *reimpl::at<std::int32_t>(0x140a10ff0) = team;
    *reimpl::at<std::int32_t>(0x140a10ff4) = other;
    for (std::int32_t i = 0; i < list->Count; ++i) {
        auto* item = list->Items[i];
        if (item) {
            if (item->Team == other) Append_Id(secondary, item->Id);
            if (item->Team == team) Append_Id(primary, item->Id);
        }
    }
    return static_cast<std::uint32_t>(primary->Count);
}
REIMPL_REPLACE(0x140083c10, leaf::Collect_Team_Ids_KU);

void Populate_Dialog_Lines_KU(void* name, void* value) {
    Populate_Lines(static_cast<String*>(name), static_cast<WString*>(value), engine::ui::Campaign_Score().Dialog);
}
REIMPL_REPLACE(0x140094030, leaf::Populate_Dialog_Lines_KU);
void Populate_Alternate_Dialog_Lines_KU(void* name, void* value) {
    Populate_Lines(static_cast<String*>(name), static_cast<WString*>(value), *reimpl::at<std::int32_t>(0x140a11bbc));
}
REIMPL_REPLACE(0x1400da250, leaf::Populate_Alternate_Dialog_Lines_KU);

void Filter_Server_List_KU() {
    const auto min_players = *reimpl::at<std::int32_t>(0x140a1188c);
    const auto max_players = *reimpl::at<std::int32_t>(0x140a11890);
    const auto type = *reimpl::at<std::int32_t>(0x140a61fa8);
    const auto max_ping = *reimpl::at<std::int32_t>(0x140a61fac);
    auto* list = reimpl::at<ServerList>(0x140a11848);
    std::int32_t source = list->Count;
    for (std::int32_t index = list->Count - 1; index >= 0; --index, --source) {
        auto* record = list->Data + index;
        if ((type != 0 && record->Type != type) || record->Players < min_players) {
            if (index < list->Count) {
                const auto tail = list->Count - index - 1;
                if (tail != 0) {
                    if ((list->Flags & 0x80000000u) != 0) {
                        std::memmove(list->Data + static_cast<std::uint32_t>(index), list->Data + source, static_cast<std::size_t>(tail) * sizeof(ServerRecord));
                    } else if (source < index) {
                        auto dst = index - 1 + tail;
                        auto src = source - 1 + tail;
                        for (std::int32_t n = 0; n < tail; ++n, --dst, --src) Assign_Wide_Record_CB(list->Data + dst, list->Data + src);
                    } else {
                        for (std::int32_t n = 0; n < tail; ++n) Assign_Wide_Record_CB(list->Data + index + n, list->Data + source + n);
                    }
                }
                --list->Count;
            }
        } else if (record->Players > max_players || (max_ping != 0 && (record->Ping == 0 || record->Ping > max_ping))) {
            Erase_Record108_Keep_Order_JE_Entry(list, index);
        }
    }
}
REIMPL_REPLACE(0x1400c3200, leaf::Filter_Server_List_KU);

void Update_Server_Filter_Controls_KU() {
    const char* names[] = {"IDC_GAME_TYPE_FILTER_COMBO", "IDC_MIN_PLAYERS_FILTER_COMBO", "IDC_MAX_PLAYERS_FILTER_COMBO", "IDC_MAX_PING_FILTER_COMBO"};
    const std::uint64_t lengths[] = {26, 28, 28, 25};
    const std::uintptr_t globals[] = {0x140a61fa0, 0x140a11884, 0x140a11888, 0x140a61fa4};
    for (unsigned i = 0; i != 4; ++i) {
        String name;
        name.Pointer = static_cast<char*>(game_stl::Game_New(32));
        name.Size = lengths[i]; name.Capacity = 31;
        std::memcpy(name.Pointer, names[i], static_cast<std::size_t>(lengths[i] + 1));
        statics::Dialog_Control_Action_With<0x1401e96e0>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(), *reimpl::at<std::int32_t>(0x140a11880), Text(&name), *reimpl::at<std::int32_t>(globals[i]));
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    }
}
REIMPL_REPLACE(0x1400c4b00, leaf::Update_Server_Filter_Controls_KU);

void Make_Wide_Name_Heap_KU(void* first, void* last) {
    auto** data = static_cast<NamedObject**>(first);
    const auto count = static_cast<NamedObject**>(last) - data;
    for (auto parent = count >> 1; parent > 0;) {
        auto* value = data[--parent];
        Sift_Name_Heap(data, parent, static_cast<std::uint64_t>(count), &value);
    }
}
REIMPL_REPLACE(0x1400da6b0, leaf::Make_Wide_Name_Heap_KU);
void* Sift_Wide_Name_Heap_KU(void* data, std::int64_t hole, std::uint64_t count, void* value) {
    return Sift_Name_Heap(static_cast<NamedObject**>(data), hole, count, static_cast<NamedObject**>(value));
}
REIMPL_REPLACE(0x1400daf30, leaf::Sift_Wide_Name_Heap_KU);

void Append_Story_Recap_KU(void* value) {
    Vector<WString> lines{};
    auto name = Inline_Name("IDC_STORY_RECAP", 15);
    Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(), engine::ui::Story_Summary().Dialog, Text(&name), Text(static_cast<WString*>(value)), reinterpret_cast<std::vector<std::wstring>*>(&lines));
    game_stl::Tidy(&name);
    if (lines.Last - lines.First != 0) {
        for (auto* line = lines.First; line != lines.Last; ++line) Append_Story_Line(line);
    }
    Destroy_Lines(&lines);
}
REIMPL_REPLACE(0x140108720, leaf::Append_Story_Recap_KU);
void Append_Blank_Story_Lines_KU(std::int32_t count) {
    if (count <= 0) return;
    auto source = Inline_Name(" ", 1);
    WString wide;
    Construct_Wide_From_UTF8_BP(&wide, Text(&source));
    game_stl::Tidy(&source);
    for (std::int32_t i = 0; i < count; ++i) Append_Story_Line(&wide);
    if (wide.Capacity >= 8) game_stl::Deallocate_Bytes(wide.Pointer, wide.Capacity * 2 + 2);
}
REIMPL_REPLACE(0x1401091b0, leaf::Append_Blank_Story_Lines_KU);
} // namespace leaf

namespace {
// Story statistics record, +0x34/38/3c are the three summed dwords.
struct StoryStats {
    std::uint8_t Pad00[0x34]; std::uint32_t First; std::uint32_t Second; std::uint32_t Third;
    std::uint8_t Pad40[0x168];
};
static_assert(offsetof(StoryStats, First) == 0x34 && offsetof(StoryStats, Second) == 0x38 && offsetof(StoryStats, Third) == 0x3c);
static_assert(sizeof(StoryStats) == 0x1a8);
struct Totals { std::uint32_t First; std::uint32_t Second; std::uint32_t Third; };
static_assert(offsetof(Totals, First) == 0 && offsetof(Totals, Second) == 4 && offsetof(Totals, Third) == 8);

// Fixed 0x108-byte value assignment: 66 successive dword loads/stores.
struct DwordRecord { std::uint32_t Values[66]; };
static_assert(offsetof(DwordRecord, Values) == 0 && sizeof(DwordRecord) == 0x108);

// Terrain's indexed linked list caches current node and index.
struct TerrainNode { void* Unknown00; TerrainNode* Next; void* Unknown10; void* Value; };
struct TerrainQuery {
    std::uint8_t Pad00[0x180]; TerrainNode* Head; std::uint8_t Pad188[0x18];
    std::int32_t Count; std::uint32_t Pad1A4; std::int32_t Index; std::uint32_t Pad1AC;
    TerrainNode* Current; std::uint8_t Pad1B8[0x48]; float DefaultHeight;
};
struct TerrainShape {
    std::uint8_t Pad00[0x10]; std::uint8_t ListValue; std::uint8_t Pad11[0xef]; float HeightOffset; std::uint8_t Pad104[0xa4]; std::uint32_t Type;
};
static_assert(offsetof(TerrainNode, Next) == 8 && offsetof(TerrainNode, Value) == 0x18);
static_assert(offsetof(TerrainQuery, Head) == 0x180 && offsetof(TerrainQuery, Count) == 0x1a0);
static_assert(offsetof(TerrainQuery, Index) == 0x1a8 && offsetof(TerrainQuery, Current) == 0x1b0 && offsetof(TerrainQuery, DefaultHeight) == 0x200);
static_assert(offsetof(TerrainShape, HeightOffset) == 0x100 && offsetof(TerrainShape, Type) == 0x1a8);
static_assert(offsetof(TerrainShape, ListValue) == 0x10);

// alCamera projection fields after its world transform (evidence 140140fa0).
struct Camera {
    float Matrix[3][4]; float Near; std::uint8_t Pad34[0x10];
    std::int32_t Projection; float Fov; float Aspect; float Left; float Right; float Bottom; float Top;
};
static_assert(offsetof(Camera, Matrix) == 0 && offsetof(Camera, Near) == 0x30);
static_assert(offsetof(Camera, Projection) == 0x44 && offsetof(Camera, Fov) == 0x48 && offsetof(Camera, Aspect) == 0x4c);
static_assert(offsetof(Camera, Left) == 0x50 && offsetof(Camera, Right) == 0x54 && offsetof(Camera, Bottom) == 0x58 && offsetof(Camera, Top) == 0x5c);
float Negate(float value) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value) ^ 0x80000000u); }

// alAssetManager RTTI at 140819530; nested DynamicVectorClass vtables were
// identified with rtti.py (renderable/anim/emitter/string respectively).
struct AssetVector { void* Vtable; void* Data; std::uint64_t CountCapacity; };
struct AssetManager {
    void* Vtable; AssetVector Renderables; AssetVector Animations; AssetVector Emitters;
    std::uint8_t Flag; std::uint8_t Pad51[3]; float MaxLoad;
    game_stl::List Assets; Vector<void*> Buckets; std::uint64_t Mask; std::uint64_t BucketCount;
    std::uint64_t Unknown90; std::uint64_t Unknown98; std::uint64_t UnknownA0;
    char Path[0x104]; std::uint8_t Enabled; std::uint8_t Pad1AD[3]; AssetVector Names;
};
static_assert(sizeof(AssetVector) == 0x18);
static_assert(offsetof(AssetVector, Data) == 8 && offsetof(AssetVector, CountCapacity) == 0x10);
static_assert(offsetof(AssetManager, Vtable) == 0 && offsetof(AssetManager, Renderables) == 8 && offsetof(AssetManager, Animations) == 0x20 && offsetof(AssetManager, Emitters) == 0x38);
static_assert(offsetof(AssetManager, Flag) == 0x50 && offsetof(AssetManager, MaxLoad) == 0x54 && offsetof(AssetManager, Assets) == 0x58 && offsetof(AssetManager, Buckets) == 0x68);
static_assert(offsetof(AssetManager, Mask) == 0x80 && offsetof(AssetManager, BucketCount) == 0x88);
static_assert(offsetof(AssetManager, Unknown90) == 0x90 && offsetof(AssetManager, Unknown98) == 0x98 && offsetof(AssetManager, UnknownA0) == 0xa0);
static_assert(offsetof(AssetManager, Path) == 0xa8 && offsetof(AssetManager, Enabled) == 0x1ac && offsetof(AssetManager, Names) == 0x1b0);
static_assert(sizeof(AssetManager) == 0x1c8);
} // namespace

namespace leaf {
std::uint32_t Select_Story_Goal_KU(const char* name, std::int32_t category) {
    auto& ui=engine::ui::Story_Summary();
    const auto& goals=ui.Goals->Records;
    std::uint32_t visible=0;
    std::uint32_t selected=0xffffffffu;
    for(int i=0;i<goals.Count;++i) {
        const auto& goal=goals.Data[i];
        if((goal.Flags[0]!=0)==(ui.Active_Filter!=0))continue;
        if(name && goal.ID==category && goal.Text.Size==std::strlen(name) &&
           !std::memcmp(goal.Text.c_str(),name,goal.Text.Size)) {
            auto control=Inline_Name("IDC_GOAL_LIST",13);
            ui.Selected=visible;
            engine::ui::Select_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),ui.Dialog,Text(&control),visible);
            return i;
        }
        if(visible==static_cast<std::uint32_t>(ui.Selected))selected=i;
        ++visible;
    }
    return selected;
}
REIMPL_REPLACE(0x140109d30, leaf::Select_Story_Goal_KU);

void Sum_Story_Statistics_KU() {
    auto* stats = reimpl::at<Vector<StoryStats>>(0x140a62538);
    const auto count = static_cast<std::int32_t>(stats->Last - stats->First);
    if (*reimpl::at<std::int32_t>(0x140a62360) != 1) return;
    auto* totals = reimpl::at<Totals>(0x140a623c4);
    totals->First = 0; totals->Second = 0; totals->Third = 0;
    // paddd accumulations wrap modulo 2^32, so regrouping the eight lanes is exact.
    std::uint32_t first = 0, second = 0, third = 0;
    std::int32_t i = 0;
    if (count >= 8) {
        const auto limit = count - count % 8;
        for (; i < limit; i += 8) {
            for (std::int32_t lane = 0; lane != 8; ++lane) {
                first += stats->First[i + lane].First;
                second += stats->First[i + lane].Second;
                third += stats->First[i + lane].Third;
            }
        }
        totals->First = first; totals->Third = third; totals->Second = second;
    }
    for (; i < count; ++i) {
        first += stats->First[i].First; totals->First = first;
        third += stats->First[i].Third; totals->Third = third;
        second += stats->First[i].Second; totals->Second = second;
    }
}
REIMPL_REPLACE(0x14010bd40, leaf::Sum_Story_Statistics_KU);

void Rehash_String_Table_KU(void* self, std::uint64_t requested) {
    auto* table = static_cast<HashTable<String>*>(self);
    auto* head = table->Head;
    const auto count = Bucket_Count(requested);
    Assign_Qword_Storage_KO(&table->Buckets, count * 2, reinterpret_cast<std::uintptr_t>(head));
    table->Mask = count - 1;
    table->Count = count;
    auto* node = table->Head->Next;
    while (node != head) {
        auto* next = node->Next;
        const auto hash = Name_Hash_Schrage(reinterpret_cast<std::uintptr_t>(table), Text(&node->Value));
        auto* bucket = reinterpret_cast<Bucket<String>*>(table->Buckets.First) + (static_cast<std::uint64_t>(hash) & table->Mask);
        auto* first = bucket->First;
        if (first == head) {
            bucket->First = node; bucket->Last = node;
        } else {
            auto* position = bucket->Last;
            if ((String_Less_IY(&node->Value, &position->Value) & 0xff) == 0) {
                position = position->Next;
                if (position != node) Splice(node, next, position);
                bucket->Last = node;
            } else {
                bool inserted = false;
                if (first != position) {
                    const auto length = node->Value.Size;
                    do {
                        position = position->Prev;
                        const auto other_length = position->Value.Size;
                        const auto n = other_length < length ? other_length : length;
                        const auto compare = std::memcmp(node->Value.c_str(), position->Value.c_str(), static_cast<std::size_t>(n));
                        if (compare > 0 || (compare == 0 && length >= other_length)) {
                            Splice(node, next, position->Next);
                            inserted = true;
                            break;
                        }
                    } while (first != position);
                }
                if (!inserted) {
                    Splice(node, next, position);
                    bucket->First = node;
                }
            }
        }
        node = next;
    }
}
REIMPL_REPLACE(0x14011fa50, leaf::Rehash_String_Table_KU);



void Build_Texture_Transform_KU(void* self) {
 engine::graphics::Build_Terrain_Material_Matrix(self);
}
REIMPL_REPLACE(0x140134e80, leaf::Build_Texture_Transform_KU);

float Query_Terrain_Height_KU(void* self, const float* position) {
    auto* terrain = static_cast<TerrainQuery*>(self);
    const auto count = terrain->Count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto next_index = static_cast<std::int32_t>(static_cast<std::uint32_t>(terrain->Index) + 1);
        if (i == next_index) {
            terrain->Index = next_index;
            terrain->Current = terrain->Current->Next;
        } else if (i != terrain->Index) {
            auto* node = terrain->Head;
            terrain->Current = node; terrain->Index = 0;
            for (std::int32_t n = 0; n < i;) {
                node = node->Next;
                terrain->Current = node; terrain->Index = ++n;
            }
        }
        auto* value = terrain->Current->Value;
        // The list stores the +0x10 subobject, rather than the complete shape.
        auto* shape = value ? reinterpret_cast<TerrainShape*>(reinterpret_cast<std::uintptr_t>(value) - offsetof(TerrainShape, ListValue)) : nullptr;
        if (tiny::Get_Dword_Field<0x1a8>(shape) == 2) {
            float copy[3] = {position[0], position[1], position[2]};
            if (Query_Vertical_Segment_KO(shape, copy) != 0) {
                return Terrain_Bilinear_Height_CE(self, position[0], position[1]) + shape->HeightOffset;
            }
        }
    }
    return terrain->DefaultHeight;
}
REIMPL_REPLACE(0x140136660, leaf::Query_Terrain_Height_KU);

bool Camera_Pixel_Ray_KU(void* self, std::int32_t x, std::int32_t y, float* origin, float* direction) {
    auto* camera = static_cast<Camera*>(self);
    std::int32_t width, height;
    leaf::Get_Render_Dimensions_LL(reinterpret_cast<std::uint32_t*>(&width),reinterpret_cast<std::uint32_t*>(&height),nullptr);
    float left = -1.0f, right = 1.0f, bottom = -1.0f, top = 1.0f;
    const auto projection = camera->Projection;
    const auto screen_width = static_cast<float>(width);
    const auto screen_height = static_cast<float>(height);
    const auto screen_x = static_cast<float>(x) - screen_width * 0.5f;
    const auto screen_y = screen_height * 0.5f - static_cast<float>(y);
    if (projection == 0) {
        right = std::tan(camera->Fov * 0.5f);
        top = right / camera->Aspect;
        left = Negate(right); bottom = Negate(top);
    } else if (projection == 1) {
        left = camera->Left; right = camera->Right; bottom = camera->Bottom; top = camera->Top;
    }
    float view_x = (screen_x / screen_width + 0.5f) * (right - left) + left;
    float view_y = (screen_y / screen_height + 0.5f) * (top - bottom) + bottom;
    const auto near_distance = camera->Near;
    if (projection == 0) { view_x *= near_distance; view_y *= near_distance; }
    const auto view_z = Negate(near_distance);
    const auto& m = camera->Matrix;
    float dx = (view_y * m[0][1] + view_x * m[0][0]) + m[0][2] * view_z;
    float ox = m[0][3] + dx;
    float oy = (view_y * m[1][1] + view_x * m[1][0]) + (view_z * m[1][2] + m[1][3]);
    float oz = (view_y * m[2][1] + view_x * m[2][0]) + (view_z * m[2][2] + m[2][3]);
    float dy, dz;
    if (projection == 0) {
        dy = oy - m[1][3]; dz = oz - m[2][3];
        const auto length = std::sqrt((dy * dy + dx * dx) + dz * dz);
        if (length > 0.0f) {
            const auto inverse = 1.0f / length;
            dy *= inverse; dx = inverse * dx; dz *= inverse;
        }
        ox = m[0][3]; oy = m[1][3]; oz = m[2][3];
    } else {
        dx = Negate(m[0][2]); dy = Negate(m[1][2]); dz = Negate(m[2][2]);
    }
    if (origin) { origin[0] = ox; origin[1] = oy; origin[2] = oz; }
    if (direction) { direction[0] = dx; direction[1] = dy; direction[2] = dz; }
    return true;
}
REIMPL_REPLACE(0x140140fa0, leaf::Camera_Pixel_Ray_KU);

} // namespace leaf
