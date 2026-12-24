#include "game/players/default_registry.hpp"
#include "game/players/registry.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {
// Shared layout also accepts non-primary recovered PlayerListClass instances.
struct ListView {
    game_stl::Vector<void*> Owned;
    DynamicVectorClass<void*> Indexed;
    std::int32_t Current;
};
static_assert(sizeof(ListView) == players::kRegistryBytes);
std::size_t Size(const game_stl::Vector<void*>& vector) {
    if (!vector.First) return 0;
    return static_cast<std::size_t>(vector.Last-vector.First);
}
std::size_t Capacity(const game_stl::Vector<void*>& vector) {
    if (!vector.First) return 0;
    return static_cast<std::size_t>(vector.End-vector.First);
}
std::int32_t Id(void* player) {
    std::int32_t id;
    std::memcpy(&id,static_cast<unsigned char*>(player)+0x4c,sizeof(id));
    return id;
}
void Reference(void* player, unsigned slot) {
    if (!player) return;
    void* reference = static_cast<unsigned char*>(player)+0x18;
    auto** table = *static_cast<void***>(reference);
    reinterpret_cast<void(*)(void*)>(table[slot])(reference);
}
}  // namespace

void players::Clear_Owners(game_stl::Vector<void*>& owners, bool release_storage) {
    for (auto** p=owners.First; p!=owners.Last; ++p) Reference(*p,1);
    if (release_storage) {
        if (owners.First) game_stl::Deallocate_Bytes(owners.First,Capacity(owners)*sizeof(void*));
        owners = {};
    } else owners.Last = owners.First;
}

players::Selection_Callback& players::Current_Selection_Callback() noexcept {static Selection_Callback callback=nullptr;return callback;}

players::Registry::~Registry() { Clear_List(this,true); }
void* players::Primary_Storage() noexcept {
    static Registry registry;
    return &registry;
}
void* players::Default_Storage() noexcept {static Registry registry;return &registry;}
int players::Initialize_Default_Registry(){Default_Storage();return 0;}
void players::Shutdown_Default_Registry(){Clear_List(Default_Storage(),true);}
REIMPL_REPLACE(0x140017190,players::Initialize_Default_Registry);
REIMPL_REPLACE(0x1407eeec0,players::Shutdown_Default_Registry);
std::int32_t players::Primary_Count() noexcept {
    return static_cast<std::int32_t>(Size(static_cast<ListView*>(Primary_Storage())->Owned));
}
void players::Clear_List(void* list, bool release_owner_storage) {
    auto& view = *static_cast<ListView*>(list);
    if (release_owner_storage) {
        foundation::resize_trivial_vector(&view.Indexed,0,false,false);
        Clear_Owners(view.Owned,true);
    } else {
        Clear_Owners(view.Owned,false);
        foundation::resize_trivial_vector(&view.Indexed,0,false,false);
    }
    view.Current = 0;
}
void players::Shutdown_Primary_Registry() { Clear_List(Primary_Storage(),true); }
REIMPL_REPLACE(0x1407eeee0, players::Shutdown_Primary_Registry);
int players::Initialize_Primary_Registry() {
    Primary_Storage();
    return std::atexit(Shutdown_Primary_Registry);
}
REIMPL_REPLACE(0x1400171a0, players::Initialize_Primary_Registry);

void players::Append_Player(void* list, void* player) {
    auto& owners = static_cast<ListView*>(list)->Owned;
    if (owners.Last==owners.End) leaf::Insert_Player_Reference_Vector_SO(&owners,owners.Last,&player);
    else { Reference(player,0); *owners.Last++=player; }
}

std::int32_t players::Find_Available_Id(const void* list, std::int32_t maximum) {
    const auto& owned = static_cast<const ListView*>(list)->Owned;
    if (maximum <= 0 || Size(owned) >= static_cast<std::size_t>(maximum)) return -1;
    for (std::int32_t candidate=0; candidate<maximum; ++candidate) {
        bool used = false;
        for (auto** p=owned.First; p!=owned.Last; ++p)
            if (*p && Id(*p)==candidate) { used=true; break; }
        if (!used) return candidate;
    }
    return -1;
}
void players::Rebuild_Index(void* list) {
    auto& view = *static_cast<ListView*>(list);
    std::vector<void*> ranked;
    ranked.reserve(Size(view.Owned));
    for (auto** p=view.Owned.First; p!=view.Owned.Last; ++p) {
        // The original reads before the array if it cannot choose another key.
        if (!*p || Id(*p)>=0x7fff || std::find(ranked.begin(),ranked.end(),*p)!=ranked.end())
            throw std::invalid_argument("Invalid player list entry");
        ranked.push_back(*p);
    }
    std::stable_sort(ranked.begin(),ranked.end(),[](void* a,void* b){ return Id(a)<Id(b); });
    auto capacity = static_cast<unsigned>(view.Indexed.VectorMax);
    while (capacity<ranked.size()) capacity += std::max(capacity/10,10u);
    if (capacity>static_cast<unsigned>(view.Indexed.VectorMax))
        foundation::resize_trivial_vector(&view.Indexed,capacity,false,false);
    for (std::size_t i=0; i<ranked.size(); ++i) {
        view.Indexed.Vector[i] = ranked[i];
        const auto index = static_cast<std::int32_t>(i);
        std::memcpy(static_cast<unsigned char*>(ranked[i])+0x48,&index,sizeof(index));
    }
    view.Indexed.ActiveCount = static_cast<int>(ranked.size());
}
REIMPL_REPLACE(0x140293130, players::Rebuild_Index);

void* leaf::Insert_Player_Reference_Vector_SO(void* self, void* position, const void* value) {
    auto& vector = *static_cast<game_stl::Vector<void*>*>(self);
    const auto size = Size(vector), old_capacity = Capacity(vector);
    constexpr auto maximum = (std::numeric_limits<std::size_t>::max)()/sizeof(void*);
    if (size>=maximum) throw std::length_error("Player owner vector too long");
    const auto index = vector.First ? static_cast<void**>(position)-vector.First : 0;
    if (index<0 || static_cast<std::size_t>(index)>size) throw std::out_of_range("Player insert position");
    const auto grown = old_capacity>maximum-old_capacity/2 ? maximum : old_capacity+old_capacity/2;
    const auto capacity = std::max(grown,size+1);
    auto** data = static_cast<void**>(game_stl::Allocate_Bytes(capacity*sizeof(void*)));
    // Retain before releasing old storage, including an aliased insertion value.
    data[index] = *static_cast<void* const*>(value);
    Reference(data[index],0);
    for (std::size_t i=0; i<size; ++i) {
        const auto destination = i<static_cast<std::size_t>(index) ? i : i+1;
        data[destination] = vector.First[i];
        Reference(data[destination],0);
    }
    players::Clear_Owners(vector,true);
    vector.First=data; vector.Last=data+size+1; vector.End=data+capacity;
    return data+index;
}
REIMPL_REPLACE(0x1402915f0, leaf::Insert_Player_Reference_Vector_SO);
