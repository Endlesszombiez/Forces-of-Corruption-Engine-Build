#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include <stdexcept>
#include "core/hook.hpp"
#include "game/render/transform_state.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include <cstring>
float normalize_constraint_vector(float* vector);
namespace {
struct FloatDefaults {
    float Axis0[5], Axis14[5], Axis28[3];
    float FarDistance, Zero38, Minus3c, Minus40, Zero44;
    std::uint32_t AngleBits, AspectBits;
    float Minus50, One54, Minus58, One5c;
    std::uint8_t Enabled, Pad61[3];
    float Normal[3], PlaneDistance;
    float Pair74[2], One7c, One80;
    float Axis84[5], Axis98[5], Pairac[2];
    float Axisb4[5], Axisc8[5], Axisdc[5], Onef0;
    std::uint8_t Padf4[0x210], TailFlag;
};
}
namespace leaf {
void* Construct_Float_Defaults_KJ(void* self) {
    auto* object = static_cast<FloatDefaults*>(self);
    object->Axis0[0] = 1.0f;
    for (std::size_t i = 1; i < 5; ++i) object->Axis0[i] = 0.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axis14[i] = 0.0f;
    object->Axis14[0] = 1.0f; object->Axis14[1] = 0.0f;
    object->Axis28[0] = 1.0f; object->Axis28[1] = 0.0f; object->Axis28[2] = 1.0f;
    object->FarDistance = 1000.0f; object->Zero38 = 0.0f;
    object->Minus3c = -1.0f; object->Minus40 = -1.0f; object->Zero44 = 0.0f;
    object->AngleBits = 0x3f490fdb; object->AspectBits = 0x3faaaaab;
    object->Minus50 = -1.0f; object->One54 = 1.0f;
    object->Minus58 = -1.0f; object->One5c = 1.0f; object->Enabled = 0;
    object->Normal[0] = 0.0f; object->Normal[1] = 0.0f; object->Normal[2] = 1.0f;
    object->PlaneDistance = -0.0f;
    const float length = normalize_constraint_vector(object->Normal);
    object->PlaneDistance /= length;
    object->Pair74[0] = 0.0f; object->Pair74[1] = 0.0f;
    object->One7c = 1.0f; object->One80 = 1.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axis84[i] = 0.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axis98[i] = 0.0f;
    object->Axis84[0] = 1.0f; object->Axis84[1] = 0.0f;
    object->Axis98[0] = 1.0f; object->Axis98[1] = 0.0f;
    object->Pairac[0] = 1.0f; object->Pairac[1] = 0.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axisb4[i] = 0.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axisc8[i] = 0.0f;
    for (std::size_t i = 2; i < 5; ++i) object->Axisdc[i] = 0.0f;
    object->Axisb4[0] = 1.0f; object->Axisb4[1] = 0.0f;
    object->Axisc8[0] = 1.0f; object->Axisc8[1] = 0.0f;
    object->Axisdc[0] = 1.0f; object->Axisdc[1] = 0.0f;
    object->Onef0 = 1.0f; object->TailFlag = 0;
    return self;
}
REIMPL_REPLACE(0x140140100, leaf::Construct_Float_Defaults_KJ);
void* Construct_Render_State_LJ(void* self){
    auto* s=static_cast<engine::graphics::Transform_State*>(self);
    // Allocate before mutating the owner so a failed allocation is retryable.
    auto* upload=static_cast<std::uint32_t(*)[16]>(foundation::Allocate(0x4000));
    std::memset(s->Dirty,1,10);
    Construct_Float_Defaults_KJ(s->Camera);
    s->Enabled=0;s->Dirty_Transforms=1;s->Use_Indices=1;s->Upload=upload;
    const auto identity=[](std::uint32_t* m){for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)m[4*r+c]=r==c?0x3f800000u:0u;};
    identity(s->World_Upload);identity(s->View);identity(s->Projection);
    for(auto& m:s->Matrices)identity(m);
    for(unsigned i=0;i<256;++i)identity(upload[i]);
    for(unsigned i=0;i<8;++i){s->Stage_Mode[i]=0;for(unsigned r=0;r<3;++r)for(unsigned c=0;c<4;++c)s->Stage_Rows[i][4*r+c]=r==c?0x3f800000u:0u;identity(s->Stage_Upload[i]);}
    return self;
}
}
REIMPL_REPLACE(0x1401abed0,leaf::Construct_Render_State_LJ);
namespace leaf_fk {
void Release_Buffer_9A0(void* self){auto* s=static_cast<engine::graphics::Transform_State*>(self);foundation::Deallocate(s->Upload);s->Upload=nullptr;}
}
namespace {
void Initialize_Transforms(){(void)engine::graphics::Transforms();}
void Release_Transforms(){leaf_fk::Release_Buffer_9A0(&engine::graphics::Transforms());}
}
REIMPL_REPLACE(0x140013b90,Initialize_Transforms);
REIMPL_REPLACE(0x1407eba30,Release_Transforms);
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
Transform_State& Transforms() {
    struct Owner {
        Transform_State State{};
        Owner(){leaf::Construct_Render_State_LJ(&State);}
        ~Owner(){foundation::Deallocate(State.Upload);}
    };
    static Owner owner;return owner.State;
}
std::uint8_t* Render_Pass_Active_Storage() noexcept {static std::uint8_t active=0;return &active;}
std::uint8_t* Inverse_Basis_Dirty_Field() noexcept {static std::uint8_t dirty=1;return &dirty;}
struct Hl_Global_Matrix_Block {std::uint32_t Rows_3x4[12],Transposed_4x4[16];};
void Set_World_Matrix(const std::uint32_t* values) {
    Hl_Global_Matrix_Block* block = Transform_Field<Hl_Global_Matrix_Block,0x314>();
    for (int i = 0; i < 12; ++i) {
        block->Rows_3x4[i] = values[i];
    }
    // Transposed_4x4[4 * r + c]: columns 0..2 come from values[4 * c + r];
    // column 3 is 0, except the last row which holds 1.0f.
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            std::uint32_t v;
            if (c < 3) {
                v = values[4 * c + r];
            } else {
                v = (r == 3) ? 0x3f800000u : 0u;
            }
            block->Transposed_4x4[4 * r + c] = v;
        }
    }
    *Transform_Field<std::uint8_t,1>() = 1;
    *Transform_Field<std::uint32_t,3>() = 0x01010101u;
    *Transform_Field<std::uint8_t,7>() = 1;
    *Transform_Field<std::uint8_t,9>() = 1;
}
}
REIMPL_REPLACE(0x14017f510,engine::graphics::Set_World_Matrix);
namespace leaf {
void Enable_Global_Flag_SD(){*engine::graphics::Inverse_Basis_Dirty_Field()=1;}
void Set_Matrix_And_Enable_SQ(const std::uint32_t* values){engine::graphics::Set_World_Matrix(values);Enable_Global_Flag_SD();}
}
REIMPL_REPLACE(0x140195bc0,leaf::Enable_Global_Flag_SD);
REIMPL_REPLACE(0x14013d850,leaf::Set_Matrix_And_Enable_SQ);
namespace {
void* World_Upload(){return engine::graphics::Transforms().World_Upload;}
void* View(){return engine::graphics::Transforms().View;}
void* Projection(){return engine::graphics::Transforms().Projection;}
}
REIMPL_REPLACE(0x14017f790,World_Upload);
REIMPL_REPLACE(0x14017f7a0,View);
REIMPL_REPLACE(0x14017f7b0,Projection);
REIMPL_REPLACE(0x1401ac5b0,leaf_fk::Release_Buffer_9A0);
namespace engine::graphics {
std::uint64_t Set_Texture_Stage_Transform(void* owner,int stage,std::uint32_t mode,const float* matrix){
 if(!owner||stage<0||stage>=8)throw std::out_of_range("Texture transform stage");auto& p=*static_cast<Transform_State*>(owner);auto& source=p.Stage_Rows[stage];const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};if(matrix)std::memmove(source,matrix,sizeof source);else std::memcpy(source,identity,sizeof source);
 auto& upload=p.Stage_Upload[stage];for(int row=0;row<4;++row)for(int column=0;column<4;++column)upload[row*4+column]=column<3?source[column*4+row]:(row==3?0x3f800000u:0u);p.Stage_Mode[stage]=mode;
 if(mode<=1){leaf::Count_And_Forward_Three_To_Global_Slot67(stage,0x18,mode==1?2:0);leaf::Count_And_Forward_Three_To_Global_Slot67(stage,0xb,stage);}if(mode==1){upload[8]=upload[12];upload[9]=upload[13];upload[12]=upload[13]=0;}
 return leaf::Forward_Two_Args_To_Global_Slot44(16+stage,reinterpret_cast<std::uint64_t>(upload));
}
}
