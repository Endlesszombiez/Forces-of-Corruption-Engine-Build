#include "gui_manager_runtime.hpp"
#include <cstdlib>
#include "gui_manager.hpp"
#include "game/text/font_manager.hpp"
#include "game/text/text_record.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/render_thread.hpp"
#include <stdexcept>
#include <type_traits>
#include "game/foundation/hash_map_layout.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <exception>
namespace engine::ui
{
namespace
{
void Require()
{
    if (graphics::Render_Thread_Id() != 0 && !graphics::Is_Render_Thread())
        throw std::logic_error("GUI manager lifetime requires renderer thread");
    graphics::Require_Draw_Queue_Mutation();
    text::Require_Text_Record_Observer_Mutation();
}
void Empty(game_stl::String &s)
{
    s = {};
    s.Capacity = 15;
}
void Empty(game_stl::WString &s)
{
    s = {};
    s.Capacity = 7;
}
void Default(Dialog_Style &s)
{
    s = {};
    Empty(s.Name);
    std::fill_n(s.Foreground, 4, 1.f);
    std::fill_n(s.Background, 4, 1.f);
    s.Scale = 1;
}
void Clear_Style_Name(Dialog_Style &s) { game_stl::Tidy(&s.Name); }
void Release(Dialog_Style &s)
{
    if (s.Font)
        text::Release_Font(text::Font_Manager(), s.Font);
}
void Destroy_Value(Dialog_Id_Styles *n)
{
    for (auto &s : n->Records)
        Clear_Style_Name(s);
}
void Destroy_Value(Dialog_Name_Style *n)
{
    Clear_Style_Name(n->Value);
    game_stl::Tidy(&n->Node.Key);
}
void Destroy_Value(GUI_Name_Value *n)
{
    game_stl::Tidy(&n->Value);
    game_stl::Tidy(&n->Node.Key);
}
template <class Map, class Node> void Init_Map(Map &m, std::size_t bytes)
{
    auto *h = static_cast<Node *>(game_stl::Game_New(bytes));
    std::memset(h, 0, bytes);
    auto *links = reinterpret_cast<game_stl::ListNode *>(h);
    links->Next = links->Prev = links;
    m.Head = reinterpret_cast<decltype(m.Head)>(h);
    m.MaximumLoad = 1;
    m.Mask = 7;
    m.BucketCount = 8;
    using Bucket = std::remove_pointer_t<decltype(m.Buckets)>;
    auto *b = static_cast<Bucket *>(game_stl::Game_New(8 * sizeof(Bucket)));
    for (unsigned i = 0; i < 8; ++i)
        b[i] = {m.Head, m.Head};
    m.Buckets = b;
    m.End = m.Capacity = b + 8;
}
template <class Node, class Map> void Clear_Map(Map &m)
{
    auto *head = reinterpret_cast<game_stl::ListNode *>(m.Head);
    if (!head)
        return;
    for (auto *p = head->Next; p != head;)
    {
        auto *next = p->Next;
        Destroy_Value(reinterpret_cast<Node *>(p));
        game_stl::Game_Delete(p, sizeof(Node));
        p = next;
    }
    head->Next = head->Prev = head;
    m.Count = 0;
    for (auto *b = m.Buckets; b != m.End; ++b)
        *b = {m.Head, m.Head};
}
template <class Node, class Map> void Destroy_Map(Map &m)
{
    Clear_Map<Node>(m);
    if (m.Buckets)
        game_stl::Deallocate_Bytes(m.Buckets, static_cast<std::size_t>(m.Capacity - m.Buckets) *
                                                  sizeof(*m.Buckets));
    if (m.Head)
        game_stl::Game_Delete(m.Head, sizeof(Node));
    m = {};
}
void Init_List(game_stl::List &list)
{
    auto *h = static_cast<game_stl::ListNode *>(game_stl::Game_New(0x18));
    h->Next = h->Prev = h;
    list.Head = h;
    list.Size = 0;
}
void Free_Lists(GUI_Manager &m)
{
    for (auto *l : {&m.Dialogs, &m.Templates})
    {
        if (l->Head)
            game_stl::Game_Delete(l->Head, 0x18);
        *l = {};
    }
}
// Remove the owning link before user notification. Continue cleanup after a
// throwing callback, then report its exception with all owned dialogs drained.
void Drain(game_stl::List &list, bool notify, std::exception_ptr &failure)
{
    if (!list.Head)
        return;
    struct Node
    {
        Node *Next;
        Node *Previous;
        Dialog *Value;
    };
    auto *head = reinterpret_cast<Node *>(list.Head);
    while (head->Next != head)
    {
        auto *n = head->Next;
        auto *d = n->Value;
        head->Next = n->Next;
        n->Next->Previous = head;
        --list.Size;
        game_stl::Game_Delete(n, sizeof(Node));
        try
        {
            if (notify)
                Delete_Dialog_And_Notify(d);
            else
                Delete_Dialog(d);
        }
        catch (...)
        {
            if (!failure)
                failure = std::current_exception();
        }
    }
    list.Size = 0;
}
} // namespace
void Clear_GUI_Id_Styles(void *raw)
{
    Clear_Map<Dialog_Id_Styles>(*static_cast<Dialog_Id_Map_View *>(raw));
}
void Destroy_GUI_Id_Styles(void *raw)
{
    Destroy_Map<Dialog_Id_Styles>(*static_cast<Dialog_Id_Map_View *>(raw));
}
void Destroy_GUI_Name_Styles(void *raw)
{
    Destroy_Map<Dialog_Name_Style>(*static_cast<foundation::String_Hash_View *>(raw));
}
void Destroy_GUI_Name_Values(void *raw)
{
    Destroy_Map<GUI_Name_Value>(*static_cast<foundation::String_Hash_View *>(raw));
}
GUI_Manager::GUI_Manager()
{
    Empty(Source);
    Empty(Defines);
    Empty(TextureFile);
    Empty(WindowName);
    Empty(ControlName);
    Empty(TooltipText);
    for (auto &s : Defaults)
        Default(s);
    try
    {
        Init_List(Templates);
        Init_List(Dialogs);
        Init_Map<Dialog_Id_Map_View, Dialog_Id_Styles>(Ids, sizeof(Dialog_Id_Styles));
        Init_Map<foundation::String_Hash_View, foundation::String_Hash_Node>(
            Names, sizeof(Dialog_Name_Style));
        Init_Map<foundation::String_Hash_View, GUI_Name_Value>(Values, sizeof(GUI_Name_Value));
    }
    catch (...)
    {
        Destroy_GUI_Name_Values(&Values);
        Destroy_GUI_Name_Styles(&Names);
        Destroy_GUI_Id_Styles(&Ids);
        Free_Lists(*this);
        throw;
    }
}
void Clear_Styles(GUI_Manager &m)
{
    // The original retains a fontless default record verbatim.
    for (auto &s : m.Defaults)
        if (s.Font)
        {
            Release(s);
            Clear_Style_Name(s);
            Default(s);
        }
    for (auto *n = m.Names.Head->Next; n != m.Names.Head; n = n->Next)
        Release(reinterpret_cast<Dialog_Name_Style *>(n)->Value);
    Clear_Map<Dialog_Name_Style>(m.Names);
    for (auto *n = m.Ids.Head->Next; n != m.Ids.Head; n = n->Next)
        for (auto &s : n->Records)
            Release(s);
    Clear_GUI_Id_Styles(&m.Ids);
}
void Clear_GUI_Style_Caches(void *raw)
{
    Require();
    auto &m = *static_cast<GUI_Manager *>(raw);
    if (m.Padding01[0])
        throw std::logic_error("GUI manager mutation during close notification");
    Clear_Styles(m);
}
void Reset_GUI_Manager(void *raw)
{
    Require();
    auto &m = *static_cast<GUI_Manager *>(raw);
    if (m.Padding01[0])
        throw std::logic_error("GUI manager mutation during close notification");
    struct Mutation
    {
        std::uint8_t &Busy;
        Mutation(std::uint8_t &b) : Busy(b) { Busy = 1; }
        ~Mutation() { Busy = 0; }
    } mutation(m.Padding01[0]);
    std::exception_ptr failure;
    Drain(m.Templates, false, failure);
    Drain(m.Dialogs, true, failure);
    m.Loaded = 0;
    m.LastUpdate = 0;
    m.Source.Size = m.Defines.Size = 0;
    const_cast<char *>(m.Source.c_str())[0] = const_cast<char *>(m.Defines.c_str())[0] = 0;
    m.SourceTime = m.TextureTime = 0;
    m.Sounds = 0;
    m.TooltipId = -1;
    m.TooltipActive = 0;
    m.TooltipTime = 0;
    Clear_Styles(m);
    if (failure)
        std::rethrow_exception(failure);
}
GUI_Manager::~GUI_Manager() noexcept(false)
{
    std::exception_ptr failure;
    try
    {
        Reset_GUI_Manager(this);
    }
    catch (...)
    {
        failure = std::current_exception();
    }
    game_stl::Tidy(&TooltipText);
    game_stl::Tidy(&ControlName);
    game_stl::Tidy(&WindowName);
    Destroy_GUI_Name_Values(&Values);
    Destroy_GUI_Name_Styles(&Names);
    Destroy_GUI_Id_Styles(&Ids);
    for (auto &s : Defaults)
        Clear_Style_Name(s);
    if (Texture)
    {
        Texture->Release();
        Texture = nullptr;
    }
    Free_Lists(*this);
    game_stl::Tidy(&TextureFile);
    game_stl::Tidy(&Defines);
    game_stl::Tidy(&Source);
    if (failure)
        std::rethrow_exception(failure);
}
void *Construct_GUI_Manager(void *raw)
{
    Require();
    return ::new (raw) GUI_Manager;
}
void Destroy_GUI_Manager(void *raw)
{
    Require();
    auto &m = *static_cast<GUI_Manager *>(raw);
    if (m.Padding01[0])
        throw std::logic_error("GUI manager destruction during close notification");
    m.~GUI_Manager();
}
} // namespace engine::ui
REIMPL_REPLACE(0x1401c0480, engine::ui::Destroy_GUI_Id_Styles);
REIMPL_REPLACE(0x1401c0500, engine::ui::Destroy_GUI_Name_Styles);
REIMPL_REPLACE(0x1401c0560, engine::ui::Destroy_GUI_Name_Values);
REIMPL_REPLACE(0x1401c96c0, engine::ui::Clear_GUI_Id_Styles);

namespace engine::ui {
namespace {
alignas(GUI_Manager) unsigned char primary_storage[sizeof(GUI_Manager)]{};
enum class Primary_Phase {Cold,Constructing,Live,Destroying};
Primary_Phase primary_phase=Primary_Phase::Cold;
std::uint64_t Destroy_Primary_Exit(){Shutdown_Primary_GUI_Manager();return 0;}
}
Help_Update_Callback& Encyclopedia_Help_Callback() noexcept {static Help_Update_Callback callback=nullptr;return callback;}
int Initialize_Primary_GUI_Manager(){
 if(primary_phase==Primary_Phase::Live || primary_phase==Primary_Phase::Destroying)return 0;
 if(primary_phase==Primary_Phase::Constructing)throw std::logic_error("Recursive primary GUI construction");
 (void)text::Font_Manager(); // Font storage must outlive GUI-owned style leases.
 static const bool registered=[] {if(std::atexit(Shutdown_Primary_GUI_Manager))throw std::runtime_error("Primary GUI exit registration failed");return true;}();(void)registered;
 primary_phase=Primary_Phase::Constructing;
 try{Construct_GUI_Manager(primary_storage);}catch(...){primary_phase=Primary_Phase::Cold;throw;}
 primary_phase=Primary_Phase::Live;return 0;
}
void* Primary_GUI_Manager_Pointer(){Initialize_Primary_GUI_Manager();return primary_storage;}
void* Peek_Primary_GUI_Manager() noexcept {return primary_phase==Primary_Phase::Live || primary_phase==Primary_Phase::Destroying?primary_storage:nullptr;}
void Shutdown_Primary_GUI_Manager(){
 if(primary_phase==Primary_Phase::Cold)return;
 if(primary_phase!=Primary_Phase::Live)throw std::logic_error("Primary GUI destruction during mutation");
 Require();
 auto* manager=reinterpret_cast<GUI_Manager*>(primary_storage);
 if(manager->Padding01[0])throw std::logic_error("Primary GUI destruction during close notification");
 primary_phase=Primary_Phase::Destroying;
 try{manager->~GUI_Manager();}catch(...){primary_phase=Primary_Phase::Cold;throw;}
 primary_phase=Primary_Phase::Cold;
}
}
REIMPL_REPLACE(0x140013cc0,engine::ui::Initialize_Primary_GUI_Manager);
REIMPL_REPLACE(0x1407ec0d0,engine::ui::Destroy_Primary_Exit);

namespace engine::ui {
Droid_Log_State& Droid_Log() noexcept {static constinit Droid_Log_State state;return state;}
std::uint32_t* Panel_Offset_Bits() noexcept {static constinit std::uint32_t bits[2]{};return bits;}
Tech_Tree_State& Tech_Tree() noexcept {static constinit Tech_Tree_State state;return state;}
std::uint32_t& Panel_Phase() noexcept {static constinit std::uint32_t phase=0;return phase;}
}

namespace engine::ui {
namespace {
using Tech_Map=foundation::HashMapLayout<game_stl::String,void*>;
static_assert(sizeof(Tech_Map)==0x40&&sizeof(Tech_Map::Node)==0x38&&offsetof(Tech_Map,Head)==8&&offsetof(Tech_Map::Node,Value)==0x30);
void Destroy_Tech_Map(Tech_Map& map) noexcept {
 if(!map.Head)return;
 if(map.BucketsBegin)game_stl::Deallocate_Bytes(map.BucketsBegin,static_cast<std::uint64_t>(map.BucketsEnd-map.BucketsBegin)*sizeof(void*));
 foundation::Free_String_List38(nullptr,map.Head);game_stl::Game_Delete(map.Head,0x38);map={};
}
struct Tech_Map_Owner {Tech_Map Value{};~Tech_Map_Owner(){Destroy_Tech_Map(Value);}};
Tech_Map_Owner& Tech_Map_State(){static Tech_Map_Owner state;return state;}
}
void* Tech_Tree_Map(){
 auto& map=Tech_Map_State().Value;
 if(!map.Head){try{map.Construct();}catch(...){Destroy_Tech_Map(map);throw;}}
 return &map;
}
void* Peek_Tech_Tree_Map() noexcept {auto& map=Tech_Map_State().Value;return map.Head?&map:nullptr;}
void* Tech_Tree_Map_Sentinel(){return static_cast<Tech_Map*>(Tech_Tree_Map())->Head;}
void Initialize_Tech_Tree_Map(){(void)Tech_Tree_Map();}
void Shutdown_Tech_Tree_Map() noexcept {Destroy_Tech_Map(Tech_Map_State().Value);}
}

namespace engine::ui {
wchar_t* Wrapped_Text_Scratch() noexcept {static constinit wchar_t scratch[1024]{};return scratch;}
}
