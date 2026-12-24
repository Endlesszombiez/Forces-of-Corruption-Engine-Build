#include "game/simulation/frame_synchronizer.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <new>
#include <bit>
#include <xmmintrin.h>

LocomotorSubObject::LocomotorSubObject(const LocomotorSubObject& other)
    : Keys(other.Keys), Words(other.Words), Value_30(other.Value_30),
      Value_34(other.Value_34), Value_38(other.Value_38), Value_3c(other.Value_3c),
      Value_40(other.Value_40), Value_44(other.Value_44) {}
REIMPL_CONSTRUCTOR(0x14054e4e0, LocomotorSubObject, const LocomotorSubObject&);

LocomotorSubObject& LocomotorSubObject::operator=(const LocomotorSubObject& other) {
    if (this == &other) return *this;
    Keys = other.Keys;
    Words = other.Words;
    Value_30 = other.Value_30; Value_34 = other.Value_34; Value_38 = other.Value_38;
    Value_3c = other.Value_3c; Value_40 = other.Value_40; Value_44 = other.Value_44;
    return *this;
}

// Existing native constructor 5c4720 is registered in leaf_ab.
LocomotorElement::LocomotorElement()
    : Ids(), Sub(), Value_60(0), Value_64(0), Value_68(0), Value_6c(0), Value_6d(0) {}
LocomotorElement::LocomotorElement(const LocomotorElement& other)
    : Ids(other.Ids), Sub(other.Sub), Value_60(other.Value_60), Value_64(other.Value_64),
      Value_68(other.Value_68), Value_6c(other.Value_6c), Value_6d(other.Value_6d) {}
REIMPL_CONSTRUCTOR(0x1405c45d0, LocomotorElement, const LocomotorElement&);

LocomotorElement& LocomotorElement::operator=(const LocomotorElement& other) {
    if (this == &other) return *this;
    Ids = other.Ids;
    Sub = other.Sub;
    Value_60 = other.Value_60; Value_64 = other.Value_64; Value_68 = other.Value_68;
    Value_6c = other.Value_6c; Value_6d = other.Value_6d;
    return *this;
}

LocomotorElement::~LocomotorElement() {
    Sub.~LocomotorSubObject();
    Ids.~IdVector();
    new (&Ids) IdVector();
}
REIMPL_DESTRUCTOR(0x14040db50, LocomotorElement);

std::uint32_t LocomotorDataPackClass::Load_Elements(ChunkReaderClass* reader) {
    // A nonzero marker removes only the prefix preceding its first match.
    // No match removes the whole list; a first-element match retains it all.
    if (Value_248 == 0) Elements_138.clear();
    else {
        auto end = Elements_138.begin();
        while (end != Elements_138.end() && end->Sub.Value_34 != Value_248) ++end;
        if (end != Elements_138.begin()) Elements_138.erase(Elements_138.begin(), end);
    }
    bool ok = true;
    while (reader->Open_Chunk()) {
        if (reader->Cur_Chunk_Id() == 5) {
            LocomotorElement element;
            ok &= element.Load(reader) != 0;
            Elements_138.push_back(element); // append even when Load failed
        }
        reader->Close_Chunk();
    }
    return static_cast<std::uint32_t>(ok);
}
REIMPL_METHOD(0x140557920, LocomotorDataPackClass, Load_Elements);

void LocomotorDataPackClass::Clear_Queued_Elements(void* object, std::int32_t force) {
    if (force == 0 && Value_248 != 0) {
        auto end = Elements_138.begin();
        while (end != Elements_138.end() && end->Sub.Value_34 != Value_248) ++end;
        if (end != Elements_138.begin()) Elements_138.erase(Elements_138.begin(), end);
    } else Elements_138.clear();
    if (object) {
        Notify_Queued_Path_Changed(object);
        Value_288 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    }
}
REIMPL_METHOD(0x140554480, LocomotorDataPackClass, Clear_Queued_Elements);

void LocomotorDataPackClass::Pop_Last_Queued_Element(void* object) {
    if (Elements_138.empty()) return;
    Elements_138.pop_back();
    Notify_Queued_Path_Changed(object);
    Value_288 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
}
REIMPL_METHOD(0x140557b10, LocomotorDataPackClass, Pop_Last_Queued_Element);

void LocomotorDataPackClass::Remove_Marked_Queued_Elements() {
    if (Elements_138.empty()) return;
    auto current = Elements_138.begin();
    while (current != Elements_138.end()) {
        if (current->Sub.Value_34 != 0) current = Elements_138.erase(current);
        else ++current;
    }
    // Even an unchanged nonempty queue refreshes this timestamp.
    Value_288 = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
}
REIMPL_METHOD(0x140559410, LocomotorDataPackClass, Remove_Marked_Queued_Elements);

bool LocomotorDataPackClass::Has_Queued_Marker(std::int32_t marker) {
    if (marker == 0) return !Elements_138.empty();
    for (std::uint32_t index=0;index<Elements_138.size();++index)
        if (Elements_138[index].Sub.Value_34 == static_cast<std::uint32_t>(marker)) return true;
    return false;
}
REIMPL_METHOD(0x1405569f0, LocomotorDataPackClass, Has_Queued_Marker);

bool LocomotorDataPackClass::Has_Flagged_Queued_Path() {
    for (std::uint32_t index=0;index<Elements_138.size();++index)
        if (Elements_138[index].Sub.Value_44 != 0) return true;
    return false;
}
REIMPL_METHOD(0x140556a70, LocomotorDataPackClass, Has_Flagged_Queued_Path);

void LocomotorDataPackClass::Reset_Path_Timer() {
    Value_d0 = 1;
    Value_d4 = -1;
}
REIMPL_METHOD(0x140554640, LocomotorDataPackClass, Reset_Path_Timer);

namespace {
// ADDSS's destination selects the NaN payload when both operands are NaN.
__declspec(noinline) float Ordered_Add_Record_Offset(float value, float stored) {
    return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(value), _mm_set_ss(stored)));
}
}
void LocomotorDataPackClass::Add_Last_Record_Offset(float value) {
    if (Records_f8.empty()) return;
    auto& word=Records_f8.back().Words[0];
    word=std::bit_cast<std::uint32_t>(Ordered_Add_Record_Offset(value,std::bit_cast<float>(word)));
}
REIMPL_METHOD(0x140554440, LocomotorDataPackClass, Add_Last_Record_Offset);
