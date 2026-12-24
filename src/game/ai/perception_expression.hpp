#pragma once
#include "perception_arithmetic.hpp"
#include <cctype>
#include <cstdlib>
#include <limits>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace engine::ai::perception_detail {
enum class Expression_Kind { Number, String, Conversion, Lookup, Call, Arithmetic };
struct Expression {
    Expression_Kind Kind = Expression_Kind::Number;
    Operation Operator = Operation::Add;
    double Number = 0;
    std::string Text, Value;
    std::vector<std::string> Path, Parameter_Names;
    std::vector<Expression> Children;
};
struct Parse_Error { std::size_t Offset = 0; std::string Message; };

// Grammar recovered at 1800120b0; numeric recognizer at 18000e850.
// Parsing owns its tree and never mutates the caller's previous tree on failure.
class Expression_Parser {
    std::string_view Source;
    std::size_t Position = 0;
    Parse_Error Failure;
    static bool Alpha(char c) { return std::isalpha(static_cast<unsigned char>(c)) != 0; }
    static bool Alnum(char c) { return std::isalnum(static_cast<unsigned char>(c)) != 0; }
    static bool Digit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }
    void Skip() { while (Position < Source.size() && std::isspace(static_cast<unsigned char>(Source[Position]))) ++Position; }
    bool Fail(const char* message) {
        if (Position >= Failure.Offset) Failure = {Position, message};
        return false;
    }
    bool Take(char c) {
        Skip();
        if (Position == Source.size() || Source[Position] != c) return false;
        ++Position;
        return true;
    }
    bool Name(std::string& name) {
        Skip();
        const auto begin = Position;
        if (Position == Source.size() || !Alpha(Source[Position])) return Fail("Expected identifier");
        ++Position;
        while (Position < Source.size() && (Alnum(Source[Position]) || Source[Position] == '_')) ++Position;
        name.assign(Source.substr(begin, Position - begin));
        return true;
    }
    // The Spirit real recognizer accumulates integer/fraction/exponent digits
    // into doubles and rejects an overflowing digit run before CRT conversion.
    bool Digits() {
        const auto begin = Position;
        double value = 0;
        while (Position < Source.size() && Digit(Source[Position])) {
            const double digit = Source[Position] - '0';
            if (value > 1.7976931348623158e307) return Fail("Number digit run overflow");
            value *= 10;
            if (value > std::numeric_limits<double>::max() - digit) return Fail("Number digit run overflow");
            value += digit;
            ++Position;
        }
        return Position != begin;
    }
    bool Number(Expression& out) {
        Skip();
        const auto begin = Position;
        if (Position < Source.size() && (Source[Position] == '+' || Source[Position] == '-')) ++Position;
        const auto whole_begin = Position;
        const bool whole = Digits();
        if (!whole && Position != whole_begin) return false;
        bool fraction = false;
        if (Position < Source.size() && Source[Position] == '.') {
            ++Position;
            const auto fraction_begin = Position;
            fraction = Digits();
            if (!fraction && Position != fraction_begin) return false;
        }
        if (!whole && !fraction) return Fail("Expected number");
        if (Position < Source.size() && (Source[Position] == 'e' || Source[Position] == 'E')) {
            ++Position;
            if (Position < Source.size() && (Source[Position] == '+' || Source[Position] == '-')) ++Position;
            if (!Digits()) return Fail("Expected exponent digits");
        }
        out.Kind = Expression_Kind::Number;
        out.Text.assign(Source.substr(begin, Position - begin));
        out.Number = std::strtod(out.Text.c_str(), nullptr);
        return true;
    }
    bool String(Expression& out) {
        if (!Take('"')) return Fail("Expected quoted parameter value");
        const auto begin = Position;
        while (Position < Source.size() && (Alnum(Source[Position]) || Source[Position] == '_' || Source[Position] == ' ')) ++Position;
        out.Kind = Expression_Kind::String;
        out.Text.assign(Source.substr(begin, Position - begin));
        // The quote must immediately follow the lexeme; no escapes or skipped
        // whitespace are allowed inside this leaf parser.
        if (Position == Source.size() || Source[Position] != '"') return Fail("Invalid quoted parameter value");
        ++Position;
        return true;
    }
    bool Parameters(Expression& out) {
        // Caller has consumed '{'. Repeated keys are retained in source order.
        do {
            std::string name;
            if (!Name(name) || !Take('=')) return Fail("Expected parameter assignment");
            Expression value;
            Skip();
            if (Position < Source.size() && Source[Position] == '"') {
                if (!String(value)) return false;
            } else if (!Binary(value, 0)) return false;
            out.Parameter_Names.push_back(std::move(name));
            out.Children.push_back(std::move(value));
        } while (Take(','));
        return Take('}') || Fail("Expected closing parameter brace");
    }
    bool Named(Expression& out) {
        std::string name;
        if (!Name(name)) return false;
        if (Take('.')) {
            out.Kind = Expression_Kind::Lookup;
            out.Path.push_back(std::move(name));
            do {
                std::string part;
                if (!Name(part)) return false;
                out.Path.push_back(std::move(part));
            } while (Take('.'));
            return !Take('{') || Parameters(out);
        }
        if (Take('[')) {
            Skip();
            const auto begin = Position;
            if (Position == Source.size() || !Alpha(Source[Position])) return Fail("Expected conversion value");
            ++Position;
            while (Position < Source.size() && (Alnum(Source[Position]) || Source[Position] == '_' || Source[Position] == ' ' || Source[Position] == '|')) ++Position;
            out.Kind = Expression_Kind::Conversion;
            out.Text = std::move(name);
            out.Value.assign(Source.substr(begin, Position - begin));
            return Take(']') || Fail("Expected closing conversion bracket");
        }
        if (Take('(')) {
            out.Kind = Expression_Kind::Call;
            out.Text = std::move(name);
            if (Take(')')) return true;
            do {
                Expression argument;
                if (!Binary(argument, 0)) return false;
                out.Children.push_back(std::move(argument));
            } while (Take(','));
            return Take(')') || Fail("Expected closing function parenthesis");
        }
        return Fail("Expected dotted lookup, conversion, or function call");
    }
    bool Factor(Expression& out) {
        Skip();
        const auto begin = Position;
        if (Number(out)) return true;
        Position = begin;
        out = {};
        if (Position < Source.size() && Alpha(Source[Position])) return Named(out);
        if (Take('(')) return Binary(out, 0) && (Take(')') || Fail("Expected closing expression parenthesis"));
        if (Take('-')) {
            out.Kind = Expression_Kind::Arithmetic;
            out.Operator = Operation::Negate;
            Expression child;
            if (!Factor(child)) return false;
            out.Children.push_back(std::move(child));
            return true;
        }
        return Fail("Expected expression operand");
    }
    bool Operator(unsigned level, Operation& operation) {
        Skip();
        if (Position == Source.size()) return false;
        const auto remaining = Source.substr(Position);
        if (level == 0) {
            constexpr std::pair<std::string_view, Operation> comparisons[] = {
                {"==", Operation::Equal}, {"!=", Operation::Not_Equal}, {">=", Operation::Greater_Equal},
                {"<=", Operation::Less_Equal}, {"<", Operation::Less}, {">", Operation::Greater}};
            for (const auto& [text, op] : comparisons) if (remaining.starts_with(text)) {
                Position += text.size(); operation = op; return true;
            }
        } else if (level == 1) {
            if (Source[Position] == '+') operation = Operation::Add;
            else if (Source[Position] == '-') operation = Operation::Subtract;
            else return false;
            ++Position;
            return true;
        } else {
            if (Source[Position] == '*') operation = Operation::Multiply;
            else if (Source[Position] == '/') operation = Operation::Divide;
            else if (Source[Position] == '#') operation = Operation::Random;
            else return false;
            ++Position;
            return true;
        }
        return false;
    }
    bool Binary(Expression& out, unsigned level) {
        if (!(level == 3 ? Factor(out) : Binary(out, level + 1))) return false;
        if (level == 3) return true;
        Operation operation;
        while (Operator(level, operation)) {
            Expression right;
            if (!Binary(right, level + 1)) return false;
            Expression combined;
            combined.Kind = Expression_Kind::Arithmetic;
            combined.Operator = operation;
            combined.Children.push_back(std::move(out));
            combined.Children.push_back(std::move(right));
            out = std::move(combined);
        }
        return true;
    }
public:
    explicit Expression_Parser(std::string_view source) : Source(source.substr(0, source.find('\0'))) {}
    bool Parse(Expression& output, Parse_Error& error) {
        Expression result;
        if (!Binary(result, 0)) { error = Failure; return false; }
        Skip();
        if (Position != Source.size()) {
            Fail("Unexpected trailing expression text"); error = Failure; return false;
        }
        output = std::move(result);
        error = {};
        return true;
    }
};
inline bool Parse_Expression(std::string_view source, Expression& output, Parse_Error& error) {
    return Expression_Parser(source).Parse(output, error);
}
}
