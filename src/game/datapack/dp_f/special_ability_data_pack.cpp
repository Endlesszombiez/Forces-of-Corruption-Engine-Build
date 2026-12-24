#include "game/datapack/dp_f/special_ability_data_pack.hpp"

#include "core/hook.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_aco/leaf_api_aco.hpp"

namespace {

bool Save_Data(SpecialAbilityDataPackClass* self, ChunkWriterClass* writer) {
    return self->SpecialAbilityDataPackClass::Save(writer);
}
bool Load_Data(SpecialAbilityDataPackClass* self, ChunkReaderClass* reader) {
    return self->SpecialAbilityDataPackClass::Load(reader);
}
struct Data_Table {decltype(&Save_Data) Save; decltype(&Load_Data) Load;};
static_assert(sizeof(Data_Table)==2*sizeof(void*));
const Data_Table Native_Data_Table{Save_Data,Load_Data};
void* Delete_Effects(void* vector, std::uint32_t flags);
using Delete = void*(*)(void*,std::uint32_t);
const Delete Effects_Table[]{Delete_Effects};
void* Delete_Effects(void* vector, std::uint32_t flags) {
    datapack::Install_Special_Ability_Effects_Table(vector);
    leaf::Tidy_Texture_References_OU(vector);
    if(flags&1)foundation::Deallocate_Sized(vector,0x18);
    return vector;
}
REIMPL_REPLACE(0x14055e0c0,Delete_Effects);
// Empty vector fields are independent from table installation.
template <class T>
void Init_Empty_Vector(DynamicVectorClass<T>& vector, std::uintptr_t vtable) {
    if(vtable==SpecialAbilityDataPackClass::kSmartPtrVectorVTable)
        datapack::Install_Special_Ability_Effects_Table(&vector);
    else engine::modes::Install_Vector_Table(&vector,vtable==SpecialAbilityDataPackClass::kObjectVectorVTable
        ?engine::modes::Vector_Kind::Object_Pointers:engine::modes::Vector_Kind::Indices);
    vector.Vector = nullptr;
    vector.ActiveCount = 0;
    vector.VectorMax = 0;
    vector.IsAllocated = 0;
}

}  // namespace
namespace datapack {
void Install_Special_Ability_Data_Table(void* data) noexcept {
    *static_cast<const Data_Table**>(data)=&Native_Data_Table;
}
void Install_Special_Ability_Effects_Table(void* vector) noexcept {
    *static_cast<const Delete**>(vector)=Effects_Table;
}
}

SpecialAbilityDataPackClass::SpecialAbilityDataPackClass() {
    datapack::Install_Special_Ability_Data_Table(this);

    // +0x08: Manager_08 is built by its own member constructor (0x14037b430).
    // +0x50 and +0xa8: Entries_50 and Entries_a8 are built by their member
    // constructors: each allocates a list head node and sets the size to zero.

    Value_48 = 0;
    Float_4c = 1.0f;   // the original stores zero, then 1.0f

    Iterators_60.assign(16, Entries_50.end());
    Value_78 = 7;
    Value_80 = 8;
    Value_88 = 0;
    Value_90 = 0;
    Value_98 = 0;
    Value_9a = 0;
    Value_a0 = 0;
    Float_a4 = 1.0f;

    Iterators_b8.assign(16, Entries_a8.end());
    Value_d0 = 7;
    Value_d8 = 8;
    Value_e0 = 0;
    Value_e8 = 0;
    Value_f0 = 0;
    Value_f8 = 0;
    Value_100 = 0;
    Value_108 = 0;
    Value_110 = 0;
    Value_118 = 0;
    Value_120 = 0;
    Value_128 = 0;
    Value_130 = 0;
    Value_138 = 0;
    Value_13c[0] = 0xffffffff;
    Value_13c[1] = 0xffffffff;
    Value_148 = 0;
    Value_150 = 0;
    Value_154 = -1;

    // +0x158: string-like field, empty. Only the first buffer qword and the
    // size are written; the capacity is the small-buffer limit 0xf.
    Name_158 = 0;
    Name_168 = 0;
    Name_170 = 0xf;
    Value_178 = 0x3fffff;
    Value_17c = 0;
    Value_180 = 0;
    Value_188 = 0;
    Value_190 = 0;
    Value_198 = 0x3fffff;
    Value_1a0 = 0;

    // +0x1a8, +0x1c0, +0x1d8, +0x1f0: embedded DynamicVectorClass objects.
    Init_Empty_Vector(Effects_1a8, kSmartPtrVectorVTable);
    Init_Empty_Vector(Objects_1c0, kObjectVectorVTable);
    Init_Empty_Vector(Ints_1d8, kIntVectorVTable);
    Init_Empty_Vector(Ints_1f0, kIntVectorVTable);

    Value_208 = 0;
    Value_210 = 0;
    Value_214[0] = 0;
    Value_214[1] = 0;
    Value_21c = 0;
    Value_220 = 0;
    Value_228 = 0;
    Value_22c = 0;
    Value_230 = 0;
    for (std::uint64_t& value : Value_238) {
        value = 0;
    }
    Value_278 = -1;
    Value_280 = 0;
    Value_288 = -1;
    Value_28c = 0;
    Value_290 = 0;
    Value_298 = 0;
    Float_29c = 1.0f;
    Float_2a0 = 1.0f;
    Value_2a4 = 0;

    // Colour (0, 0, 0, 0xff / 255): FUN_1401f93e0 divides each byte by 255.
    Color_2a8[0] = 0.0f;
    Color_2a8[1] = 0.0f;
    Color_2a8[2] = 0.0f;
    Color_2a8[3] = 1.0f;

    Value_2b8 = 0;
    Value_2c0 = 0;
    Value_2c4[0] = 0x3fffff;
    Value_2c4[1] = 0;
    Value_2cc[0] = 0;
    Value_2cc[1] = 0;
    Value_2d4 = 0;
    Value_2d8 = 0;
    Value_2e0 = 0;
    Value_2e4 = 0x3fffff;
    Value_2e8 = 0x3fffff;
    Value_2f0 = 0;
    Value_2f8 = 0;
    Value_308 = -1;
    Value_318 = 0;
    Value_330 = 0;
    Value_338 = -1;
    Value_33c[0] = 0;
    Value_33c[1] = 0;
    Value_344 = 0;
    Value_348 = 0;
    Value_350 = 0;
    Value_358 = 0;
    Value_360 = 0;
    Value_368 = 0;
    Value_370 = 0;
    Value_374[0] = 0x3fffff;
    Value_374[1] = 0;
    Value_380 = 0;
    Value_388 = 0;
    Value_390 = 0;
    Value_398 = 0x3fffff;
    Value_39c[0] = 0x3fffff;
    Value_39c[1] = 0;
    Value_3a4[0] = 0;
    Value_3a4[1] = 0;
    Value_3ac[0] = 0;
    Value_3ac[1] = 0;
    Value_3b4 = 0;
}
REIMPL_CONSTRUCTOR(0x14055d530, SpecialAbilityDataPackClass);

bool SpecialAbilityDataPackClass::Save(ChunkWriterClass* writer) {
    return static_cast<bool>(leaf::Save_State_Records_RL(this, writer));
}

bool SpecialAbilityDataPackClass::Load(ChunkReaderClass* reader) {
    return static_cast<bool>(leaf::SpecialAbilityDataPack_Load_ACO(this, reader));
}
