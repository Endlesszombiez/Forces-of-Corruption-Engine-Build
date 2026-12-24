#include "named_state.hpp"
#include "reference_fixups.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "core/hook.hpp"
namespace {
struct SaveOF {
    ChunkWriterClass* W;
    std::uint8_t Good;
    void Begin(std::uint32_t id) { Good &= static_cast<std::uint8_t>(W->Begin_Chunk(id)); }
    void End() { Good &= static_cast<std::uint8_t>(W->End_Chunk()); }
    void Micro(std::uint8_t id) { Good &= static_cast<std::uint8_t>(W->Begin_Micro_Chunk(id)); }
    void Close() { Good &= static_cast<std::uint8_t>(W->End_Micro_Chunk()); }
    void Data(const void* data, std::int32_t bytes) { Good &= static_cast<std::uint8_t>(W->Write(data,bytes,nullptr)); }
    void Field(std::uint8_t id,const void* data,std::int32_t bytes) { Micro(id); Data(data,bytes); Close(); }
    void Text(std::uint8_t id,const char* text) { Micro(id); Good &= static_cast<std::uint8_t>(W->Write_String(text,nullptr)); Close(); }
};
}
namespace leaf {
std::uint8_t Save_Hint_Flags_LA(void* writer_ptr, void* self, std::uint32_t chunk, std::uint32_t flags, void* context, std::uint32_t mode) {
    (void)context; (void)mode; // 0x1401fed10 ignores all three incoming arguments.
    if (!writer_ptr || !self) return 0;
    auto* writer = static_cast<ChunkWriterClass*>(writer_ptr); auto* list = static_cast<foundation::Named_Byte_Map*>(self);
    std::uint8_t ok = writer->Begin_Chunk(chunk) & 1;
    for (auto* node = list->Head->Next; node != list->Head; node = node->Next) {
        (void)flags; // Recovered flag callbacks are trivial.
        
        std::uint8_t item = writer->Begin_Chunk(0) & 1;
        item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1))); item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->Write(&node->Key, 4, nullptr)));
        item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->End_Micro_Chunk())); item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2)));
        item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->Write(&node->Value, 1, nullptr))); item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->End_Micro_Chunk()));
        item = static_cast<std::uint8_t>(item & static_cast<std::uint8_t>(writer->End_Chunk())); ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(item));
    }
    return static_cast<std::uint8_t>(static_cast<std::uint8_t>(writer->End_Chunk()) & ok);
}
REIMPL_REPLACE(0x1405a8370, leaf::Save_Hint_Flags_LA);
std::uint8_t Save_Hints_OF(void* object,void* writer) {
    auto* self=static_cast<foundation::Named_State*>(object);
    std::uint32_t value60=static_cast<std::uint32_t>(self->FirstBytes.Count),valueE0=static_cast<std::uint32_t>(self->Names.Count);
    SaveOF save{static_cast<ChunkWriterClass*>(writer),1};
    save.Begin(0); void* identity=object; save.Field(2,&identity,8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    save.Field(4,&valueE0,4); save.Field(3,&value60,4); save.Text(1,self->Name.c_str());
    save.Micro(5); save.Data(&self->Values[0],4); save.Data(&self->Values[1],4); save.Data(&self->Values[2],4); save.Close();
    save.Field(6,self->Record,16); save.Field(13,&self->Value150,4);
    for(auto* node=self->Names.Head->Next;node!=self->Names.Head;node=node->Next) {
        save.Text(8,node->Key.c_str()); save.Field(9,&node->Value,4);
    }
    save.End();
    std::uint8_t pairs=0;
    if(reinterpret_cast<std::uintptr_t>(object)!=std::uintptr_t(0)-0x110 && writer) {
        SaveOF list{save.W,1}; list.Begin(14);
        for(auto* node=self->Identities.sentinel->next;node!=self->Identities.sentinel;node=node->next) {
            SaveOF entry{save.W,1}; entry.Begin(0); entry.Field(1,&node->key,8); entry.Field(2,&node->value,4); entry.End(); list.Good &= entry.Good;
        }
        list.End(); pairs=list.Good;
    }
    auto first=Save_Hint_Flags_LA(writer,&self->FirstBytes,7,0,nullptr,0);
    auto second=Save_Hint_Flags_LA(writer,&self->SecondBytes,15,0,nullptr,0);
    return second & save.Good & first & pairs;
}
REIMPL_REPLACE(0x1405a9670,leaf::Save_Hints_OF);
}
