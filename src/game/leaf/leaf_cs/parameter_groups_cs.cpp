#include "game/simulation/random_state.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
namespace {
struct ParameterGroupCS {std::uint8_t Data[0x20];};
struct ParameterGroupsCS {ParameterGroupCS Groups[11];};
struct TurnTypeCS {std::uint8_t Pad0[0x39c];float Magnitude;};
struct TurnObjectCS {
    std::uint8_t Pad0[0x78];float Position[3];
    std::uint8_t Pad84[0x298-0x84];TurnTypeCS* Type;
};
struct TurnOutputCS {
    std::uint8_t Pad0[0x38];float Direction[3];float Magnitude;
    std::uint8_t Pad48[0x54-0x48];float Time;
};
static_assert(sizeof(ParameterGroupCS)==0x20);
static_assert(sizeof(ParameterGroupsCS)==0x160);
static_assert(offsetof(TurnObjectCS,Position)==0x78);
static_assert(offsetof(TurnObjectCS,Type)==0x298);
static_assert(offsetof(TurnTypeCS,Magnitude)==0x39c);
static_assert(offsetof(TurnOutputCS,Direction)==0x38);
static_assert(offsetof(TurnOutputCS,Magnitude)==0x44);
static_assert(offsetof(TurnOutputCS,Time)==0x54);
}
namespace leaf {
std::uint8_t Load_Eleven_Parameter_Groups_CS(void* object,ChunkReaderClass* reader) {
    if (!reader) return 0;
    auto* self=static_cast<ParameterGroupsCS*>(object);
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if (id==0) success &= static_cast<std::uint8_t>(leaf::Load_Keyed_Records_TK(&self->Groups[0],reader));
        else if (id>=2 && id<=11) success &= static_cast<std::uint8_t>(leaf::Load_Keyed_Records_TK(&self->Groups[id-1],reader));
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x1405366b0,Load_Eleven_Parameter_Groups_CS);
void Initialize_Random_Turn_CS(void* self,void* target,void* output) {
    auto* object=static_cast<TurnObjectCS*>(target);
    auto* result=static_cast<TurnOutputCS*>(output);
    auto* random=engine::simulation::Random_State_Field<std::uint32_t>();
    *random=*random*0x41c64e6du+0xbdfu;
    const std::uint32_t mode=((~(*random>>10))&1u)|2u;
    auto magnitude=std::bit_cast<std::uint32_t>(object->Type->Magnitude);
    if (mode==2) magnitude^=0x80000000u;
    result->Magnitude=std::bit_cast<float>(magnitude);
    result->Time=std::bit_cast<float>(0x3e19999au);
    tiny::Set_Dword_Field<0x48>(output,mode);
    const float position[3]={object->Position[0],object->Position[1],object->Position[2]};
    const auto* destination=static_cast<const float*>(leaf::Get_Render_Value_NF(self));
    float direction[3];
    Direction_To_Euler_BV(direction,position,destination);
    result->Direction[0]=direction[0];result->Direction[2]=direction[2];result->Direction[1]=direction[1];
}
REIMPL_REPLACE(0x140623fe0,Initialize_Random_Turn_CS);
}
