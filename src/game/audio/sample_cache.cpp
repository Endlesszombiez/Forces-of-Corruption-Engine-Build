#include "game/audio/sample_cache.hpp"
#include "core/hook.hpp"
#include "game/audio/stream_pool.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rk/leaf_api_rk.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <emmintrin.h>
#include <memory>
#include <stdexcept>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t, const std::string *);
namespace
{
using Cache = audio::StreamSampleCache;
using Name = audio::CachedName;
using Identity = audio::CachedIdentity;
template <class N> using Map = audio::SampleCacheMap<N>;
struct Free
{
    void operator()(void *p) const noexcept
    {
        foundation::Deallocate(p);
    }
};
struct FreeName
{
    void operator()(Name *p) const noexcept
    {
        if (p)
        {
            game_stl::Tidy(&p->Name);
            foundation::Deallocate(p);
        }
    }
};
std::int32_t Wrap(std::uint32_t n) noexcept
{
    return std::bit_cast<std::int32_t>(n);
}
std::uint64_t Hash(std::uint64_t key) noexcept
{
    const auto n = (std::uint32_t(key) ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto h = Wrap((n % 127773u) * 16807u - (n / 127773u) * 2836u);
    return h < 0 ? std::uint64_t(std::int64_t(h) + 0x7fffffffLL) : std::uint64_t(h);
}
std::uint64_t Hash(const game_stl::String &text) noexcept
{
    // The native hash already operates on this project's release MSVC string ABI.
    return Name_Hash_Schrage(0, reinterpret_cast<const std::string *>(&text));
}
const game_stl::String &Key(Name *n) noexcept
{
    return n->Name;
}
std::uint64_t Key(Identity *n) noexcept
{
    return n->Key;
}
bool Less(std::uint64_t a, std::uint64_t b) noexcept
{
    return a < b;
}
bool Less(const game_stl::String &a, const game_stl::String &b) noexcept
{
    const auto size = (std::min)(a.Size, b.Size);
    const auto order = std::memcmp(a.c_str(), b.c_str(), static_cast<std::size_t>(size));
    return order < 0 || (order == 0 && a.Size < b.Size);
}
template <class N, class K> N *Position(Map<N> &map, const K &key, N **found) noexcept
{
    const auto &bucket = map.Buckets[Hash(key) & map.Mask];
    auto *node = bucket.Last;
    *found = nullptr;
    if (node == map.Head)
        return map.Head;
    while (Less(key, Key(node)))
    {
        if (node == bucket.First)
            return node;
        node = node->Prev;
    }
    if (!Less(Key(node), key))
        *found = node;
    return node->Next;
}
template <class N> void Link(Map<N> &map, N *node) noexcept
{
    N *found;
    auto *before = Position(map, Key(node), &found);
    auto *previous = before->Prev;
    ++map.Count;
    node->Next = before;
    node->Prev = previous;
    previous->Next = node;
    before->Prev = node;
    auto &bucket = map.Buckets[Hash(Key(node)) & map.Mask];
    if (bucket.First == map.Head)
        bucket.First = bucket.Last = node;
    else if (bucket.First == before)
        bucket.First = node;
    else if (bucket.Last == previous)
        bucket.Last = node;
}
template <class N> void Unlink(Map<N> &map, N *node) noexcept
{
    auto &bucket = map.Buckets[Hash(Key(node)) & map.Mask];
    if (bucket.Last == node)
    {
        if (bucket.First == node)
            bucket.First = bucket.Last = map.Head;
        else
            bucket.Last = node->Prev;
    }
    else if (bucket.First == node)
        bucket.First = node->Next;
    --map.Count;
    node->Prev->Next = node->Next;
    node->Next->Prev = node->Prev;
}
template <class N> Map<N> Make_Map(std::uint32_t policy)
{
    Map<N> map{};
    std::unique_ptr<N, Free> head(static_cast<N *>(foundation::Allocate(sizeof(N))));
    auto *buckets = static_cast<audio::SampleCacheBucket<N> *>(game_stl::Allocate_Bytes(8 * sizeof(*map.Buckets)));
    head->Next = head.get();
    head->Prev = head.get();
    for (unsigned i = 0; i < 8; ++i)
        buckets[i] = {head.get(), head.get()};
    map.Policy = policy & 0xffffff00u;
    map.MaximumLoad = 1.0f;
    map.Head = head.release();
    map.Buckets = buckets;
    map.BucketsEnd = map.BucketsCapacity = buckets + 8;
    map.Mask = 7;
    map.BucketCount = 8;
    return map;
}
template <class N> void Free_Storage(Map<N> &map) noexcept
{
    game_stl::Deallocate_Bytes(map.Buckets,
                               static_cast<std::uint64_t>(map.BucketsEnd - map.Buckets) * sizeof(*map.Buckets));
    foundation::Deallocate(map.Head);
    map.Head = nullptr;
    map.Buckets = map.BucketsEnd = map.BucketsCapacity = nullptr;
    map.Count = 0;
}
template <class N> void Splice(N *node, N *next, N *before) noexcept
{
    auto *previous = node->Prev;
    previous->Next = next;
    auto *tail = next->Prev;
    tail->Next = before;
    auto *prior = before->Prev;
    prior->Next = node;
    before->Prev = tail;
    next->Prev = previous;
    node->Prev = prior;
}
float Unsigned_Float(std::uint64_t n) noexcept
{
    if (!(n >> 63))
        return static_cast<float>(static_cast<std::int64_t>(n));
    const auto half = static_cast<float>(static_cast<std::int64_t>((n >> 1) | (n & 1)));
    return half + half;
}
template <class N> void Ensure_Growth(Map<N> &map)
{
    if (map.Count >= UINT64_MAX / sizeof(N))
        throw std::length_error("Sample cache map too large");
    if (!(Unsigned_Float(map.Count + 1) / Unsigned_Float(map.BucketCount) > map.MaximumLoad))
        return;
    if (!(map.MaximumLoad > 0))
        throw std::length_error("Invalid sample cache load factor");
    auto request = std::ceil(Unsigned_Float(map.Count + 1) / map.MaximumLoad);
    std::uint64_t high = 0;
    if (request >= 0x1p63f)
    {
        request -= 0x1p63f;
        if (request < 0x1p63f)
            high = std::uint64_t{1} << 63;
    }
    const auto converted = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(request))) + high;
    const auto minimum = (std::max)(converted, std::uint64_t{8});
    auto wanted = map.BucketCount;
    if (wanted < minimum)
    {
        wanted = wanted < 0x200 ? wanted * 8 : minimum;
        if (wanted < minimum)
            wanted = minimum;
    }
    if (wanted > (std::uint64_t{1} << 59))
        throw std::length_error("Sample cache bucket count too large");
    const auto count = std::uint64_t{1} << std::bit_width((wanted - 1) | 1);
    const auto old = static_cast<std::uint64_t>(map.BucketsEnd - map.Buckets);
    // Allocate before touching existing links. A failed rehash leaves a valid map.
    auto *fresh = static_cast<audio::SampleCacheBucket<N> *>(game_stl::Allocate_Bytes(count * sizeof(*map.Buckets)));
    for (std::uint64_t i = 0; i < count; ++i)
        fresh[i] = {map.Head, map.Head};
    game_stl::Deallocate_Bytes(map.Buckets, old * sizeof(*map.Buckets));
    map.Buckets = fresh;
    map.BucketsEnd = map.BucketsCapacity = fresh + count;
    map.Mask = count - 1;
    map.BucketCount = count;
    for (auto *node = map.Head->Next; node != map.Head;)
    {
        auto *next = node->Next;
        auto &bucket = map.Buckets[Hash(Key(node)) & map.Mask];
        if (bucket.First == map.Head)
            bucket.First = bucket.Last = node;
        else
        {
            auto *pos = bucket.Last;
            if (!Less(Key(node), Key(pos)))
            {
                auto *before = pos->Next;
                if (before != node)
                    Splice(node, next, before);
                bucket.Last = node;
            }
            else
            {
                while (pos != bucket.First)
                {
                    pos = pos->Prev;
                    if (!Less(Key(node), Key(pos)))
                        break;
                }
                if (Less(Key(node), Key(pos)))
                {
                    Splice(node, next, pos);
                    bucket.First = node;
                }
                else
                    Splice(node, next, pos->Next);
            }
        }
        node = next;
    }
}
void Evict(Cache &cache, Name *victim) noexcept
{
    auto *value = victim->Value;
    cache.Used = Wrap(std::uint32_t(cache.Used) - std::uint32_t(value->Bytes));
    if (auto *identity = audio::Find_Cached_Data(&cache, reinterpret_cast<std::uint64_t>(value->Data)))
    {
        Unlink(cache.Identities, identity);
        foundation::Deallocate(identity);
    }
    Unlink(cache.Names, victim);
    FreeName{}(victim);
    foundation::Deallocate(value->Data);
    foundation::Deallocate(value);
}
} // namespace
void audio::Initialize_Sample_Cache(void *self)
{
    auto *cache = static_cast<Cache *>(self);
    auto names = Make_Map<Name>(cache->Names.Policy);
    Map<Identity> identities;
    try
    {
        identities = Make_Map<Identity>(cache->Identities.Policy);
    }
    catch (...)
    {
        Free_Storage(names);
        throw;
    }
    cache->Names = names;
    cache->Identities = identities;
    cache->Limit = 0x600000;
    cache->Used = 0;
    cache->Stamp = 0;
}
void audio::Destroy_Sample_Cache(void *self) noexcept
{
    auto *cache = static_cast<Cache *>(self);
    for (auto *n = cache->Names.Head->Next; n != cache->Names.Head;)
    {
        auto *next = n->Next;
        if (auto *v = n->Value)
        {
            foundation::Deallocate(v->Data);
            foundation::Deallocate(v);
        }
        FreeName{}(n);
        n = next;
    }
    for (auto *n = cache->Identities.Head->Next; n != cache->Identities.Head;)
    {
        auto *next = n->Next;
        foundation::Deallocate(n);
        n = next;
    }
    Free_Storage(cache->Identities);
    Free_Storage(cache->Names);
}
audio::CachedName *audio::Find_Cached_Name(void *self, const game_stl::String &key) noexcept
{
    Name *found;
    Position(static_cast<Cache *>(self)->Names, key, &found);
    return found;
}
audio::CachedIdentity *audio::Find_Cached_Data(void *self, std::uint64_t key) noexcept
{
    Identity *found;
    Position(static_cast<Cache *>(self)->Identities, key, &found);
    return found;
}
std::int32_t leaf::Advance_Sample_Cache_Stamp(void *self)
{
    auto *cache = static_cast<Cache *>(self);
    auto stamp = Wrap(std::uint32_t(cache->Stamp) + 1u);
    cache->Stamp = stamp;
    if (stamp > 0x7ffffffe)
        for (auto *n = cache->Names.Head->Next; n != cache->Names.Head; n = n->Next)
        {
            auto adjusted = Wrap(std::uint32_t(n->Value->Stamp) - 0x40000000u);
            n->Value->Stamp = adjusted < 0 ? 0 : adjusted;
            stamp = Wrap(std::uint32_t(cache->Stamp) - 0x40000000u);
            cache->Stamp = stamp;
        }
    return stamp;
}
REIMPL_REPLACE(0x14022ba40, leaf::Advance_Sample_Cache_Stamp);
audio::CachedSample *audio::Insert_Cached_Sample(void *self, const game_stl::String &name, void *data,
                                                 std::int32_t bytes)
{
    auto &cache = *static_cast<Cache *>(self);
    if (auto *existing = Find_Cached_Name(self, name))
        return existing->Value;
    // Unique-buffer ownership is required: a second owning name would double free.
    if (Find_Cached_Data(self, reinterpret_cast<std::uint64_t>(data)))
        throw std::invalid_argument("Sample cache buffer already owned");
    while (cache.Limit < Wrap(std::uint32_t(cache.Used) + std::uint32_t(bytes)))
    {
        Name *oldest = nullptr;
        std::int32_t stamp = INT32_MAX;
        for (auto *n = cache.Names.Head->Next; n != cache.Names.Head; n = n->Next)
            if (n->Value->References <= 0 && n->Value->Stamp < stamp)
            {
                oldest = n;
                stamp = n->Value->Stamp;
            }
        if (!oldest)
            break;
        Evict(cache, oldest);
    }
    std::unique_ptr<audio::CachedSample, Free> value(
        static_cast<audio::CachedSample *>(foundation::Allocate(sizeof(audio::CachedSample))));
    std::unique_ptr<Name, FreeName> ownedName(static_cast<Name *>(foundation::Allocate(sizeof(Name))));
    game_stl::Construct_Empty(&ownedName->Name);
    leaf::Copy_String_Construct(&ownedName->Name, &name);
    std::unique_ptr<Identity, Free> ownedIdentity(static_cast<Identity *>(foundation::Allocate(sizeof(Identity))));
    ownedIdentity->Key = reinterpret_cast<std::uint64_t>(data);
    Ensure_Growth(cache.Names);
    Ensure_Growth(cache.Identities);
    value->Data = data;
    value->Bytes = bytes;
    value->References = 0;
    value->Stamp = leaf::Advance_Sample_Cache_Stamp(self);
    ownedName->Value = value.get();
    ownedIdentity->Value = value.get();
    Link(cache.Names, ownedName.get());
    Link(cache.Identities, ownedIdentity.get());
    ownedName.release();
    ownedIdentity.release();
    cache.Used = Wrap(std::uint32_t(cache.Used) + std::uint32_t(bytes));
    return value.release();
}
bool leaf::Sample_Cache_Insert_RK(void *self, const void *name, void *data, std::int32_t bytes)
{
    audio::Insert_Cached_Sample(self, *static_cast<const game_stl::String *>(name), data, bytes);
    return true;
}
REIMPL_REPLACE(0x14022b770, leaf::Sample_Cache_Insert_RK);
void leaf::Destroy_Owned_Maps_LT(void *self)
{
    audio::Destroy_Sample_Cache(self);
}
REIMPL_REPLACE(0x14022b6f0, leaf::Destroy_Owned_Maps_LT);
void *leaf::Construct_Record_Block_Manager_LQ(void *self)
{
    audio::Initialize_Sample_Cache(&static_cast<audio::StreamSamplePool *>(self)->Cache);
    leaf::Reset_Record_Blocks_KW(self);
    return self;
}
REIMPL_REPLACE(0x140229320, leaf::Construct_Record_Block_Manager_LQ);
void leaf::Destroy_Record_Map_Owner_QP(void *self)
{
    audio::Close_Sample_Pool(self);
    audio::Destroy_Sample_Cache(&static_cast<audio::StreamSamplePool *>(self)->Cache);
}
REIMPL_REPLACE(0x140229970, leaf::Destroy_Record_Map_Owner_QP);
