#include "game/net/bit_stream.hpp"

#include <cstring>
#include <string>

#include "core/hook.hpp"

namespace {

// The original keeps positions and limits in 32-bit registers; additions
// wrap instead of overflowing.
constexpr std::int32_t Wrap_Add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

constexpr std::int32_t Wrap_Sub(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}

// Low `bits` bits, computed as the original does: 0xffffffff >> ((32 - bits) & 31).
// bits == 0 therefore keeps all 32 bits; the callers rely on that only through
// the quirks noted in their comments.
constexpr std::uint32_t Low_Bits_Mask(int bits) {
    return 0xffffffffu >> ((0x20 - bits) & 0x1f);
}

}  // namespace

BitStreamClass::BitStreamClass(std::uint8_t* buffer, int bits)
    : Buffer(buffer),
      Write_Position(0),
      Read_Position(0),
      Saved_Read_Positions{},
      Saved_Write_Positions{},
      Write_Limit(bits),
      Read_Limit(bits) {
    // The compiler supplies this stream and both queues with owned vtables.
}
REIMPL_CONSTRUCTOR(0x140204360, BitStreamClass, std::uint8_t*, int);

void BitStreamClass::Release_Saved_Positions() noexcept {
    Saved_Write_Positions.Clear();
    Saved_Read_Positions.Clear();
}

void BitStreamClass::Save_Read_Position() {
    Saved_Read_Positions.Append(Read_Position);
}
REIMPL_METHOD(0x140205220, BitStreamClass, Save_Read_Position);

void BitStreamClass::Restore_Read_Position() {
    Read_Position = Saved_Read_Positions.Pop();
}
REIMPL_METHOD(0x140205240, BitStreamClass, Restore_Read_Position);

void BitStreamClass::Save_Write_Position() {
    Saved_Write_Positions.Append(Write_Position);
}
REIMPL_METHOD(0x140205260, BitStreamClass, Save_Write_Position);

void BitStreamClass::Restore_Write_Position() {
    Write_Position = Saved_Write_Positions.Pop();
}
REIMPL_METHOD(0x140205280, BitStreamClass, Restore_Write_Position);

void BitStreamClass::Attach_Buffer(std::uint8_t* buffer, int bytes) {
    Buffer = buffer;
    // One 8-byte store in the original zeroes Write_Position and Read_Position together.
    Write_Position = 0;
    Read_Position = 0;
    // lea eax, [r8*8]: 32-bit multiply, wraps for absurdly large sizes.
    Write_Limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(bytes) * 8u);
    Read_Limit = Write_Limit;
}
REIMPL_METHOD(0x140205200, BitStreamClass, Attach_Buffer);

void BitStreamClass::Reset() {
    // memset(Buffer, 0, Write_Limit >> 3): clears the bytes of the write limit,
    // not the read limit. Write_Position returns to 0; Read_Position is not touched.
    std::memset(Buffer, 0, static_cast<std::size_t>(Write_Limit >> 3));
    Write_Position = 0;
}
REIMPL_METHOD(0x1402047d0, BitStreamClass, Reset);

bool BitStreamClass::Can_Write_Bits(int bits) {
    return bits < Wrap_Sub(Write_Limit, Write_Position);
}
REIMPL_METHOD(0x1402051e0, BitStreamClass, Can_Write_Bits);

bool BitStreamClass::Can_Read_Bits(int bits) {
    return bits < Wrap_Sub(Read_Limit, Read_Position);
}
REIMPL_METHOD(0x1402051c0, BitStreamClass, Can_Read_Bits);

bool BitStreamClass::Write_Bits(std::uint32_t value, int bits) {
    value &= Low_Bits_Mask(bits);

    // Refused unless the write ends strictly below the limit (a write that
    // lands exactly on Write_Limit fails). Nothing is written on failure.
    const std::int32_t end = Wrap_Add(Write_Position, bits);
    if (end >= Write_Limit) {
        return false;
    }

    std::uint8_t* out = Buffer + (Write_Position >> 3);
    const int offset = Write_Position & 7;
    int consumed = 0;
    if (offset != 0) {
        // Fill the rest of the partially used byte. The byte OR happens even
        // when bits == 0, so a zero-bit write at an unaligned cursor ORs the
        // low bits of `value` into that byte. Kept as in the original.
        *out |= static_cast<std::uint8_t>(value << offset);
        ++out;
        consumed = (8 - offset < bits) ? 8 - offset : bits;
        value >>= consumed;
    }

    if (consumed != bits) {
        // Bits still to write after the partial byte. When more than 32 bits
        // remain in the buffer past this point the original ORs a whole
        // 32-bit word; otherwise it ORs one byte at a time. Both give the same
        // bits because the value above `bits` is zero.
        const int remaining = Wrap_Sub(Wrap_Sub(Write_Limit, Write_Position), consumed);
        if (remaining > 32) {
            std::uint32_t word;
            std::memcpy(&word, out, sizeof word);  // unaligned read-modify-write
            word |= value;
            std::memcpy(out, &word, sizeof word);
        } else {
            const int bytes = ((bits - consumed - 1) >> 3) + 1;
            for (int i = 0; i < bytes; ++i) {
                *out |= static_cast<std::uint8_t>(value);
                ++out;
                value >>= 8;
            }
        }
    }

    Write_Position = Wrap_Add(Write_Position, bits);
    return true;
}
REIMPL_METHOD(0x1402046f0, BitStreamClass, Write_Bits);

std::uint32_t BitStreamClass::Read_Bits(int bits) {
    // Refused without moving the cursor unless the read ends strictly below
    // Read_Limit.
    const std::int32_t end = Wrap_Add(Read_Position, bits);
    if (end >= Read_Limit) {
        return 0;
    }

    std::uint32_t value = 0;
    int consumed = 0;
    const std::uint8_t* in = Buffer + (Read_Position >> 3);
    const int offset = Read_Position & 7;
    if (offset != 0) {
        // Bits of the current byte above the cursor. For bits == 0 this value
        // is returned unmasked (the mask is all ones), which the original does.
        value = static_cast<std::uint32_t>(*in) >> offset;
        ++in;
        consumed = (8 - offset < bits) ? 8 - offset : bits;
    }

    if (consumed != bits) {
        const int remaining = Wrap_Sub(Wrap_Sub(Read_Limit, Read_Position), consumed);
        // Bit position within `value` of the next byte from the buffer.
        const int shift = (8 - offset) & 7;
        if (remaining > 32) {
            std::uint32_t word;
            std::memcpy(&word, in, sizeof word);  // unaligned 32-bit load
            value |= word << shift;
        } else {
            const int bytes = ((bits - consumed - 1) >> 3) + 1;
            int position = shift;
            for (int i = 0; i < bytes; ++i) {
                value |= static_cast<std::uint32_t>(*in) << position;
                ++in;
                position += 8;
            }
        }
    }

    Read_Position = end;
    return value & Low_Bits_Mask(bits);
}
REIMPL_METHOD(0x1402043b0, BitStreamClass, Read_Bits);

bool BitStreamClass::Write_Bit_Block(const std::uint8_t* source, int bits) {
    // The count split is the original's: words = bits / 32, bytes = (bits / 8) % 4,
    // then bits % 8 in one final write.
    const int words = bits >> 5;
    const int bytes = (bits >> 3) & 3;
    const int rest = bits & 7;

    const std::uint8_t* in = source;
    for (int i = 0; i < words; ++i) {
        std::uint32_t word;
        std::memcpy(&word, in, sizeof word);
        in += sizeof word;
        if (!Write_Bits(word, 32)) {
            return false;
        }
    }
    for (int i = 0; i < bytes; ++i) {
        if (!Write_Bits(*in, 8)) {
            return false;
        }
        ++in;
    }
    if (rest != 0 && !Write_Bits(*in, rest)) {
        return false;
    }
    return true;
}
REIMPL_METHOD(0x140204620, BitStreamClass, Write_Bit_Block);

bool BitStreamClass::Read_Bit_Block(std::uint8_t* destination, int bits) {
    const int words = bits >> 5;
    const int bytes = (bits >> 3) & 3;
    const int rest = bits & 7;

    std::uint8_t* out = destination;
    for (int i = 0; i < words; ++i) {
        const std::uint32_t word = Read_Bits(32);
        std::memcpy(out, &word, sizeof word);
        out += sizeof word;
    }
    for (int i = 0; i < bytes; ++i) {
        *out = static_cast<std::uint8_t>(Read_Bits(8));
        ++out;
    }
    if (rest != 0) {
        // Stored even when the read was refused (Read_Bits then returns 0).
        *out = static_cast<std::uint8_t>(Read_Bits(rest));
    }
    return Read_Position < Read_Limit;
}
REIMPL_METHOD(0x1402044a0, BitStreamClass, Read_Bit_Block);

bool BitStreamClass::Read_Char_Buffer(char* destination, int capacity) {
    // A null destination fails before anything is read.
    if (destination == nullptr) {
        return false;
    }
    const std::uint32_t length = Read_Bits(8);
    // Must leave room for the terminator, and the bytes must fit in the stream.
    if (static_cast<std::int32_t>(length) >= capacity ||
        static_cast<std::int32_t>(length * 8) > Wrap_Sub(Read_Limit, Read_Position)) {
        return false;
    }
    for (std::uint32_t i = 0; i < length; ++i) {
        destination[i] = static_cast<char>(Read_Bits(8));
    }
    destination[length] = '\0';
    return true;
}
REIMPL_METHOD(0x140204890, BitStreamClass, Read_Char_Buffer);

bool BitStreamClass::Read_String(std::string& value) {
    const std::uint32_t length = Read_Bits(8);
    if (length >= 0x3ff || static_cast<std::int32_t>(length * 8) > Wrap_Sub(Read_Limit, Read_Position)) {
        return false;
    }
    char buffer[0x400];
    for (std::uint32_t i = 0; i < length; ++i) {
        buffer[i] = static_cast<char>(Read_Bits(8));
    }
    buffer[length] = '\0';
    // The original assigns strlen(buffer) characters, so an embedded zero
    // truncates the string even though `length` bytes were read.
    value.assign(buffer, std::strlen(buffer));
    return true;
}
REIMPL_METHOD(0x140204930, BitStreamClass, Read_String);

bool BitStreamClass::Read_Wide_Buffer(wchar_t* destination, int capacity) {
    if (destination == nullptr) {
        return false;
    }
    const std::uint32_t length = Read_Bits(8);
    if (static_cast<std::int32_t>(length) >= capacity ||
        static_cast<std::int32_t>(length * 16) > Wrap_Sub(Read_Limit, Read_Position)) {
        return false;
    }
    for (std::uint32_t i = 0; i < length; ++i) {
        destination[i] = static_cast<wchar_t>(Read_Bits(16));
    }
    destination[length] = L'\0';
    return true;
}
REIMPL_METHOD(0x140204a20, BitStreamClass, Read_Wide_Buffer);

bool BitStreamClass::Read_Wide_String(std::wstring& value) {
    const std::uint32_t length = Read_Bits(8);
    if (length >= 0x7ff || static_cast<std::int32_t>(length * 16) > Wrap_Sub(Read_Limit, Read_Position)) {
        return false;
    }
    // The original reads into a fixed 1024-wchar stack array. Lengths of
    // 1023 and up overrun it there (undefined behavior); this version uses
    // a heap string of the right size, so those lengths are well defined.
    std::wstring buffer(length, L'\0');
    for (std::uint32_t i = 0; i < length; ++i) {
        buffer[i] = static_cast<wchar_t>(Read_Bits(16));
    }
    value.assign(buffer.c_str(), std::wcslen(buffer.c_str()));
    return true;
}
REIMPL_METHOD(0x140204ad0, BitStreamClass, Read_Wide_String);

bool BitStreamClass::Write_CString(const char* value) {
    if (value == nullptr) {
        return false;
    }
    const std::size_t length = std::strlen(value);
    // Needs 8 bits for the length plus 8 bits per character.
    if (Wrap_Sub(Write_Limit, Write_Position) < static_cast<std::int32_t>(length * 8 + 8)) {
        return false;
    }
    if (!Write_Bits(static_cast<std::uint32_t>(length & 0xff), 8)) {
        return false;
    }
    for (std::size_t i = 0; i < length; ++i) {
        Write_Bits(static_cast<std::uint8_t>(value[i]), 8);
    }
    return true;
}
REIMPL_METHOD(0x140204d40, BitStreamClass, Write_CString);

bool BitStreamClass::Write_String(const std::string& value) {
    return Write_CString(value.c_str());
}
REIMPL_METHOD(0x140204e00, BitStreamClass, Write_String);

bool BitStreamClass::Write_Wide_CString(const wchar_t* value) {
    if (value == nullptr) {
        return false;
    }
    const std::size_t length = std::wcslen(value);
    // Needs 8 bits for the length plus 16 bits per character.
    if (Wrap_Sub(Write_Limit, Write_Position) < static_cast<std::int32_t>(length * 16 + 8)) {
        return false;
    }
    if (!Write_Bits(static_cast<std::uint32_t>(length & 0xff), 8)) {
        return false;
    }
    for (std::size_t i = 0; i < length; ++i) {
        Write_Bits(static_cast<std::uint16_t>(value[i]), 16);
    }
    return true;
}
REIMPL_METHOD(0x140204e40, BitStreamClass, Write_Wide_CString);

bool BitStreamClass::Write_Wide_String(const std::wstring& value) {
    return Write_Wide_CString(value.c_str());
}
REIMPL_METHOD(0x1402050f0, BitStreamClass, Write_Wide_String);
