#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace audio
{
// Borrowed file bytes remain owned by the sample cache after a stream ends.
struct CachedSample
{
    void *Data;
    std::int32_t Bytes, Stamp, References;
    std::uint32_t Padding;
};
struct CachedName
{
    CachedName *Next;
    CachedName *Prev;
    game_stl::String Name;
    CachedSample *Value;
};
struct CachedIdentity
{
    CachedIdentity *Next;
    CachedIdentity *Prev;
    std::uint64_t Key;
    CachedSample *Value;
};
template <class Node> struct SampleCacheBucket
{
    Node *First;
    Node *Last;
};
template <class Node> struct SampleCacheMap
{
    std::uint32_t Policy;
    float MaximumLoad;
    Node *Head;
    std::uint64_t Count;
    SampleCacheBucket<Node> *Buckets;
    SampleCacheBucket<Node> *BucketsEnd;
    SampleCacheBucket<Node> *BucketsCapacity;
    std::uint64_t Mask, BucketCount;
};
struct StreamSampleCache
{
    std::int32_t Limit, Used;
    SampleCacheMap<CachedName> Names;
    SampleCacheMap<CachedIdentity> Identities;
    std::int32_t Stamp;
    std::uint8_t Padding8c[4];
};
// Owns two map storages and every successfully inserted unique buffer.
// Duplicate names return the existing entry without consuming the input buffer.
// Failure retains caller ownership; completed evictions and map growth may remain.
void Initialize_Sample_Cache(void *cache);
void Destroy_Sample_Cache(void *cache) noexcept;
CachedSample *Insert_Cached_Sample(void *cache, const game_stl::String &name, void *data, std::int32_t bytes);
CachedName *Find_Cached_Name(void *cache, const game_stl::String &name) noexcept;
CachedIdentity *Find_Cached_Data(void *cache, std::uint64_t key) noexcept;
} // namespace audio
