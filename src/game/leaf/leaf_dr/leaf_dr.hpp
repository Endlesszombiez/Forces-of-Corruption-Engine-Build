#pragma once

// Virtual group leaf_dr: shared object layouts and the virtual-call helper for
// the functions in leaf_dr_space.cpp and leaf_dr_locomotor.cpp. Only the fields
// those functions touch are named; the rest is padding. Class names come from
// RTTI; the names of helper structs are descriptive where the class is not
// recovered.

#include <cstddef>
#include <cstdint>

namespace leaf_dr {

// Calls the virtual at byte offset `slot` of `object` (0x50 is slot 10). The
// arguments are the registers the original passes through unchanged, so their
// types match the callee's disassembly, not the pseudocode.
template <class R, class... Args>
R Call_Virtual_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot / sizeof(void*)])(object, args...);
}

// Sixteen bytes copied as four dwords (one movups in the original).
struct Dword4 {
    std::uint32_t d[4];
};
static_assert(sizeof(Dword4) == 0x10);

// Sixteen bytes copied as two qwords.
struct Qword2 {
    std::uint64_t q[2];
};
static_assert(sizeof(Qword2) == 0x10);

// ModelComponentClass, vtable 0x140864498.
struct ModelComponentClass {
    std::uint8_t Pad0[0xc8];
    void* Child_c8;
};
static_assert(offsetof(ModelComponentClass, Child_c8) == 0xc8);

// SpaceLocationPerceptualEvaluatorClass, primary vtable 0x1408c0918.
struct SpaceLocationPerceptualEvaluatorClass {
    std::uint8_t Pad0[0xf0];
    void* Source_f0;
    std::int32_t Value_f8;
    std::int32_t Value_fc;
    float Value_100;
};
static_assert(offsetof(SpaceLocationPerceptualEvaluatorClass, Source_f0) == 0xf0);
static_assert(offsetof(SpaceLocationPerceptualEvaluatorClass, Value_f8) == 0xf8);
static_assert(offsetof(SpaceLocationPerceptualEvaluatorClass, Value_fc) == 0xfc);
static_assert(offsetof(SpaceLocationPerceptualEvaluatorClass, Value_100) == 0x100);

// Object whose key is at +0x38 (the listener the original unregisters).
// Class not recovered.
struct ListenerObject {
    std::uint8_t Pad0[0x38];
    std::uint8_t Key_38;
};
static_assert(offsetof(ListenerObject, Key_38) == 0x38);

// Secondary base of SpaceLocationPerceptualEvaluatorClass, vtable 0x1408c09c8.
struct SpaceLocationPerceptualEvaluatorSecondary {
    std::uint8_t Pad0[0x20];
    ListenerObject* Owner_20;
};
static_assert(offsetof(SpaceLocationPerceptualEvaluatorSecondary, Owner_20) == 0x20);

// Source record read by SpaceLocationPerceptualEvaluatorClass::Set_Source.
struct LocationSource {
    std::uint8_t Pad0[0x30];
    std::int32_t Value_30;
    std::int32_t Value_34;
    float Value_38;
};
static_assert(offsetof(LocationSource, Value_30) == 0x30);
static_assert(offsetof(LocationSource, Value_34) == 0x34);
static_assert(offsetof(LocationSource, Value_38) == 0x38);

// Global-holder record: the value at +0x10 is read as an int32 (0x140b15418).
struct DivisorHolder {
    std::uint8_t Pad0[0x10];
    std::int32_t Value_10;
};
static_assert(offsetof(DivisorHolder, Value_10) == 0x10);

// Owner object of WalkLocomotorBehaviorClass (the pointer at +0x28). Class not
// recovered.
struct LocomotorOwner;

// Auxiliary record at owner+0xa8. Class not recovered.
struct LocomotorAux {
    std::uint8_t Pad0[0x48];
    std::int32_t Kind_48;
    std::uint8_t Pad1[0x270 - 0x4c];
    std::uint32_t Value_270;
    std::uint8_t Pad2[0x2b3 - 0x274];
    std::uint8_t Flag_2b3;
};
static_assert(offsetof(LocomotorAux, Kind_48) == 0x48);
static_assert(offsetof(LocomotorAux, Value_270) == 0x270);
static_assert(offsetof(LocomotorAux, Flag_2b3) == 0x2b3);

// Model record at owner+0x298. Class not recovered.
struct LocomotorModel {
    std::uint8_t Pad0[0xd2];
    std::uint8_t Flag_d2;
    std::uint8_t Pad1[0x23b0 - 0xd3];
    float Value_23b0;
};
static_assert(offsetof(LocomotorModel, Flag_d2) == 0xd2);
static_assert(offsetof(LocomotorModel, Value_23b0) == 0x23b0);

struct LocomotorOwner {
    std::uint8_t Pad0[0x84];
    std::uint32_t Value_84;
    std::uint32_t Value_88;
    std::uint32_t Value_8c;
    std::uint8_t Pad1[0xa8 - 0x90];
    LocomotorAux* Aux_a8;
    std::uint8_t Pad2[0x298 - 0xb0];
    LocomotorModel* Model_298;
};
static_assert(offsetof(LocomotorOwner, Value_84) == 0x84);
static_assert(offsetof(LocomotorOwner, Aux_a8) == 0xa8);
static_assert(offsetof(LocomotorOwner, Model_298) == 0x298);

// WalkLocomotorBehaviorClass, vtable 0x1408ad798.
struct WalkLocomotorBehaviorClass {
    std::uint8_t Pad0[0x28];
    LocomotorOwner* Owner_28;
};
static_assert(offsetof(WalkLocomotorBehaviorClass, Owner_28) == 0x28);

// TeletypeTextClass, vtable 0x14085a178. Block_a0 and Block_dc overlap the
// dword fields the original writes at +0xac and +0xe8; those are written as
// the fourth element of each block.
struct TeletypeTextClass {
    std::uint8_t Pad0[0xa0];
    Dword4 Block_a0;
    std::uint8_t Pad1[0xd0 - 0xb0];
    std::uint8_t Flag_d0;
    std::uint8_t Pad2[0xdc - 0xd1];
    Dword4 Block_dc;
    std::uint8_t Pad3[0x120 - 0xec];
    std::uint8_t Field_120;  // only its address is used (the item at +0x120)
    std::uint8_t Pad4[0x160 - 0x121];
    std::uint8_t Flag_160;
};
static_assert(offsetof(TeletypeTextClass, Block_a0) == 0xa0);
static_assert(offsetof(TeletypeTextClass, Flag_d0) == 0xd0);
static_assert(offsetof(TeletypeTextClass, Block_dc) == 0xdc);
static_assert(offsetof(TeletypeTextClass, Field_120) == 0x120);
static_assert(offsetof(TeletypeTextClass, Flag_160) == 0x160);

// alHModel, primary vtable 0x140818d90.
struct alHModel {
    std::uint8_t Pad0[0x30];
    std::uint8_t Flags_30;
};
static_assert(offsetof(alHModel, Flags_30) == 0x30);

// alHModel secondary base (vtable 0x140818e38), 0x20 bytes into the object.
struct alHModelSecondary {
    std::uint8_t Pad0[0x78];
    std::uint8_t Field_78;  // only its address is returned
};
static_assert(offsetof(alHModelSecondary, Field_78) == 0x78);

// alSimpleSceneIterator, vtable 0x14081de28.
struct alSimpleSceneIterator;

// Head sentinel of the scene list (the cursor compares against head + 8).
struct SceneHead {
    std::uint8_t Pad0[0x8];
    std::uint8_t Sentinel_08;
};
static_assert(offsetof(SceneHead, Sentinel_08) == 0x8);

// Scene node: the payload at +0x18 has its item header 0x10 bytes before it.
struct SceneNode {
    std::uint8_t Pad0[0x18];
    void* Payload_18;
};
static_assert(offsetof(SceneNode, Payload_18) == 0x18);

struct alSimpleSceneIterator {
    std::uint8_t Pad0[0x10];
    SceneHead* Head_10;
    SceneNode* Cursor_18;
};
static_assert(offsetof(alSimpleSceneIterator, Head_10) == 0x10);
static_assert(offsetof(alSimpleSceneIterator, Cursor_18) == 0x18);

}  // namespace leaf_dr
namespace leaf_dr {
void SpaceLocationPerceptualEvaluatorClass_Scale_Result(void*,std::uintptr_t,double*);
void SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary(void*);
void SpaceLocationPerceptualEvaluatorClass_Set_Source(void*,const void*);
}
