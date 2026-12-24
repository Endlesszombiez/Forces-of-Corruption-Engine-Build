#pragma once
// Leaf routines (src/game/leaf/leaf_*) that other recovered code calls
// directly. Object parameters are untyped where the owning class is not
// declared yet; each definition casts to its own partial layout struct.
// Original names are unknown for all of them.
#include <cstdint>
#include <string>

class GameObjectClass;

namespace leaf {
// Owned entry for the existing BH camera-origin/direction bit stores.
void Get_Camera_Origin_And_Direction_Entry(void* owner, void* origin, void* direction);
// Typed owned entry point for the existing HH mesh-point transform.
void Transform_Point_Through_Object_Matrix_HH(void* self, std::int32_t index, float* out);
// Owned entry for the existing HP system-command predicate.
std::uint32_t Code_F100_Or_F170_Enabled_Entry(std::uint64_t code);
bool Write_Four_Dwords_In_Micro_Chunk(void* self, std::uint8_t flag, void* words); // 0x1406834d0
bool Vector_Contains_Pointer(void* self, std::uintptr_t value); // 0x14066efe0


// leaf_a
void* Pair16_Value_At(void* owner, std::int32_t index);                       // 0x14012d6f0
void* Find_Entry_By_Name(void* owner, const std::string* key);                 // 0x1401e1ef0
float Read_Quantized_Field(void* stream, std::int32_t field);                  // 0x140204800
bool Write_Quantized_Field(void* stream, float value, std::int32_t field);     // 0x140204bd0

// leaf_b. The two extra arguments are the format's first varargs (r8/r9).
void Log_Warn_Message_Popup(const char* text, std::uint64_t arg1 = 0, std::uint64_t arg2 = 0);  // 0x1402149d0
std::int32_t Round_Float_To_Int(float value);                                  // 0x14022f9c0
void Set_Flag_Pair(void* owner, std::uint8_t flag);                            // 0x140264c80
bool Flag_Table_Is_Clear(void* owner, std::int32_t index);                     // 0x1402823c0

// leaf_c (the player list at 0x140a16fd0 is a PointerList)
void* Current_Pointer(void* list);                                             // 0x140294a40
std::int32_t Current_Pointer_Field_4C(void* list);                             // 0x140294a70
void* Select_Field_By_Current(void* node, std::uint8_t flag);                  // 0x14033e340
void* Vector_Element_Or_Null(void* owner, std::int32_t index);                 // 0x140396cb0

// leaf_d
void Set_Position_Refresh(GameObjectClass* object, const float* position, std::uint8_t refresh);  // 0x1403a8f90
void Set_Interface_46_Value(GameObjectClass* object, std::int32_t value);      // 0x1403a9840
void Clear_Object_Key_Record(void* record);                                    // 0x1404ad530
void* Get_First_Node_Link(void* owner);                                        // 0x1404ec820
void* Construct_Base_Event_Factory_Returning(void* self);                      // 0x1405960f0

// Registered under other names in their groups; these are the entry points
// other groups call.
void Dispatch_Box_Layout_By_Mode(void* self);                                  // 0x140141260
bool Value_List_Contains(const void* value, const void* owner_object);         // 0x14020a980
void* Find_Child_By_Id(void* owner, std::int32_t id);                          // 0x14028a950
std::int32_t Int_From_Owner_Or_Object_Sub(void* self, void* obj);              // 0x1403733c0
bool Mask_Key_Expected_Record_Matches(void* record, void* stream);             // 0x1402074d0
void* First_Element_With_Flag_108(void* self);                                 // 0x140331cc0
void* Construct_AIDiagnostics_Object21(void* self);                            // 0x1405f6520
std::uint32_t Flag62_Zero_Or_Global_Byte(void* self);                          // 0x140289050
void Mark_First_Entry_For_Each_Bit(void* self, std::uint32_t mask);            // 0x140539040
std::uint32_t Get_Object_Gate(void* object);                                   // 0x1403a9760
std::int32_t Get_Registry_Value10();                                           // 0x1404c2030
bool Dynamic_Vector_Add_Pointer(void* vector, const void* element);            // 0x140047170
void* Construct_SetGuiIndex_Event(void* self);                                 // 0x1405b1170
void Set_Registry_Value_And_Scaled(void* out, float scale);                    // 0x1404ad3a0

}  // namespace leaf

// Later rounds declare theirs per group.
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_aw/leaf_api_aw.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"

#include "game/leaf/leaf_q/leaf_api_q.hpp"

#include "game/leaf/leaf_be/leaf_api_be.hpp"

#include "game/leaf/leaf_bf/leaf_api_bf.hpp"

#include "game/leaf/leaf_bg/leaf_api_bg.hpp"

#include "game/leaf/leaf_bi/leaf_api_bi.hpp"

#include "game/leaf/leaf_bj/leaf_api_bj.hpp"

#include "game/leaf/leaf_bk/leaf_api_bk.hpp"

namespace leaf {
void Update_Sum_Of_Spans_Div_472(void* object); // 0x14006deb0
}

#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"

namespace leaf {
void* Get_Entry_Clamped(void* entries, std::uint32_t index); // 0x14054fe50
}

namespace leaf {
void* Init_Record30_Default(void* self); // 0x140278e50
float Gated_Float_Or_Minus1(void* self); // 0x1402647a0
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"

namespace leaf {
float* Copy_Float4(float* dst, const float* src); // 0x1401f9320
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"

namespace leaf {
void Reset_Owned_Buffer(void* self); // 0x140047a20
void Release_Object_860_When_State_One(void* self); // 0x1400354d0
void Invoke_Callback_If_Flagged(void* self, std::uint64_t flag, std::uint64_t r8, std::uint64_t r9); // 0x1402f48f0
void* Pointer_Vector_1ab0_At(void* self, std::int32_t index); // 0x140374b90
void* Owner_Ext110_Ptr_50_Or_Null(void* self); // 0x140404c20
std::uint32_t Crc32_Of_Uppercase_Name(const void* name); // 0x140372bb0
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"

namespace leaf {
bool Target_Field_2f4_Not_Minus_One(void* self); // 0x1403a0910
void* Find_Ptr_Matching_Value(void* self, std::int32_t value); // 0x14048f4d0
float Slot2_Child_Or_Scaled_890(void* self, void* obj); // 0x140371230
void Report_Hero_Defeated(void* self, void* other); // 0x14039fe20
}

#include "game/leaf/leaf_by/leaf_api_by.hpp"

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"

#include "game/leaf/leaf_cb/leaf_api_cb.hpp"

#include "game/leaf/leaf_cc/leaf_api_cc.hpp"

#include "game/leaf/leaf_cd/leaf_api_cd.hpp"

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"

#include "game/leaf/leaf_cg/leaf_api_cg.hpp"

#include "game/leaf/leaf_ch/leaf_api_ch.hpp"

#include "game/leaf/leaf_ci/leaf_api_ci.hpp"

#include "game/leaf/leaf_cj/leaf_api_cj.hpp"

namespace leaf {
float Clamp_Field_28_By_Value(void* self); // 0x140385a70
void* Sample_Vec3_By_Index(void* self, void* out); // 0x140385c70
}

namespace leaf {
float Wrap_Degrees_To_0_360(float angle); // 0x14020b710
}

#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"

namespace leaf {
std::int64_t Pointer_Range_Count_Of_Field_B0(void* self, std::int32_t index); // 0x140264a40
bool Try_Begin_Scaled_Counter(void* self, float scale, std::uint32_t value); // 0x1404b72e0
}

#include "game/leaf/leaf_cn/leaf_api_cn.hpp"

#include "game/leaf/leaf_co/leaf_api_co.hpp"

#include "game/leaf/leaf_cp/leaf_api_cp.hpp"

namespace leaf {
float Find_Float_Field_By_Id_And_Key(void* self, std::int32_t id, const std::string* key); // 0x1401c8fc0
}

#include "game/leaf/leaf_cq/leaf_api_cq.hpp"

#include "game/leaf/leaf_cr/leaf_api_cr.hpp"

#include "game/leaf/leaf_cs/leaf_api_cs.hpp"

namespace leaf {
std::int32_t Find_First_Mask_Hit(void* self, std::uint64_t mask); // 0x1402c7bb0
}

namespace leaf {
std::int32_t Find_Last_Mask_Hit(void* self, std::uint64_t mask); // 0x1402c8480
}

namespace leaf {
std::int32_t Field_Pair_By_Index(void* self, std::int32_t index); // 0x140373500
}

namespace leaf {
bool Flags_Mask_Test_Or_Call_810(void* self, void* object); // 0x140373490
}

namespace leaf {
void* Keyed_Record_Find_From_Back(void* self, std::int32_t key); // 0x1405567e0
}

#include "game/leaf/leaf_ct/leaf_api_ct.hpp"

#include "game/leaf/leaf_cu/leaf_api_cu.hpp"

#include "game/leaf/leaf_cv/leaf_api_cv.hpp"

#include <string>
namespace leaf {
void Clamp_Store_Value_50(void* self, float value); // 0x140693730
void* Find_Crc_Keyed_Entry(void* owner, const std::string& name); // 0x14055e330
}
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"

namespace leaf {
float Set_Clamped_Scalar_0_To_Limit(void* self,float value); // 0x140387ca0
}

#include "game/leaf/leaf_cw/leaf_api_cw.hpp"

#include "game/leaf/leaf_cy/leaf_api_cy.hpp"

namespace leaf {
void* Construct_NameRef_Vector_Register_Flag(void* self); // 0x1404c3ad0
void* Construct_NameRef_Vector_Compare_Then_Register(void* self, void* other); // 0x1404c3a80
void* Clear_Pair16_Base(void* self); // 0x1404c3df0
}

namespace game { void* Construct_Special_Ability(void* self); } // 0x14048c780

namespace leaf {
std::uint32_t Xml_Cursor_Get_Name(void*,std::string*); // 0x140239bf0
std::uint32_t Xml_Cursor_Get_Text(void*,std::string*); // 0x140239c50
std::uint32_t Xml_Cursor_Next_Sibling(void*); // 0x140239d40
}

namespace leaf { void* Init_Object_Key_From_Name(void*,void*,void*,std::int32_t); } // 0x14048e1e0

namespace leaf { void Release_Owned_Pointer_Base(void** self); } // 0x1404c4770
namespace game { void Destroy_Special_Ability(void* self); } // 0x14048c8d0

namespace leaf {
void* Pointer_Pair_At_38(void*,std::int32_t); // 0x140559b40
void Set_Entry_Flag_If_Key_Matches(void*,std::int32_t,std::uint64_t,std::uint8_t); // 0x14053bee0
}

namespace leaf { void* Construct_PlayerPerceptualEvaluator(void*,void*); } // 0x1406dfac0

#include "game/render/model_hierarchy.hpp"

namespace leaf { void Set_Gamma_And_Save_Profile(float); } // 0x14025fcc0

namespace leaf { std::int32_t Count_Flagged62_And_180(void*); } // 0x140294b80

namespace leaf {
void Store_Pair_With_Global_Base(void* out, std::int32_t value); // 0x1404ad380
void* Construct_AIPlayer_Tail(void* self, std::uint64_t arg2, std::uint64_t arg3); // 0x1404af810
void* Owner_Index_Lookup_Field30(void* self); // 0x1405f55c0
void* Copy_Record_522(void* self, void* source); // 0x140522f90
void Release_Slot_Objects(void* self); // 0x140244000
void* Init_Record_With_Value(void* self, std::uintptr_t value); // 0x1405ee0e0
std::int32_t Int32_2F4_Of_Sub_B8_Or_Minus1(void* self); // 0x140397450
}

namespace leaf {
bool Remove_Pointer_From_Vector_18(void* owner, void* unused, std::uintptr_t value); // 0x14037a040
bool Object_Typed_Check_8(void* self, void* object); // 0x14037cc10
bool Object_Typed_Check_7(void* self, void* object); // 0x14037cd80
bool Object_Typed_Check_7_If_Kind(void* self, void* object); // 0x14037cdc0
void* Find_Entry_By_Id_38(void* self, std::int32_t id); // 0x14037bd50
void Update_Scaled_Timer_Max(void* self, std::uint8_t flag, float scale); // 0x1405545a0
}

namespace leaf {
bool Call_Helper_Then_True(void* self); // 0x14049b670
void Reset_State_Block(void* self); // 0x1402cbb80
}

namespace leaf {
void One_Time_Setup_Table(); // 0x140197540
std::uint64_t Lookup_Then_Call_Zero_Args(void* self, const char* text); // 0x140530770
void Copy_Int3_Pair_Entries(void* self, std::int32_t index, void* out_a, void* out_b); // 0x1401885d0
}

// Entry points the Lua binding groups call (round 54-55).
namespace leaf {
void* Get_Record64_Payload(void* self, std::int32_t index); // 0x1402457b0
std::int32_t Count_Entries_Without_Flag2_Entry(void* unused, void* self); // 0x1403f9530
std::uint64_t Flag_B9_Or_Linked_2C8_Entry(void* self, void* other); // 0x140375220
void* Create_Record820_From_Triple_Entry(const void* triple); // 0x14060eba0
float Get_Inner_Value_C_Or_Zero_Entry(void* self); // 0x14058bb60
void Set_Float_158_Of_Sub_Entry(void* self, float value); // 0x140568df0
void* Find_Name_Value_Sentinel18_Pointer_Entry(void* map, const void* key); // 0x1402d4750
void* Forward_Object58_Flag_Entry(void* self, void* passthrough, std::uint8_t flag); // 0x140246fb0
void Forward_Object58_Two_Pointers_Entry(void* self, void* first, void* second); // 0x140247000
void Store_Target_Index_Field_Entry(void* self, void* source); // 0x14044aef0
void Set_Subobject_Flag_Entry(void* unused, void* self, std::uint8_t flag); // 0x14044b420
void Set_Named_Resource_Flag_Entry(void* unused, void* self, std::uint8_t flag, const char* name); // 0x14044b470
void Store_Float_Pair_With_Target_Field_Entry(void* self, float first, float second); // 0x14044bfc0
void Init_Vector_Record_Index_Entry(void* self, const void* vector, void* source); // 0x14044c770
void* Create_BinkMovieBlockStatus_Entry(std::int32_t value); // 0x140540650
bool Masks_Overlap_Or_Unset_Entry(void* self, void* other); // 0x14038f9a0
void Set_Field30_After_Base_Call_Entry(void* self, std::uintptr_t rdx_arg, std::uint32_t value); // 0x1406aeaf0
void Copy_Values_Into_Table_Record_Entry(void* self, void* source, void* other, std::int32_t index, std::uint8_t flag); // 0x1404903c0
void* Construct_SetUnitAbilityModeEvent_Entry(void* self, std::uint8_t flag); // 0x14042fee0
void Notify_Item_If_Ready_Entry(void* self, std::int32_t index); // 0x14035d4f0
bool Compare_Paired_Values_Entry(void* self, void* a, void* b); // 0x140244070
void* Construct_Move_To_Garrison_Event_Entry(void* self); // 0x1403ad3b0
std::int32_t Int32_9F8_Or_9FC_Entry(void* self); // 0x1403743f0
void* Resolve_Target_Or_Self_Entry(void* self); // 0x1406c00c0
void Set_Record72_Byte00_If_In_Range_Entry(void* table, std::int32_t index, std::uint8_t value); // 0x14052aee0
void* Record72_At_Index_Entry(void* self, std::int32_t index); // 0x1402acb70
std::uint64_t Forward_Target_80_To_0x140612d60(void* self); // 0x1406927d0 (leaf_au)
}

// Entry points from tools/entry_point_scan.py (round 58).
namespace leaf {
std::uint32_t crc32_bytes_Entry(const void* source, std::uint32_t bytes, std::uint32_t previous); // 0x140215a30
std::uint32_t Advance_84_If_Below_88_Entry(void* self); // 0x140282190
void* Find_Successor_Field_498_Entry(void* self, void* key); // 0x14028aaa0
void* First_Flagged62_Element_Entry(void* self); // 0x140294a00
void* Get_Head_If_Count_Entry(void* self); // 0x1402ac5a0
void* Cached_List_Element_At_Entry(void* self, std::int32_t index); // 0x1402ac9c0
void* Lookup_And_Attach_Entry(void* self, std::uint64_t key, std::int32_t flag); // 0x1402bd2f0
void Clear_Byte_6c_For_Kinds_5_To_10_Entry(void* self); // 0x140392570
bool Sub_Query_Greater_Than_Zero_Entry(void* self, std::uintptr_t arg); // 0x140398670
std::uint32_t Check_Target_100_Key_Entry(void* self, std::uint64_t key); // 0x1403a00b0
void* Construct_Hash_Map_U32_JL(void* self, std::uint64_t allocator_param); // 0x1403ef160
bool Erase_Node_By_Key_Entry(void* self, std::uint64_t key); // 0x1403fdb40
void Remove_Pointer_And_Delete_Entry(void* self, void* item); // 0x1404260d0
bool Record150_Level_Le_Global_Level_Entry(void* a0, void* object); // 0x14042daf0
float Ratio_Of_Object_Target_158_Entry(void* ignored, void* object); // 0x140491f30
void* Copy_Object_Key_Record_Entry(void* destination, const void* source); // 0x1404ad4a0
void* Init_Key_Record_Mask_3fffff_Entry(void* self); // 0x1404ad510
void* Find_Element_Iterator_By_Key_Entry(void* self, void* out, std::uint64_t key); // 0x1404b03b0
void* Lookup_Matching_Element_Owner_Entry(void* self); // 0x1404b0660
void* Construct_InvasionBlockStatus_Entry(void* self); // 0x140511820
bool Singleton_Gate_Check_Entry(void* self); // 0x140527620
void* Construct_FleetManagementEvent_Entry(void* self); // 0x1405af020
std::uint32_t Lookup_Key_Ptr_Flag_Entry(void* self, std::int32_t key, void* ptr); // 0x1405b42c0
void* Get_Entry_To_Out_Then_Slot0_Entry(void* self, void* out, std::uint32_t index); // 0x1405fcc10
void* Record100_Copy_Entry(void* destination, const void* source); // 0x140647b90
std::int32_t Pointer_Table_Item_Field_18_Entry(void* self, std::int32_t index); // 0x14066fca0
void* Item_Body_At_Index_Entry(void* self, std::int32_t index); // 0x14066fcb0
void* Factory_ReinforceBlockStatus_Entry(std::int32_t value); // 0x14069fbb0
void* Factory_TacticalBuildBlockStatus_Entry(std::int32_t value); // 0x1406e6830
void* Construct_SpaceMovementBlockStatus_Entry(void* self); // 0x140738870
std::uint32_t Flag_Check_Child_Record_Entry(void* self); // 0x140739480
void Connect_Item_To_Holder_40_Entry(void* self, void* item); // 0x14073ba00
void Attach_New_GameObject_List_Entry(void* self, void* keep); // 0x14073ba70
void* Construct_LandMovementBlockStatus_Entry(void* self); // 0x14073baf0
std::uint32_t Get_Byte_40_After_Optional_Refresh_Entry(void* self); // 0x14073cab0
void Uninitialized_Move_Strings_Entry(void* context,void* first,void* last,void* destination); // 0x140148a10
}

namespace leaf {
// Owned entry for the existing scene angle-pair operation.
void Store_Angle_Pair_Vector_Entry(void* self, std::int32_t index, float angle_a, float angle_b);
}  // namespace leaf
