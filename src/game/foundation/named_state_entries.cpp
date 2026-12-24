#include "named_state.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
namespace leaf {
void* Insert_Unsigned_Default_MV(void* map,void* result,const void* key){return foundation::Insert_Named_Byte(map,result,key);}
void* Insert_Moved_String_Int_MV(void* map,void* result,void* value){return foundation::Insert_Named_String(map,result,value);}
void Rehash_String_Nodes_KV(void* map,std::uint64_t requested){foundation::Rehash_Named_Strings(map,requested);}
std::uint32_t Load_Unsigned_Byte_Map_QM(void* reader,void* self) {
    if(!reader || !self) return false;
    foundation::Clear_Named_Byte_Map(*static_cast<foundation::Named_Byte_Map*>(self)); auto* in=static_cast<ChunkReaderClass*>(reader); std::uint8_t ok=1;
    while(in->Open_Chunk()) {
        std::uint32_t key=0; std::uint8_t value=0;
        while(in->Open_Micro_Chunk()) {
            const auto id=in->Cur_Micro_Chunk_Id();
            if(id==1) in->Read(&key,4,nullptr); else if(id==2) in->Read(&value,1,nullptr);
            in->Close_Micro_Chunk();
        }
        if(ok) { foundation::Named_Insert_Result out; auto* result=static_cast<foundation::Named_Insert_Result*>(Insert_Unsigned_Default_MV(self,&out,&key)); static_cast<foundation::Named_Byte_Node*>(result->Node)->Value=value; }
        ok &= static_cast<std::uint8_t>(in->Close_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1405a8260,leaf::Load_Unsigned_Byte_Map_QM);
}
REIMPL_REPLACE(0x1405a84f0,leaf::Insert_Unsigned_Default_MV);
REIMPL_REPLACE(0x1405a89f0,leaf::Insert_Moved_String_Int_MV);
REIMPL_REPLACE(0x140145230,leaf::Rehash_String_Nodes_KV);
