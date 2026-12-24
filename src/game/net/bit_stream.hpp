#pragma once
// BitStreamClass: bit-granular writer and reader over a byte buffer, used to
// pack network events. RTTI name BitStreamClass; vtable 0x140851bd0 with a
// single slot (Reset). PacketClass derives from it. Positions and limits are
// in bits. Only the fields that the recovered code touches are named; the
// saved-cursor queues at +0x18 and +0x30 retain their recovered layout.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/net/cursor_queue.hpp"

class BitStreamClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140851bd0;

    // Buffer starts at `buffer`, both cursors at bit 0, both limits `bits`
    // (note: bits, not bytes, unlike Attach_Buffer). The two saved-position
    // lists start empty.
    BitStreamClass(std::uint8_t* buffer, int bits);

    // Nonvirtual: Reset remains the sole virtual slot, preserving packet ABI.
    ~BitStreamClass() = default;
    BitStreamClass(const BitStreamClass&) = delete;
    BitStreamClass& operator=(const BitStreamClass&) = delete;
    // Used by the recovered packet destructor, which owns a raw-layout base.
    void Release_Saved_Positions() noexcept;

    // Points the stream at an existing buffer of `bytes` bytes; both cursors
    // return to bit 0 and both limits become bytes * 8.
    void Attach_Buffer(std::uint8_t* buffer, int bytes);

    // Pushes the current cursor onto a saved list (appended at the end).
    // Restore takes back the OLDEST entry (index 0) and removes it, so the
    // lists behave as queues: nested save/restore pairs are not LIFO.
    void Save_Read_Position();
    void Restore_Read_Position();
    void Save_Write_Position();
    void Restore_Write_Position();

    // Vtable slot 0. Zeroes the write-limit bytes of the buffer and rewinds
    // the write cursor. The read cursor is left alone.
    virtual void Reset();

    // Appends the low `bits` bits of `value` (bits in 0..32). Returns false
    // and writes nothing when the write would not end strictly below
    // Write_Limit. Writing 0 bits at an unaligned cursor still ORs the low
    // bits of `value` into the current byte (see the .cpp).
    bool Write_Bits(std::uint32_t value, int bits);

    // Reads `bits` bits (0..32) at the read cursor. Returns 0 without moving
    // the cursor when the read would not end strictly below Read_Limit.
    std::uint32_t Read_Bits(int bits);

    // True when `bits` bits can be written (bits < Write_Limit - Write_Position).
    bool Can_Write_Bits(int bits);
    // True when `bits` bits can be read (bits < Read_Limit - Read_Position).
    bool Can_Read_Bits(int bits);

    // Writes `bits` bits from `source`: 32-bit words first, then whole bytes,
    // then the remaining bits of one final byte. Stops at the first failed
    // write and returns false.
    bool Write_Bit_Block(const std::uint8_t* source, int bits);
    // Reads the same layout into `destination`. Each piece is read as far as
    // the stream allows; the final partial byte is stored even when its read
    // failed (as zero). Returns Read_Position < Read_Limit afterwards.
    bool Read_Bit_Block(std::uint8_t* destination, int bits);

    // Reads an 8-bit length, then that many bytes into `destination`, which
    // gets a terminating zero. Fails when length >= capacity or the bytes do
    // not fit in the remaining read bits. The length is consumed even when
    // the call fails.
    bool Read_Char_Buffer(char* destination, int capacity);
    // Reads an 8-bit length (must be below 0x3ff) and that many bytes, then
    // assigns the result up to the first zero byte.
    bool Read_String(std::string& value);
    // 16-bit-unit counterpart of Read_Char_Buffer.
    bool Read_Wide_Buffer(wchar_t* destination, int capacity);
    // Reads an 8-bit length (must be below 0x7ff) and that many 16-bit units,
    // then assigns the result up to the first zero unit.
    bool Read_Wide_String(std::wstring& value);

    // Writes an 8-bit length, then the bytes of a NUL-terminated string. The
    // length is truncated to 8 bits; longer strings still write all bytes.
    bool Write_CString(const char* value);
    // Same as Write_CString for a std::string (tail-calls it, so the bool
    // result is the same register value).
    bool Write_String(const std::string& value);
    // Writes an 8-bit length, then each character as 16 bits.
    bool Write_Wide_CString(const wchar_t* value);
    // Same as Write_Wide_CString for a std::wstring.
    bool Write_Wide_String(const std::wstring& value);

    // Byte offsets in the original object.
    std::uint8_t* Buffer;                          // +0x08
    std::int32_t Write_Position;                   // +0x10 bit index of the next write
    std::int32_t Read_Position;                    // +0x14 bit index of the next read
    BitStreamCursorQueue Saved_Read_Positions;   // +0x18 saved read cursors
    BitStreamCursorQueue Saved_Write_Positions;  // +0x30 saved write cursors
    std::int32_t Write_Limit;                      // +0x48 writes must end below this bit
    std::int32_t Read_Limit;                       // +0x4c reads must end below this bit
};

static_assert(sizeof(BitStreamClass) == 0x50);
static_assert(offsetof(BitStreamClass, Buffer) == 0x08);
static_assert(offsetof(BitStreamClass, Write_Position) == 0x10);
static_assert(offsetof(BitStreamClass, Read_Position) == 0x14);
static_assert(offsetof(BitStreamClass, Saved_Read_Positions) == 0x18);
static_assert(offsetof(BitStreamClass, Saved_Write_Positions) == 0x30);
static_assert(offsetof(BitStreamClass, Write_Limit) == 0x48);
static_assert(offsetof(BitStreamClass, Read_Limit) == 0x4c);
