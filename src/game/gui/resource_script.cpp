#include "game/gui/resource_script.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/io/file_class.hpp"
#include "game/io/logging.hpp"
#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>

namespace engine::gui::script
{
namespace
{
struct Keyword
{
    const char *Text;
    std::int32_t Code;
};
constexpr Keyword Keywords[] = {{"DS_SETFONT", 33},
                                {"DS_MODALFRAME", 33},
                                {"DS_FIXEDSYS", 33},
                                {"DS_CENTER", 33},
                                {"WS_POPUP", 34},
                                {"WS_CAPTION", 34},
                                {"WS_SYSMENU", 34},
                                {"WS_BORDER", 34},
                                {"WS_VSCROLL", 34},
                                {"WS_TABSTOP", 34},
                                {"DIALOGEX", 11},
                                {"STYLE", 12},
                                {"CAPTION", 13},
                                {"FONT", 14},
                                {"BEGIN", 15},
                                {"END", 16},
                                {"DEFPUSHBUTTON", 17},
                                {"PUSHBUTTON", 17},
                                {"LTEXT", 18},
                                {"RTEXT", 18},
                                {"CTEXT", 18},
                                {"EDITTEXT", 19},
                                {"COMBOBOX", 20},
                                {"LISTBOX", 21},
                                {"SCROLLBAR", 22},
                                {"GROUPBOX", 32},
                                {"CONTROL", 23},
                                {"\"Button\"", 25},
                                {"\"msctls_trackbar32\"", 26},
                                {"\"SysListView32\"", 27},
                                {"\"msctls_progress32\"", 28},
                                {"\"IMEEditBox\"", 29},
                                {"\"IMELocaleIndicator\"", 30},
                                {"\"PETROGLYPH_DIALOG_IMAGE\"", 31},
                                {"BS_AUTOCHECKBOX", 35},
                                {"BS_AUTORADIOBUTTON", 35},
                                {"BS_PUSHLIKE", 35},
                                {"BS_LEFT", 35},
                                {"BS_RIGHT", 35},
                                {"BS_CENTER", 35},
                                {"ES_AUTOHSCROLL", 36},
                                {"ES_CENTER", 36},
                                {"ES_RIGHT", 36},
                                {"CBS_DROPDOWN", 37},
                                {"CBS_SORT", 37},
                                {"LBS_SORT", 38},
                                {"LBS_NOINTEGRALHEIGHT", 38},
                                {"SBS_VERT", 39},
                                {"TBS_VERT", 40},
                                {"TBS_BOTH", 40},
                                {"TBS_NOTICKS", 40},
                                {"LVS_ALIGNLEFT", 41},
                                {"LANGUAGE", 42},
                                {"LANG_ENGLISH", 42},
                                {"SUBLANG_ENGLISH_US", 42},
                                {"GUIDELINES", 43}};
static_assert(std::size(Keywords) == 56);
struct String_Owner
{
    game_stl::String Value{};
    String_Owner() { Value.Capacity = 15; }
    ~String_Owner() { game_stl::Tidy(&Value); }
};
struct Token_Owner
{
    Token Value{};
    Token_Owner() { Value.Text.Capacity = 15; }
    ~Token_Owner() { game_stl::Tidy(&Value.Text); }
};
void Assign(game_stl::String &out, std::string_view text)
{
    leaf::Assign_String_TA(&out, text.data(), text.size());
}
bool Delimiter(char c) { return c == ' ' || c == '\t' || c == ','; }
template <class List> void Commit(List &target, List &staged)
{
    if (!staged.Size)
        return;
    if (target.Size > std::numeric_limits<std::uint64_t>::max() - staged.Size)
        throw std::length_error("GUI script list too long");
    auto *first = staged.Head->Next;
    auto *last = staged.Head->Previous;
    auto *previous = target.Head->Previous;
    previous->Next = first;
    first->Previous = previous;
    last->Next = target.Head;
    target.Head->Previous = last;
    target.Size += staged.Size;
    staged.Head->Next = staged.Head->Previous = staged.Head;
    staged.Size = 0;
}
void Append(Define_List &list, std::string_view name, std::int32_t number)
{
    auto *node = static_cast<Define_Node *>(game_stl::Game_New(sizeof(Define_Node)));
    *node = {};
    node->Name.Capacity = 15;
    try
    {
        Assign(node->Name, name);
    }
    catch (...)
    {
        game_stl::Game_Delete(node, sizeof(*node));
        throw;
    }
    node->Number = number;
    node->Next = list.Head;
    node->Previous = list.Head->Previous;
    node->Previous->Next = node;
    list.Head->Previous = node;
    ++list.Size;
}
void Append(Token_List &list, const Token &value)
{
    auto *node = static_cast<Token_Node *>(game_stl::Game_New(sizeof(Token_Node)));
    *node = {};
    node->Value.Text.Capacity = 15;
    try
    {
        Assign(node->Value.Text, {value.Text.c_str(), static_cast<std::size_t>(value.Text.Size)});
    }
    catch (...)
    {
        game_stl::Game_Delete(node, sizeof(*node));
        throw;
    }
    node->Value.Kind = value.Kind;
    node->Value.Number = value.Number;
    node->Value.End_Line = value.End_Line;
    node->Next = list.Head;
    node->Previous = list.Head->Previous;
    node->Previous->Next = node;
    list.Head->Previous = node;
    ++list.Size;
}
bool Classify(Token &out, const game_stl::String &source)
{
    out.Kind = 0;
    out.Number = 0;
    out.End_Line = 0;
    Assign(out.Text, {});
    const char *data = source.c_str();
    const auto size = source.Size;
    if (!size)
        return false;
    const unsigned char first = static_cast<unsigned char>(data[0]);
    if (size >= 2 && first == '/' && data[1] == '/')
    {
        out.Kind = 1;
        out.End_Line = 1;
        return true;
    }
    if (first == '+' || first == '-' || (first >= '0' && first <= '9'))
    {
        out.Kind = 2;
        if (size >= 2 && first == '0' && (data[1] == 'x' || data[1] == 'X'))
            std::sscanf(data, "%x", &out.Number);
        else
        {
            int number = 0;
            std::sscanf(data, "%d", &number);
            out.Number = static_cast<std::uint32_t>(number);
        }
        return true;
    }
    if (first == '"')
    {
        out.Kind = Find_Code(data);
        if (!out.Kind)
        {
            out.Kind = 3;
            const auto count = size >= 2 ? size - 2 : 0;
            Assign(out.Text, {data + 1, static_cast<std::size_t>(count)});
        }
        else
            Assign(out.Text, {data, static_cast<std::size_t>(size)});
        return true;
    }
    if (foundation::Compare_Case_Insensitive(data, "#define") == 0)
    {
        out.Kind = 4;
        return true;
    }
    switch (first)
    {
    case '#':
        out.Kind = 5;
        out.End_Line = 1;
        return true;
    case '|':
        out.Kind = 7;
        return true;
    case ',':
        out.Kind = 6;
        return true;
    case 13:
        out.Kind = 8;
        return true;
    case 10:
        out.Kind = 9;
        return true;
    default:
        break;
    }
    if (first >= 'A' && first <= 'Z')
    {
        out.Kind = Find_Code(data);
        Assign(out.Text, {data, static_cast<std::size_t>(size)});
        return true;
    }
    engine::logging::Write_Debug(
        (std::string("Warning: Unknown token to build, std::wstring = ") + data + "\n").c_str());
    return false;
}
struct Buffer_Delete
{
    void operator()(char *p) const noexcept { foundation::Deallocate(p); }
};
using Buffer = std::unique_ptr<char, Buffer_Delete>;
bool Load(const char *filename, Buffer &data, std::uint32_t &size)
{
    FileClass file(filename);
    if (!file.FileClass::Open(0, false))
        return false;
    size = file.FileClass::Size();
    if (size > INT_MAX)
        return false; // FileClass's Read result is signed32.
    data.reset(static_cast<char *>(foundation::Allocate(static_cast<std::size_t>(size) + 1)));
    if (file.FileClass::Read(data.get(), size) != static_cast<int>(size))
        return false;
    data.get()[size] = 0;
    return file.FileClass::Close();
}
} // namespace
std::int32_t Find_Code(const char *text)
{
    if (std::strstr(text, "IDD_"))
        return 10;
    if (std::strstr(text, "IDC_"))
        return 24;
    for (const auto &entry : Keywords)
        if (std::strcmp(text, entry.Text) == 0)
            return entry.Code;
    return 0;
}
void Clear(Define_List &list) noexcept
{
    for (auto *node = list.Head->Next; node != list.Head;)
    {
        auto *next = node->Next;
        game_stl::Tidy(&node->Name);
        game_stl::Game_Delete(node, sizeof(*node));
        node = next;
    }
    list.Head->Next = list.Head->Previous = list.Head;
    list.Size = 0;
}
void Clear(Token_List &list) noexcept
{
    for (auto *node = list.Head->Next; node != list.Head;)
    {
        auto *next = node->Next;
        game_stl::Tidy(&node->Value.Text);
        game_stl::Game_Delete(node, sizeof(*node));
        node = next;
    }
    list.Head->Next = list.Head->Previous = list.Head;
    list.Size = 0;
}
bool Read_Word(game_stl::String &output, const char *text, std::uint32_t length,
               std::uint32_t &position)
{
    Assign(output, {});
    while (position < length && Delimiter(text[position]))
        ++position;
    if (position >= length)
        return false;
    const auto start = position;
    if (text[position] == '"')
    {
        ++position;
        while (position < length && text[position] != '"')
            ++position;
        if (position == length)
            throw std::invalid_argument("Unterminated GUI resource quote");
        ++position;
        Assign(output, {text + start, position - start});
    }
    else
    {
        while (position < length)
        {
            const char c = text[position];
            if (Delimiter(c))
                break;
            if (c == '\r' || c == '\n')
                break;
            ++position;
            if (c == '"')
            {
                Assign(output, {text + start, position - start});
                return true;
            }
        }
        Assign(output, {text + start, position - start});
        if (position < length && (text[position] == '\r' || text[position] == '\n'))
            ++position;
    }
    return true;
}
bool Build_Token(Token &token, const game_stl::String &word, std::uint32_t limit,
                 std::uint32_t position)
{
    if (position >= limit)
    {
        token.Kind = 0;
        token.Number = 0;
        token.End_Line = 0;
        Assign(token.Text, {});
        return false;
    }
    return Classify(token, word);
}
void Parse_Defines(std::string_view input, Define_List &target)
{
    Clear(target);
    Define_Storage stage;
    const auto nul = input.find('\0');
    if (nul != input.npos)
        input = input.substr(0, nul);
    auto next = [&]()
    {
        const auto start = input.find_first_not_of(" ,\t\n");
        if (start == input.npos)
        {
            input = {};
            return std::string_view{};
        }
        input.remove_prefix(start);
        const auto end = input.find_first_of(" ,\t\n");
        const auto word = input.substr(0, end);
        input.remove_prefix(word.size());
        return word;
    };
    String_Owner local;
    for (auto word = next(); !word.empty(); word = next())
    {
        Assign(local.Value, word);
        if (foundation::Compare_Case_Insensitive(local.Value.c_str(), "#define"))
            continue;
        const auto name = next();
        const auto number = next();
        if (name.empty() || number.empty())
            throw std::invalid_argument("Incomplete GUI define");
        Assign(local.Value, number);
        Append(stage.Value, name, foundation::Parse_Integer(local.Value.c_str()));
    }
    Commit(target, stage.Value);
}
void Parse_Tokens(std::string_view input, Token_List &target, const Define_List &names)
{
    if (input.size() > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("GUI script too long");
    Token_Storage stage;
    String_Owner word;
    Token_Owner token;
    std::uint32_t position = 0;
    const auto length = static_cast<std::uint32_t>(input.size());
    while (Read_Word(word.Value, input.data(), length, position))
    {
        if (!word.Value.Size)
            continue;
        Classify(token.Value, word.Value); // Includes a real word ending exactly at EOF.
        auto &value = token.Value;
        if (value.Kind == 1 || value.Kind == 5)
        {
            while (position < length && input[position] != '\n')
                ++position;
        }
        else if (value.Kind == 10 || value.Kind == 24)
        {
            value.Number = 0xffffffff;
            for (auto *it = names.Head->Next; it != names.Head; it = it->Next)
                if (it->Name.Size == value.Text.Size &&
                    !std::memcmp(it->Name.c_str(), value.Text.c_str(), it->Name.Size))
                {
                    value.Number = static_cast<std::uint32_t>(it->Number);
                    break;
                }
        }
        if (!value.End_Line)
            Append(stage.Value, value);
        if (value.Kind == 43)
            break;
    }
    Commit(target, stage.Value);
}
std::uint32_t Read_Defines(const char *filename, Define_List &target)
{
    Clear(target);
    Buffer buffer;
    std::uint32_t size = 0;
    if (!Load(filename, buffer, size))
        return 0;
    try
    {
        Parse_Defines({buffer.get(), size}, target);
        return 1;
    }
    catch (const std::invalid_argument &)
    {
        return 0;
    }
}
std::uint32_t Read_Tokens(const char *filename, Token_List &target, const Define_List &names)
{
    Buffer buffer;
    std::uint32_t size = 0;
    if (!Load(filename, buffer, size))
        return 0;
    try
    {
        Parse_Tokens({buffer.get(), size}, target, names);
        return 1;
    }
    catch (const std::invalid_argument &)
    {
        return 0;
    }
}
} // namespace engine::gui::script
