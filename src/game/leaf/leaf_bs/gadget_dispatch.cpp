#include "game/ui/custom_image.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstring>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"

namespace {
// Original class/message names unknown. These messages match the records
// consumed by GUIGadgetListboxClass and GUIGadgetTrackbarSliderClass slot14.
struct GadgetMessage {
    std::int32_t Type;
    std::uint32_t Sender;
    std::uint32_t Value;
    std::uint8_t Flag;
    std::uint8_t Unknown0D[3];
    std::uint32_t First;
    std::uint32_t Second;
    float Scalar;
    std::uint8_t Unknown1C[4];
    std::wstring Text;
    GadgetMessage(std::int32_t type, std::uint8_t flag)
        : Type(type), Sender(0), Value(0), Flag(flag), First(0), Second(0), Scalar(0.0f), Text() {}
    ~GadgetMessage() {
        Sender = 0; Value = 0; Flag = 0; First = 0; Second = 0; Scalar = 0.0f;
        Type = -1; Text.clear();
    }
};
static_assert(offsetof(GadgetMessage, Type) == 0);
static_assert(offsetof(GadgetMessage, Sender) == 4);
static_assert(offsetof(GadgetMessage, Value) == 8);
static_assert(offsetof(GadgetMessage, Flag) == 0xc);
static_assert(offsetof(GadgetMessage, First) == 0x10);
static_assert(offsetof(GadgetMessage, Second) == 0x14);
static_assert(offsetof(GadgetMessage, Scalar) == 0x18);
static_assert(offsetof(GadgetMessage, Text) == 0x20);
static_assert(sizeof(GadgetMessage) == 0x40);
struct GadgetInterface {
    virtual void Slot00() = 0; virtual void Slot01() = 0;
    virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Handle_Message(GadgetMessage* message) = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Set_Text_Colors(const std::wstring* text, const float* first, const float* second) = 0;
};
struct Entry { std::int32_t Id; std::uint8_t Unknown04[0xdc]; std::uint8_t Disabled; };
struct EntryNode { EntryNode* Next; EntryNode* Previous; Entry* Value; };
struct EntryOwner { std::uint8_t Unknown00[0x90]; EntryNode* Head; std::uint64_t Count; };
static_assert(offsetof(Entry, Id) == 0);
static_assert(offsetof(Entry, Disabled) == 0xe0);
static_assert(offsetof(EntryNode, Value) == 0x10);
static_assert(offsetof(EntryOwner, Head) == 0x90);
static_assert(offsetof(EntryOwner, Count) == 0x98);
GadgetInterface* Find_Gadget(void* object, std::int32_t id, const std::string* key) {
    auto* self = static_cast<EntryOwner*>(object);
    if (self->Count == 0) return nullptr;
    for (auto* node = self->Head->Next; node != self->Head; node = node->Next) {
        Entry* entry = node->Value;
        if (entry->Disabled == 0 && entry->Id == id)
            return static_cast<GadgetInterface*>(leaf::Find_Entry_By_Name(entry, key));
    }
    return nullptr;
}
void Dispatch_Flag(void* object, std::int32_t id, const std::string* key, std::uint8_t flag, std::int32_t kind) {
    if (auto* gadget = Find_Gadget(object, id, key)) {
        GadgetMessage message(kind, flag);
        gadget->Handle_Message(&message);
    }
}
}
namespace leaf {
void Dispatch_Gadget_Flag22_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag) {
    Dispatch_Flag(self, id, key, flag, 0x16);
}
REIMPL_REPLACE(0x1401c0d30, Dispatch_Gadget_Flag22_BS);
void Dispatch_Gadget_Flag28_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag, std::uint8_t first, std::uint8_t second) {
    if (auto* gadget = Find_Gadget(self, id, key)) {
        GadgetMessage message(0x1c, flag);
        message.First = first; message.Second = second;
        gadget->Handle_Message(&message);
    }
}
REIMPL_REPLACE(0x1401c24e0, Dispatch_Gadget_Flag28_BS);
void Set_Gadget_Image_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::string* image, const float* color, std::int32_t kind, std::uint8_t all) {
    if (image->empty()) return;
    if (auto* gadget = engine::ui::Find_Named_Control(self, id, key))
        engine::ui::Select_Custom_Image(gadget, image, color, static_cast<std::uint32_t>(kind), all);
}
REIMPL_REPLACE(0x1401c39f0, Set_Gadget_Image_By_Name_BS);
void Wrap_Gadget_Text_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::wstring* text, std::vector<std::wstring>* output) {
    output->clear();
    if (text->empty()) return;
    if (auto* gadget = Find_Gadget(self, id, key))
        leaf::Wrap_Gadget_Text_TY(gadget, text, output);
}
REIMPL_REPLACE(0x1401c3f50, Wrap_Gadget_Text_By_Name_BS);
void Dispatch_Gadget_Flag21_BS(void* self, std::int32_t id, const std::string* key, std::uint8_t flag) {
    Dispatch_Flag(self, id, key, flag, 0x15);
}
REIMPL_REPLACE(0x1401c7560, Dispatch_Gadget_Flag21_BS);
void Set_Gadget_Text_Color_By_Name_BS(void* self, std::int32_t id, const std::string* key, const std::wstring* text, const float* color) {
    if (auto* gadget = Find_Gadget(self, id, key)) {
        float copy[4];
        Copy_Float4(copy, color);
        gadget->Set_Text_Colors(text, copy, copy);
        tiny::Do_Nothing();
    }
}
REIMPL_REPLACE(0x1401c8f10, Set_Gadget_Text_Color_By_Name_BS);
void Dispatch_Gadget_Float23_BS(void* self, std::int32_t id, const std::string* key, float value) {
    if (auto* gadget = Find_Gadget(self, id, key)) {
        GadgetMessage message(0x17, 0);
        message.Scalar = value;
        gadget->Handle_Message(&message);
    }
}
REIMPL_REPLACE(0x1401c9080, Dispatch_Gadget_Float23_BS);
}
