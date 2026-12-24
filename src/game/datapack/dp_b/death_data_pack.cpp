#include "game/datapack/dp_b/death_data_pack.hpp"

#include <new>

DeathDataPackClass::DeathDataPackClass()
    // +0x0c and +0x10 are one qword store of 0x3f800000: Values[2] is 0.
    : Values{1.0f, 1.0f, 0.0f, 1.0f, 1.0f},
      Field_1C(-1),
      Path(nullptr),
      Field_28(0),
      Field_2C(0),
      Field_30(0),
      Field_34(0),
      Field_38(0),
      Field_3C(0),
      Field_40(0) {
    // Retain the compiler-owned two-slot Save/Load table.
}
REIMPL_CONSTRUCTOR(0x14058bfb0, DeathDataPackClass);

DeathDataPackClass::~DeathDataPackClass() {
    // Release the owned spline through slot 1 with the native table in place.
    // Retain the compiler-owned two-slot Save/Load table.
    if (Path != nullptr) {
        Path->Release();
        Path = nullptr;
    }
}
REIMPL_DESTRUCTOR(0x14058c000, DeathDataPackClass);

bool DeathDataPackClass::Save(ChunkWriterClass* writer) {
    // Every micro chunk is written; the results are ANDed without short circuit.
    bool ok = writer->Begin_Micro_Chunk(0);
    ok &= writer->Write(Values, sizeof(Values), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(1);
    ok &= writer->Write(&Field_1C, sizeof(Field_1C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(2);
    ok &= writer->Write(&Field_38, sizeof(Field_38), nullptr);
    ok &= writer->Write(&Field_3C, sizeof(Field_3C), nullptr);
    ok &= writer->Write(&Field_40, sizeof(Field_40), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(4);
    ok &= writer->Write(&Field_28, sizeof(Field_28), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(5);
    ok &= writer->Write(&Field_2C, sizeof(Field_2C), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(6);
    ok &= writer->Write(&Field_34, sizeof(Field_34), nullptr);
    ok &= writer->End_Micro_Chunk();

    ok &= writer->Begin_Micro_Chunk(7);
    ok &= writer->Write(&Field_30, sizeof(Field_30), nullptr);
    ok &= writer->End_Micro_Chunk();

    // Points are written only when the spline exists: one micro chunk 3 per point.
    if (Path == nullptr) {
        return ok;
    }
    const std::int64_t count = Spline_Point_Count(Path);
    for (std::int32_t index = 0; index < count; ++index) {
        std::uint32_t point[3];
        Spline_Get_Point(Path, point, index);
        ok &= writer->Begin_Micro_Chunk(3);
        ok &= writer->Write(point, sizeof(point), nullptr);
        ok &= writer->End_Micro_Chunk();
    }
    return ok;
}
REIMPL_METHOD(0x14058c240, DeathDataPackClass, Save);

bool DeathDataPackClass::Load(ChunkReaderClass* reader) {
    bool ok = true;
    // A reload replaces the spline; the original releases it first.
    if (Path != nullptr) {
        Path->Release();
        Path = nullptr;
    }
    while (reader->Open_Micro_Chunk()) {
        switch (reader->Cur_Micro_Chunk_Id()) {
            case 0:
                reader->Read(Values, sizeof(Values), nullptr);
                break;
            case 1:
                reader->Read(&Field_1C, sizeof(Field_1C), nullptr);
                break;
            case 2:
                // The three reads are combined into the result.
                ok &= reader->Read(&Field_38, sizeof(Field_38), nullptr);
                ok &= reader->Read(&Field_3C, sizeof(Field_3C), nullptr);
                ok &= reader->Read(&Field_40, sizeof(Field_40), nullptr);
                break;
            case 3: {
                // Points are read into a temporary, then appended. The spline is
                // created on the first point, with one reference held.
                std::uint32_t point[3];
                reader->Read(point, sizeof(point), nullptr);
                if (Path == nullptr) {
                    void* memory = ::operator new(kSplineClassBytes);
                    SplineClass* created = nullptr;
                    if (memory != nullptr) {
                        created = Spline_Construct(memory);
                    }
                    if (created != Path) {
                        if (Path != nullptr) {
                            Path->Release();
                        }
                        Path = created;
                        if (Path != nullptr) {
                            Path->Add_Ref();
                        }
                    }
                }
                Spline_Add_Point(Path, point);
                break;
            }
            case 4:
                reader->Read(&Field_28, sizeof(Field_28), nullptr);
                break;
            case 5:
                reader->Read(&Field_2C, sizeof(Field_2C), nullptr);
                break;
            case 6:
                reader->Read(&Field_34, sizeof(Field_34), nullptr);
                break;
            case 7:
                reader->Read(&Field_30, sizeof(Field_30), nullptr);
                break;
            default:
                // Unknown micro chunk ids make the load fail.
                ok = false;
                break;
        }
        reader->Close_Micro_Chunk();
    }
    if (Path != nullptr) {
        Spline_Recompute(Path);
    }
    return ok;
}
REIMPL_METHOD(0x14058c030, DeathDataPackClass, Load);
