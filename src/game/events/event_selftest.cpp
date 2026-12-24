#include "game/net/float_quantizer.hpp"
// Differential self-test for event Pack/Unpack and BitStreamClass (neither
// runs in a single-player game). reimpl.ini "selftest=events" writes
// reimpl_selftest_events.txt beside the executable. Run it once with the
// replacements and once with the event Pack/Unpack and BitStreamClass
// addresses disabled; the two files must be identical.
//
// Every call goes through an original address (factories and Pack/Unpack
// through the original vtables, the bit stream through its original entry
// points), so the disable= lines decide which implementation runs.
#include <windows.h>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#include "core/hook.hpp"
#include "game/events/event.hpp"

namespace {

// The global factory registry, a DynamicVectorClass<BaseEventFactoryClass*>
// created by the first factory (0x140512930), reached through 0x140b36bb8.
struct FactoryRegistry {
    void* VTable;
    void** Vector;
    std::int32_t ActiveCount;
    std::int32_t VectorMax;
};

// The original's BitStreamClass (0x50 bytes), driven only through original
// addresses here.
struct StreamBytes {
    void* VTable;
    std::uint8_t* Buffer;
    std::int32_t Write_Position;
    std::int32_t Read_Position;
    std::uint8_t Rest[0x38];
};
static_assert(sizeof(StreamBytes) == 0x50);

constexpr std::uintptr_t kRegistry = 0x140b36bb8;
constexpr std::uintptr_t kCrtHeap = 0x140b3cc00;         // the game CRT's heap handle
constexpr int kStreamBits = 0x4000;

using CreateFn = void* (*)(void* factory);
using PackFn = bool (*)(void* event, void* stream);

void** vtable_of(void* object) { return *static_cast<void***>(object); }

// Pseudo-random small values: valid as counts, ids and bit patterns, and
// never valid as pointers (a garbage pointer faults inside the guard in both
// runs alike).
std::uint32_t next(std::uint32_t& state) {
    state = state * 1664525u + 1013904223u;
    return (state >> 16) & 0x3f;
}

// In a freshly created event the only pointers are vtables (image addresses);
// padding holds leftover heap bytes, so it is filled like any field.
bool is_image_pointer(std::uint64_t value) {
    const std::uint64_t base = reimpl::image_base();
    return value >= base && value < base + 0x2000000;
}

// After Unpack, heap pointers (strings, vectors) differ between runs.
bool is_heap_pointer(std::uint64_t value) { return value >= 0x10000000000ull && value < 0x800000000000ull; }

int guarded_create(void* factory, void** event) {
    __try {
        *event = reinterpret_cast<CreateFn>(vtable_of(factory)[0])(factory);
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return static_cast<int>(GetExceptionCode());
    }
}

int guarded_slot(void* event, int slot, void* stream, bool* ok) {
    __try {
        *ok = reinterpret_cast<PackFn>(vtable_of(event)[slot])(event, stream);
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return static_cast<int>(GetExceptionCode());
    }
}

int guarded_read_bits(void* stream, int bits) {
    __try {
        reimpl::call<std::uint32_t>(0x1402043b0, stream, bits);
        return 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return static_cast<int>(GetExceptionCode());
    }
}

void open_stream(StreamBytes* stream, std::uint8_t* buffer) {
    reimpl::call<void*>(0x140204360, stream, buffer, kStreamBits);  // BitStreamClass(buffer, bits)
}

// Writes the event's 32-bit words from PlayerID on, skipping pointer-sized
// values (heap addresses differ between runs) and the scheduled-event target
// vector.
void dump_fields(FILE* out, const std::uint8_t* event, std::size_t size, bool scheduled) {
    for (std::size_t offset = 0x24; offset + 4 <= size; offset += 4) {
        if (scheduled && offset >= 0x30 && offset < 0x48) continue;
        std::uint64_t qword = 0;
        std::memcpy(&qword, event + (offset & ~std::size_t{7}), (offset & ~std::size_t{7}) + 8 <= size ? 8 : 4);
        if (is_image_pointer(qword)) {
            std::fprintf(out, " img");
            continue;
        }
        if (is_heap_pointer(qword)) {
            std::fprintf(out, " ptr");
            continue;
        }
        std::uint32_t value;
        std::memcpy(&value, event + offset, 4);
        std::fprintf(out, " %x", value);
    }
}

// Qwords a constructor sets to a vtable (embedded sub-objects) must survive
// the fill. A fresh allocation can also hold stale vtable pointers of freed
// objects, which differ between runs, so a qword counts as a vtable only when
// a second fresh instance (created while the first is still alive) holds the
// same image pointer at the same offset.
std::vector<bool> vtable_qwords(const std::uint8_t* first, const std::uint8_t* second, std::size_t size) {
    std::vector<bool> keep(size / 8, false);
    for (std::size_t q = 0; q < keep.size(); ++q) {
        std::uint64_t a = 0;
        std::uint64_t b = 0;
        std::memcpy(&a, first + q * 8, 8);
        std::memcpy(&b, second + q * 8, 8);
        keep[q] = a == b && is_image_pointer(a);
    }
    return keep;
}

void fill_fields(std::uint8_t* event, std::size_t size, bool scheduled, const std::vector<bool>& keep,
                 std::uint32_t seed) {
    for (std::size_t offset = 0x24; offset + 4 <= size; offset += 4) {
        if (scheduled && offset >= 0x30 && offset < 0x48) continue;
        if (offset / 8 < keep.size() && keep[offset / 8]) continue;
        const std::uint32_t value = next(seed);
        std::memcpy(event + offset, &value, 4);
    }
}

void run_event_selftest() {
    // The quantized-field table (0x140b09c40, 16-byte records, bit count at
    // +0xc) is filled some time after startup; until then position events
    // pack 0-bit fields. The menu can also clear it again while the test
    // runs, so wait for fields 1-3 (up to 60 s) before every event type.
    const auto* table = reinterpret_cast<std::uint8_t*>(net::Event_Quantizers().data());
    auto table_ready = [table] {
        for (int field = 1; field <= 3; ++field) {
            if (*reinterpret_cast<const volatile std::int32_t*>(table + field * 0x10 + 0xc) == 0) return false;
        }
        return true;
    };
    auto wait_for_table = [&table_ready] {
        int waited = 0;
        for (; waited < 600 && !table_ready(); ++waited) Sleep(100);
        return waited;
    };
    const int first_wait = wait_for_table();
    FILE* out = _wfopen(reimpl::game_path(L"reimpl_selftest_events.txt").c_str(), L"w");
    if (!out) return;
    // '#' lines are not compared (selftest.ps1 drops them).
    std::fprintf(out, "# quantized table ready after %d ms\n", first_wait * 100);
    auto* registry = *reimpl::at<FactoryRegistry*>(kRegistry);
    HANDLE heap = *reimpl::at<HANDLE>(kCrtHeap);
    if (registry == nullptr) {
        std::fprintf(out, "no factory registry\n");
        std::fclose(out);
        return;
    }
    // Exercise the normal seven-bit player protocol in both differential runs.
    ScheduledEventClass native_scheduled;
    const void* native_int_vtable = *reinterpret_cast<void**>(&native_scheduled.Targets);
    const void* int_vector_vtable = reimpl::at<void>(ScheduledEventClass::kIntVectorVTable);

    for (std::int32_t i = 0; i < registry->ActiveCount; ++i) {
        void* factory = registry->Vector[i];
        if (const int waited = wait_for_table(); waited != 0) {
            std::fprintf(out, "# quantized table cleared; ready again after %d ms\n", waited * 100);
        }
        void* event = nullptr;
        if (int code = guarded_create(factory, &event); code != 0 || event == nullptr) {
            std::fprintf(out, "factory %d: create fault %x\n", i, code);
            continue;
        }
        auto* bytes = static_cast<std::uint8_t*>(event);
        const std::size_t size = HeapSize(heap, 0, event);
        const std::int32_t type = static_cast<EventClass*>(event)->Type;
        const bool scheduled = size >= 0x48 && (*reinterpret_cast<void**>(bytes + 0x30) == int_vector_vtable || *reinterpret_cast<void**>(bytes + 0x30) == native_int_vtable);
        std::fprintf(out, "event type %d size %zx%s\n", type, size, scheduled ? " scheduled" : "");
        void* probe = nullptr;
        if (guarded_create(factory, &probe) != 0 || probe == nullptr) {
            std::fprintf(out, "  probe create fault\n");
            continue;
        }
        const std::vector<bool> keep = vtable_qwords(bytes, static_cast<std::uint8_t*>(probe),
                                                     (std::min)(size, HeapSize(heap, 0, probe)));

        // Three rounds with different field values.
        for (std::uint32_t round = 0; round < 3; ++round) {
            const std::uint32_t seed = static_cast<std::uint32_t>(type) * 7919u + round * 104729u;
            fill_fields(bytes, size, scheduled, keep, seed);
            std::uint8_t buffer[kStreamBits / 8 + 16] = {};
            StreamBytes writer;
            open_stream(&writer, buffer);
            bool packed = false;
            const int pack_fault = guarded_slot(event, 5, &writer, &packed);
            std::fprintf(out, "  round %u pack %d fault %x bits %d:", round, packed, pack_fault, writer.Write_Position);
            const int written = writer.Write_Position < 0 ? 0 : (writer.Write_Position + 7) / 8;
            for (int b = 0; b < written && b < kStreamBits / 8; ++b) std::fprintf(out, " %02x", buffer[b]);
            std::fprintf(out, "\n");

            void* copy = nullptr;
            if (guarded_create(factory, &copy) != 0 || copy == nullptr) continue;
            // Deterministic contents for the fields Unpack does not write.
            fill_fields(static_cast<std::uint8_t*>(copy), size, scheduled, keep, seed ^ 0x5a5a5a5au);
            StreamBytes reader;
            open_stream(&reader, buffer);
            const int skip_fault = guarded_read_bits(&reader, events::kEventTypeBits);
            bool unpacked = false;
            const int unpack_fault = guarded_slot(copy, 6, &reader, &unpacked);
            std::fprintf(out, "  round %u unpack %d fault %x/%x read %d:", round, unpacked, skip_fault, unpack_fault,
                         reader.Read_Position);
            dump_fields(out, static_cast<std::uint8_t*>(copy), size, scheduled);
            std::fprintf(out, "\n");
        }
        std::fflush(out);
    }
    std::fclose(out);
}

}  // namespace

REIMPL_SELFTEST("events", run_event_selftest);
