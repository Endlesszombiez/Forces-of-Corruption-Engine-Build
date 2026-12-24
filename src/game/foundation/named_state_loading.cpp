#include "named_state.hpp"
#include "save_load_state.hpp"
#include "identity_map.hpp"
#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstdlib>
#include <stdexcept>
namespace foundation {
namespace {constinit game_stl::String scratch{{},0,15};}
void Destroy_Named_State_Scratch() noexcept{game_stl::Tidy(&scratch);}
game_stl::String& Named_State_Scratch(){
    static const bool registered=[](){if(std::atexit(Destroy_Named_State_Scratch))throw std::runtime_error("Named-state scratch exit registration failed");return true;}();
    (void)registered;return scratch;
}
}
REIMPL_REPLACE(0x1407f56d0,foundation::Destroy_Named_State_Scratch);
namespace leaf {
std::uint32_t Load_Named_State_XU(void* self,void* reader) {
 auto* s=static_cast<foundation::Named_State*>(self);auto* r=static_cast<ChunkReaderClass*>(reader);std::uint8_t ok=1;
 std::uint32_t unused3=0,unused4=0;
 while(r->Open_Chunk()) {
  switch(r->Cur_Chunk_Id()) {
  case 0: {
   if(r->Open_Micro_Chunk()) {
    do {
     auto& scratch=foundation::Named_State_Scratch();
     std::uint32_t value=0;
     switch(r->Cur_Micro_Chunk_Id()) {
     case 1:r->Read_Engine_String(&s->Name,nullptr);break;
     case 2:{std::uint64_t saved=0;const auto legacy=foundation::legacy_reference_flag();ok &= static_cast<std::uint8_t>(r->Read(&saved,legacy?4:8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break;}
     case 3:r->Read(&unused3,4,nullptr);break;
     case 4:r->Read(&unused4,4,nullptr);break;
     case 5:for(std::size_t i=0;i<3;++i)ok &= static_cast<std::uint8_t>(r->Read(&s->Values[i],4,nullptr));break;
     case 6:r->Read(s->Record,16,nullptr);break;
     case 8:r->Read_Engine_String(&scratch,nullptr);break;
     case 9:{
      r->Read(&value,4,nullptr);auto* name=&scratch;
      game_stl::String copied;copied.Pointer=nullptr;copied.Size=0;copied.Capacity=15;
      std::uint64_t length=0;while(name->c_str()[length])++length;Assign_String_TA(&copied,name->c_str(),length);
      foundation::Named_String_Value record{copied,value,0};foundation::Named_Insert_Result result;
      struct Guard{game_stl::String& Text;~Guard(){game_stl::Tidy(&Text);}}guard{record.Key};
      Insert_Moved_String_Int_MV(&s->Names,&result,&record);static_cast<foundation::Named_String_Node*>(result.Node)->Value=value;break;
     }
     case 13:r->Read(&s->Value150,4,nullptr);break;
     default:break;
     }
     r->Close_Micro_Chunk();
    }while(r->Open_Micro_Chunk());
   }
   break;
  }
  case 7:ok &= static_cast<std::uint8_t>(Load_Unsigned_Byte_Map_QM(reader,&s->FirstBytes));break;
  case 14:ok &= static_cast<std::uint8_t>(Load_Identity_Pairs_XS(reader,&s->Identities,foundation::legacy_reference_flag()!=0));break;
  case 15:ok &= static_cast<std::uint8_t>(Load_Unsigned_Byte_Map_QM(reader,&s->SecondBytes));break;
  default:break;
  }
  r->Close_Chunk();
 }
 return ok;
}
REIMPL_REPLACE(0x1405a9100,leaf::Load_Named_State_XU);
}
