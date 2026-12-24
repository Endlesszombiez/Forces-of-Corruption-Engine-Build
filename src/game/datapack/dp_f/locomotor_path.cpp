#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "core/hook.hpp"
#include <new>

LocomotorSubObject::~LocomotorSubObject() {
    Words.~WordVector();
    new (&Words) WordVector();
    Keys.~KeyVector();
    new (&Keys) KeyVector();
}
REIMPL_DESTRUCTOR(0x14054e660, LocomotorSubObject);

bool LocomotorPathKey::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Micro_Chunk(0);
    for (const auto& value : Position) ok &= writer->Write(&value, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(1);
    for (const auto& value : Direction) ok &= writer->Write(&value, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Value_18, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(3);
    for (const auto& value : Orientation) ok &= writer->Write(&value, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Value_2c, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Value_30, 4, nullptr);
    ok &= writer->End_Micro_Chunk();
    return ok;
}
REIMPL_METHOD(0x140550760, LocomotorPathKey, Save);

bool LocomotorSubObject::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    const auto write_micro = [&](std::uint8_t id, const void* field) {
        ok &= writer->Begin_Micro_Chunk(id);
        ok &= writer->Write(field, 4, nullptr);
        ok &= writer->End_Micro_Chunk();
    };
    write_micro(0, &Value_30);
    write_micro(1, &Value_34);
    write_micro(2, &Value_40);
    write_micro(3, &Value_38);
    write_micro(4, &Value_3c);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(1);
    std::uint32_t index = 0;
    while (static_cast<std::size_t>(index) < Keys.size()) {
        ok &= writer->Begin_Chunk(2);
        ok &= Keys[index].Save(writer);
        ok &= writer->End_Chunk();
        ++index;
    }
    ok &= writer->End_Chunk();
    const auto count = static_cast<std::uint32_t>(Words.size());
    ok &= writer->Begin_Chunk(3);
    for (std::uint32_t i = 0; i < count; ++i) {
        ok &= writer->Begin_Micro_Chunk(3);
        ok &= writer->Write(&Words[i], 4, nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x140550960, LocomotorSubObject, Save);

bool LocomotorElement::Save(ChunkWriterClass* writer) {
    bool ok = writer->Begin_Chunk(0);
    const auto write_micro = [&](std::uint8_t id, const void* field, std::int32_t bytes) {
        ok &= writer->Begin_Micro_Chunk(id);
        ok &= writer->Write(field, bytes, nullptr);
        ok &= writer->End_Micro_Chunk();
    };
    write_micro(0, &Value_60, 4);
    write_micro(1, &Value_64, 4);
    write_micro(2, &Value_6c, 1);
    write_micro(3, &Value_68, 4);
    write_micro(4, &Value_6d, 1);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(1);
    ok &= Sub.Save(writer);
    ok &= writer->End_Chunk();
    ok &= writer->Begin_Chunk(2);
    std::uint32_t index = 0;
    while (static_cast<std::size_t>(index) < Ids.size()) {
        ok &= writer->Begin_Chunk(3);
        auto* pair = &Ids[index];
        write_micro(0, &pair->First, 4);
        write_micro(1, &pair->Second, 4);
        ok &= writer->End_Chunk();
        ++index;
    }
    ok &= writer->End_Chunk();
    return ok;
}
REIMPL_METHOD(0x1405c5b40, LocomotorElement, Save);

std::uint32_t LocomotorPathKey::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
        case 0:
            for (auto& value : Position) ok &= reader->Read(&value, 4, nullptr);
            break;
        case 1:
            for (auto& value : Direction) ok &= reader->Read(&value, 4, nullptr);
            break;
        case 2: reader->Read(&Value_18, 4, nullptr); break;
        case 3:
            for (auto& value : Orientation) ok &= reader->Read(&value, 4, nullptr);
            break;
        case 4: reader->Read(&Value_2c, 4, nullptr); break;
        case 5: reader->Read(&Value_30, 4, nullptr); break;
        default: ok = false; break;
        }
        reader->Close_Micro_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x140550200, LocomotorPathKey, Load);

std::uint32_t LocomotorSubObject::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        bool group_ok = true;
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&Value_30, 4, nullptr); break;
                case 1: reader->Read(&Value_34, 4, nullptr); break;
                case 2: reader->Read(&Value_40, 4, nullptr); break;
                case 3: reader->Read(&Value_38, 4, nullptr); break;
                case 4: reader->Read(&Value_3c, 4, nullptr); break;
                default: group_ok = false; break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 1:
            // Keys append even after a failed read; existing keys are retained.
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 2) {
                    LocomotorPathKey key{};
                    key.Value_2c = 0x3fffff;
                    group_ok &= key.Load(reader) != 0;
                    Keys.push_back(key);
                }
                reader->Close_Chunk();
            }
            break;
        case 3:
            Words.clear();
            while (reader->Open_Micro_Chunk()) {
                if (reader->Cur_Micro_Chunk_Id() == 3) {
                    std::uint32_t value;
                    group_ok &= reader->Read(&value, 4, nullptr);
                    // A failed word suppresses every later append in this group.
                    if (group_ok) Words.push_back(value);
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: group_ok = false; break;
        }
        ok &= group_ok;
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405503c0, LocomotorSubObject, Load);

std::uint32_t LocomotorElement::Load(ChunkReaderClass* reader) {
    bool ok = true;
    while (reader->Open_Chunk()) {
        switch (reader->Cur_Chunk_Id()) {
        case 0:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 0: reader->Read(&Value_60, 4, nullptr); break;
                case 1: reader->Read(&Value_64, 4, nullptr); break;
                case 2: reader->Read(&Value_6c, 1, nullptr); break;
                case 3: reader->Read(&Value_68, 4, nullptr); break;
                case 4: reader->Read(&Value_6d, 1, nullptr); break;
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 1: ok &= Sub.Load(reader) != 0; break;
        case 2: {
            bool group_ok = true;
            while (reader->Open_Chunk()) {
                if (reader->Cur_Chunk_Id() == 3) {
                    // Raw float encodings: both components default to 1.0f.
                    IdPair pair{0x3f800000, 0x3f800000};
                    bool item_ok = true;
                    while (reader->Open_Micro_Chunk()) {
                        switch (reader->Cur_Micro_Chunk_Id()) {
                        case 0: reader->Read(&pair.First, 4, nullptr); break;
                        case 1: reader->Read(&pair.Second, 4, nullptr); break;
                        default: item_ok = false; break;
                        }
                        reader->Close_Micro_Chunk();
                    }
                    group_ok &= item_ok;
                    Ids.push_back(pair);
                }
                reader->Close_Chunk();
            }
            ok &= group_ok;
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x1405c5950, LocomotorElement, Load);
