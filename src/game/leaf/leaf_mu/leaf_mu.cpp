#include "game/ai/region_target.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/render_features.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/resource_registry.hpp"
// Descriptive names for routines whose original names are unknown.
#include "core/hook.hpp"
#include "leaf_api_mu.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/anim/animation_math.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <unknwn.h>
#include <xmmintrin.h>

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
// 140038470: pointer array at +48 and signed, re-read count at +50.
struct Ranked_Container { std::uint8_t Pad[0x48]; GameObjectClass** Objects; std::int32_t Count; };
FIELD(Ranked_Container, Objects, 0x48); FIELD(Ranked_Container, Count, 0x50);
struct Ranked_Type { std::uint8_t Pad[0x1648]; std::uint64_t Mask; std::uint8_t Pad1650[0x10]; std::int32_t Priority; };
FIELD(Ranked_Type, Mask, 0x1648); FIELD(Ranked_Type, Priority, 0x1660);
// GameObjectClass fields used by 140038470, type at +298 and interface index +336.
struct Ranked_Object { std::uint8_t Pad[0xf8]; void* Children; std::uint8_t Pad100[0x198]; Ranked_Type* Type; std::uint8_t Pad2a0[0x96]; std::int8_t Interface_Index; };
FIELD(Ranked_Object, Children, 0xf8); FIELD(Ranked_Object, Type, 0x298); FIELD(Ranked_Object, Interface_Index, 0x336);
// Resource queried by 140182880: an optional native object at +70.
struct Render_Resource { std::uint8_t Pad[0x70]; void* Native; };
FIELD(Render_Resource, Native, 0x70);

// alD3dEffect (RTTI 14081d670), strings, parameter vectors and ID3DXEffect.
// 1401ae720 passes &Interface to D3DXCreateEffect (1407a8845).
struct Effect {
    void* VTable; std::uint8_t Pad8[8]; std::uint8_t Links[0x20];
    std::uint8_t Resource[0x18]; game_stl::String Name; IUnknown* Interface;
    std::uint8_t Pad70[0xc8]; game_stl::Vector<void*> Handles;
    std::uint8_t Parameter_Vector[0x20]; std::uint8_t* Parameters[3];
    game_stl::String Filename; std::uint8_t Pad1a8[0x10]; void* File_Buffer;
    game_stl::Vector<void*> Cached_Handles;
};
FIELD(Effect, VTable, 0); FIELD(Effect, Links, 0x10); FIELD(Effect, Resource, 0x30);
FIELD(Effect, Name, 0x48); FIELD(Effect, Interface, 0x68); FIELD(Effect, Handles, 0x138);
FIELD(Effect, Parameter_Vector, 0x150); FIELD(Effect, Parameters, 0x170);
FIELD(Effect, Filename, 0x188); FIELD(Effect, File_Buffer, 0x1b8); FIELD(Effect, Cached_Handles, 0x1c0);

// Non-RTTI microchunk records. Field widths follow the Read calls, not inferred types.
struct Micro_Fields {
    std::uint8_t Enabled, Flag; std::uint8_t Pad2[2]; std::uint32_t Value4, Value8, ValueC;
    std::uint32_t Value10, Value14, Value18; std::uint8_t Pad1c[4]; void* Object; std::uint8_t Flag28;
};
FIELD(Micro_Fields, Enabled, 0); FIELD(Micro_Fields, Flag, 1);
FIELD(Micro_Fields, Value4, 4); FIELD(Micro_Fields, Value8, 8); FIELD(Micro_Fields, ValueC, 0xc);
FIELD(Micro_Fields, Value10, 0x10); FIELD(Micro_Fields, Value14, 0x14); FIELD(Micro_Fields, Value18, 0x18);
FIELD(Micro_Fields, Object, 0x20); FIELD(Micro_Fields, Flag28, 0x28);
struct Chunk6_Fields {
    std::uint8_t Enabled, Flag; std::uint8_t Pad2[2]; std::uint32_t Value4, Value8, ValueC, Value10;
    std::uint8_t Pad14[4]; void* Object; std::uint8_t Flag20, Pad21[3];
    std::uint32_t Value24, Value28, Value2C, Triple[3], Value3C; std::uint8_t Flag40;
};
FIELD(Chunk6_Fields, Enabled, 0); FIELD(Chunk6_Fields, Flag, 1); FIELD(Chunk6_Fields, Value4, 4);
FIELD(Chunk6_Fields, Value8, 8); FIELD(Chunk6_Fields, ValueC, 0xc); FIELD(Chunk6_Fields, Value10, 0x10);
FIELD(Chunk6_Fields, Object, 0x18); FIELD(Chunk6_Fields, Flag20, 0x20); FIELD(Chunk6_Fields, Value24, 0x24);
FIELD(Chunk6_Fields, Value28, 0x28); FIELD(Chunk6_Fields, Value2C, 0x2c); FIELD(Chunk6_Fields, Triple, 0x30);
FIELD(Chunk6_Fields, Value3C, 0x3c); FIELD(Chunk6_Fields, Flag40, 0x40);
// TacticalBuildObjectsDataPackClass, RTTI/vtable 1408999c0, slot 1.
struct Build_Data { void* VTable; void* First; void* Second; void* Object; std::uint32_t Value20, Value24, Value28; std::uint8_t Flag; };
FIELD(Build_Data, First, 8); FIELD(Build_Data, Second, 0x10); FIELD(Build_Data, Object, 0x18);
FIELD(Build_Data, Value20, 0x20); FIELD(Build_Data, Value24, 0x24); FIELD(Build_Data, Value28, 0x28); FIELD(Build_Data, Flag, 0x2c);

// 1405e9f30: objects at +a0/+a8 and random-distance limits +dc/+e0.
struct Position_Finder { std::uint8_t Pad[0xa0]; GameObjectClass* Origin; GameObjectClass* Target; std::uint8_t PadB0[0x2c]; float Minimum, Maximum; std::uint8_t PadE4[3], Exhausted; };
FIELD(Position_Finder, Origin, 0xa0); FIELD(Position_Finder, Target, 0xa8);
FIELD(Position_Finder, Minimum, 0xdc); FIELD(Position_Finder, Maximum, 0xe0); FIELD(Position_Finder, Exhausted, 0xe7);
// Four float pairs constructed by 14038de80. The third pair is replaced before testing.
struct Bounds { float Position[2], Size[2], Axis[2], Other_Axis[2]; };
FIELD(Bounds, Position, 0); FIELD(Bounds, Size, 8); FIELD(Bounds, Axis, 0x10); FIELD(Bounds, Other_Axis, 0x18); static_assert(sizeof(Bounds) == 0x20);
struct Difficulty_Values { std::uint8_t Pad[0xd0]; void* Values[1]; };
FIELD(Difficulty_Values, Values, 0xd0);
// 140657db0: one 24-byte vector per layer, grid geometry at +b0.
struct Grid_Owner { std::uint8_t Pad[0x40]; game_stl::Vector<void*>* Layers; std::uint8_t Pad48[0x68]; std::int32_t Width, Height; float Cell_Width, Cell_Height; };
FIELD(Grid_Owner, Layers, 0x40); FIELD(Grid_Owner, Width, 0xb0); FIELD(Grid_Owner, Height, 0xb4);
FIELD(Grid_Owner, Cell_Width, 0xb8); FIELD(Grid_Owner, Cell_Height, 0xbc);
struct Layer { std::uint8_t Pad[0x48]; std::int32_t Index; }; FIELD(Layer, Index, 0x48);
struct Obstacle { std::uint8_t Pad[0x40]; float* Radii; std::uint8_t Pad48[0x10]; float (*Positions)[2]; };
FIELD(Obstacle, Radii, 0x40); FIELD(Obstacle, Positions, 0x58);
// Generic grid with int32 origin/extent and a dword array. Source cells are dwords,
// destination cells are packed bits; callback coordinates may be modified.
struct Grid { void* VTable; std::int32_t X, Y; std::uint32_t Width, Height; std::uint32_t* Data; };
FIELD(Grid, X, 8); FIELD(Grid, Y, 0xc); FIELD(Grid, Width, 0x10); FIELD(Grid, Height, 0x14); FIELD(Grid, Data, 0x18);
struct Coordinate { std::int32_t X, Y; }; FIELD(Coordinate, X, 0); FIELD(Coordinate, Y, 4);

// ZoneReachabilityClass, RTTI 1408cf750. Arrays are contiguous runs in the ctor.
struct Zone_Reachability {
    void* VTable; std::uint32_t State; std::uint8_t PadC[4]; void* Owner;
    std::uint64_t Lists[33]; AnimationBits Reachable[11]; std::int32_t Cached_Indices[11];
    std::uint8_t Pad1fc[4]; std::uint64_t Cached[33];
};
FIELD(Zone_Reachability, VTable, 0); FIELD(Zone_Reachability, State, 8); FIELD(Zone_Reachability, Owner, 0x10);
FIELD(Zone_Reachability, Lists, 0x18); FIELD(Zone_Reachability, Reachable, 0x120);
FIELD(Zone_Reachability, Cached_Indices, 0x1d0); FIELD(Zone_Reachability, Cached, 0x200);
struct Mode_Reference { std::uint8_t Pad[0x34]; std::int32_t Id; }; FIELD(Mode_Reference, Id, 0x34);
struct Zone_Context { std::uint8_t Pad[0x28]; Mode_Reference* Mode; }; FIELD(Zone_Context, Mode, 0x28);
struct Zone_Owner { std::uint8_t Pad[0x10]; Zone_Context* Context; }; FIELD(Zone_Owner, Context, 0x10);
#undef FIELD

template<class Fn> Fn Slot(void* self, std::size_t slot) { return (*static_cast<Fn**>(self))[slot]; }
void* Read_Object_Id(ChunkReaderClass* reader, std::uint8_t& result) {
    std::int32_t id = -1;
    result &= static_cast<std::uint8_t>(reader->Read(&id, 4, nullptr));
    return id ? leaf::Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), static_cast<std::uint32_t>(id)) : nullptr;
}
std::int32_t Truncate(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
std::uint32_t Grid_Index(Grid* grid, std::int32_t x, std::int32_t y) {
    return (static_cast<std::uint32_t>(y) - static_cast<std::uint32_t>(grid->Y)) * grid->Width -
           static_cast<std::uint32_t>(grid->X) + static_cast<std::uint32_t>(x);
}
bool Contains(Grid* grid, std::int32_t x, std::int32_t y) {
    return x >= grid->X && x < static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->X) + grid->Width) &&
           y >= grid->Y && y < static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Y) + grid->Height);
}
}

namespace leaf {
void* Select_Ranked_Contained_Object_MU(void* self, std::uint8_t nested) {
    auto* container = static_cast<Ranked_Container*>(self);
    if (container->Count == 0) return nullptr;
    void* best = nullptr;
    std::int32_t rank = -1, priority = -1;
    for (std::int32_t i = 0; i < container->Count; ++i) {
        auto* object = container->Objects[i];
        auto* fields = reinterpret_cast<Ranked_Object*>(object);
        if (fields->Interface_Index == -1) {
            auto* type = fields->Type;
            if (type->Mask != 0) {
                const auto current_priority = type->Priority;
                const auto current_rank = Find_Last_Mask_Hit(engine::config::Game_Constants_Field<void,0x0>(), type->Mask);
                if (current_rank >= 0) {
                    if (rank == -1 || current_rank > rank) {
                        rank = current_rank; best = object; priority = current_priority;
                    } else if (priority == -1 || current_priority > priority) {
                        best = object; priority = current_priority;
                    }
                }
            }
            if (nested == 1 && fields->Children) {
                std::int32_t child_rank = -1, child_priority = -1;
                auto* child = Select_Maximum_Ranked_Object_CQ(fields->Children, &child_rank, &child_priority);
                if (child) {
                    if (rank == -1 || child_rank < rank) {
                        rank = child_rank; priority = child_priority; best = child;
                    } else if (priority == -1 || child_priority < priority) {
                        priority = child_priority; best = child;
                    }
                }
            }
        } else if (nested == 1) {
            // GameObjectClass primary slot 2 (140395ac0), Get_Interface(int32)->void*.
            using Get = void* (*)(void*, std::int32_t);
            void* behavior = Slot<Get>(object, 2)(object, 4);
            if (behavior) {
                std::int32_t child_rank = -1, child_priority = -1;
                using Select = void* (*)(void*, void*, std::int32_t*, std::int32_t*, std::uint8_t);
                void* child = reimpl::original<Select>(0x140432a30)(behavior, object, &child_rank, &child_priority, 1);
                if (child) {
                    if (rank == -1 || child_rank > rank) {
                        rank = child_rank; priority = child_priority; best = child;
                    } else if (priority == -1 || child_priority > priority) {
                        priority = child_priority; best = child;
                    }
                }
            }
        }
    }
    return best;
}
REIMPL_REPLACE(0x140038470, leaf::Select_Ranked_Contained_Object_MU);

bool Render_Resource_Is_Available_MU(std::uint32_t kind) {
    const int quality=kind==8 && engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():0;
    return engine::graphics::Primitive_Mode_Available(kind,quality);
}
REIMPL_REPLACE(0x140182880, leaf::Render_Resource_Is_Available_MU);


std::uint32_t Save_Lua_User_Variable_MU(void* writer, void* script, void* variable) {
    // LuaUserVar: Members_Last +18, Pool_Index +20 (lua_script.hpp).
    struct User_Variable { std::uint8_t Pad[0x18]; void* Members_Last; std::int32_t Pool_Index; };
    static_assert(offsetof(User_Variable, Members_Last) == 0x18);
    static_assert(offsetof(User_Variable, Pool_Index) == 0x20);
    auto* out = static_cast<ChunkWriterClass*>(writer);
    auto* value = static_cast<User_Variable*>(variable);
    std::int32_t mode;
    if (!value || !value->Pool_Index) {
        mode = 3;
        out->Begin_Chunk(0); out->Write(&mode, 4, nullptr); out->End_Chunk();
        return 1;
    }
    std::int32_t pool_index = value->Pool_Index;
    mode = 2 - static_cast<std::int32_t>(Is_Registered_Key_KP(reinterpret_cast<std::uint64_t>(value)));
    std::uint8_t result = static_cast<std::uint8_t>(out->Begin_Chunk(0)) & 1;
    result &= static_cast<std::uint8_t>(out->Write(&mode, 4, nullptr));
    result &= static_cast<std::uint8_t>(out->End_Chunk());
    void* last = value->Members_Last;
    if (last) {
        result &= static_cast<std::uint8_t>(out->Begin_Chunk(4));
        result &= static_cast<std::uint8_t>(out->Write(&last, 8, nullptr));
        result &= static_cast<std::uint8_t>(out->End_Chunk());
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(last));
    }
    result &= static_cast<std::uint8_t>(out->Begin_Chunk(3));
    result &= static_cast<std::uint8_t>(out->Write(&value, 8, nullptr));
    result &= static_cast<std::uint8_t>(out->End_Chunk());
    if (mode == 2) {
        result &= static_cast<std::uint8_t>(out->Begin_Chunk(1));
        result &= static_cast<std::uint8_t>(out->Write(&pool_index, 4, nullptr));
        result &= static_cast<std::uint8_t>(out->End_Chunk());
        result &= static_cast<std::uint8_t>(out->Begin_Chunk(5));
        result &= static_cast<std::uint8_t>(out->End_Chunk());
        result &= static_cast<std::uint8_t>(out->Begin_Chunk(2));
        // LuaUserVar slot 14 Save(self,script,writer): 14017dc70 (base),
        // 140258b00,140259b00,14057f4c0,140604970,140606630,14060f100,
        // 1406a40f0,1406a5bf0,1406bd720,140724700: byte result, <=3 args.
        using Save = std::uint8_t (*)(void*, void*, void*);
        result &= Slot<Save>(value, 14)(value, script, writer);
        result &= static_cast<std::uint8_t>(out->End_Chunk());
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(value));
    }
    return result;
}
REIMPL_REPLACE(0x14024b470, leaf::Save_Lua_User_Variable_MU);

std::uint32_t Load_Micro_Fields_MU(void* self, void* reader) {
    if (!reader) return 0;
    auto* fields = static_cast<Micro_Fields*>(self);
    auto* in = static_cast<ChunkReaderClass*>(reader);
    std::uint8_t result = 1;
    // Table 1404950b0; only the identity read contributes to result.
    while (in->Open_Micro_Chunk()) {
        switch (in->Cur_Micro_Chunk_Id()) {
        case 7: in->Read(&fields->Enabled, 1, nullptr); break;
        case 8: in->Read(&fields->Flag, 1, nullptr); break;
        case 9: in->Read(&fields->Flag28, 1, nullptr); break;
        case 10: in->Read(&fields->Value4, 4, nullptr); break;
        case 11: in->Read(&fields->Value8, 4, nullptr); break;
        case 12: in->Read(&fields->Value10, 4, nullptr); break;
        case 13: in->Read(&fields->Value14, 4, nullptr); break;
        case 14: in->Read(&fields->Value18, 4, nullptr); break;
        case 15: fields->Object = Read_Object_Id(in, result); break;
        case 19: in->Read(&fields->ValueC, 4, nullptr); break;
        default: break;
        }
        in->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140494f10, leaf::Load_Micro_Fields_MU);

std::uint32_t Load_Chunk6_Fields_MU(void* self, void* reader) {
    auto* fields = static_cast<Chunk6_Fields*>(self);
    auto* in = static_cast<ChunkReaderClass*>(reader);
    std::uint8_t result = 1;
    while (in->Open_Chunk()) {
        if (in->Cur_Chunk_Id() == 6) {
            // Table 140529488; identity and the triple alone accumulate errors.
            while (in->Open_Micro_Chunk()) {
                switch (in->Cur_Micro_Chunk_Id()) {
                case 7: in->Read(&fields->Enabled, 1, nullptr); break;
                case 8: in->Read(&fields->Flag, 1, nullptr); break;
                case 9: in->Read(&fields->Flag20, 1, nullptr); break;
                case 10: in->Read(&fields->Value4, 4, nullptr); break;
                case 11: in->Read(&fields->Value8, 4, nullptr); break;
                case 12: fields->Object = Read_Object_Id(in, result); break;
                case 13: in->Read(&fields->Value10, 4, nullptr); break;
                case 14: in->Read(&fields->Value24, 4, nullptr); break;
                case 15: in->Read(&fields->Value28, 4, nullptr); break;
                case 16:
                    result &= static_cast<std::uint8_t>(in->Read(&fields->Triple[0], 4, nullptr));
                    result &= static_cast<std::uint8_t>(in->Read(&fields->Triple[1], 4, nullptr));
                    result &= static_cast<std::uint8_t>(in->Read(&fields->Triple[2], 4, nullptr));
                    break;
                case 18: in->Read(&fields->Value2C, 4, nullptr); break;
                case 22: in->Read(&fields->Value3C, 4, nullptr); break;
                case 23: in->Read(&fields->ValueC, 4, nullptr); break;
                case 24: in->Read(&fields->Flag40, 1, nullptr); break;
                default: break;
                }
                in->Close_Micro_Chunk();
            }
        }
        in->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1405292a0, leaf::Load_Chunk6_Fields_MU);

std::uint32_t TacticalBuildObjectsDataPackClass_Load_MU(void* self, void* reader, std::uint8_t compact) {
    auto* fields = static_cast<Build_Data*>(self);
    auto* in = static_cast<ChunkReaderClass*>(reader);
    std::uint8_t result = 1;
    while (in->Open_Chunk()) {
        if (in->Cur_Chunk_Id() == 1) {
            // Table 140561488. Preserve the byte XOR, including non-boolean input.
            while (in->Open_Micro_Chunk()) {
                switch (in->Cur_Micro_Chunk_Id()) {
                case 0:
                    result &= static_cast<std::uint8_t>(in->Read(&fields->First, (static_cast<std::int32_t>(compact) ^ 1) * 4 + 4, nullptr));
                    if (fields->First) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&fields->First), reinterpret_cast<std::uint64_t>(fields->First), 0, 0);
                    break;
                case 1:
                    result &= static_cast<std::uint8_t>(in->Read(&fields->Second, (static_cast<std::int32_t>(compact) ^ 1) * 4 + 4, nullptr));
                    if (fields->Second) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&fields->Second), reinterpret_cast<std::uint64_t>(fields->Second), 0, 0);
                    break;
                case 2: fields->Object = Read_Object_Id(in, result); break;
                case 3: in->Read(&fields->Value20, 4, nullptr); break;
                case 4: in->Read(&fields->Flag, 1, nullptr); break;
                case 5: in->Read(&fields->Value24, 4, nullptr); break;
                case 6: in->Read(&fields->Value28, 4, nullptr); break;
                default: break;
                }
                in->Close_Micro_Chunk();
            }
        }
        in->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1405612d0, leaf::TacticalBuildObjectsDataPackClass_Load_MU);

bool Find_Random_Clear_Position_MU(void* self, float* output) {
    auto* finder = static_cast<Position_Finder*>(self);
    // Constants loaded once before the retry loop: 3, +pi, -pi.
    const float divisor = (3.0f);
    const float positive_pi = (0x1.921fb6p+1f);
    const float negative_pi = (-0x1.921fb6p+1f);
    for (std::int32_t attempt = 0; attempt < 5; ++attempt) {
        auto* origin = finder->Origin;
        auto* target = finder->Target;
        float direction[3] = {target->PositionX - origin->PositionX, target->PositionY - origin->PositionY, target->PositionZ - origin->PositionZ};
        const float distance = normalize_constraint_vector(direction);
        const float length = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), finder->Minimum, finder->Maximum) + distance;
        // COMISS 0,length; JAE also takes the unordered case.
        if (!(length > 0.0f)) { finder->Exhausted = 1; return false; }
        float offset[3] = {direction[0] * length, direction[1] * length, direction[2] * length};
        const float angle = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), negative_pi / divisor, positive_pi / divisor);
        Rotate_Vec2_By_Angle_KS_Entry(offset, angle);
        origin = finder->Origin;
        float position[3] = {offset[0] + origin->PositionX, offset[1] + origin->PositionY, offset[2] + origin->PositionZ};
        Set_Terrain_Position_Height_CS(self, position);
        if (Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(&engine::modes::Collision_Grid(), finder->Origin, position)) {
            // GameModeClass slot 71: land 1403b8080, space 1403b8070,
            // galactic/base 14017d070. All return a pointer and read only self.
            auto* mode = game::Active_Game_Mode();
            using Get = void* (*)(void*);
            void* grid = Slot<Get>(mode, 71)(mode);
            if (grid) {
                Bounds bounds;
                Construct_Rotated_Bounds_KR(finder->Origin, &bounds);
                bounds.Axis[0] = position[0]; bounds.Axis[1] = position[1];
                if (static_cast<std::int32_t>(Dispatch_Land_Entry_MC(grid, reinterpret_cast<std::uint64_t>(&bounds), static_cast<std::uint32_t>(finder->Origin->Unknown50), 0x3fffff)) != 0) continue;
            }
            output[0] = position[0]; output[2] = position[2]; output[1] = position[1];
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1405e9f30, leaf::Find_Random_Clear_Position_MU);

bool Load_Difficulty_Values_MU(void* self,void* cursor) {
 if(!self||!cursor)return false;engine::ai::Personality_Cursor_Guard restore(cursor);
 if(static_cast<std::int32_t>(engine_xml::Enter(cursor))<0)return false;
 bool good=true;do{std::string name,text;std::int32_t difficulty=-1;
 if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(cursor,&name))<0||!game::Difficulty_Level_Types()->String_To_Enum(reinterpret_cast<const game_stl::String*>(&name),&difficulty)||difficulty<0||difficulty>=3||static_cast<std::int32_t>(Xml_Cursor_Get_Text(cursor,&text))<0)good=false;
 else{auto value=Tree_Find_Value_Or_Zero(engine::ai::Difficulty_Registry_Slot(),&text);if(!value)good=false;else static_cast<engine::ai::Personality*>(self)->Difficulty[difficulty]=reinterpret_cast<void*>(value);}
 }while(static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(cursor))>=0);
 return static_cast<std::int32_t>(engine_xml::Leave(cursor))>=0&&good;
}

REIMPL_REPLACE(0x14060fb70, leaf::Load_Difficulty_Values_MU);



bool Transform_Grid_To_Bits_MU(void* self, void* destination, bool (*predicate)(void*, std::uint32_t*)) {
    auto* source = static_cast<Grid*>(self);
    auto* target = static_cast<Grid*>(destination);
    const auto origin_x = source->X;
    auto y = source->Y;
    const auto width = source->Width, height = source->Height;
    if (origin_x != target->X || y != target->Y || width != target->Width || height != target->Height) return false;
    // Caller 14067861c supplies 14067ce80: bool(coord*, uint32_t*); the
    // predicate reads the dword and returns AL. Keep coordinates writable.
    for (std::uint64_t row = height; row; --row, y = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) + 1u)) {
        auto x = origin_x;
        for (std::uint64_t column = width; column; --column, x = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + 1u)) {
            Coordinate coordinate{x, y};
            std::uint32_t value = Contains(source, x, y) ? source->Data[Grid_Index(source, x, y)] : 0;
            const bool set = predicate(&coordinate, &value);
            if (Contains(target, coordinate.X, coordinate.Y)) {
                const auto index = Grid_Index(target, coordinate.X, coordinate.Y);
                auto& word = target->Data[index >> 5];
                const auto mask = std::uint32_t{1} << (index & 31);
                word = set ? word | mask : word & ~mask;
            }
        }
    }
    return true;
}
REIMPL_REPLACE(0x140672fb0, leaf::Transform_Grid_To_Bits_MU);

void* ZoneReachabilityClass_Construct_MU(void* self, void* owner) {
    auto* zone = static_cast<Zone_Reachability*>(self);
    zone->Owner = owner;
    zone->State = 0;
    engine::ai::Install_Zone_Reachability_Table(self);
    for (auto& value : zone->Lists) value = 0;
    for (auto& bits : zone->Reachable) construct_animation_bits(&bits, 0);
    for (auto& value : zone->Cached) value = 0;
    // Eleven int32 -1 values, constant vector at 140866880. +1fc is untouched.
    for (auto& index : zone->Cached_Indices) index = -1;
    auto* context = static_cast<Zone_Owner*>(owner)->Context;
    void* mode = Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), context->Mode->Id);
    if (mode) {
        // GameModeClass slot 49: land 1403b7fd0 (count in RAX), base,
        // galactic and space 14017d070 (zero). No parameters beyond self.
        using Count = std::uintptr_t (*)(void*);
        const auto count = static_cast<std::int32_t>(Slot<Count>(mode, 49)(mode));
        for (auto& bits : zone->Reachable) resize_animation_bits(&bits, count);
    }
    return self;
}
REIMPL_REPLACE(0x14073f1d0, leaf::ZoneReachabilityClass_Construct_MU);
}
