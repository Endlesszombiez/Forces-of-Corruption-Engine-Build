#include "identity_pair_loading.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_nh/leaf_api_nh.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
namespace leaf {
bool Load_Identity_Pairs_XS(void* reader,void* target,std::uint8_t legacy){return foundation::load_identity_pairs(static_cast<ChunkReaderClass*>(reader),static_cast<foundation::IdentityMap*>(target),legacy);}
void Destroy_Deferred_Map_Pairs_NH(void* context){foundation::complete_identity_pairs(context);}
void* Insert_Qword_Dword_Map_KY(void* self,void* result,const void* pair){return foundation::Insert_Identity_Dword(self,result,pair);}
}
REIMPL_REPLACE(0x1403bc890,leaf::Load_Identity_Pairs_XS);
REIMPL_REPLACE(0x1403bc7c0,leaf::Destroy_Deferred_Map_Pairs_NH);
REIMPL_REPLACE(0x1403bce10,leaf::Insert_Qword_Dword_Map_KY);
