#include "game/foundation/last_formation_order.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
// Leaf group hx: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose callee contracts or return
// values could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"

namespace game {
// Recovered in game/crc32.cpp (no header); the CRC routine 0x140215a70 itself.
std::uint32_t crc32_words(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// ---- Toggle family (0x140347360, 0x1403473c0, 0x140347420, 0x140347480,
// 0x140347520) -------------------------------------------------------------
// Each routine flips one flag byte (sete on its old value) and returns the old
// value zero-extended. When the old value was clear, it also clears a few
// neighbouring bytes and, if the global pointer it names is set, posts that
// pointer to the global object at 0x140b27e60 through 0x1402d5290. The
// third argument there is a float zero (xmm2); r9 and the stack slot are int
// zeros. The flag bytes and the cleared ranges never overlap.

// Flips the byte at flag_va and returns its old value.
std::uint32_t Flip_Flag_Byte(std::uintptr_t flag_va) {
    std::uint8_t* flag = reinterpret_cast<std::uint8_t*>(static_cast<unsigned char*>(engine::ui::Command_Bar())+(flag_va-0x140b27f60));
    const std::uint32_t old = *flag;
    *flag = old == 0 ? 1 : 0;
    return old;
}

// Posts the global pointer at value_va to the global object. Returns the
// callee's eax, or 0 when there is nothing to post (the original then leaves
// rax as the zero old value).
// Returns 0x1402d5290's full rax (the toggles end in that call).
std::uint64_t Post_Global_Pointer(void** value_field) {
    void* value = *value_field;
    if (value == nullptr) {
        return 0;
    }
    return static_cast<std::uint64_t>(static_cast<std::uint64_t>(leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), value, 0.0f, std::uint8_t{0}, std::int32_t{0})));
}

// 0x140347360: flag byte 0x140b29fc1; clears word 0x140b29fc2 and bytes
// 0x140b29fc4, 0x140b29fc0; posts 0x140b302a8.
std::uint64_t Toggle_Flag_Post_A() {
    const std::uint32_t old = Flip_Flag_Byte(0x140b29fc1);
    if (old != 0) {
        return old;
    }
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc2>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>() = 0;
    return Post_Global_Pointer(audio::Audio_Constants_Field<void*,0x148>());
}
REIMPL_REPLACE(0x140347360, Toggle_Flag_Post_A);
extern "C" void* Owned_Named_Method_140347360() noexcept {return reinterpret_cast<void*>(&Toggle_Flag_Post_A);}

// 0x1403473c0: flag byte 0x140b29fc3; clears word 0x140b29fc1 and bytes
// 0x140b29fc4, 0x140b29fc0; posts 0x140b302b8.
std::uint64_t Toggle_Flag_Post_B() {
    const std::uint32_t old = Flip_Flag_Byte(0x140b29fc3);
    if (old != 0) {
        return old;
    }
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>() = 0;
    return Post_Global_Pointer(audio::Audio_Constants_Field<void*,0x158>());
}
REIMPL_REPLACE(0x1403473c0, Toggle_Flag_Post_B);
extern "C" void* Owned_Named_Method_1403473c0() noexcept {return reinterpret_cast<void*>(&Toggle_Flag_Post_B);}

// 0x140347420: flag byte 0x140b29fc2; clears word 0x140b29fc0 and word
// 0x140b29fc3; posts 0x140b302c8.
std::uint64_t Toggle_Flag_Post_C() {
    const std::uint32_t old = Flip_Flag_Byte(0x140b29fc2);
    if (old != 0) {
        return old;
    }
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc0>() = 0;
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc3>() = 0;
    return Post_Global_Pointer(audio::Audio_Constants_Field<void*,0x168>());
}
REIMPL_REPLACE(0x140347420, Toggle_Flag_Post_C);
extern "C" void* Owned_Named_Method_140347420() noexcept {return reinterpret_cast<void*>(&Toggle_Flag_Post_C);}

// 0x140347480: flag byte 0x140b29fc4; clears word 0x140b29fc1 and bytes
// 0x140b29fc3, 0x140b29fc0; posts 0x140b302d8.
std::uint64_t Toggle_Flag_Post_D() {
    const std::uint32_t old = Flip_Flag_Byte(0x140b29fc4);
    if (old != 0) {
        return old;
    }
    *engine::ui::Command_Bar_At<std::uint16_t,0x140b29fc1>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc3>() = 0;
    *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc0>() = 0;
    return Post_Global_Pointer(audio::Audio_Constants_Field<void*,0x178>());
}
REIMPL_REPLACE(0x140347480, Toggle_Flag_Post_D);
extern "C" void* Owned_Named_Method_140347480() noexcept {return reinterpret_cast<void*>(&Toggle_Flag_Post_D);}

// 0x140347520: flag byte 0x140b29fc0; clears the dword at 0x140b29fc1; posts
// 0x140b302f8.
std::uint64_t Toggle_Flag_Post_E() {
    const std::uint32_t old = Flip_Flag_Byte(0x140b29fc0);
    if (old != 0) {
        return old;
    }
    *engine::ui::Command_Bar_At<std::uint32_t,0x140b29fc1>() = 0;
    return Post_Global_Pointer(audio::Audio_Constants_Field<void*,0x198>());
}
REIMPL_REPLACE(0x140347520, Toggle_Flag_Post_E);
extern "C" void* Owned_Named_Method_140347520() noexcept {return reinterpret_cast<void*>(&Toggle_Flag_Post_E);}

// ---- 0x140040f760 family: float keys --------------------------------------
// Original name unknown. Score of an object: field_114 * K + C * field_118,
// where the object's data is reached through +0xa8 and K (0x140b2f108) and C
// (0x140b2f10c) are float globals in .data, read at run time.
struct Score_Data {
    std::uint8_t pad_0000[0x114];
    float field_114;
    float field_118;
};
static_assert(offsetof(Score_Data, field_114) == 0x114);
static_assert(offsetof(Score_Data, field_118) == 0x118);

struct Score_Object {
    std::uint8_t pad_0000[0xa8];
    Score_Data* data_a8;
};
static_assert(offsetof(Score_Object, data_a8) == 0xa8);

float Score_Of(void* object) {
    const float k = foundation::Formation_Sort_Direction()[0];
    const float c = foundation::Formation_Sort_Direction()[1];
    const Score_Data* data = static_cast<Score_Object*>(object)->data_a8;
    return data->field_114 * k + c * data->field_118;
}

// 0x14040f760: returns Score_Of(a) > Score_Of(b). A NaN score gives false.
bool Is_Scaled_Score_Greater(void* a, void* b) {
    const float score_a = Score_Of(a);
    const float score_b = Score_Of(b);
    return score_a > score_b;
}
REIMPL_REPLACE(0x14040f760, Is_Scaled_Score_Greater);

// 0x14043b420: returns key(a) > key(b), where key is the float returned by
// 0x14041b2a0 (it reads only rcx). Either pointer null gives false.
bool Is_Float_Key_Greater(void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    const float key_a = static_cast<float>(leaf::Minimum_Selected_Speed_PC(a));
    const float key_b = static_cast<float>(leaf::Minimum_Selected_Speed_PC(b));
    return key_a > key_b;
}
REIMPL_REPLACE(0x14043b420, Is_Float_Key_Greater);

// ---- 0x1405a9bb0 ------------------------------------------------------------
// Original name unknown. Each object carries a sub-object at +0x30; 0x140215a70
// is called on it with edx = 12 and r8 = 0 (both set by the original), and the
// two unsigned results are compared: first < second.
struct Keyed_Object {
    std::uint8_t pad_0000[0x30];
    std::uint8_t key_30[1];
};
static_assert(offsetof(Keyed_Object, key_30) == 0x30);

std::uint32_t Keyed_Sub_Object_Value(void* object) {
    return game::crc32_words(static_cast<Keyed_Object*>(object)->key_30, 12, 0);
}

bool Is_Keyed_Sub_Object_Less(void* a, void* b) {
    const std::uint32_t first = Keyed_Sub_Object_Value(a);
    const std::uint32_t second = Keyed_Sub_Object_Value(b);
    return first < second;
}
REIMPL_REPLACE(0x1405a9bb0, Is_Keyed_Sub_Object_Less);

// ---- 0x14057d870: GameObjectWrapper::Mark_Parent_Mode_Object_For_Death -----
// The wrapper holds its target object at +0x60. A null target logs the
// message through 0x140248620 (with the context argument, which the original
// passes in rcx). Otherwise, unless the target's field at +0x54 is 0x3fffff, it
// calls 0x1402b2cc0(target+0x2b8, field_54, target+0x298, target). Returns 0.
struct Mark_Target {
    std::uint8_t pad_0000[0x54];
    std::int32_t field_54;
    std::uint8_t pad_0058[0x298 - 0x58];
    void* ptr_298;
    std::uint8_t pad_02a0[0x2b8 - 0x2a0];
    void* ptr_2b8;
};
static_assert(offsetof(Mark_Target, field_54) == 0x54);
static_assert(offsetof(Mark_Target, ptr_298) == 0x298);
static_assert(offsetof(Mark_Target, ptr_2b8) == 0x2b8);

struct Mark_Wrapper {
    std::uint8_t pad_0000[0x60];
    Mark_Target* target_60;
};
static_assert(offsetof(Mark_Wrapper, target_60) == 0x60);

std::uint32_t Mark_Parent_Mode_Object_For_Death(void* wrapper, void* context) {
    Mark_Target* target = static_cast<Mark_Wrapper*>(wrapper)->target_60;
    if (target == nullptr) {
        leaf::Lua_Warning_WA(context,
                           reimpl::at<const char>(0x14089d330));
        return 0;
    }
    if (target->field_54 != 0x3fffff) {
        leaf::Mark_Successor_Owner_TG(target->ptr_2b8, target->field_54, target->ptr_298,
                           static_cast<void*>(target));
    }
    return 0;
}
REIMPL_REPLACE(0x14057d870, Mark_Parent_Mode_Object_For_Death);

// ---- 0x14057ea50: GameObjectWrapper::Play_Cinematic_Engine_Flyby -----------
// Same wrapper as above. A null target logs through 0x140248190 with the
// context. Otherwise the target's sub-object at +0x298 gives a value at +0x1520;
// when that is set, 0x1402d5320(global, value, target, 0.0f, 0) is called
// (the fourth slot is a float, so r9 is not an argument). Returns 0.
struct Flyby_Sub {
    std::uint8_t pad_0000[0x1520];
    void* ptr_1520;
};
static_assert(offsetof(Flyby_Sub, ptr_1520) == 0x1520);

struct Flyby_Target {
    std::uint8_t pad_0000[0x298];
    Flyby_Sub* sub_298;
};
static_assert(offsetof(Flyby_Target, sub_298) == 0x298);

struct Flyby_Wrapper {
    std::uint8_t pad_0000[0x60];
    Flyby_Target* target_60;
};
static_assert(offsetof(Flyby_Wrapper, target_60) == 0x60);

std::uint32_t Play_Cinematic_Engine_Flyby(void* wrapper, void* context) {
    Flyby_Target* target = static_cast<Flyby_Wrapper*>(wrapper)->target_60;
    if (target == nullptr) {
        leaf::Script_Error_VR(context, "GameObjectWrapper::Play_Cinematic_Engine_Flyby -- Object invalid");
        return 0;
    }
    void* value = target->sub_298->ptr_1520;
    if (value != nullptr) {
        leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), value,
                           static_cast<void*>(target), 0.0f, std::uint8_t{0});
    }
    return 0;
}
REIMPL_REPLACE(0x14057ea50, Play_Cinematic_Engine_Flyby);

// ---- Property getters (0x14064fd20, 0x1406511c0, 0x14065c120, 0x14065c160,
// 0x14065e010, 0x14065e4f0, 0x14065e5a0) -------------------------------------
// These take (self, rdx, double* out). rdx is never read by the originals and
// is only a placeholder here. A null sub-object gives false and leaves *out
// alone; otherwise the routine returns true.

// 0x14064fd20: object at +0x88; *out = 1.0 when the object's byte at +0x13 is
// set, else 0.0 (the constant 0x1407ffaf8 is 1.0f).
struct Flag_Object {
    std::uint8_t pad_0000[0x13];
    std::uint8_t flag_13;
};
static_assert(offsetof(Flag_Object, flag_13) == 0x13);

struct Flag_Owner {
    std::uint8_t pad_0000[0x88];
    Flag_Object* object_88;
};
static_assert(offsetof(Flag_Owner, object_88) == 0x88);

bool Get_Flag_As_One_Or_Zero(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    Flag_Object* object = static_cast<Flag_Owner*>(self)->object_88;
    if (object == nullptr) {
        return false;
    }
    *out = object->flag_13 != 0 ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x14064fd20, Get_Flag_As_One_Or_Zero);

// 0x1406511c0: object at +0x88; *out = (double)0x1403733c0(object, 0), with
// the out pointer still in r8 (the callee does not read it).
struct Int_Query_Owner {
    std::uint8_t pad_0000[0x88];
    void* object_88;
};
static_assert(offsetof(Int_Query_Owner, object_88) == 0x88);

bool Get_Int_Query_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    void* object = static_cast<Int_Query_Owner*>(self)->object_88;
    if (object == nullptr) {
        return false;
    }
    const std::int32_t value = leaf::Int_From_Owner_Or_Object_Sub(object, nullptr);
    *out = static_cast<double>(value);
    return true;
}
REIMPL_REPLACE(0x1406511c0, Get_Int_Query_As_Double);

// Objects at +0x98 of self (the "A" object) and +0x58/+0x50 of the second
// argument (the "C" object), shared by the two query routines below.
struct Query_Owner {
    std::uint8_t pad_0000[0x98];
    void* object_98;
};
static_assert(offsetof(Query_Owner, object_98) == 0x98);

struct Query_Source {
    std::uint8_t pad_0000[0x50];
    void* value_50;
};
static_assert(offsetof(Query_Source, value_50) == 0x50);

struct Query_Link {
    std::uint8_t pad_0000[0x58];
    Query_Source* source_58;
};
static_assert(offsetof(Query_Link, source_58) == 0x58);

// Calls 0x1404e1dc0(A, out, C, flag). When it returns zero, *out is set to 0.
bool Query_Into_Out(void* self, void* link, double* out, std::uint8_t flag) {
    void* a = static_cast<Query_Owner*>(self)->object_98;
    void* c = static_cast<Query_Link*>(link)->source_58->value_50;
    const std::uint8_t result = static_cast<std::uint8_t>(leaf::Find_Table_Entry(a, out, c, flag));
    if (result == 0) {
        *out = 0.0;
    }
    return true;
}

// 0x14065c120: flag argument 0.
bool Query_Into_Out_Flag_0(void* self, void* link, double* out) {
    return Query_Into_Out(self, link, out, std::uint8_t{0});
}
REIMPL_REPLACE(0x14065c120, Query_Into_Out_Flag_0);

// 0x14065c160: flag argument 1 (only its low byte is set by the original).
bool Query_Into_Out_Flag_1(void* self, void* link, double* out) {
    return Query_Into_Out(self, link, out, std::uint8_t{1});
}
REIMPL_REPLACE(0x14065c160, Query_Into_Out_Flag_1);

// 0x14065e010: object at +0x98; calls 0x1403a0910(object), which reads only
// rcx. When it returns true, *out = 1.0.
bool Get_Object_Flag_As_One(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    void* object = static_cast<Query_Owner*>(self)->object_98;
    if (object == nullptr) {
        return false;
    }
    if (leaf::Target_Field_2f4_Not_Minus_One(object)) {
        *out = 1.0;
    }
    return true;
}
REIMPL_REPLACE(0x14065e010, Get_Object_Flag_As_One);

// Object at +0x98 whose +0x298 pointer is the first callee argument and which
// is also passed as the second argument (rdx).
struct Query_Object {
    std::uint8_t pad_0000[0x298];
    void* ptr_298;
};
static_assert(offsetof(Query_Object, ptr_298) == 0x298);

// 0x14065e4f0: *out = (double)(unsigned)Field<0x238,0x668>(obj+0x298, obj).
bool Get_Uint_Query_B_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    void* object = static_cast<Query_Owner*>(self)->object_98;
    if (object == nullptr) {
        return false;
    }
    const auto value = static_cast<std::uint32_t>(statics::Field_Of_Object_Or_Own<0x238, 0x668>(
        static_cast<const std::uint8_t*>(static_cast<Query_Object*>(object)->ptr_298),
        static_cast<const std::uint8_t*>(object)));
    *out = static_cast<double>(value);
    return true;
}
REIMPL_REPLACE(0x14065e4f0, Get_Uint_Query_B_As_Double);

// 0x14065e5a0: *out = (double)Field<0x230,0x92c>(obj+0x298, obj), signed.
bool Get_Int_Query_B_As_Double(void* self, std::uintptr_t /*unused_rdx*/, double* out) {
    void* object = static_cast<Query_Owner*>(self)->object_98;
    if (object == nullptr) {
        return false;
    }
    const std::int32_t value = statics::Field_Of_Object_Or_Own<0x230, 0x92c>(
        static_cast<const std::uint8_t*>(static_cast<Query_Object*>(object)->ptr_298),
        static_cast<const std::uint8_t*>(object));
    *out = static_cast<double>(value);
    return true;
}
REIMPL_REPLACE(0x14065e5a0, Get_Int_Query_B_As_Double);

// ---- 0x140602640: PlayerWrapper::Lua_Enable_As_Actor ----------------------
// The wrapper's player (+0x28) must exist; its AI (+0x360) is then enabled
// through 0x1404b0250 with the global at 0x140b15418. A missing AI logs
// through 0x140248190 with the context. Returns 0.
struct Actor_Player {
    std::uint8_t pad_0000[0x360];
    void* ai_360;
};
static_assert(offsetof(Actor_Player, ai_360) == 0x360);

struct Actor_Wrapper {
    std::uint8_t pad_0000[0x28];
    Actor_Player* player_28;
};
static_assert(offsetof(Actor_Wrapper, player_28) == 0x28);

std::uint32_t PlayerWrapper_Lua_Enable_As_Actor(void* self, void* context) {
    Actor_Player* player = static_cast<Actor_Wrapper*>(self)->player_28;
    if (player == nullptr) {
        return 0;
    }
    void* ai = player->ai_360;
    if (ai == nullptr) {
        leaf::Script_Error_VR(context,
                           "PlayerWrapper::Lua_Enable_As_Actor -- This player has no AI attached to it.");
        return 0;
    }
    leaf::Ensure_Tactical_AI_UC(ai, *engine::modes::Manager_Field<void*,0x38>(), 0, 0);
    return 0;
}
REIMPL_REPLACE(0x140602640, leaf::Player_Enable_As_Actor_HX);

// ---- 0x1403ffda0 ------------------------------------------------------------
// Original name unknown. For an object whose byte at +0x335 is not 0xff, the
// object returned by 0x1403956c0 must have its int at +4 equal to the global
// dword at 0x140a288fc, and the object returned again must have its int at +0xc
// equal to that global (the global is read after each call).
struct Lookup_Owner {
    std::uint8_t pad_0000[0x335];
    std::uint8_t byte_335;
};
static_assert(offsetof(Lookup_Owner, byte_335) == 0x335);

struct Lookup_Result {
    std::uint8_t pad_0000[4];
    std::int32_t field_4;
    std::uint8_t pad_0008[4];
    std::int32_t field_c;
};
static_assert(offsetof(Lookup_Result, field_4) == 4);
static_assert(offsetof(Lookup_Result, field_c) == 0xc);

bool Matches_Current_Lookup_Id(void* self) {
    if (self == nullptr || static_cast<Lookup_Owner*>(self)->byte_335 == 0xff) {
        return false;
    }
    const auto* first = static_cast<Lookup_Result*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(self)));
    if (first->field_4 != engine::planets::Current_Filter.Owner) {
        return false;
    }
    const auto* second = static_cast<Lookup_Result*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(self)));
    return second->field_c == engine::planets::Current_Filter.Owner;
}
REIMPL_REPLACE(0x1403ffda0, Matches_Current_Lookup_Id);

}  // namespace

namespace leaf {
std::uint32_t Player_Enable_As_Actor_HX(void* p,void* s){return PlayerWrapper_Lua_Enable_As_Actor(p,s);}
std::uint32_t Wrapper_Mark_Parent_HX(void* p,void* s){return Mark_Parent_Mode_Object_For_Death(p,s);}
std::uint32_t Wrapper_Engine_Flyby_HX(void* p,void* s){return Play_Cinematic_Engine_Flyby(p,s);}
}

namespace leaf {
bool Evaluate_Type_Hero_Flag(void* owner,void*,double* output){return Get_Flag_As_One_Or_Zero(owner,0,output);}
bool Evaluate_Type_Planet_Income(void* owner,void*,double* output){return Get_Int_Query_As_Double(owner,0,output);}
}

namespace foundation {bool Compare_Formation_Queued_Positions(const void* a,const void* b){return ::Is_Scaled_Score_Greater(const_cast<void*>(a),const_cast<void*>(b));}}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c120(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Query_Into_Out_Flag_0(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65c160(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Query_Into_Out_Flag_1(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e010(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Object_Flag_As_One(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e4f0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Uint_Query_B_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
bool Planet_Callback_65e5a0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Get_Int_Query_B_As_Double(self,reinterpret_cast<std::uintptr_t>(context),const_cast<double*>(output)))!=0;}
}
