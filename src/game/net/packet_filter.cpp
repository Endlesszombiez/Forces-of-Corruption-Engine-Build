#include "game/net/packet_filter.hpp"
#include "game/net/bit_stream.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_mj/leaf_api_mj.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "core/hook.hpp"
#include <mutex>
#include <cstring>
#include <cstdlib>
#include <stdexcept>
namespace {
std::uint32_t mask_for(std::int32_t bits) noexcept {
    // Signed comparison and x64 modulo-32 shift, including negative widths.
    return bits < 32 ? ~(0xffffffffu << (static_cast<std::uint32_t>(bits) & 31u)) : 0xffffffffu;
}
struct Registration { net::PacketFilter Filter; void* Owner; };
static_assert(sizeof(Registration) == 0x18 && offsetof(Registration,Owner) == 0x10);
struct Registry {
    std::mutex Lock;
    foundation::OwnedTrivialVector<Registration> Records;
    void* Add(void* owner) {
        Registration value{}; std::memcpy(&value.Filter,owner,sizeof value.Filter); value.Owner=owner;
        Records.Append(value); return Records.Vector;
    }
    std::uintptr_t Remove(void* owner) {
        for (int i=0; i<Records.Count(); ++i) if (Records[i].Owner == owner) {
            const int trailing=Records.Count()-i-1;
            if (trailing) std::memmove(&Records[i],&Records[i+1],sizeof(Registration)*trailing);
            --Records.ActiveCount;
            if (!Records.Count()) Records.Clear();
            return static_cast<std::uintptr_t>(Records.Count());
        }
        return static_cast<std::uintptr_t>(Records.Count());
    }
};
Registry& registry() { static Registry value; return value; }
constexpr net::PacketFilter defaults[13] = {
        {static_cast<std::uint32_t>(-268374016), 32, 0},
        {static_cast<std::uint32_t>(-268374015), 32, 0},
        {static_cast<std::uint32_t>(1234567898), 32, 0},
        {static_cast<std::uint32_t>(1234567681), 32, 0},
        {static_cast<std::uint32_t>(13), 4, 0},
        {static_cast<std::uint32_t>(9), 4, 0},
        {static_cast<std::uint32_t>(8), 4, 0},
        {static_cast<std::uint32_t>(6), 4, 0},
        {static_cast<std::uint32_t>(7), 4, 0},
        {static_cast<std::uint32_t>(5), 4, 0},
        {static_cast<std::uint32_t>(4), 4, 0},
        {static_cast<std::uint32_t>(3), 4, 0},
        {static_cast<std::uint32_t>(2), 4, 0},
};
struct Builtins {
    net::PacketFilter Fields[13]{};
    bool Active[13]{};
    Builtins() {
        auto& r=registry(); std::lock_guard guard(r.Lock);
        try { for (int i=0;i<13;++i) { Fields[i]=defaults[i]; Fields[i].Mask=mask_for(Fields[i].Bits); r.Add(&Fields[i]); Active[i]=true; } }
        catch (...) { for (int i=0;i<13;++i) if (Active[i]) r.Remove(&Fields[i]); throw; }
    }
    ~Builtins() { for (int i=0;i<13;++i) Destroy(i); }
    void Destroy(int i) {
        auto& r=registry(); std::lock_guard guard(r.Lock);
        if (Active[i]) { r.Remove(&Fields[i]); Active[i]=false; }
    }
    net::PacketFilter* Get(int i) {
        auto& r=registry(); std::lock_guard guard(r.Lock);
        if (!Active[i]) { Fields[i]=defaults[i]; Fields[i].Mask=mask_for(Fields[i].Bits); r.Add(&Fields[i]); Active[i]=true; }
        return &Fields[i];
    }
};
Builtins& builtins() {
    registry(); // Registry outlives the builtin records and their shutdown callbacks.
    static Builtins value; return value;
}
template<int I> void destroy_builtin() { builtins().Destroy(I); }
template<int I> int initialize_builtin() {
    builtins().Get(I); return std::atexit(destroy_builtin<I>);
}
}
net::PacketFilter* net::Packet_Filter(PacketFilterId id) {
    const int index=static_cast<int>(id);
    if (index<0 || index>=13) throw std::out_of_range("Invalid packet filter ID");
    return builtins().Get(index);
}
void* net::Register_Packet_Filter(void* record) {
    auto& r=registry(); std::lock_guard guard(r.Lock); return r.Add(record);
}
std::uintptr_t net::Remove_Packet_Filter(void* record) {
    auto& r=registry(); std::lock_guard guard(r.Lock); return r.Remove(record);
}
void* net::Initialize_Packet_Filter(void* record, std::uint32_t value, std::int32_t bits) {
    auto& field=*static_cast<PacketFilter*>(record);
    field={value,bits,mask_for(bits)}; Register_Packet_Filter(record); return record;
}
bool net::Any_Packet_Filter_Matches(std::uint32_t bits, std::int32_t level) {
    builtins(); auto& r=registry(); std::lock_guard guard(r.Lock);
    for (int i=0;i<r.Records.Count();++i) {
        const auto& field=r.Records[i].Filter;
        const auto mask=field.Bits>level ? mask_for(level) : field.Mask;
        if ((field.Value & mask)==(bits & mask)) return true;
    }
    return false;
}
bool net::Consume_Packet_Filter(const void* record, void* stream) {
    if (!stream) return false;
    const auto& field=*static_cast<const PacketFilter*>(record);
    auto& bits=*static_cast<BitStreamClass*>(stream);
    return bits.Can_Read_Bits(field.Bits) && bits.Read_Bits(field.Bits)==(field.Value & field.Mask);
}
bool net::Peek_Packet_Filter(const void* record, void* stream) {
    if (!stream) return false;
    const auto& field=*static_cast<const PacketFilter*>(record);
    auto& bits=*static_cast<BitStreamClass*>(stream);
    if (!bits.Can_Read_Bits(field.Bits)) return false;
    // Preserve recovered FIFO saved-cursor semantics, including preexisting saves.
    bits.Save_Read_Position(); const auto found=bits.Read_Bits(field.Bits); bits.Restore_Read_Position();
    return found==(field.Value & field.Mask);
}
bool net::Write_Packet_Filter(const void* record, void* stream) {
    if (!stream) return false;
    // The guarded writer also accepts a bare 8-byte {Value,Bits} record.
    std::uint32_t value; std::int32_t width;
    std::memcpy(&value,record,4); std::memcpy(&width,static_cast<const char*>(record)+4,4);
    auto& bits=*static_cast<BitStreamClass*>(stream);
    return bits.Can_Write_Bits(width) && bits.Write_Bits(value,width);
}
namespace leaf {
void* Init_Masked_Bits_Field_Entry(void* object,std::uint32_t value,std::int32_t bits) { return net::Initialize_Packet_Filter(object,value,bits); }
bool Masked_Bits_Field_Matches_Stream_KQ_Entry(const void* field,BitStreamClass* stream) { return net::Consume_Packet_Filter(field,stream); }
bool Mask_Key_Expected_Record_Matches(void* field,void* stream) { return net::Peek_Packet_Filter(field,stream); }
void* Register_Packet_Magic_NV(void* self) { return net::Register_Packet_Filter(self); }
std::uintptr_t Remove_Packet_Magic_MJ(void* self) { return net::Remove_Packet_Filter(self); }
std::uintptr_t Remove_Packet_Magic_RV(void* self) { return net::Remove_Packet_Filter(self); }
bool Any_Record_Matches_Masked_Bits(std::uint32_t bits,std::int32_t level) { return net::Any_Packet_Filter_Matches(bits,level); }
}
REIMPL_REPLACE(0x140207410, leaf::Init_Masked_Bits_Field_Entry);
REIMPL_REPLACE(0x140207550, leaf::Masked_Bits_Field_Matches_Stream_KQ_Entry);
REIMPL_REPLACE(0x1402074d0, leaf::Mask_Key_Expected_Record_Matches);
REIMPL_REPLACE(0x140207600, leaf::Register_Packet_Magic_NV);
REIMPL_REPLACE(0x140207860, leaf::Remove_Packet_Magic_MJ);
REIMPL_REPLACE(0x140207450, leaf::Remove_Packet_Magic_RV);
REIMPL_REPLACE(0x140207460, leaf::Any_Record_Matches_Masked_Bits);
REIMPL_REPLACE(0x1402075b0, net::Write_Packet_Filter);
REIMPL_REPLACE(0x140014b90, initialize_builtin<0>);
REIMPL_REPLACE(0x1407ed2a0, destroy_builtin<0>);
REIMPL_REPLACE(0x140014bc0, initialize_builtin<1>);
REIMPL_REPLACE(0x1407ed2b0, destroy_builtin<1>);
REIMPL_REPLACE(0x140015050, initialize_builtin<2>);
REIMPL_REPLACE(0x1407edbd0, destroy_builtin<2>);
REIMPL_REPLACE(0x140015180, initialize_builtin<3>);
REIMPL_REPLACE(0x1407edc70, destroy_builtin<3>);
REIMPL_REPLACE(0x140015330, initialize_builtin<4>);
REIMPL_REPLACE(0x1407edf80, destroy_builtin<4>);
REIMPL_REPLACE(0x140019990, initialize_builtin<5>);
REIMPL_REPLACE(0x1407f33a0, destroy_builtin<5>);
REIMPL_REPLACE(0x1400199c0, initialize_builtin<6>);
REIMPL_REPLACE(0x1407f33b0, destroy_builtin<6>);
REIMPL_REPLACE(0x140019a20, initialize_builtin<7>);
REIMPL_REPLACE(0x1407f33d0, destroy_builtin<7>);
REIMPL_REPLACE(0x140019a50, initialize_builtin<8>);
REIMPL_REPLACE(0x1407f33e0, destroy_builtin<8>);
REIMPL_REPLACE(0x140019a80, initialize_builtin<9>);
REIMPL_REPLACE(0x1407f33f0, destroy_builtin<9>);
REIMPL_REPLACE(0x140019930, initialize_builtin<10>);
REIMPL_REPLACE(0x1407f3380, destroy_builtin<10>);
REIMPL_REPLACE(0x140019960, initialize_builtin<11>);
REIMPL_REPLACE(0x1407f3390, destroy_builtin<11>);
REIMPL_REPLACE(0x1400199f0, initialize_builtin<12>);
REIMPL_REPLACE(0x1407f33c0, destroy_builtin<12>);
