#include "ai_hint_zone.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "core/hook.hpp"
namespace {
struct Hint_Owner {std::uint8_t Padding[0x3a0];game_stl::Vector<void*> Hints;};
static_assert(offsetof(Hint_Owner,Hints)==0x3a0);
struct Temporary_Reference {foundation::AI_Hint_Zone* Hint;~Temporary_Reference(){if(Hint)Hint->Release();}};
}
namespace leaf {
std::uint32_t Load_AI_Hints_YD(void* self,void* reader){
    auto& hints=static_cast<Hint_Owner*>(self)->Hints;auto& input=*static_cast<ChunkReaderClass*>(reader);std::uint8_t ok=1;
    while(input.Open_Chunk()){
        if(input.Cur_Chunk_Id()==0){
            // A throwing constructor deletes its raw allocation after storage rollback.
            auto* hint=new foundation::AI_Hint_Zone;hint->AddRef();
            {Temporary_Reference temporary{hint};void* value=hint;
             if(hints.Last==hints.End)Insert_Ref_Vector_TB(&hints,hints.Last,&value);
             else{*hints.Last=hint;hint->AddRef();++hints.Last;}}
            // Preserve publication and original Last[-1] selection before loading.
            // A failed load leaves this entry owned by the parent vector.
            ok &= static_cast<std::uint8_t>(Load_Named_State_XU(hints.Last[-1],reader));
        }
        input.Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x1403b8bc0,leaf::Load_AI_Hints_YD);
}
