#include "game/ai/perceptual_wrappers.hpp"
#include <stdexcept>
#include "game/lua/script/weighted_type_list.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group qr. Descriptive names are original-name unknown unless RTTI is cited.
#include "core/hook.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cmath>
#include <xmmintrin.h>

namespace {
// Layout evidence: the two threshold routines' loads and hash-map calls.
struct ThresholdMode { std::uint8_t Pad[0x34]; std::int32_t Disabled; };
static_assert(offsetof(ThresholdMode, Disabled)==0x34);
struct DwordMap_QR { std::uint8_t Prefix[8]; void* Head; std::uint8_t Rest[0x30]; };
static_assert(offsetof(DwordMap_QR, Head)==8);
static_assert(sizeof(DwordMap_QR)==0x40);
struct ThresholdOwner {
    std::uint8_t Pad[0x28]; DwordMap_QR Map;
    std::uint8_t Pad68[8]; float Minimum; std::uint8_t Pad74[4]; ThresholdMode* Mode;
};
static_assert(offsetof(ThresholdOwner, Map)==0x28);
static_assert(offsetof(ThresholdOwner, Minimum)==0x70);
static_assert(offsetof(ThresholdOwner, Mode)==0x78);
struct ObjectType { std::uint8_t Pad[0x28]; std::uint32_t Key; std::uint8_t Pad2c[4]; float Limit; };
static_assert(offsetof(ObjectType, Key)==0x28);
static_assert(offsetof(ObjectType, Limit)==0x30);
struct ThresholdObject { std::uint8_t Pad[0x48]; ObjectType** Type; std::uint8_t Pad50[0x2c]; float Value; };
static_assert(offsetof(ThresholdObject, Type)==0x48);
static_assert(offsetof(ThresholdObject, Value)==0x7c);
struct ThresholdCoefficients { std::uint8_t Pad[0x44]; float PrimaryBase, PrimaryScale, SecondaryBase, SecondaryScale; };
static_assert(offsetof(ThresholdCoefficients, PrimaryBase)==0x44);
static_assert(offsetof(ThresholdCoefficients, PrimaryScale)==0x48);
static_assert(offsetof(ThresholdCoefficients, SecondaryBase)==0x4c);
static_assert(offsetof(ThresholdCoefficients, SecondaryScale)==0x50);
struct ThresholdNode { std::uint8_t Pad[0x18]; ThresholdCoefficients* Value; };
static_assert(offsetof(ThresholdNode, Value)==0x18);
struct ThresholdRecord { std::uint8_t Pad[0x28]; float Base, Added, Level; std::uint8_t Pad34[4]; float Removed; };
static_assert(offsetof(ThresholdRecord, Base)==0x28);
static_assert(offsetof(ThresholdRecord, Added)==0x2c);
static_assert(offsetof(ThresholdRecord, Level)==0x30);
static_assert(offsetof(ThresholdRecord, Removed)==0x38);
// SSE MINSS/MAXSS select the second operand for unordered or equal operands.
float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
bool Meets_Threshold(void* self, void* object, bool secondary) {
    auto* owner=static_cast<ThresholdOwner*>(self);
    auto* candidate=static_cast<ThresholdObject*>(object);
    if(owner->Mode->Disabled!=0) return true;
    // Missing categories cannot fund this goal. A threshold query must
    // leave the category map untouched for later allocation and removal.
    const auto key=(*candidate->Type)->Key;
    void* found=nullptr;
    leaf::Find_Node_By_Dword_Key_JK(&owner->Map,&found,&key);
    if(found==owner->Map.Head) return false;
    auto* coefficients=static_cast<ThresholdNode*>(found)->Value;
    if(!coefficients) return false;
    auto* record=static_cast<ThresholdRecord*>(leaf::Find_Entry_For_Object_KM(self,object));
    const float scale=secondary ? coefficients->SecondaryScale : coefficients->PrimaryScale;
    const float base=secondary ? coefficients->SecondaryBase : coefficients->PrimaryBase;
    if(record) {
        const float level=Maximum(record->Level,owner->Minimum);
        // The primary routine reverses MAXSS operands, observable for NaNs and signed zero.
        const float initial=secondary ? Maximum(record->Base,0.0f) : Maximum(0.0f,record->Base);
        const float threshold=Maximum(level*scale+base,0.0f);
        const float required=(initial+record->Added)-record->Removed;
        return threshold>=required; // COMISS/JB rejects unordered as well.
    }
    float level=candidate->Value;
    const float limit=(*candidate->Type)->Limit;
    if(limit!=-1.0f) level=Minimum(level,limit); // .rdata 14080080c = -1
    level=Maximum(level,owner->Minimum);
    const float threshold=Maximum(level*scale+base,0.0f);
    return threshold>=leaf::Get_Mode_Gated_Float_MS(object);
}
struct EvaluatorOwner { std::uint8_t Pad[0x40]; DwordMap_QR Records; };
static_assert(offsetof(EvaluatorOwner, Records)==0x40);
struct IntegerPointer { std::uint32_t Key; std::uint8_t Pad[4]; void* Value; };
static_assert(offsetof(IntegerPointer, Key)==0);
static_assert(offsetof(IntegerPointer, Value)==8);
// RTTI GameObjectTypePerceptualEvaluatorClass: secondary base at +18.
struct TypeEvaluator { void* VTable; std::uint8_t Pad[0x10]; void* DiagnosticsVTable; };
static_assert(offsetof(TypeEvaluator, DiagnosticsVTable)==0x18);
// RTTI WeightedTypeListClass: the vector is at +28 (destructor disassembly).
struct WeightedEntry { std::uint8_t Data[0x28]; };
static_assert(sizeof(WeightedEntry)==0x28);
struct WeightedList { void* VTable; std::uint8_t Pad[0x20]; game_stl::Vector<WeightedEntry> Entries; };
static_assert(offsetof(WeightedList, Entries)==0x28);
struct Vec3 { float X,Y,Z; };
static_assert(sizeof(Vec3)==12);
static_assert(offsetof(Vec3, X)==0);
static_assert(offsetof(Vec3, Y)==4);
static_assert(offsetof(Vec3, Z)==8);
struct PathOwner { std::uint8_t Pad[0x194]; float Step; };
static_assert(offsetof(PathOwner, Step)==0x194);
struct MovingObject { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(MovingObject, Type)==0x298);
struct PathTarget { std::uint8_t Pad[0x78]; float X,Y; };
static_assert(offsetof(PathTarget, X)==0x78);
static_assert(offsetof(PathTarget, Y)==0x7c);
struct PathState { std::uint8_t Pad[0x148]; void* Positions; std::uint8_t Pad150[4]; std::int32_t Side; };
static_assert(offsetof(PathState, Positions)==0x148);
static_assert(offsetof(PathState, Side)==0x154);
}
namespace leaf {
bool Meets_Primary_Threshold_QR(void* self,void* object) { return Meets_Threshold(self,object,false); }
REIMPL_REPLACE(0x1406129c0,leaf::Meets_Primary_Threshold_QR);
bool Meets_Secondary_Threshold_QR(void* self,void* object) { return Meets_Threshold(self,object,true); }
REIMPL_REPLACE(0x1406139f0,leaf::Meets_Secondary_Threshold_QR);
bool Insert_Evaluator_Record_QR(void* self,std::uint32_t key,void* value) {
    if(!value) return false;
    auto* owner=static_cast<EvaluatorOwner*>(self);
    void* found[2];
    auto* result=Find_Node_By_Dword_Key_JK(&owner->Records,found,&key);
    if(*result!=owner->Records.Head) return false;
    IntegerPointer pair; pair.Key=key; pair.Value=value;
    std::uint8_t output[16];
    Insert_Integer_Pointer_QJ(&owner->Records,output,&pair);
    return true;
}
REIMPL_REPLACE(0x14064cbd0,leaf::Insert_Evaluator_Record_QR);
void Destroy_Game_Object_Type_Evaluator_QR(void* self) {
    auto* object=static_cast<TypeEvaluator*>(self);
    engine::ai::Install_Type_Evaluator_Tables(object);
    engine::ai::Delete_Type_Evaluator(self,0);
}
REIMPL_REPLACE(0x14064f440,leaf::Destroy_Game_Object_Type_Evaluator_QR);
void* Destroy_Weighted_Type_List_QR(void* self) {return engine::lua::Delete_Weighted_Type_List(self,0);}
REIMPL_REPLACE(0x14068d730,leaf::Destroy_Weighted_Type_List_QR);
std::uint64_t Reallocate_Weighted_Entries_QR(void* self,std::uint64_t capacity) {
    auto* vector=static_cast<game_stl::Vector<WeightedEntry>*>(self);
    const auto count=vector->First?vector->size():0;
    if(capacity>0x666666666666666ULL || capacity<count)throw std::length_error("WeightedTypeList capacity");
    auto* buffer=static_cast<WeightedEntry*>(game_stl::Allocate_Bytes(capacity*0x28));
    std::uint64_t copied=0;
    try{for(;copied<count;++copied){
        std::memcpy(buffer+copied,vector->First+copied,0x28);
        // New addresses must be registered before retiring the old storage.
        *reinterpret_cast<void**>(buffer[copied].Data+0x10)=nullptr;
        foundation::Copy_Name_Reference(buffer[copied].Data+0x10,vector->First[copied].Data+0x10);
    }}catch(...){for(std::uint64_t i=0;i<copied;++i)foundation::Destroy_Name_Reference(buffer[i].Data+0x10);game_stl::Deallocate_Bytes(buffer,capacity*0x28);throw;}
    foundation::Destroy_Name_Entry_Record_Vector(vector);
    vector->First=buffer;vector->Last=buffer?buffer+count:nullptr;vector->End=buffer?buffer+capacity:nullptr;
    return capacity*5;
}
REIMPL_REPLACE(0x14068e810,leaf::Reallocate_Weighted_Entries_QR);
void Advance_Path_Position_QR(void* self,void* object,void* target,void* path,std::int32_t index) {
    auto* state=static_cast<PathState*>(path);
    auto* destination=static_cast<PathTarget*>(target);
    void* positions=state->Positions; // RSI retains this pointer across all callees.
    // Original locals: position at rsp+20, perpendicular at +30, other at +40;
    // each has 16 bytes available before the next local/saved register.
    struct alignas(16) LocalVector { Vec3 Value; float Padding; };
    LocalVector position,perpendicular,other;
    reimpl::original<Vec3*(*)(void*,Vec3*,std::int32_t)>(0x1407b0540)(positions,&position.Value,index);
    const float targetX=destination->X, targetY=destination->Y;
    float dx=targetX-position.Value.X, dy=targetY-position.Value.Y;
    float dz=position.Value.Z-position.Value.Z; // Preserve NaN propagation.
    float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    if(distance>0.0f) { const float inverse=1.0f/distance; dx*=inverse; dy*=inverse; dz*=inverse; }
    const float step=static_cast<PathOwner*>(self)->Step;
    float speed=collision::Collision_Type_Speed(static_cast<MovingObject*>(object)->Type,object);
    speed*=0.2f; // .rdata 1408007b8
    speed*=step;
    distance=Minimum(distance,speed);
    perpendicular.Value={-dy,dx,0.0f};
    Normalize_Vector3_Fast_BP(&perpendicular.Value);
    const float blend=(0x1.99999ap-4f); // 0.1f
    const float otherWeight=1.0f-blend;
    const float cross=((position.Value.Y-(perpendicular.Value.Y+position.Value.Y))*targetX-
        (targetY-(perpendicular.Value.Y+position.Value.Y))*position.Value.X)+
        (targetY-position.Value.Y)*(perpendicular.Value.X+position.Value.X);
    if(0.0f>cross) {
        other.Value={perpendicular.Value.X*otherWeight+dx*blend,dy*blend+perpendicular.Value.Y*otherWeight,dz*blend+perpendicular.Value.Z*otherWeight};
        perpendicular.Value={dx*blend-perpendicular.Value.X*otherWeight,dy*blend-perpendicular.Value.Y*otherWeight,dz*blend-perpendicular.Value.Z*otherWeight};
    } else {
        other.Value={dx*blend-perpendicular.Value.X*otherWeight,dy*blend-perpendicular.Value.Y*otherWeight,dz*blend-perpendicular.Value.Z*otherWeight};
        perpendicular.Value={perpendicular.Value.X*otherWeight+dx*blend,dy*blend+perpendicular.Value.Y*otherWeight,dz*blend+perpendicular.Value.Z*otherWeight};
    }
    Normalize_Vector3_Fast_BP(&other.Value);
    Normalize_Vector3_Fast_BP(&perpendicular.Value);
    Vec3 result;
    if(index==0) {
        dx*=distance; dy*=distance; dz*=distance;
        result={position.Value.X+dx,position.Value.Y+dy,position.Value.Z+dz};
    } else {
        const Vec3 direction=state->Side==0 ? perpendicular.Value : other.Value;
        distance*=0.5f; // .rdata 1408007c0
        result={position.Value.X+direction.X*distance,position.Value.Y+direction.Y*distance,position.Value.Z+direction.Z*distance};
    }
    position.Value=result;
    other.Value=result;
    reimpl::original<void(*)(void*,std::int32_t,const Vec3*)>(0x1407b04c0)(positions,index,&other.Value);
}
REIMPL_REPLACE(0x1406f2490,leaf::Advance_Path_Position_QR);
}
