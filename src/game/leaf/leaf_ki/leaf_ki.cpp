#include "game/ui/gameplay_options.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/net/broadcaster.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/foundation/trade_route_database.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/console/storage.hpp"
#include "game/foundation/random_state.hpp"
// Original names unknown except the RTTI classes documented below.
#include "game/foundation/byte_compare.hpp"
#include "leaf_api_ki.hpp"
#include "core/hook.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstring>
#include <immintrin.h>

namespace {
using TreeNode = statics::TreeNodeLayout;
static_assert(offsetof(TreeNode, Left) == 0);
static_assert(offsetof(TreeNode, Parent) == 8);
static_assert(offsetof(TreeNode, Right) == 0x10);
static_assert(offsetof(TreeNode, Color) == 0x18);
static_assert(offsetof(TreeNode, IsNil) == 0x19);
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(Tree, Head) == 0);
static_assert(offsetof(Tree, Size) == 8);

TreeNode* New_Tree_Head(std::uint64_t bytes) {
    auto* head = static_cast<TreeNode*>(game_stl::Game_New(bytes));
    head->Left = head;
    head->Parent = head;
    head->Right = head;
    head->Color = 1;
    head->IsNil = 1;
    return head;
}
void Reset_Head(TreeNode* head) {
    head->Parent = head;
    head->Left = head;
    head->Right = head;
}
void Clear_Trivial_Tree(Tree* tree) {
    auto* head = tree->Head;
    auto* node = head->Parent;
    while (node->IsNil == 0) {
        statics::Erase_Tree_Trivial<0x30>(tree, tree, node->Right);
        auto* removed = node;
        node = node->Left;
        game_stl::Game_Delete(removed, 0x30);
    }
    Reset_Head(head);
    tree->Size = 0;
}
// Static owner: flag +0, string +8, trivial map +0x30, optional string map +0x40.
struct StringMapOwner {
    std::uint8_t Enabled;
    std::uint8_t Pad01[7];
    game_stl::String Text;
    std::uint8_t Pad28[8];
    Tree Plain;
    Tree Strings;
};
static_assert(offsetof(StringMapOwner, Enabled) == 0);
static_assert(offsetof(StringMapOwner, Text) == 8);
static_assert(offsetof(StringMapOwner, Plain) == 0x30);
static_assert(offsetof(StringMapOwner, Strings) == 0x40);
void Clear_Text(std::uint8_t& enabled, game_stl::String& text) {
    char* buffer = text.Capacity >= 16 ? text.Pointer : text.Buffer;
    enabled = 0;
    text.Size = 0;
    *buffer = 0;
}
std::int32_t Init_String_Map(std::uintptr_t global, std::uintptr_t destructor) {
    auto* owner = reimpl::at<StringMapOwner>(global);
    owner->Plain.Head = New_Tree_Head(0x30);
    Clear_Text(owner->Enabled, owner->Text);
    Clear_Trivial_Tree(&owner->Plain);
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}
struct StringMapPairOwner {
    std::uint8_t Enabled;
    std::uint8_t Pad01[7];
    game_stl::String Text;
    Tree Plain;
    Tree Strings;
};
static_assert(offsetof(StringMapPairOwner, Enabled) == 0);
static_assert(offsetof(StringMapPairOwner, Text) == 8);
static_assert(offsetof(StringMapPairOwner, Plain) == 0x28);
static_assert(offsetof(StringMapPairOwner, Strings) == 0x38);
std::int32_t Init_String_Map_Pair(std::uintptr_t global, std::uintptr_t destructor) {
    auto* owner = reimpl::at<StringMapPairOwner>(global);
    owner->Plain.Head = New_Tree_Head(0x30);
    owner->Strings.Head = nullptr;
    owner->Strings.Size = 0;
    owner->Strings.Head = New_Tree_Head(0x50);
    Clear_Text(owner->Enabled, owner->Text);
    auto* head = owner->Strings.Head;
    statics::Erase_Tree<0x14001ec10, 0x20, 0x50>(&owner->Strings, &owner->Strings, head->Parent);
    Reset_Head(head);
    owner->Strings.Size = 0;
    Clear_Trivial_Tree(&owner->Plain);
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(destructor));
}
struct FontValue {
    std::uint64_t Key;
    game_stl::String Text;
    std::uint8_t Pad28[0x10];
};
static_assert(offsetof(FontValue, Text) == 8);
static_assert(sizeof(FontValue) == 0x38);
struct FontNode {
    FontNode* Next;
    FontNode* Previous;
    FontValue Value;
};
static_assert(offsetof(FontNode, Next) == 0);
static_assert(offsetof(FontNode, Previous) == 8);
static_assert(offsetof(FontNode, Value) == 0x10);
static_assert(sizeof(FontNode) == 0x48);
struct FontRegistry {
    std::uint8_t Enabled;
    std::uint8_t Pad01[7];
    FontNode* Head;
    std::uint64_t Size;
    Tree Lookup;
};
static_assert(offsetof(FontRegistry, Enabled) == 0);
static_assert(offsetof(FontRegistry, Head) == 8);
static_assert(offsetof(FontRegistry, Size) == 0x10);
static_assert(offsetof(FontRegistry, Lookup) == 0x18);

// ScheduledEventQueueClass (RTTI 0x14085c090), based on the initializer's stores.
// The four dynamic vectors use RTTI 0x140805d78; the final one 0x140800000.
struct VectorLayout {
    void* VTable;
    void* Data;
    std::uint32_t Count;
    std::uint32_t Flags;
};
static_assert(offsetof(VectorLayout, Data) == 8);
static_assert(offsetof(VectorLayout, Count) == 0x10);
static_assert(offsetof(VectorLayout, Flags) == 0x14);
static_assert(sizeof(VectorLayout) == 0x18);
struct ScheduledQueue {
    std::uint8_t Base[0x28];
    void* Pending;
    void* Current;
    std::uint32_t State;
    std::uint8_t Pad3c[4];
    std::uint64_t Counters[2];
    std::uint32_t Counter;
    std::uint8_t Pad54[4];
    VectorLayout Queues[4];
    std::uint32_t Status;
    std::uint16_t StatusWord;
    std::uint8_t StatusByte;
    std::uint8_t Padbf;
    game_stl::String Names[3];
    std::uint8_t Pad120[8];
    game_stl::String Name;
    std::uint32_t Mode;
    std::uint8_t Flag;
    std::uint8_t Pad14d[3];
    VectorLayout Players;
    std::uint8_t PlayersFlag;
};
static_assert(offsetof(ScheduledQueue, Base) == 0);
static_assert(offsetof(ScheduledQueue, Pending) == 0x28);
static_assert(offsetof(ScheduledQueue, Current) == 0x30);
static_assert(offsetof(ScheduledQueue, State) == 0x38);
static_assert(offsetof(ScheduledQueue, Counters) == 0x40);
static_assert(offsetof(ScheduledQueue, Counter) == 0x50);
static_assert(offsetof(ScheduledQueue, Queues) == 0x58);
static_assert(offsetof(ScheduledQueue, Status) == 0xb8);
static_assert(offsetof(ScheduledQueue, StatusWord) == 0xbc);
static_assert(offsetof(ScheduledQueue, StatusByte) == 0xbe);
static_assert(offsetof(ScheduledQueue, Names) == 0xc0);
static_assert(offsetof(ScheduledQueue, Name) == 0x128);
static_assert(offsetof(ScheduledQueue, Mode) == 0x148);
static_assert(offsetof(ScheduledQueue, Flag) == 0x14c);
static_assert(offsetof(ScheduledQueue, Players) == 0x150);
static_assert(offsetof(ScheduledQueue, PlayersFlag) == 0x168);

struct PointerArray {
    std::uint8_t Pad00[0x48];
    void** Data;
    std::int32_t Count;
};
static_assert(offsetof(PointerArray, Data) == 0x48);
static_assert(offsetof(PointerArray, Count) == 0x50);
struct StringTreeNode {
    TreeNode Links;
    game_stl::String Key;
};
static_assert(offsetof(StringTreeNode, Key) == 0x20);
struct TreeSearchResult {
    TreeNode* Parent;
    std::uint32_t GoLeft;
    std::uint8_t Pad0c[4];
    TreeNode* Bound;
};
static_assert(offsetof(TreeSearchResult, Parent) == 0);
static_assert(offsetof(TreeSearchResult, GoLeft) == 8);
static_assert(offsetof(TreeSearchResult, Bound) == 0x10);
struct KeyPair {
    std::int32_t First;
    std::int32_t Second;
    std::uint8_t Pad08[8];
};
static_assert(offsetof(KeyPair, First) == 0);
static_assert(offsetof(KeyPair, Second) == 4);
static_assert(sizeof(KeyPair) == 0x10);
struct FlaggedRecord {
    std::uint8_t Pad00[0xc3];
    std::uint8_t FirstFlag;
    std::uint8_t SecondFlag;
    std::uint8_t Padc5[0x7b];
    game_stl::Vector<KeyPair> Pairs;
    std::uint8_t Pad158[0x80];
};
static_assert(offsetof(FlaggedRecord, FirstFlag) == 0xc3);
static_assert(offsetof(FlaggedRecord, SecondFlag) == 0xc4);
static_assert(offsetof(FlaggedRecord, Pairs) == 0x140);
static_assert(sizeof(FlaggedRecord) == 0x1d8);
struct RecordOwner {
    std::uint8_t Pad00[0x2d0];
    game_stl::Vector<FlaggedRecord> Records;
    std::uint8_t Pad2e8[0x58];
    std::int32_t Selected;
    std::uint8_t Locked;
};
static_assert(offsetof(RecordOwner, Records) == 0x2d0);
static_assert(offsetof(RecordOwner, Selected) == 0x340);
static_assert(offsetof(RecordOwner, Locked) == 0x344);
struct PairOwner {
    std::uint8_t Pad00[0x140];
    game_stl::Vector<KeyPair> Pairs;
};
static_assert(offsetof(PairOwner, Pairs) == 0x140);
// Original class name unknown. Embedded DynamicVectorClass<std::wstring>
// at +0x68 is confirmed by RTTI 0x1407ff8e0; ctor callers allocate 0xd0 bytes.
struct TimedRecord {
    std::uint16_t State;
    std::uint8_t Pad02[6];
    std::uint64_t Handle;
    std::uint8_t Flag;
    std::uint8_t Pad11[7];
    game_stl::Vector<game_stl::WString> Texts;
    game_stl::Vector<void*> Pointers;
    game_stl::WString Name;
    statics::VectorClassLayout WideStrings;
    std::uint32_t Count;
    std::uint8_t Enabled;
    std::uint8_t Pad85[7];
    std::int32_t StartTicks;
    std::uint32_t Elapsed;
    std::int32_t First;
    std::int32_t Second;
    std::uint8_t Pad9c[4];
    game_stl::Vector<void*> ExtraPointers;
    std::uint8_t Padb8[8];
    std::uint64_t Token;
    std::uint8_t EndFlag;
};
static_assert(offsetof(TimedRecord, State) == 0);
static_assert(offsetof(TimedRecord, Handle) == 8);
static_assert(offsetof(TimedRecord, Flag) == 0x10);
static_assert(offsetof(TimedRecord, Texts) == 0x18);
static_assert(offsetof(TimedRecord, Pointers) == 0x30);
static_assert(offsetof(TimedRecord, Name) == 0x48);
static_assert(offsetof(TimedRecord, WideStrings) == 0x68);
static_assert(offsetof(TimedRecord, Count) == 0x80);
static_assert(offsetof(TimedRecord, Enabled) == 0x84);
static_assert(offsetof(TimedRecord, StartTicks) == 0x8c);
static_assert(offsetof(TimedRecord, Elapsed) == 0x90);
static_assert(offsetof(TimedRecord, First) == 0x94);
static_assert(offsetof(TimedRecord, Second) == 0x98);
static_assert(offsetof(TimedRecord, ExtraPointers) == 0xa0);
static_assert(offsetof(TimedRecord, Token) == 0xc0);
static_assert(offsetof(TimedRecord, EndFlag) == 0xc8);

float Slider_Value(const char* text, float end, std::int32_t steps) {
    const std::string key(text);
    const auto value = leaf::Find_Float_Field_By_Id_And_Key(engine::ui::Primary_GUI_Field<void,0>(),
        engine::ui::Gameplay_Options().Id, &key);
    return leaf::Quantized_Interp_Step_KI(value, 0.0f, end, steps);
}
} // namespace

namespace leaf {
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.

std::int32_t Initialize_Scheduled_Event_Queue_KI() {
    events::Scheduled_Storage();
    return 0;
}
REIMPL_REPLACE(0x140017260, leaf::Initialize_Scheduled_Event_Queue_KI);

std::int32_t Initialize_String_Map_B_KI() { engine::graphics::Terrain_Decal_Database();return 0; }
REIMPL_REPLACE(0x140018dd0, leaf::Initialize_String_Map_B_KI);
std::int32_t Initialize_String_Map_Pair_A_KI() { engine::resources::Trade_Routes();return 0; }
REIMPL_REPLACE(0x140018ea0, leaf::Initialize_String_Map_Pair_A_KI);
std::int32_t Initialize_String_Map_Pair_B_KI() { engine::resources::Hardpoints();return 0; }
REIMPL_REPLACE(0x140018fd0, leaf::Initialize_String_Map_Pair_B_KI);

std::int32_t Initialize_String_Map_Pair_C_KI() {(void)engine::resources::Campaigns();return 0;}
REIMPL_REPLACE(0x1400191b0, leaf::Initialize_String_Map_Pair_C_KI);
std::int32_t Initialize_String_Map_C_KI() {(void)engine::text::Text_Crawl_Database();return 0;}
REIMPL_REPLACE(0x140019640, leaf::Initialize_String_Map_C_KI);

void* Random_Nonmatching_Pointer_KI(void* self, void* excluded, std::uint8_t mode) {
    auto* array = static_cast<PointerArray*>(self);
    const auto count = array->Count;
    if (count == 0 || (count == 1 && array->Data[0] == excluded)) return nullptr;
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1);
    std::int32_t misses = 0;
    for (;;) {
        const auto index = foundation::random_integer((mode == 1 ? engine::simulation::Random_State_Field<std::uint32_t>() : foundation::Free_Random_State_Field<std::uint32_t>()), 0, last);
        void* value = array->Data[index];
        if (value == excluded) {
            if (++misses > 50) return nullptr;
        } else if (value != nullptr) return value;
    }
}
REIMPL_REPLACE(0x140038680, leaf::Random_Nonmatching_Pointer_KI);

void* Clear_Global_Identity_Map_KI() {
    auto* map = story::Field<foundation::IdentityMap>();
    story::Operation operation(map);
    // The original leaves no meaningful RAX on the empty-map path.
    if (map->count == 0) return nullptr; // no meaningful result on this path
    const auto threshold = map->bucket_count >> 3;
    if (threshold > map->count) return Erase_Identity_Range_Node38_KI(map, map->sentinel->next, map->sentinel);
    auto* sentinel = map->sentinel;
    sentinel->previous->next = nullptr;
    auto* node = sentinel->next;
    while (node != nullptr) {
        auto* next = node->next;
        game_stl::Game_Delete(node, 0x38);
        node = next;
    }
    map->sentinel->next = map->sentinel;
    map->sentinel->previous = map->sentinel;
    const auto begin = reinterpret_cast<std::uintptr_t>(map->buckets);
    const auto end = reinterpret_cast<std::uintptr_t>(map->buckets_end);
    map->count = 0;
    const auto slots = begin > end ? 0 : (end - begin + 7) >> 3;
    auto* result = map->sentinel;
    auto** buckets = reinterpret_cast<foundation::IdentityNode**>(map->buckets);
    for (std::uint64_t i = 0; i < slots; ++i) buckets[i] = result;
    return result;
}
REIMPL_REPLACE(0x140069890, leaf::Clear_Global_Identity_Map_KI);

void* String_Tree_Lower_Bound_KI(void* self, void* out, const void* key_void) {
    auto* tree = static_cast<Tree*>(self);
    auto* result = static_cast<TreeSearchResult*>(out);
    auto* key = static_cast<const game_stl::String*>(key_void);
    auto* node = tree->Head->Parent;
    result->GoLeft = 0;
    result->Bound = tree->Head;
    result->Parent = node;
    if (node->IsNil == 0) {
        const auto size = key->Size;
        const auto capacity = key->Capacity;
        do {
            result->Parent = node;
            const char* data = capacity >= 16 ? key->Pointer : key->Buffer;
            const auto& node_key = reinterpret_cast<StringTreeNode*>(node)->Key;
            const auto node_size = node_key.Size;
            const auto common = size < node_size ? size : node_size;
            const auto comparison = foundation::Compare_Byte_Spans( node_key.c_str(), data, common);
            if (comparison < 0 || (comparison == 0 && node_size < size)) {
                node = node->Right;
                result->GoLeft = 0;
            } else {
                result->Bound = node;
                node = node->Left;
                result->GoLeft = 1;
            }
        } while (node->IsNil == 0);
    }
    return out;
}
REIMPL_REPLACE(0x14006ae20, leaf::String_Tree_Lower_Bound_KI);

void Select_Last_Flagged_Record_KI(void* self, std::int32_t index) {
    auto* owner = static_cast<RecordOwner*>(self);
    if (owner->Locked != 0) return;
    owner->Selected = -1;
    if (index == -1) return;
    auto* record = owner->Records.First;
    auto count = owner->Records.Last - record;
    FlaggedRecord* first = nullptr;
    FlaggedRecord* second = nullptr;
    if (count == 0) return;
    do {
        if (record->SecondFlag != 0) second = record;
        if (record->FirstFlag != 0) first = record;
        ++record;
    } while (--count != 0);
    if (first == nullptr || second == nullptr) return;
    if (static_cast<std::int32_t>(second->Pairs.Last - second->Pairs.First) <= index) return;
    const auto& pair = second->Pairs.First[static_cast<std::int64_t>(index)];
    owner->Selected = Find_Active_Record_Index_KI(&engine::saves::Metadata(), pair.First, pair.Second);
}
REIMPL_REPLACE(0x140076f90, leaf::Select_Last_Flagged_Record_KI);

void* Construct_Timed_Record_KI(void* self, std::int32_t first, std::int32_t second) {
    return engine::console::Construct(self,first,second);
}
// Registration is owned by game/console/storage.cpp.

void Reset_Timed_Record_KI(void* self) {
    engine::console::Destroy_Storage(self);
}
// Registration is owned by game/console/storage.cpp.

std::int32_t Read_Game_Speed_Slider_KI() {
    return _mm_cvttss_si32(_mm_set_ss(Slider_Value("IDC_GAME_SPEED_SLIDER", 4.0f, 5))); // 0x1408007e0 = 4
}
REIMPL_REPLACE(0x1400a23a0, leaf::Read_Game_Speed_Slider_KI);
std::int32_t Read_Strategic_Speed_Slider_KI() {
    return _mm_cvttss_si32(_mm_set_ss(Slider_Value("IDC_STRATEGIC_GAME_SPEED_SLIDER", 4.0f, 5)));
}
REIMPL_REPLACE(0x1400a2480, leaf::Read_Strategic_Speed_Slider_KI);
float Read_Scroll_Speed_Slider_KI() {
    return Slider_Value("IDC_SCROLL_SPEED_SLIDER", 3.0f, 10); // 0x1408007d8 = 3
}
REIMPL_REPLACE(0x1400a2570, leaf::Read_Scroll_Speed_Slider_KI);

void Select_Record_From_Text_KI(void* self, void* text_void, std::uintptr_t, std::uintptr_t fourth) {
    if (*reimpl::at<std::uint8_t>(0x140a61f29) != 0) return;
    *reimpl::at<std::int32_t>(0x140a11758) = -1;
    auto* text = static_cast<game_stl::WString*>(text_void);
    if (text->Size < 2) return;
    std::int32_t index = -1;
    // 140058a10 is a wide scanner. Original format8152e8 is UTF16 "%2X".
    const wchar_t* buffer = text->Capacity >= 8 ? text->Pointer : text->Buffer;
    Scan_Wide_Common_Options_KI(buffer, L"%2X", &index, fourth);
    if (((static_cast<std::uint32_t>(index) + 1) & 0xfffffeffu) == 0) return;
    if (Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0)) == nullptr) return;
    auto* owner = static_cast<PairOwner*>(self);
    if (static_cast<std::int32_t>(owner->Pairs.Last - owner->Pairs.First) <= index) return;
    const auto& pair = owner->Pairs.First[static_cast<std::int64_t>(index)];
    *reimpl::at<std::int32_t>(0x140a11758) = Find_Active_Record_Index_KI(&engine::saves::Metadata(), pair.First, pair.Second);
}
REIMPL_REPLACE(0x1400ba320, leaf::Select_Record_From_Text_KI);

std::uint32_t Sort_Three_Name_Pointers_KI(void** first, void** middle, void** last) {
    void* a = *first;
    void* b = *middle;
    std::uint64_t context; // Comparator overwrites RCX before reading it.
    auto result = Name_298_Less_KI(&context, b, a);
    if ((result & 0xff) != 0) {
        *middle = a;
        *first = b;
        b = *middle;
    }
    a = *last;
    result = Name_298_Less_KI(&context, a, b);
    if ((result & 0xff) != 0) {
        *last = b;
        *middle = a;
        b = *first;
        result = Name_298_Less_KI(&context, a, b);
        if ((result & 0xff) != 0) { *middle = b; *first = a; }
    }
    return result;
}
REIMPL_REPLACE(0x1400da8f0, leaf::Sort_Three_Name_Pointers_KI);
} // namespace leaf
