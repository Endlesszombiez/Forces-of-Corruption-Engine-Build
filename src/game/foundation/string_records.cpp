#include "game/foundation/string_records.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace
{
using String = foundation::StringRecord;
using Vector = foundation::StringRecordVector;
constexpr std::uint64_t maximum = 0x7fffffffffffffffull;
void Destroy_Range(String *first, String *last) noexcept
{
    for (; first != last; ++first)
        game_stl::Tidy(first);
}
// Tracks only fully constructed records, including a partial copy on failure.
struct RangeStage
{
    String *First;
    String *Last;
    std::uint64_t Capacity;
    bool OwnsStorage;
    ~RangeStage()
    {
        if (First)
        {
            Destroy_Range(First, Last);
            if (OwnsStorage)
                game_stl::Deallocate_Bytes(First, Capacity * sizeof(String));
        }
    }
    void Copy(const String *first, const String *last)
    {
        for (; first != last; ++first)
        {
            leaf::Copy_String_Construct(Last, first);
            ++Last;
        }
    }
    void Release() noexcept
    {
        First = nullptr;
    }
};
} // namespace
void *leaf::Assign_String_TA(void *object, const char *source, std::uint64_t count)
{
    auto *text = static_cast<String *>(object);
    const auto old = text->Capacity;
    if (count <= old)
    {
        auto *buffer = old >= 16 ? text->Pointer : text->Buffer;
        if (count)
            std::memmove(buffer, source, static_cast<std::size_t>(count));
        text->Size = count;
        buffer[count] = 0;
        return object;
    }
    if (count > maximum)
        throw std::length_error("String too long");
    const auto rounded = count | 15;
    auto capacity = maximum;
    if (rounded <= maximum && old <= maximum - (old >> 1))
        capacity = (std::max)(rounded, old + (old >> 1));
    auto *buffer = static_cast<char *>(game_stl::Allocate_Bytes(capacity + 1));
    std::memmove(buffer, source, static_cast<std::size_t>(count));
    buffer[count] = 0;
    if (old >= 16)
        game_stl::Deallocate_Bytes(text->Pointer, old + 1);
    text->Pointer = buffer;
    text->Size = count;
    text->Capacity = capacity;
    return object;
}
REIMPL_REPLACE(0x140022730, leaf::Assign_String_TA);
void *leaf::Copy_String_Construct(void *object, const void *input)
{
    auto *self = static_cast<String *>(object);
    const auto *source = static_cast<const String *>(input);
    self->Pointer = nullptr;
    self->Size = 0;
    self->Capacity = 0;
    const auto size = source->Size;
    const auto *data = source->c_str();
    if (size < 16)
    {
        std::memcpy(self->Buffer, data, 16);
        self->Size = size;
        self->Capacity = 15;
        return object;
    }
    if (size > maximum)
        throw std::length_error("String too long");
    const auto capacity = (std::min)(size | 15, maximum);
    auto *block = static_cast<char *>(game_stl::Allocate_Bytes(capacity + 1));
    std::memcpy(block, data, static_cast<std::size_t>(size + 1));
    self->Pointer = block;
    self->Size = size;
    self->Capacity = capacity;
    return object;
}
REIMPL_REPLACE(0x14001e680, leaf::Copy_String_Construct);
void foundation::Destroy_String_Records(void *object) noexcept
{
    auto *vector = static_cast<Vector *>(object);
    if (!vector->First)
        return;
    Destroy_Range(vector->First, vector->Last);
    game_stl::Free_Storage(vector);
}
void leaf::Tidy_Vector_Of_Strings_IY(void *object)
{
    foundation::Destroy_String_Records(object);
}
REIMPL_REPLACE(0x140066600, leaf::Tidy_Vector_Of_Strings_IY);
void leaf::Assign_String_Range_TZ(void *object, const void *first, const void *last)
{
    auto *vector = static_cast<Vector *>(object);
    const auto *source = static_cast<const String *>(first);
    const auto *end = static_cast<const String *>(last);
    const auto begin_address = reinterpret_cast<std::uintptr_t>(first),
               end_address = reinterpret_cast<std::uintptr_t>(last);
    if (end_address < begin_address || (end_address - begin_address) % sizeof(String))
        throw std::length_error("Invalid string range");
    const auto count = (end_address - begin_address) / sizeof(String);
    const auto old = vector->First ? vector->size() : 0, capacity = vector->First ? vector->capacity() : 0;
    if (count > capacity)
    {
        constexpr std::uint64_t max = 0x7ffffffffffffffull;
        if (count > max)
            throw std::length_error("String vector too long");
        const auto growth = (std::max)(count, capacity > max - (capacity >> 1) ? max : capacity + (capacity >> 1));
        auto *fresh = static_cast<String *>(game_stl::Allocate_Bytes(growth * sizeof(String)));
        RangeStage stage{fresh, fresh, growth, true};
        stage.Copy(source, end);
        foundation::Destroy_String_Records(vector);
        *vector = {fresh, stage.Last, fresh + growth};
        stage.Release();
        return;
    }
    const auto common = (std::min)(old, count);
    for (std::uint64_t i = 0; i < common; ++i)
        if (vector->First + i != source + i)
            leaf::Assign_String_TA(vector->First + i, source[i].c_str(), source[i].Size);
    if (count > old)
    {
        RangeStage stage{vector->Last, vector->Last, 0, false};
        stage.Copy(source + old, end);
        vector->Last = stage.Last;
        stage.Release();
    }
    else
    {
        auto *new_end = count ? vector->First + count : vector->First;
        Destroy_Range(new_end, vector->Last);
        vector->Last = new_end;
    }
}
REIMPL_REPLACE(0x14025cbc0, leaf::Assign_String_Range_TZ);

void foundation::Append_String_Record(StringRecordVector& vector,const char* data,std::size_t size){
 String value{{},0,15};
 struct Guard{String& Value;~Guard(){game_stl::Tidy(&Value);}}guard{value};
 leaf::Assign_String_TA(&value,data,size);
 const auto count=vector.First?vector.size():0,capacity=vector.First?vector.capacity():0;
 if(count==0x7ffffffffffffffull)throw std::length_error("String vector too long");
 if(count==capacity){
  const auto grown=(std::max)(count+1,capacity>0x7ffffffffffffffull-(capacity>>1)?0x7ffffffffffffffull:capacity+(capacity>>1));
  auto* fresh=static_cast<String*>(game_stl::Allocate_Bytes(grown*sizeof(String)));
  // Move the ABI string records without copying/releasing their payloads.
  if(count)std::memcpy(fresh,vector.First,count*sizeof(String));
  if(vector.First)game_stl::Free_Storage(&vector);
  vector={fresh,fresh+count,fresh+grown};
 }
 *vector.Last++=value;game_stl::Construct_Empty(&value);
}
