#include "game/crc32.hpp"
#include "game/application/startup_settings.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <bit>
#include "game/gameobject/game_object.hpp"

namespace game {
std::uint32_t crc32_words(const void*, std::uint32_t, std::uint32_t) noexcept;
}
namespace {
// These checksum methods mix raw CRC steps with complemented crc32_words.
// Raw and complemented updates use the same writable native table.
std::uint32_t Raw_Word(std::uint32_t crc, std::uint32_t word) {
    const auto* table=game::crc32_table();
    for(unsigned byte=0;byte<4;++byte) {
        crc=(crc>>8)^table[(crc^word)&0xff];
        word>>=8;
    }
    return crc;
}
void Add_Word(std::uint32_t& crc, std::uint32_t word) { crc=Raw_Word(crc,word); }
void Add_Float(std::uint32_t& crc, float value) { Add_Word(crc,std::bit_cast<std::uint32_t>(value)); }
}

std::uint32_t LocomotorSubObject::Checksum() {
    std::uint32_t crc=0;
    for(std::uint32_t index=0;index<Keys.size();++index) {
        const auto& key=Keys[index];
        for(const auto value:key.Position) Add_Float(crc,value);
        for(const auto value:key.Direction) Add_Float(crc,value);
        Add_Word(crc,key.Value_18);
    }
    Add_Word(crc,Value_30);
    Add_Word(crc,Value_34);
    return crc;
}
REIMPL_METHOD(0x14054f160, LocomotorSubObject, Checksum);

std::uint32_t LocomotorElement::Checksum() {
    std::uint32_t crc=Raw_Word(0,Value_60);
    crc=game::crc32_words(&Value_64,4,crc);
    crc=game::crc32_words(&Value_6d,1,crc);
    crc=game::crc32_words(&Value_6c,1,crc);
    Add_Word(crc,Value_68);
    Add_Word(crc,Sub.Checksum());
    for(std::uint32_t index=0;index<Ids.size();++index) {
        const auto& id=Ids[index];
        Add_Word(crc,Raw_Word(Raw_Word(0,id.First),id.Second));
    }
    return crc;
}
REIMPL_METHOD(0x1405c4c10, LocomotorElement, Checksum);

std::uint32_t LocomotorDataPackClass::Checksum() {
    std::uint32_t crc=0;
    Add_Word(crc,Parts_08.First);Add_Word(crc,Parts_08.Second);
    Add_Word(crc,Parts_10.First);Add_Word(crc,Parts_10.Second);
    Add_Word(crc,Parts_18.First);Add_Word(crc,Parts_18.Second);
    Add_Word(crc,Parts_20.First);Add_Word(crc,Parts_20.Second);
    Add_Word(crc,Parts_28.First);
    Add_Word(crc,Parts_38.First);Add_Word(crc,Parts_38.Second);
    Add_Word(crc,Parts_40.First);Add_Word(crc,Parts_40.Second);
    Add_Word(crc,Parts_48.First);
    Add_Word(crc,Parts_50.Second);
    Add_Word(crc,Parts_58.First);Add_Word(crc,Parts_58.Second);
    Add_Word(crc,Value_60);
    const auto item_count=Items_68.size();
    for(std::uint32_t index=0;index<item_count;++index)
        for(const auto word:Items_68[index].Words) Add_Word(crc,word);
    Add_Word(crc,Value_80);
    crc=game::crc32_words(&Bytes_84.First,1,crc);
    crc=game::crc32_words(&Bytes_84.Second,1,crc);
    Add_Word(crc,Parts_88.First);Add_Word(crc,Parts_88.Second);
    Add_Word(crc,Parts_90.First);Add_Word(crc,Parts_90.Second);
    Add_Word(crc,Parts_98.First);Add_Word(crc,Parts_98.Second);
    Add_Word(crc,Parts_a0.First);Add_Word(crc,Parts_a0.Second);
    Add_Word(crc,Parts_a8.First);Add_Word(crc,Parts_a8.Second);
    Add_Word(crc,Parts_b0.First);Add_Word(crc,Parts_b0.Second);
    const auto word_count=Words_b8.size();
    for(std::uint32_t index=0;index<word_count;++index) Add_Word(crc,Words_b8[index]);
    crc=game::crc32_words(&Bytes_d0.First,1,crc);
    crc=game::crc32_words(&Bytes_d0.Second,1,crc);
    Add_Word(crc,Value_d4);Add_Word(crc,Parts_e8.First);
    const auto record_count=Records_f8.size();
    for(std::uint32_t index=0;index<record_count;++index)
        for(const auto word:Records_f8[index].Words) Add_Word(crc,word);
    Add_Word(crc,Parts_110.First);Add_Word(crc,Parts_110.Second);
    Add_Word(crc,Parts_118.First);Add_Word(crc,Parts_118.Second);
    Add_Word(crc,Parts_120.First);Add_Word(crc,Parts_120.Second);
    Add_Word(crc,Parts_128.First);Add_Word(crc,Parts_128.Second);
    Add_Word(crc,Parts_130.First);Add_Word(crc,Parts_130.Second);
    for(std::uint32_t index=0;index<Elements_138.size();++index) Add_Word(crc,Elements_138[index].Checksum());
    Add_Word(crc,Parts_150.Second);
    Add_Word(crc,Parts_158.First);Add_Word(crc,Parts_158.Second);
    crc=game::crc32_words(&Value_160,1,crc);
    Add_Float(crc,Float_164);Add_Word(crc,Value_168);
    for(const auto word:Value_16c) Add_Word(crc,word);
    Add_Word(crc,Value_174);Add_Float(crc,Float_178);Add_Word(crc,Value_17c);
    for(const auto word:Value_180) Add_Word(crc,word);
    Add_Word(crc,Value_188);Add_Float(crc,Float_18c);
    Add_Word(crc,Value_190);Add_Float(crc,Float_194);Add_Word(crc,Value_198);
    for(const auto word:Value_19c) Add_Word(crc,word);
    Add_Word(crc,Value_1a4);Add_Float(crc,Float_1a8);
    Add_Word(crc,Value_1ac);for(const auto word:Value_1b0) Add_Word(crc,word);
    Add_Word(crc,Value_1b8);Add_Float(crc,Float_1bc);Add_Word(crc,Value_1c0);
    return crc;
}
REIMPL_METHOD(0x140554930, LocomotorDataPackClass, Checksum);

// Original name unknown. Network synchronization folds position/orientation,
// optional movement scalar, and (when enabled) the locomotor state checksum.
std::uint32_t Game_Object_Motion_Checksum(GameObjectClass* object) {
    const auto folded=std::bit_cast<std::uint32_t>(object->PositionX) ^
        std::bit_cast<std::uint32_t>(object->PositionY) ^ std::bit_cast<std::uint32_t>(object->PositionZ) ^
        object->Unknown84 ^ static_cast<std::uint32_t>(object->Unknown88) ^
        static_cast<std::uint32_t>(object->Unknown88>>32);
    std::uint32_t crc=Raw_Word(0,folded);
    const auto scalar=std::bit_cast<float>(object->Unknown5C);
    if (scalar != 0.0f) Add_Word(crc,std::bit_cast<std::uint32_t>(scalar));
    if (object->LocomotorData && *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync)!=0)
        Add_Word(crc,object->LocomotorData->Checksum());
    object->Unknown2C8=std::bit_cast<std::int32_t>(crc);
    return crc;
}
REIMPL_REPLACE(0x1404ee890, Game_Object_Motion_Checksum);
namespace leaf { std::uint32_t Game_Object_Motion_Checksum(void* object) { return ::Game_Object_Motion_Checksum(static_cast<GameObjectClass*>(object)); } }  // 0x1404ee890
