#pragma once
#include <bit>
#include <cstdint>
#include <span>

namespace engine::ai::perception_detail {
// Recovered PerceptionFunctionG nodes 180017070..180017a54. The manager
// reports failures; this layer evaluates operands without changing output on
// failure. Lookup and constant nodes are handled by the program executor.
enum class Operation {
    Add, Subtract, Multiply, Divide, Equal, Not_Equal,
    Greater_Equal, Greater, Less_Equal, Less, Negate, Random, Clamp
};
enum class Arithmetic_Result { Success, Stack_Underflow, Divide_By_Zero, Invalid_Clamp_Bounds };
using Random_Range = float (*)(float, float);
constexpr unsigned Operand_Count(Operation operation) noexcept {
    return operation == Operation::Clamp ? 3u : operation == Operation::Negate ? 1u : 2u;
}
inline Arithmetic_Result Evaluate_Arithmetic(Operation operation, std::span<const double> operands,
                                              double& output, Random_Range random) {
    const auto count = Operand_Count(operation);
    if (operands.size() < count) return Arithmetic_Result::Stack_Underflow;
    // Postorder execution consumes the top operands, left to right.
    operands = operands.last(count);
    const double left = operands[0];
    double result;
    if (operation == Operation::Negate) {
        // The native node XORs the sign bit, preserving all NaN payload bits.
        result = std::bit_cast<double>(std::bit_cast<std::uint64_t>(left) ^ (std::uint64_t{1} << 63));
    } else if (operation == Operation::Clamp) {
        const double low = operands[1], high = operands[2];
        if (low > high) return Arithmetic_Result::Invalid_Clamp_Bounds;
        // COMISD/JA followed by MINSD(high,value). The second operand wins
        // on equality or unordered values, including either sign of zero.
        result = low > left ? low : high < left ? high : left;
    } else {
        const double right = operands[1];
        switch (operation) {
        case Operation::Add: result = left + right; break;
        case Operation::Subtract: result = left - right; break;
        case Operation::Multiply: result = left * right; break;
        case Operation::Divide:
            // Native numerator-zero fast path succeeds even for 0/0 or 0/NaN.
            if (left == 0.0) result = 0.0;
            else if (right == 0.0) return Arithmetic_Result::Divide_By_Zero;
            else result = left / right;
            break;
        case Operation::Equal: result = left == right ? 1.0 : 0.0; break;
        case Operation::Not_Equal: result = left != right ? 1.0 : 0.0; break;
        case Operation::Greater_Equal: result = left >= right ? 1.0 : 0.0; break;
        case Operation::Greater: result = left > right ? 1.0 : 0.0; break;
        case Operation::Less_Equal: result = left <= right ? 1.0 : 0.0; break;
        case Operation::Less: result = left < right ? 1.0 : 0.0; break;
        case Operation::Random:
            // Host callback has a float ABI even though the stack holds doubles.
            result = static_cast<double>(random(static_cast<float>(left), static_cast<float>(right)));
            break;
        default: return Arithmetic_Result::Stack_Underflow;
        }
    }
    output = result;
    return Arithmetic_Result::Success;
}
}
