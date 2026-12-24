#include "game/ai/selection_cache.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/production.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown; these partial layouts follow the assigned instructions.
struct Signal_Listener { std::uint8_t pad[0xd8]; void* Membership; };
static_assert(offsetof(Signal_Listener, Membership)==0xd8);
struct Signal_Source { std::uint8_t pad[0x18]; std::uint8_t Membership[0x20]; std::uint8_t Signal_Interface; };
static_assert(offsetof(Signal_Source, Membership)==0x18);
static_assert(offsetof(Signal_Source, Signal_Interface)==0x38);
struct Path_Parameters {
    std::uint8_t pad[0x78];
    std::uint32_t First, Second, Third, Fourth, Fifth;
    std::uint32_t Quad_A[4], Quad_B[4];
    std::uint32_t Value_AC, Value_B0, Value_B4, Value_B8;
    std::uint8_t Flag_BC, Flag_BD, Flag_BE;
};
static_assert(offsetof(Path_Parameters, First)==0x78);
static_assert(offsetof(Path_Parameters, Second)==0x7c);
static_assert(offsetof(Path_Parameters, Third)==0x80);
static_assert(offsetof(Path_Parameters, Fourth)==0x84);
static_assert(offsetof(Path_Parameters, Fifth)==0x88);
static_assert(offsetof(Path_Parameters, Quad_A)==0x8c);
static_assert(offsetof(Path_Parameters, Quad_B)==0x9c);
static_assert(offsetof(Path_Parameters, Value_AC)==0xac);
static_assert(offsetof(Path_Parameters, Value_B0)==0xb0);
static_assert(offsetof(Path_Parameters, Value_B4)==0xb4);
static_assert(offsetof(Path_Parameters, Value_B8)==0xb8);
static_assert(offsetof(Path_Parameters, Flag_BC)==0xbc);
static_assert(offsetof(Path_Parameters, Flag_BD)==0xbd);
static_assert(offsetof(Path_Parameters, Flag_BE)==0xbe);
struct Relation_Object {
    std::uint8_t pad[0x58]; std::uint32_t Owner_Id;
    std::uint8_t gap[0x2a0-0x5c]; void* Required_Component;
    std::uint8_t gap2[0x3b4-0x2a8]; std::uint8_t Special_Relation;
};
static_assert(offsetof(Relation_Object, Owner_Id)==0x58);
static_assert(offsetof(Relation_Object, Required_Component)==0x2a0);
static_assert(offsetof(Relation_Object, Special_Relation)==0x3b4);
struct Evaluator { std::uint8_t pad[0x98]; void* Object; };
static_assert(offsetof(Evaluator, Object)==0x98);
struct Type_Data { std::uint8_t pad[0x960]; std::int32_t Special_Count; std::uint8_t gap[0x1648-0x964]; std::uint64_t Categories; };
static_assert(offsetof(Type_Data, Special_Count)==0x960);
static_assert(offsetof(Type_Data, Categories)==0x1648);
struct Hardpoint_Type { std::uint8_t pad[0x4d]; std::uint8_t Active; };
static_assert(offsetof(Hardpoint_Type, Active)==0x4d);
struct Hardpoint { std::uint8_t pad[0x20]; Hardpoint_Type* Type; float Value; };
static_assert(offsetof(Hardpoint, Type)==0x20);
static_assert(offsetof(Hardpoint, Value)==0x28);
struct Hardpoint_List { std::uint8_t pad[8]; Hardpoint** Items; std::int32_t Count; };
static_assert(offsetof(Hardpoint_List, Items)==8);
static_assert(offsetof(Hardpoint_List, Count)==0x10);
struct Hardpoint_Mode { std::uint8_t pad[0xa8]; std::uint8_t Enabled; };
static_assert(offsetof(Hardpoint_Mode, Enabled)==0xa8);
struct Hardpoint_Object { std::uint8_t pad[0x298]; Hardpoint_Mode* Mode; std::uint8_t gap[0x30]; Hardpoint_List* Hardpoints; };
static_assert(offsetof(Hardpoint_Object, Mode)==0x298);
static_assert(offsetof(Hardpoint_Object, Hardpoints)==0x2d0);
struct Weight { std::int32_t Category; float Value; };
static_assert(offsetof(Weight, Category)==0);
static_assert(offsetof(Weight, Value)==4);
static_assert(sizeof(Weight)==8);
struct Weight_Owner { std::uint8_t pad[0x98]; Weight* First; Weight* Last; };
static_assert(offsetof(Weight_Owner, First)==0x98);
static_assert(offsetof(Weight_Owner, Last)==0xa0);
struct Category_Value { std::uint64_t Id; double Value; std::uint8_t Special; std::uint8_t pad[7]; };
static_assert(offsetof(Category_Value, Id)==0);
static_assert(offsetof(Category_Value, Value)==8);
static_assert(offsetof(Category_Value, Special)==0x10);
static_assert(sizeof(Category_Value)==0x18);
struct Category_Vector { Category_Value* First; Category_Value* Last; };
static_assert(offsetof(Category_Vector, First)==0);
static_assert(offsetof(Category_Vector, Last)==8);
struct Modifier_Vector { float* First; };
static_assert(offsetof(Modifier_Vector, First)==0);
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
struct Motion_Parent { std::uint8_t pad[0x164]; Matrix Transform; };
static_assert(offsetof(Motion_Parent, Transform)==0x164);
struct Motion_Object {
    std::uint8_t pad[0x78]; float Position[3]; std::uint8_t gap[0x24]; Motion_Parent* Parent;
    std::uint8_t gap2[0x248-0xb0]; Matrix Transform;
};
static_assert(offsetof(Motion_Object, Position)==0x78);
static_assert(offsetof(Motion_Object, Parent)==0xa8);
static_assert(offsetof(Motion_Object, Transform)==0x248);
static_assert(offsetof(Matrix, Values)==0);
// All writes must run, even when an earlier writer operation failed.
void Write_Field(ChunkWriterClass* writer, std::uint8_t id, const void* field, std::int32_t bytes, std::uint8_t& ok) {
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Micro_Chunk(id));
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Write(field, bytes, nullptr));
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Micro_Chunk());
}
}

namespace leaf {
// Callback pointer at 0x14087b870. Unhandled signals return an unspecified RAX (zero here).
std::uintptr_t Path_Object_Signal_RQ(void* self, void* sender, std::uint32_t signal, void* argument) {
    if (signal==0x1c) return Attach_Eligible_Path_Object_RO(self,argument);
    if (signal!=0x10) return 0;
    void* member=nullptr;
    if (sender) {
        auto* source=reinterpret_cast<Signal_Source*>(static_cast<std::uint8_t*>(sender)-offsetof(Signal_Source,Signal_Interface));
        if (source) member=source->Membership;
    }
    Detach_Intrusive_Membership_BP(static_cast<Signal_Listener*>(self)->Membership,member);
    return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,self,0x10);
}
REIMPL_REPLACE(0x14050a240, leaf::Path_Object_Signal_RQ);

// Vtable references at 0x1408b54b8 and 0x1408b55d0.
std::uint8_t Save_Path_Pair_RQ(void* self, void* output) {
    auto* p=static_cast<Path_Parameters*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=Save_Path_Record_RN(self,output);
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Chunk(0x10000));
    Write_Field(writer,0,&p->First,4,ok);
    Write_Field(writer,1,&p->Second,4,ok);
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1406874c0, leaf::Save_Path_Pair_RQ);

// Vtable reference at 0x1408ca760.
bool Can_Target_Damaged_Object_RQ(void* self, void* owner, void* target) {
    if (!owner) return false;
    auto* a=static_cast<Relation_Object*>(owner);
    auto* b=static_cast<Relation_Object*>(target);
    if (!Relate_Flag_Owner_Pair_Entry(target,a->Owner_Id,0)) return false;
    if (Get_Speed_Fraction_RN(target)>=1.0f) return false;
    if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),target)) return false;
    if (!b->Required_Component) return false;
    if ((a->Special_Relation==1 || b->Special_Relation==1) && !GameObject_Shares_Hero_Clash_OT(owner,target)) return false;
    return true;
}
REIMPL_REPLACE(0x14070ca40, leaf::Can_Target_Damaged_Object_RQ);

// Vtable references at 0x1408c0a48, 0x1408c10a0 and 0x1408ceaf8.
bool Evaluate_Remaining_Type_Value_RQ(void* self, void* context, double* result) {
    auto* evaluator=static_cast<Evaluator*>(self);
    if (evaluator->Object) {
        std::uint64_t number_bits=0;
        Lookup_Lua_Number_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c64>(),&number_bits);
        std::uint64_t mask=~std::uint64_t{0};
        Lookup_Lua_Pointer_Bits_NL(context,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
        auto* type=static_cast<Type_Data*>(Query_Slot2_Then_Forward(evaluator->Object));
        if (type) {
            double value=0.0;
            if (mask&type->Categories) {
                double coefficient; std::memcpy(&coefficient,&number_bits,8);
                const float remaining=1.0f-Get_Speed_Fraction_RN(evaluator->Object);
                const double multiplier=1.0-static_cast<double>(remaining)*coefficient;
                value=static_cast<double>(Get_Type_Scaled_Value_MC(type))*multiplier;
            }
            *result=value;
            return true;
        }
    }
    *result=0.0;
    return false;
}
REIMPL_REPLACE(0x140733400, leaf::Evaluate_Remaining_Type_Value_RQ);

float Get_Active_Hardpoint_Fraction_RQ(void* self) {
    float fallback=Get_Speed_Fraction_RN(self);
    auto* object=static_cast<Hardpoint_Object*>(self);
    auto* list=object->Hardpoints;
    if (!list || list->Count<1) return fallback;
    const std::int64_t count=list->Count;
    auto** items=list->Items;
    std::int32_t active=0;
    for (std::int64_t i=0;i<count;++i) if (items[i] && items[i]->Type->Active==1) ++active;
    if (active<1 || !object->Mode->Enabled) return fallback;
    active=0;
    for (std::int64_t i=0;i<count;++i) if (items[i] && items[i]->Type->Active==1) ++active;
    if (active<1 || static_cast<std::uint32_t>(active)==Count_Destroyed_Level_Hardpoints_CL(self)) return 0.0f;
    float total=0.0f, maximum=0.0f;
    for (std::int64_t i=0;i<count;++i) {
        auto* item=object->Hardpoints->Items[i];
        if (item->Type->Active==1 && Clamp_Field_28_By_Value(item)>0.0f) {
            item=object->Hardpoints->Items[i];
            total+=item->Value;
            maximum+=Get_Modified_Mode_Value_RI(item);
        }
    }
    if (total==0.0f || maximum==0.0f) return 0.0f;
    const float fraction=total/maximum;
    // COMISS 1,fraction takes the saturation path for unordered inputs too.
    if (!(1.0f>fraction)) return 1.0f;
    return fraction>0.0f ? fraction : 0.0f;
}
REIMPL_REPLACE(0x140396e60, leaf::Get_Active_Hardpoint_Fraction_RQ);

void Select_Weighted_Category_RQ(void*, void* type, void* weights, void* values, void* limits, float* best, std::int32_t* selected, void* object, float scale, std::uint8_t unrestricted) {
    float strength=Get_Type_Scaled_Value_MC(type);
    if (object) strength*=Get_Speed_Fraction_RN(object);
    if (0.0f>=strength) return; // Unordered falls through in the original COMISS.
    auto* entries=static_cast<Weight_Owner*>(weights);
    auto* scores=static_cast<Category_Vector*>(values);
    auto* thresholds=static_cast<Category_Vector*>(limits);
    if (entries->First==entries->Last) return;
    std::uint32_t i=0;
    do {
        const auto weight=entries->First[i];
        const auto category=weight.Category;
        float value=static_cast<float>(scores->First[category].Value);
        if (!(0.0f>=weight.Value) && !(0.0f>=value)) {
            bool accept=unrestricted!=0;
            if (!accept) {
                const float limit=static_cast<float>(thresholds->First[category].Value)*scale;
                if (!(limit>=value)) {
                    accept=true;
                    if (Field_Pair_By_Index(type,0)>0 && engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap!=unrestricted) {
                        const auto divisor=Field_Pair_By_Index(type,0);
                        const float decrement=static_cast<float>(*engine::ai::Selection_Cache_Value<std::int32_t>(engine::ai::Selection_Value::PopulationCapacity)/divisor)*(weight.Value*strength);
                        if (value-decrement>limit) accept=false;
                    }
                }
            }
            if (accept) {
                const float amount=weight.Value*strength;
                float residual=value-amount;
                value=value>amount ? value : amount; // MAXSS uses its second operand on NaN/equality.
                residual=residual>0.0f ? residual : 0.0f;
                const float ratio=residual/value;
                const float product=ratio*(-ratio);
                float benefit=static_cast<float>(static_cast<double>(product)+1.0);
                if (!(benefit>0.0f)) benefit=0.0f;
                benefit*=weight.Value;
                if (benefit>*best) { *best=benefit; *selected=category; }
            }
        }
        ++i;
    } while (static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(entries->Last-entries->First));
}
REIMPL_REPLACE(0x14072b6a0, leaf::Select_Weighted_Category_RQ);

float* Solve_Motion_Intercept_RQ(void*, float* result, void* self, const float* destination, const float* origin, float radius) {
    auto* object=static_cast<Motion_Object*>(self);
    const float scale=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    const float offset_x=destination[0]-object->Position[0];
    const float offset_z=destination[2]-object->Position[2];
    const float offset_y=destination[1]-object->Position[1];
    const Matrix* reference=object->Parent ? &object->Parent->Transform : &object->Transform;
    const float dx=destination[0]-origin[0], dz=destination[2]-origin[2], dy=destination[1]-origin[1];
    const float vx=(object->Transform.Values[3]-reference->Values[3])*scale;
    const float vy=(object->Transform.Values[7]-reference->Values[7])*scale;
    const float vz=(object->Transform.Values[11]-reference->Values[11])*scale;
    const float scaled_radius=scale*radius;
    const float a=((vy*vy+vx*vx)+vz*vz)-scaled_radius*scaled_radius;
    const float b=((vy*dy+dx*vx)+vz*dz)*2.0f;
    const float c=(dx*dx+dy*dy)+dz*dz;
    const float discriminant=b*b-(a*4.0f)*c;
    float time=0.0f;
    bool found=false;
    if (!(0.0f>discriminant)) {
        if (a==0.0f) {
            if (b!=0.0f) { time=-c/b; found=!(0.0f>time); }
        } else {
            const float root=foundation::Square_Root(discriminant);
            const float first=(root-b)/(a*2.0f), second=(-b-root)/(a*2.0f);
            if (first>0.0f) { time=second>0.0f ? (first<second ? first : second) : first; found=true; }
            else if (second>0.0f) { time=second; found=true; }
        }
    }
    if (found) {
        auto* position=static_cast<float*>(Predict_Position_RM(self,time));
        // Load all three components before writing the possibly aliased output.
        const float z=offset_z+position[2], y=offset_y+position[1], x=offset_x+position[0];
        result[2]=z; result[1]=y; result[0]=x;
    } else { result[0]=0.0f; result[1]=0.0f; result[2]=0.0f; }
    return result;
}
REIMPL_REPLACE(0x140399e20, leaf::Solve_Motion_Intercept_RQ);

// Vtable reference at 0x1408b50f8.
std::uint8_t Save_Path_Parameters_RQ(void* self, void* output) {
    auto* p=static_cast<Path_Parameters*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=Save_Path_Record_RN(self,output);
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::Begin_Chunk(0x10000));
    Write_Field(writer,0,&p->First,4,ok);
    Write_Field(writer,1,&p->Second,4,ok);
    Write_Field(writer,2,&p->Third,4,ok);
    Write_Field(writer,5,&p->Fourth,4,ok);
    Write_Field(writer,6,&p->Fifth,4,ok);
    Write_Field(writer,9,&p->Flag_BC,1,ok);
    Write_Field(writer,7,&p->Value_B4,4,ok);
    Write_Field(writer,10,&p->Flag_BE,1,ok);
    Write_Field(writer,11,&p->Flag_BD,1,ok);
    Write_Field(writer,8,&p->Value_B8,4,ok);
    Write_Field(writer,14,&p->Value_B0,4,ok);
    Write_Field(writer,15,&p->Value_AC,4,ok);
    ok &= static_cast<std::uint8_t>(Write_Four_Dwords_In_Micro_Chunk(output,12,p->Quad_A));
    ok &= static_cast<std::uint8_t>(Write_Four_Dwords_In_Micro_Chunk(output,13,p->Quad_B));
    ok &= static_cast<std::uint8_t>(writer->ChunkWriterClass::End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140681210, leaf::Save_Path_Parameters_RQ);

void Subtract_Type_Category_Value_RQ(void* self, std::int32_t category, void* values, void* modifiers, void* context, std::int32_t key, void* object) {
    if (!self) return;
    auto* type=static_cast<Type_Data*>(self);
    auto mask=type->Categories;
    std::int32_t bit=mask ? Popcount64_Swar((mask-1)^mask)-1 : -1;
    float strength=Get_Type_Scaled_Value_MC(self);
    if (object) strength*=Get_Speed_Fraction_RN(object);
    float modifier=0.0f;
    if (bit>-1) {
        auto* data=static_cast<Modifier_Vector*>(modifiers)->First;
        do {
            if (data[bit]>modifier) modifier=data[bit]+1.0f;
            mask &= ~(std::uint64_t{1} << (bit&63));
            if (!mask) break;
            // Original inlines the same SWAR popcount after the first iteration.
            auto bits=(mask-1)^mask;
            bits=((bits>>1)&0x5555555555555555ULL)+(bits&0x5555555555555555ULL);
            bits=((bits>>2)&0x3333333333333333ULL)+(bits&0x3333333333333333ULL);
            bits=((bits>>4)&0x0f0f0f0f0f0f0f0fULL)+(bits&0x0f0f0f0f0f0f0f0fULL);
            bits=((bits>>8)&0x00ff00ff00ff00ffULL)+(bits&0x00ff00ff00ff00ffULL);
            bits=((bits>>16)&0x0000ffff0000ffffULL)+(bits&0x0000ffff0000ffffULL);
            bit=static_cast<std::int32_t>(static_cast<std::uint32_t>(bits)+static_cast<std::uint32_t>(bits>>32)-1);
        } while (bit>-1);
    }
    if (modifier!=0.0f) strength*=modifier;
    auto* vector=static_cast<Category_Vector*>(values);
    std::uint8_t special;
    if (category>0) {
        const auto id=vector->First[category].Id;
        float factor=static_cast<float>(Average_Effect_Values_LA(self,context,id));
        if (vector->First[category].Special && key!=-1) factor*=static_cast<float>(Nested_Type_Weight_KT(self,key));
        vector->First[category].Value-=static_cast<double>(factor*strength);
        special=vector->First[category].Special;
    } else {
        special=(type->Special_Count>0 || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(self),0x5b,-1)) ? 1 : 0;
    }
    const auto count=static_cast<std::uint64_t>(vector->Last-vector->First);
    for (std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
        auto& value=vector->First[i];
        if (value.Id==0 && value.Special==special) { value.Value-=static_cast<double>(strength); return; }
    }
}
REIMPL_REPLACE(0x1406bf840, leaf::Subtract_Type_Category_Value_RQ);
}
