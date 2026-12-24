#include "game/signals/generator.hpp"
#include "game/signals/registry.hpp"
#include "game/signals/map_resources.hpp"
// Small nonvirtual helpers; original names unknown except file-transfer context.
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <windows.h>
#include "core/hook.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"

namespace {
struct BasisRow { float X, Y, Z, Translation; };
struct BasisTransform { BasisRow Rows[3]; };
static_assert(sizeof(BasisRow) == 0x10);
static_assert(sizeof(BasisTransform) == 0x30);
struct TransferTransport {
    std::uint8_t Unknown[0x18];
    std::int32_t PendingCount;
};
static_assert(offsetof(TransferTransport, PendingCount) == 0x18);
struct TransferConnection {
    std::uint8_t Unknown[0x20];
    TransferTransport* Transport;
};
static_assert(offsetof(TransferConnection, Transport) == 0x20);
struct FileTransfer {
    TransferConnection* Connection;
    std::uint8_t Unknown8[8];
    std::uint32_t BytesRemaining;
    std::uint8_t Unknown14[0x20];
    std::uint8_t Sending;
    std::uint8_t Receiving;
    std::uint8_t Unknown36[0x12];
    std::uint64_t ReceivedNameLength;
};
static_assert(offsetof(FileTransfer, BytesRemaining) == 0x10);
static_assert(offsetof(FileTransfer, Sending) == 0x34);
static_assert(offsetof(FileTransfer, Receiving) == 0x35);
static_assert(offsetof(FileTransfer, ReceivedNameLength) == 0x48);
struct XmlCursor {
    std::uint8_t Unknown[0x38];
    const char* Position;
    const char* End;
    std::uint32_t Line;
    std::uint32_t Column;
};
static_assert(offsetof(XmlCursor, Position) == 0x38);
static_assert(offsetof(XmlCursor, End) == 0x40);
static_assert(offsetof(XmlCursor, Line) == 0x48);
static_assert(offsetof(XmlCursor, Column) == 0x4c);
struct SignalListener {
    std::uint8_t Unknown[0x10];
    std::uint8_t* SignalMap;
};
static_assert(offsetof(SignalListener, SignalMap) == 0x10);
struct FloatQuantizer {
    float Minimum;
    float Maximum;
    float Step;
    float BitCount;
};
static_assert(sizeof(FloatQuantizer) == 0x10);
static_assert(offsetof(FloatQuantizer, Step) == 8);
static_assert(offsetof(FloatQuantizer, BitCount) == 0xc);

// IMAGEHLP_SYMBOL64 plus the exact 1500-byte buffer initialized by the game.
// Pack 4 keeps the tail size exact; Address still lies at the API's +8.
#pragma pack(push, 4)
struct LegacySymbolBuffer {
    std::uint32_t SizeOfStruct;
    std::uint32_t Padding;
    std::uint64_t Address;
    std::uint32_t Size;
    std::uint32_t Flags;
    std::uint32_t MaxNameLength;
    char Name[1472];
};
#pragma pack(pop)
static_assert(sizeof(LegacySymbolBuffer) == 0x5dc);
static_assert(offsetof(LegacySymbolBuffer, Address) == 8);
static_assert(offsetof(LegacySymbolBuffer, Size) == 0x10);
static_assert(offsetof(LegacySymbolBuffer, MaxNameLength) == 0x18);
static_assert(offsetof(LegacySymbolBuffer, Name) == 0x1c);
using CurrentProcessFn = HANDLE (WINAPI*)();
using ResolveSymbolFn = BOOL (WINAPI*)(HANDLE, std::uint64_t, std::uint64_t*, LegacySymbolBuffer*);
using FreeLibraryFn = BOOL (WINAPI*)(HMODULE);
struct SymbolLibraryState {
    HMODULE Module;
    FARPROC Functions[19];
};
static_assert(offsetof(SymbolLibraryState, Functions) == 8);
static_assert(sizeof(SymbolLibraryState) == 0xa0);
}

namespace leaf {


bool Is_File_Transfer_Complete(void* self) {
    const auto* transfer = static_cast<const FileTransfer*>(self);
    if ((!transfer->Sending && !transfer->Receiving) || transfer->BytesRemaining != 0)
        return false;
    if (transfer->Receiving)
        return transfer->ReceivedNameLength != 0;
    if (transfer->Sending) {
        auto* transport = transfer->Connection->Transport;
        if (transport && transport->PendingCount != 0)
            return false;
    }
    return true;
}
REIMPL_REPLACE(0x14022ef00, leaf::Is_File_Transfer_Complete);

bool Advance_Xml_Cursor(void* self) {
    auto* cursor = static_cast<XmlCursor*>(self);
    if (reinterpret_cast<std::uintptr_t>(cursor->Position) >= reinterpret_cast<std::uintptr_t>(cursor->End))
        return false;
    if (*cursor->Position == '\n') {
        ++cursor->Line;
        cursor->Column = 0;
    } else {
        ++cursor->Column;
    }
    ++cursor->Position;
    return true;
}
REIMPL_REPLACE(0x14023ac00, leaf::Advance_Xml_Cursor);

char* Describe_Symbol_Address(std::uintptr_t address) {
    std::uint64_t displacement = 0;
    if (!*reimpl::at<std::uint8_t>(0x140b09390) && !leaf::Initialize_Symbols_SK())
        return nullptr;
    if (*reimpl::at<ResolveSymbolFn>(0x140b093b8)) {
        LegacySymbolBuffer symbol;
        std::memset(&symbol, 0, sizeof(symbol));
        symbol.SizeOfStruct = 0x5dc;
        symbol.MaxNameLength = 0x5bc;
        symbol.Size = 0;
        symbol.Address = address;
        HANDLE process = (*reimpl::at<CurrentProcessFn>(reimpl::Import::KERNEL32_GetCurrentProcess))();
        if (!(*reimpl::at<ResolveSymbolFn>(0x140b093b8))(process, address, &displacement, &symbol))
            return nullptr;
        static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b09440),
            "%s + %p", symbol.Name, displacement));
    }
    return reimpl::at<char>(0x140b09440);
}
REIMPL_REPLACE(0x14023b560, leaf::Describe_Symbol_Address);

void Unload_Symbol_Library() {
    auto* state = reimpl::at<SymbolLibraryState>(0x140b09398);
    HMODULE module = state->Module;
    // The initialized/in-progress flag bytes at 0x140b09390/391 are untouched.
    for (auto& function : state->Functions)
        function = nullptr;
    if (module) {
        (*reimpl::at<FreeLibraryFn>(reimpl::Import::KERNEL32_FreeLibrary))(module);
        state->Module = nullptr;
    }
}
REIMPL_REPLACE(0x14023b7b0, leaf::Unload_Symbol_Library);

void Clear_Signal_Listener_Map(void* self) {
    engine::signals::Clear_Generator(self);
}
REIMPL_REPLACE(0x140240b50, leaf::Clear_Signal_Listener_Map);

void* Initialize_Float_Quantizer(void* self) {
    auto* quantizer = static_cast<FloatQuantizer*>(self);
    quantizer->Minimum = 0.0f;
    quantizer->Maximum = 0.0f;
    quantizer->Step = 0.0f;
    quantizer->BitCount = 0.0f;
    return self;
}
REIMPL_REPLACE(0x140241890, leaf::Initialize_Float_Quantizer);
}