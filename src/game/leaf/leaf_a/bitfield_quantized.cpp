#include "game/net/float_quantizer.hpp"
// Bit-stream helpers: quantized float fields and a guarded bit-field writer.
// Uses the engine-owned quantizer table and production bit-stream operations.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/bit_stream.hpp"


// Field IDs and widths come from the same owned records used by event decoders.
float leaf::Read_Quantized_Field(void* stream, std::int32_t field) {
    const auto& range = net::Event_Quantizers()[field];
    const auto bits = static_cast<BitStreamClass*>(stream)->Read_Bits(range.Bits);
    return net::Decode_Float_Range(&range, bits);
}
REIMPL_REPLACE(0x140204800, leaf::Read_Quantized_Field);

bool leaf::Write_Quantized_Field(void* stream, float value, std::int32_t field) {
    const auto& range = net::Event_Quantizers()[field];
    const auto encoded = static_cast<std::uint32_t>(net::Encode_Float_Range(&range, value));
    return static_cast<BitStreamClass*>(stream)->Write_Bits(encoded, range.Bits);
}
REIMPL_REPLACE(0x140204bd0, leaf::Write_Quantized_Field);
