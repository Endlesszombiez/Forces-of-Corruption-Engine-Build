#include "enhancements.hpp"
#include "dialog_frame.hpp"
#include "pushbutton.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include <algorithm>
#include <vector>

namespace engine::ui::enhancements {
// Work only on a private dialog copy before its normal rebuild and fade.
// Keep the template and every existing control identity intact.
void Add_Button(Dialog& dialog) {
    const bool main = dialog.Position == 2;
    const std::string backName(main ? "IDC_OK_MAIN" : "IDC_OK_IN_GAME");
    auto* back = static_cast<Gadget*>(leaf::Find_Entry_By_Name(&dialog, &backName));
    if (!back || back->Vtable != Pushbutton_Table()) return;

    struct Node { game_stl::ListNode Links; Gadget* Value; };
    std::vector<Gadget*> column;
    auto* head = dialog.Children.Head;
    for (auto* node = head->Next; node != head; node = node->Next) {
        auto* button = reinterpret_cast<Node*>(node)->Value;
        if (button->Vtable != Pushbutton_Table()) continue;
        if (std::string_view(button->Name.c_str(), button->Name.Size) == ButtonName) return;
        if (button->Pixels[0] == back->Pixels[0] && button->Pixels[2] == back->Pixels[2] &&
            button->Pixels[1] < back->Pixels[1]) column.push_back(button);
    }
    if (column.empty()) return;
    std::sort(column.begin(), column.end(), [](auto* a, auto* b) { return a->Pixels[1] < b->Pixels[1]; });
    // The stock front-end column has room below Back for a little extra spacing.
    const bool stock = main && column.front()->Pixels[1] == 526 && back->Pixels[1] == 706;
    const int top = column.front()->Pixels[1] - (stock ? 6 : 0);
    const int span = back->Pixels[1] + (stock ? 18 : 0) - top;
    const int slots = static_cast<int>(column.size()) + 1;
    for (auto* button : column)
        if (span / slots < button->Pixels[3]) return;

    auto destroy = [](void* p) { Delete_Pushbutton(p,1); };
    std::unique_ptr<void,decltype(destroy)> owned(Clone_Pushbutton(column.back()), destroy);
    auto* added = static_cast<Gadget*>(owned.get());
    added->Id = 0x464f4301;
    leaf::Assign_String_TA(&added->Name, ButtonName, sizeof(ButtonName)-1);
    // The caption is provided by the engine after the stock localization pass.
    added->Text.Size = 0;
    (added->Text.Capacity >= 8 ? added->Text.Pointer : added->Text.Buffer)[0] = 0;
    column.push_back(added);
    for (int i = 0; i < slots; ++i) {
        column[i]->Pixels[1] = top + (span*i + slots/2) / slots;
        Refresh_Dialog_Child(dialog, column[i], false, 0);
    }
    back->Pixels[1] = top + span;
    Refresh_Dialog_Child(dialog, back, false, 0);
    leaf::Reset_Owner_Span_SG(added, &dialog);
    auto* node = static_cast<Node*>(game_stl::Game_New(sizeof(Node)));
    node->Value = added;
    node->Links = {head, head->Prev};
    head->Prev->Next = &node->Links;
    head->Prev = &node->Links;
    ++dialog.Children.Size;
    owned.release();
}
}
