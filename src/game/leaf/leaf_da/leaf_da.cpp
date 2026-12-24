#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group da: small original routines called from one place each. Each
// struct below declares only the fields these routines touch, at the offsets
// the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace {

// ---- 0x140631fe0 ------------------------------------------------------------
// Original name unknown. Copies the three dwords of arg into the record at
// self->+0x28->+0xf0 when that record exists and its int at +0x40 is not -1,
// sets the record's byte at +0xf6 to 1, and calls 0x140631210(self, arg). When
// that call returns false the byte is cleared and the result is false.
// Otherwise the result is 0x140386170 applied to the floats at +0x54 and +0x48.
struct Record_F0 {
    std::uint8_t Pad0[0x40];
    std::int32_t Int_40;
    std::uint8_t Pad44[0x48 - 0x44];
    float Float_48;
    std::uint8_t Pad4c[0x54 - 0x4c];
    float Float_54;
    std::uint8_t Pad58[0x60 - 0x58];
    std::uint32_t Dword_60;
    std::uint32_t Dword_64;
    std::uint32_t Dword_68;
    std::uint8_t Pad6c[0xf6 - 0x6c];
    std::uint8_t Byte_f6;
};
static_assert(offsetof(Record_F0, Int_40) == 0x40);
static_assert(offsetof(Record_F0, Float_48) == 0x48);
static_assert(offsetof(Record_F0, Float_54) == 0x54);
static_assert(offsetof(Record_F0, Dword_60) == 0x60);
static_assert(offsetof(Record_F0, Dword_68) == 0x68);
static_assert(offsetof(Record_F0, Byte_f6) == 0xf6);

struct Owner_28 {
    std::uint8_t Pad0[0xf0];
    Record_F0* Ptr_f0;
};
static_assert(offsetof(Owner_28, Ptr_f0) == 0xf0);

struct Actor_28 {
    std::uint8_t Pad0[0x28];
    Owner_28* Ptr_28;
};
static_assert(offsetof(Actor_28, Ptr_28) == 0x28);

bool Store_Dwords_And_Check_F0(void* self_v, const std::uint32_t* arg) {
    auto* self = static_cast<Actor_28*>(self_v);
    Record_F0* rec = self->Ptr_28->Ptr_f0;
    if (rec == nullptr || rec->Int_40 == -1) {
        return false;
    }
    rec->Dword_60 = arg[0];
    rec->Dword_64 = arg[1];
    rec->Dword_68 = arg[2];
    rec->Byte_f6 = 1;
    if (!static_cast<bool>(leaf::Update_Aiming_Bones_PV(self_v))) {
        rec->Byte_f6 = 0;
        return false;
    }
    return leaf::Angles_Equal_Within_Tolerance_BZ(&rec->Float_54, &rec->Float_48);
}
REIMPL_REPLACE(0x140631fe0, Store_Dwords_And_Check_F0);

// ---- 0x1406330f0 ------------------------------------------------------------
// Original name unknown. Works on the record at self->+0x168 (see Sub_Rec).
// When that record's mode dword at +8 is nonzero and not 3, sets mode 3, the
// float at +0xc to 1.0f, and the float at +0x1c to (float)(uint32)[0x140b0a320]
// / (float)(int32)[0x140b0a340]. Then, when the int at +0x50 is not 0x3fffff,
// looks up an entry in the table at [0x140b15418]+0x18 keyed by the old +0x50
// value (0x1402aca60); a found entry gets 0x140391310(entry, true). Finally
// +0x50 is set to 0x3fffff.
struct Sub_Rec {
    std::uint8_t Pad0[0x8];
    std::int32_t Int_08;
    float Float_0c;
    std::uint8_t Pad10[0x1c - 0x10];
    float Float_1c;
    std::uint8_t Pad20[0x40 - 0x20];
    float Float_40;
    float Float_44;
    std::uint8_t Pad48[0x4c - 0x48];
    std::int32_t Int_4c;
    std::int32_t Int_50;
};
static_assert(offsetof(Sub_Rec, Int_08) == 0x8);
static_assert(offsetof(Sub_Rec, Float_0c) == 0xc);
static_assert(offsetof(Sub_Rec, Float_1c) == 0x1c);
static_assert(offsetof(Sub_Rec, Float_40) == 0x40);
static_assert(offsetof(Sub_Rec, Float_44) == 0x44);
static_assert(offsetof(Sub_Rec, Int_4c) == 0x4c);
static_assert(offsetof(Sub_Rec, Int_50) == 0x50);

struct Owner_168 {
    std::uint8_t Pad0[0x168];
    Sub_Rec* Ptr_168;
};
static_assert(offsetof(Owner_168, Ptr_168) == 0x168);

struct Owner_160 {
    std::uint8_t Pad0[0x160];
    Sub_Rec* Ptr_160;
};
static_assert(offsetof(Owner_160, Ptr_160) == 0x160);

struct Table_Holder_15418 {
    std::uint8_t Pad0[0x18];
    void* Table_18;
};
static_assert(offsetof(Table_Holder_15418, Table_18) == 0x18);

void Set_Mode3_And_Refresh_Table(void* /*unused*/, void* self_v) {
    if (self_v == nullptr) {
        return;
    }
    Sub_Rec* rec = static_cast<Owner_168*>(self_v)->Ptr_168;
    if (rec == nullptr || rec->Int_08 == 0) {
        return;
    }
    if (rec->Int_08 != 3) {
        rec->Int_08 = 3;
        rec->Float_0c = 1.0f;  // stored as the bits 0x3f800000
        const float numerator = static_cast<float>(
            static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()));
        const float denominator =
            static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        rec->Float_1c = numerator / denominator;
    }
    if (rec->Int_50 != 0x3fffff) {
        Table_Holder_15418* holder = *engine::modes::Manager_Field<Table_Holder_15418*,0x38>();
        void* entry = collision::Find_Object_By_Id(
            holder->Table_18, static_cast<std::uint32_t>(rec->Int_50));
        if (entry != nullptr) {
            leaf::Destroy_Object_ZI(entry, std::uint8_t{1});
        }
        rec->Int_50 = 0x3fffff;
    }
}
REIMPL_REPLACE(0x1406330f0, Set_Mode3_And_Refresh_Table);

// ---- 0x1406331b0 and 0x14063efa0 -------------------------------------------
// Original names unknown. Return true when self->+0x168 (resp. +0x160) is a
// record whose mode dword at +8 is neither 0 nor 3. Both are bool getters with
// an unused first argument.
bool Mode_At_168_Is_Active(void* /*unused*/, void* self_v) {
    if (self_v == nullptr) {
        return false;
    }
    Sub_Rec* rec = static_cast<Owner_168*>(self_v)->Ptr_168;
    if (rec == nullptr) {
        return false;
    }
    const std::uint32_t mode = static_cast<std::uint32_t>(rec->Int_08);
    return mode != 0 && mode != 3;
}
REIMPL_REPLACE(0x1406331b0, Mode_At_168_Is_Active);

bool Mode_At_160_Is_Active(void* /*unused*/, void* self_v) {
    if (self_v == nullptr) {
        return false;
    }
    Sub_Rec* rec = static_cast<Owner_160*>(self_v)->Ptr_160;
    if (rec == nullptr) {
        return false;
    }
    const std::uint32_t mode = static_cast<std::uint32_t>(rec->Int_08);
    return mode != 0 && mode != 3;
}
REIMPL_REPLACE(0x14063efa0, Mode_At_160_Is_Active);

// ---- 0x140633700 and 0x14063fa30 -------------------------------------------
// Original names unknown. Store two floats (the 4th argument in xmm3 goes to
// +0x40, the 5th argument on the stack goes to +0x44) and the int at +0x50 of
// the other object (3rd argument) into the record at self->+0x168 (resp.
// +0x160). Nothing is written when either object or the record is null.
struct Other_50 {
    std::uint8_t Pad0[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(Other_50, Int_50) == 0x50);

void Store_Two_Floats_And_Int_At_168(void* /*unused*/, void* self_v,
                                     const void* other_v, float f4, float f5) {
    if (self_v == nullptr || other_v == nullptr) {
        return;
    }
    Sub_Rec* rec = static_cast<Owner_168*>(self_v)->Ptr_168;
    if (rec == nullptr) {
        return;
    }
    rec->Float_44 = f5;
    rec->Float_40 = f4;
    rec->Int_4c = static_cast<const Other_50*>(other_v)->Int_50;
}
REIMPL_REPLACE(0x140633700, Store_Two_Floats_And_Int_At_168);

void Store_Two_Floats_And_Int_At_160(void* /*unused*/, void* self_v,
                                     const void* other_v, float f4, float f5) {
    if (self_v == nullptr || other_v == nullptr) {
        return;
    }
    Sub_Rec* rec = static_cast<Owner_160*>(self_v)->Ptr_160;
    if (rec == nullptr) {
        return;
    }
    rec->Float_44 = f5;
    rec->Float_40 = f4;
    rec->Int_4c = static_cast<const Other_50*>(other_v)->Int_50;
}
REIMPL_REPLACE(0x14063fa30, Store_Two_Floats_And_Int_At_160);

// ---- 0x14063be90 -------------------------------------------------------------
// Original name unknown. The argument points at a holder whose first qword is
// a child list (items array at +0, signed byte count at +0x28). Returns the
// list when some item at index < count has bit 2 clear in its byte at +0x3a0,
// otherwise null.
struct Child_Flags_3a0 {
    std::uint8_t Pad0[0x3a0];
    std::uint8_t Byte_3a0;
};
static_assert(offsetof(Child_Flags_3a0, Byte_3a0) == 0x3a0);

struct Child_List {
    Child_Flags_3a0** Items_00;
    std::uint8_t Pad08[0x28 - 0x08];
    std::int8_t Count_28;
};
static_assert(offsetof(Child_List, Count_28) == 0x28);

struct Child_List_Holder {
    Child_List* Ptr_00;
};

Child_List* First_Child_Without_Flag_2(void* holder_v) {
    auto* holder = static_cast<Child_List_Holder*>(holder_v);
    Child_List* list = holder->Ptr_00;
    if (list == nullptr) {
        return nullptr;
    }
    const std::int32_t count = list->Count_28;
    for (std::int32_t i = 0; i < count; ++i) {
        if ((list->Items_00[i]->Byte_3a0 & 2) == 0) {
            return list;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14063be90, First_Child_Without_Flag_2);

// ---- 0x140640af0 -------------------------------------------------------------
// Original name unknown. Reads the float at +0xe8 of the object at
// self->+0x28->+0xa8. Returns 0.0f when that object is null. A positive value
// is returned as is. Otherwise the result is the float at +0xec passed to
// 0x140372560 together with the pointer at owner->+0x298 (tail call).
struct Obj_A8 {
    std::uint8_t Pad0[0xe8];
    float Float_e8;
    float Float_ec;
};
static_assert(offsetof(Obj_A8, Float_e8) == 0xe8);
static_assert(offsetof(Obj_A8, Float_ec) == 0xec);

struct Owner_A8 {
    std::uint8_t Pad0[0xa8];
    Obj_A8* Ptr_a8;
    std::uint8_t Pad_b0[0x298 - 0xb0];
    void* Ptr_298;
};
static_assert(offsetof(Owner_A8, Ptr_a8) == 0xa8);
static_assert(offsetof(Owner_A8, Ptr_298) == 0x298);

struct Actor_28_A8 {
    std::uint8_t Pad0[0x28];
    Owner_A8* Ptr_28;
};
static_assert(offsetof(Actor_28_A8, Ptr_28) == 0x28);

float Float_E8_Or_Forward_Ec(void* self_v) {
    Owner_A8* owner = static_cast<Actor_28_A8*>(self_v)->Ptr_28;
    Obj_A8* obj = owner->Ptr_a8;
    if (obj == nullptr) {
        return 0.0f;
    }
    if (obj->Float_e8 > 0.0f) {
        return obj->Float_e8;
    }
    return leaf::Scaled_Field_38C_By_Mode(owner->Ptr_298);
}
REIMPL_REPLACE(0x140640af0, Float_E8_Or_Forward_Ec);

// ---- 0x140649070 -------------------------------------------------------------
// Original name unknown. When the counter at +0xd4 is positive it is
// decremented, and on reaching zero the object: sets the flag at +0x7c to 1
// through 0x14064ab50(self, 1); if the pointer at +0xc8 is null and the object
// returned by 0x1405f6fb0(+0xa0->+0xf0) has an int at (+0x28)+0x34 equal to 0,
// sets the byte at +0x28 to 1 and the int at +0xc to 7.
struct Node_F0_88 {
    std::uint8_t Pad0[0x88];
    void* Ptr_88;
};
static_assert(offsetof(Node_F0_88, Ptr_88) == 0x88);

struct Holder_A0 {
    std::uint8_t Pad0[0xf0];
    Node_F0_88* Ptr_f0;
};
static_assert(offsetof(Holder_A0, Ptr_f0) == 0xf0);

struct Gate_Obj {
    std::uint8_t Pad0[0xc];
    std::int32_t Int_0c;
    std::uint8_t Pad10[0x28 - 0x10];
    std::uint8_t Byte_28;
    std::uint8_t Pad29[0x7c - 0x29];
    std::uint8_t Byte_7c;
    std::uint8_t Pad7d[0x88 - 0x7d];
    void* Ptr_88;
    std::uint8_t Pad90[0xa0 - 0x90];
    Holder_A0* Ptr_a0;
    std::uint8_t Byte_a8;
    std::uint8_t Pad_a9[0xc8 - 0xa9];
    void* Ptr_c8;
    std::uint8_t Byte_d0;
    std::uint8_t Pad_d1[0xd4 - 0xd1];
    std::int32_t Int_d4;
};
static_assert(offsetof(Gate_Obj, Int_0c) == 0xc);
static_assert(offsetof(Gate_Obj, Byte_28) == 0x28);
static_assert(offsetof(Gate_Obj, Byte_7c) == 0x7c);
static_assert(offsetof(Gate_Obj, Ptr_88) == 0x88);
static_assert(offsetof(Gate_Obj, Ptr_a0) == 0xa0);
static_assert(offsetof(Gate_Obj, Byte_a8) == 0xa8);
static_assert(offsetof(Gate_Obj, Ptr_c8) == 0xc8);
static_assert(offsetof(Gate_Obj, Byte_d0) == 0xd0);
static_assert(offsetof(Gate_Obj, Int_d4) == 0xd4);

struct Ret_34 {
    std::uint8_t Pad0[0x34];
    std::int32_t Int_34;
};
static_assert(offsetof(Ret_34, Int_34) == 0x34);

struct Ret_Holder {
    std::uint8_t Pad0[0x28];
    Ret_34* Ptr_28;
};
static_assert(offsetof(Ret_Holder, Ptr_28) == 0x28);

void Set_Flag_7c_And_Refresh_88(Gate_Obj* self, std::uint8_t flag);

void Decrement_Counter_D4(void* self_v) {
    auto* self = static_cast<Gate_Obj*>(self_v);
    if (self->Int_d4 <= 0) {
        return;
    }
    self->Int_d4 = self->Int_d4 - 1;
    if (self->Int_d4 != 0) {
        return;
    }
    Set_Flag_7c_And_Refresh_88(self, 1);
    if (self->Ptr_c8 != nullptr) {
        return;
    }
    auto* found = static_cast<Ret_Holder*>(
        static_cast<void*>(leaf::Get_Target_Child_Value_UB(self->Ptr_a0->Ptr_f0)));
    if (found->Ptr_28->Int_34 == 0) {
        self->Byte_28 = 1;
        self->Int_0c = 7;
    }
}
REIMPL_REPLACE(0x140649070, Decrement_Counter_D4);

// ---- 0x14064ab50 -------------------------------------------------------------
// Original name unknown. Sets the byte at +0x7c to flag (the byte as passed).
// Before that, when the pointer at +0xc8 is set, flag is nonzero, and the bytes
// at +0xd0 and +0xa8 are zero: if 0x1403711c0(+0x88, 0) is positive, sets the
// byte at +0xd0 to 1 and passes the (float) of a second 0x1403711c0 result to
// 0x140691950 together with the pointer at +0xa0->+0xf0->+0x88.
void Set_Flag_7c_And_Refresh_88(Gate_Obj* self, std::uint8_t flag) {
    if (self->Ptr_c8 != nullptr && flag != 0 && self->Byte_d0 == 0 &&
        self->Byte_a8 == 0) {
        if (static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(self->Ptr_88, nullptr)) > 0) {
            self->Byte_d0 = 1;
            const float count = static_cast<float>(
                static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(self->Ptr_88, nullptr)));
            // 0x140691950 is recovered as this template instance.
            statics::Forward_Float_To_Record<0x1406110e0>(
                static_cast<std::uint8_t*>(self->Ptr_a0->Ptr_f0->Ptr_88), count);
        }
    }
    self->Byte_7c = flag;
}
REIMPL_REPLACE(0x14064ab50, Set_Flag_7c_And_Refresh_88);

// ---- 0x140654210 -------------------------------------------------------------
// Original name unknown. Maps a float position (pos[0], pos[1]) onto grid cell
// indices: cx = (int)((pos[0] - x0) / cell_w) and cy = (int)((y1 - pos[1]) /
// cell_h), where y1 is the float at +0xa4 (y is inverted). cx is clamped into
// [0, count_x-1] and sets the result false when it was clamped. cy < 0 clamps
// to 0 and returns false; cy >= count_y writes count_y-1 and returns false.
// Otherwise the result is the x inside flag.
struct Grid {
    std::uint8_t Pad0[0xa0];
    float Float_a0;
    float Float_a4;
    std::uint8_t Pad_a8[0xb0 - 0xa8];
    std::int32_t Int_b0;
    std::int32_t Int_b4;
    float Float_b8;
    float Float_bc;
};
static_assert(offsetof(Grid, Float_a0) == 0xa0);
static_assert(offsetof(Grid, Float_a4) == 0xa4);
static_assert(offsetof(Grid, Int_b0) == 0xb0);
static_assert(offsetof(Grid, Int_b4) == 0xb4);
static_assert(offsetof(Grid, Float_b8) == 0xb8);
static_assert(offsetof(Grid, Float_bc) == 0xbc);

bool Grid_Cell_Of_Position(void* self_v, const float* pos, std::int32_t* out_x,
                           std::int32_t* out_y) {
    auto* grid = static_cast<Grid*>(self_v);
    bool inside = true;
    std::int32_t cx = static_cast<std::int32_t>((pos[0] - grid->Float_a0) / grid->Float_b8);
    if (cx < 0) {
        cx = 0;
        inside = false;
    } else if (cx >= grid->Int_b0) {
        cx = grid->Int_b0 - 1;
        inside = false;
    }
    std::int32_t cy = static_cast<std::int32_t>((grid->Float_a4 - pos[1]) / grid->Float_bc);
    if (cy < 0) {
        cy = 0;
        *out_x = cx;
        *out_y = cy;
        return false;
    }
    if (cy >= grid->Int_b4) {
        *out_x = cx;
        *out_y = grid->Int_b4 - 1;
        return false;
    }
    *out_x = cx;
    *out_y = cy;
    return inside;
}
REIMPL_REPLACE(0x140654210, Grid_Cell_Of_Position);

// ---- 0x140655e50 -------------------------------------------------------------
// Original name unknown. Returns the scale of one item in the grid: the
// item's value divided by the float at item->+0x34, times (cell_h * cell_w)
// of the grid at self (note the multiplication order). The value comes from
// 0x140396380 + 0x140370e60 when item->+0x18 is negative and the owner byte at
// +0x337 is -1, from 0x140370e60 on owner->+0x298 when it is negative
// otherwise, and from the float at +0x88 of 0x140396cb0 when it is not
// negative.
struct Item_Owner {
    std::uint8_t Pad0[0x298];
    void* Ptr_298;
    std::uint8_t Pad2a0[0x337 - 0x2a0];
    std::int8_t Byte_337;
};
static_assert(offsetof(Item_Owner, Ptr_298) == 0x298);
static_assert(offsetof(Item_Owner, Byte_337) == 0x337);

struct Item_Info {
    std::uint8_t Pad0[0x10];
    Item_Owner* Ptr_10;
    std::int32_t Int_18;
    std::uint8_t Pad1c[0x34 - 0x1c];
    float Float_34;
};
static_assert(offsetof(Item_Info, Ptr_10) == 0x10);
static_assert(offsetof(Item_Info, Int_18) == 0x18);
static_assert(offsetof(Item_Info, Float_34) == 0x34);

struct Tail_88 {
    std::uint8_t Pad0[0x88];
    float Float_88;
};
static_assert(offsetof(Tail_88, Float_88) == 0x88);

float Scale_Grid_By_Item(void* self_v, const void* /*unused_rdx*/,
                         const void* /*unused_r8*/, void* item_v) {
    auto* grid = static_cast<Grid*>(self_v);
    auto* item = static_cast<Item_Info*>(item_v);
    float value;
    if (item->Int_18 < 0) {
        Item_Owner* owner = item->Ptr_10;
        if (owner->Byte_337 == -1) {
            void* target = leaf::Query_Slot2_Then_Forward(owner);
            value = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(target));
        } else {
            value = static_cast<float>(leaf::Get_Type_Scaled_Value_MC(owner->Ptr_298));
        }
    } else {
        // The original reads the index from edx (set from +0x18 above).
        auto* obj = static_cast<Tail_88*>(
            leaf::Vector_Element_Or_Null(item->Ptr_10, item->Int_18));
        value = obj->Float_88;
    }
    return (value / item->Float_34) * (grid->Float_bc * grid->Float_b8);
}
REIMPL_REPLACE(0x140655e50, Scale_Grid_By_Item);

}  // namespace

float engine::modes::Scale_Grid_Threat_Item(void* grid,void* item){return ::Scale_Grid_By_Item(grid,nullptr,nullptr,item);}
