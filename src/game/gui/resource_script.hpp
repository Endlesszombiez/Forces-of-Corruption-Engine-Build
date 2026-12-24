#pragma once
#include "game/statics/msvc_stl.hpp"
#include <string_view>

namespace engine::gui::script
{
struct Define_Node
{
    Define_Node *Next, *Previous;
    game_stl::String Name;
    std::int32_t Number;
    std::uint32_t Padding;
};
struct Define_List
{
    Define_Node *Head;
    std::uint64_t Size;
};
struct Token
{
    std::uint32_t Kind, Padding;
    game_stl::String Text;
    std::uint32_t Number;
    std::uint8_t End_Line, Tail[3];
};
struct Token_Node
{
    Token_Node *Next, *Previous;
    Token Value;
};
struct Token_List
{
    Token_Node *Head;
    std::uint64_t Size;
};
static_assert(sizeof(Define_Node) == 0x38 && offsetof(Define_Node, Number) == 0x30);
static_assert(sizeof(Token) == 0x30 && offsetof(Token, Text) == 8 &&
              offsetof(Token, Number) == 0x28 && offsetof(Token, End_Line) == 0x2c);
static_assert(sizeof(Token_Node) == 0x40 && offsetof(Token_Node, Value) == 0x10);
static_assert(sizeof(Define_List) == 0x10 && sizeof(Token_List) == 0x10);
// Lists borrow an initialized sentinel. These operations own only linked nodes.
void Clear(Define_List &) noexcept;
void Clear(Token_List &) noexcept;
// Complete local list lifetime for the resource loader; the sentinel never
// escapes into persistent GUI state. Noncopyable because links name its address.
template <class Node, class List> class Storage
{
    Node Head{};

  public:
    List Value{&Head, 0};
    Storage() { Head.Next = Head.Previous = &Head; }
    Storage(const Storage &) = delete;
    Storage &operator=(const Storage &) = delete;
    ~Storage() { Clear(Value); }
};
using Define_Storage = Storage<Define_Node, Define_List>;
using Token_Storage = Storage<Token_Node, Token_List>;
std::int32_t Find_Code(const char *);
// Throws invalid_argument on an unterminated quote; no partial token published.
bool Read_Word(game_stl::String &, const char *, std::uint32_t, std::uint32_t &);
// Preserves the legacy entry's position>=limit rejection. File ingestion also
// classifies a final nonempty word at EOF, fixing the former silent token loss.
bool Build_Token(Token &, const game_stl::String &, std::uint32_t limit, std::uint32_t position);
// Define parsing clears first and retains the original global word stream
// (not C preprocessor line/expression rules). Only exhausted operands are syntax
// errors; nonnumeric operands retain decimal atoi prefix behavior, including0.
// Token parsing appends atomically on success.
// Syntax errors throw invalid_argument; allocation errors propagate with cleanup.
void Parse_Defines(std::string_view, Define_List &);
void Parse_Tokens(std::string_view, Token_List &, const Define_List &);
// Missing/unreadable/malformed files return0. Allocation errors propagate.
std::uint32_t Read_Defines(const char *, Define_List &);
std::uint32_t Read_Tokens(const char *, Token_List &, const Define_List &);
} // namespace engine::gui::script
