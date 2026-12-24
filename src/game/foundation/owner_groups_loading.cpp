#include "owner_groups.hpp"
#include "reference_fixups.hpp"
#include "completion_callbacks.hpp"
#include "dword_pair_chunk.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace leaf {
std::uint32_t Load_Owner_Groups_XV(void* self,void* stream) {
    auto* s=static_cast<foundation::Owner_Groups*>(self); auto* r=static_cast<ChunkReaderClass*>(stream);
    std::uint8_t success=1; std::int32_t count=0; std::size_t group=0;
    while(r->Open_Chunk()) {
        auto id=r->Cur_Chunk_Id();
        if(id==0) {
            while(r->Open_Micro_Chunk()) {
                switch(r->Cur_Micro_Chunk_Id()) {
                case 2:r->Read(&s->Flag30,1,nullptr);break; case 3:r->Read(&s->Flag31,1,nullptr);break;
                case 4:case 5: {
                    std::uint64_t identity=0; success &= static_cast<std::uint8_t>(r->Read(&identity,8,nullptr));
                    foundation::register_saved_identity(identity,reinterpret_cast<std::uintptr_t>(self));break;
                }
                case 6:r->Read(&s->Flag35,1,nullptr);break; case 7:r->Read(&s->Flag36,1,nullptr);break;
                case 8:r->Read(&count,4,nullptr);break;
                case 11:success &= static_cast<std::uint8_t>(foundation::load_dword_pair(s->Pair,r));break;
                default:break;
                }
                r->Close_Micro_Chunk();
            }
            foundation::Resize_Owner_Groups(s->Groups,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)));
        } else if(id==9) {
            // The original indexed unchecked; reject excess records before a write.
            if(!s->Groups.First || group>=s->Groups.size())throw std::out_of_range("Owner group exceeds declared count");
            auto* v=s->Groups.First+group; v->Last=v->First; std::uint8_t valid=1;
            while(r->Open_Micro_Chunk()) {
                if(r->Cur_Micro_Chunk_Id()==3) {
                    void* value; valid &= static_cast<std::uint8_t>(r->Read(&value,8,nullptr));
                    if(valid) {
                        if(v->Last==v->End)Insert_Qword_SV(v,v->Last,&value);
                        else *v->Last++=value;
                    }
                }
                r->Close_Micro_Chunk();
            }
            if(valid)for(std::uint32_t i=0;i<v->size();++i)foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(v->First+i),reinterpret_cast<std::uintptr_t>(v->First[i]),0,0);
            success &= static_cast<std::uint8_t>(valid); ++group;
        } else if(id==10)success &= static_cast<std::uint8_t>(Load_Identity_Pairs_XS(r,&s->Identities,0));
        r->Close_Chunk();
    }
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1403bc7b0)),self);
    return success;
}
REIMPL_REPLACE(0x1403befb0,leaf::Load_Owner_Groups_XV);
}
