#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/batch_operation.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_abf/leaf_api_abf.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/lua/script/game_interfaces.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
struct Vector3_ABF { float X, Y, Z; };
static_assert(sizeof(Vector3_ABF) == 12);
static_assert(offsetof(Vector3_ABF, X) == 0);
static_assert(offsetof(Vector3_ABF, Y) == 4);
static_assert(offsetof(Vector3_ABF, Z) == 8);
struct Object_ABF;
struct Registry_ABF;
struct Type_ABF;
struct Spawn_Record_ABF { std::uint64_t Count; Type_ABF* Type; };
static_assert(sizeof(Spawn_Record_ABF) == 0x10);
static_assert(offsetof(Spawn_Record_ABF, Type) == 8);
struct Planet_ABF {
    std::uint8_t Pad0[0x148];
    std::int32_t Space_Level;
};
static_assert(offsetof(Planet_ABF, Space_Level) == 0x148);
// GameObjectTypeClass: the marker name is its string at +0xf8.
struct Type_ABF {
    std::uint8_t Pad0[0x1e];
    std::uint8_t Stacked;
    std::uint8_t Pad1f[0xf8 - 0x1f];
    game_stl::String Name;
    std::uint8_t Pad118[0x8d0 - 0x118];
    Type_ABF* Required_Type;
    std::uint8_t Pad8d8[0x1d78 - 0x8d8];
    game_stl::String Placement;
    std::uint8_t Pad1d98[0x1de4 - 0x1d98];
    std::int32_t Stack_Index;
    std::uint8_t Pad1de8[0x1df8 - 0x1de8];
    float Entry_Exclusion_Radius;
    std::uint8_t Pad1dfc[0x2020 - 0x1dfc];
    DynamicVectorClass<Spawn_Record_ABF> Spawn_Types;
    std::uint8_t Pad2038[0x20f8 - 0x2038];
    DynamicVectorClass<Spawn_Record_ABF> Compatible_Types;
    std::uint8_t Pad2110[0x22f0 - 0x2110];
    Type_ABF* Tactical_Type;
};
static_assert(offsetof(Type_ABF, Stacked) == 0x1e);
static_assert(offsetof(Type_ABF, Name) == 0xf8);
static_assert(offsetof(Type_ABF, Required_Type) == 0x8d0);
static_assert(offsetof(Type_ABF, Placement) == 0x1d78);
static_assert(offsetof(Type_ABF, Stack_Index) == 0x1de4);
static_assert(offsetof(Type_ABF, Entry_Exclusion_Radius) == 0x1df8);
static_assert(offsetof(Type_ABF, Spawn_Types) == 0x2020);
static_assert(offsetof(Type_ABF, Compatible_Types) == 0x20f8);
static_assert(offsetof(Type_ABF, Tactical_Type) == 0x22f0);
// GameObjectClass: offsets read by 0x1402a1eb0 and its creation helper.
struct Object_ABF {
    void** Vtable;
    std::uint8_t Pad8[0x50 - 8];
    std::uint32_t Id;
    std::uint32_t Removal_Id;
    std::int32_t Owner;
    std::uint8_t Pad5c[0x78 - 0x5c];
    Vector3_ABF Position;
    Vector3_ABF Orientation;
    std::uint8_t Pad90[0xb8 - 0x90];
    Planet_ABF* Planet;
    std::uint8_t Padc0[0x298 - 0xc0];
    Type_ABF* Type;
    std::uint8_t Pad2a0[0x343 - 0x2a0];
    std::int8_t Marker_Kind;
    std::uint8_t Pad344[0x36b - 0x344];
    std::int8_t Global_Marker;
    std::uint8_t Pad36c[0x391 - 0x36c];
    std::int8_t Land_Structure;
    std::int8_t Space_Structure;
    std::uint8_t Pad393[0x3a6 - 0x393];
    std::uint8_t Added_Spawn;
    std::uint8_t Pad3a7[0x3ac - 0x3a7];
    std::uint8_t Placement_Index;
    std::uint8_t Pad3ad[3];
    std::int32_t Placement_Object_Id;
};
static_assert(offsetof(Object_ABF, Vtable) == 0);
static_assert(offsetof(Object_ABF, Id) == 0x50);
static_assert(offsetof(Object_ABF, Removal_Id) == 0x54);
static_assert(offsetof(Object_ABF, Owner) == 0x58);
static_assert(offsetof(Object_ABF, Position) == 0x78);
static_assert(offsetof(Object_ABF, Orientation) == 0x84);
static_assert(offsetof(Object_ABF, Planet) == 0xb8);
static_assert(offsetof(Object_ABF, Type) == 0x298);
static_assert(offsetof(Object_ABF, Marker_Kind) == 0x343);
static_assert(offsetof(Object_ABF, Global_Marker) == 0x36b);
static_assert(offsetof(Object_ABF, Land_Structure) == 0x391);
static_assert(offsetof(Object_ABF, Space_Structure) == 0x392);
static_assert(offsetof(Object_ABF, Added_Spawn) == 0x3a6);
static_assert(offsetof(Object_ABF, Placement_Index) == 0x3ac);
static_assert(offsetof(Object_ABF, Placement_Object_Id) == 0x3b0);
struct Mode_ABF {
    void** Vtable;
    std::uint8_t Pad8[0x18 - 8];
    Registry_ABF* Registry;
    std::uint8_t Pad20[0x288 - 0x20];
    Vector3_ABF* Player_Orientations;
};
static_assert(offsetof(Mode_ABF, Vtable) == 0);
static_assert(offsetof(Mode_ABF, Registry) == 0x18);
static_assert(offsetof(Mode_ABF, Player_Orientations) == 0x288);
struct Battle_ABF { std::int32_t Planet_Id, Attacker, Defender; };
static_assert(offsetof(Battle_ABF, Planet_Id) == 0);
static_assert(offsetof(Battle_ABF, Attacker) == 4);
static_assert(offsetof(Battle_ABF, Defender) == 8);
struct Object_Link_ABF {
    Object_Link_ABF* Previous;
    Object_Link_ABF* Next;
    std::uint64_t Unknown10;
    void* Object_Member;
};
static_assert(offsetof(Object_Link_ABF, Next) == 8);
static_assert(offsetof(Object_Link_ABF, Object_Member) == 0x18);
struct Registry_ABF {
    std::uint8_t Pad0[0x20];
    Mode_ABF* Mode;
    std::uint8_t Pad28[0x40 - 0x28];
    Object_Link_ABF Objects;
    std::uint8_t Pad60[0xc0 - 0x60];
    Object_ABF* Entry_Marker;
    std::uint8_t Padc8[0x450 - 0xc8];
    DynamicVectorClass<Object_ABF*> Markers;
    std::uint8_t Pad468[8];
    Battle_ABF* Space_Battles;
    std::int32_t Space_Battle_Count;
    std::uint8_t Pad47c[0x488 - 0x47c];
    Battle_ABF* Land_Battles;
    std::int32_t Land_Battle_Count;
    std::uint8_t Pad494[0x624 - 0x494];
    std::int32_t Primary_Id;
    Vector3_ABF Primary_Position;
};
static_assert(offsetof(Registry_ABF, Mode) == 0x20);
static_assert(offsetof(Registry_ABF, Objects) == 0x40);
static_assert(offsetof(Registry_ABF, Entry_Marker) == 0xc0);
static_assert(offsetof(Registry_ABF, Markers) == 0x450);
static_assert(offsetof(Registry_ABF, Space_Battles) == 0x470);
static_assert(offsetof(Registry_ABF, Space_Battle_Count) == 0x478);
static_assert(offsetof(Registry_ABF, Land_Battles) == 0x488);
static_assert(offsetof(Registry_ABF, Land_Battle_Count) == 0x490);
static_assert(offsetof(Registry_ABF, Primary_Id) == 0x624);
static_assert(offsetof(Registry_ABF, Primary_Position) == 0x628);
struct Player_ABF {
    std::uint8_t Pad0[0x48];
    std::int32_t Index;
    std::int32_t Id;
    std::uint8_t Pad50[0x68 - 0x50];
    void* Faction;
};
static_assert(offsetof(Player_ABF, Index) == 0x48);
static_assert(offsetof(Player_ABF, Id) == 0x4c);
static_assert(offsetof(Player_ABF, Faction) == 0x68);

std::int32_t Mode_Kind_ABF(Mode_ABF* mode) {
    // GameModeClass slot 28, Get_Sub_Mode_Type. Implementations 0x14017d070,
    // 0x14018ceb0 and 0x14018cec0 read no extra arguments and return EAX.
    return static_cast<std::int32_t>(reinterpret_cast<game::GameModeClass*>(mode)->Get_Sub_Mode_Type());
}
Mode_ABF* Strategic_Mode_ABF(Mode_ABF* mode) {
    return static_cast<Mode_ABF*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(), mode));
}
Player_ABF* Player_At_ABF(std::int32_t id) {
    return static_cast<Player_ABF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), id));
}
void Append_Marker_ABF(DynamicVectorClass<Object_ABF*>* vector, Object_ABF* object) {
    const std::int32_t capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        const std::int32_t growth = capacity / 10 < 10 ? 10 : capacity / 10;
        leaf::Resize_Pointer_Vector_BV(vector, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
    }
    vector->Vector[vector->ActiveCount] = object;
    ++vector->ActiveCount;
}
bool Marker_Name_ABF(Object_ABF* marker, const char* text) {
    return foundation::Compare_Case_Insensitive(marker->Type->Name.c_str(), text) == 0;
}
void Initialize_Markers_ABF(DynamicVectorClass<Object_ABF*>* vector) {
    engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);
    vector->Vector = nullptr;
    vector->ActiveCount = 0;
    vector->VectorMax = 0;
    vector->IsAllocated = -1;
}
void Free_Markers_ABF(DynamicVectorClass<Object_ABF*>* vector) {
    if (!vector->Vector) return;
    if (vector->IsAllocated) {
        // IATs verified from 0x1402a21a2/0x1402a21ac (GetProcessHeap/HeapFree).
        void* heap = (*reimpl::at<void* (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<std::int32_t (*)(void*, std::uint32_t, void*)>(reimpl::Import::KERNEL32_HeapFree))(heap, 0, vector->Vector);
    } else {
        // Sized delete ignores the original's residual RDX (indirect rule 8).
        game_stl::Game_Delete(vector->Vector, 0);
    }
}
bool Structure_For_Mode_ABF(Registry_ABF* registry, Object_ABF* object) {
    return (Mode_Kind_ABF(registry->Mode) == 2 && object->Space_Structure != -1) ||
           (Mode_Kind_ABF(registry->Mode) == 1 && object->Land_Structure != -1);
}
std::uint32_t Persistent_Id_ABF(Object_ABF* object, DynamicVectorClass<Object_ABF*>* temporary) {
    std::uint32_t id = object->Id;
    if (temporary->Vector) {
        for (std::int32_t i = 0; i < temporary->ActiveCount; ++i) {
            if (temporary->Vector[i] == object) { id = 0x3fffff; break; }
        }
    }
    return id;
}
void Set_Persistent_Id_ABF(void* created, std::uint32_t id) {
    if (!created) return;
    auto* object = static_cast<Object_ABF*>(created);
    object->Removal_Id = id;
    if (object->Global_Marker != -1) leaf::Append_Object_To_Global_Vector_LU_Entry(object);
}
void Restore_Planet_Structures_ABF(Registry_ABF* registry, Registry_ABF* strategic, Planet_ABF* planet,
                                 Battle_ABF* battle, DynamicVectorClass<Object_ABF*>* markers,
                                 DynamicVectorClass<Object_ABF*>* positions) {
    DynamicVectorClass<Object_ABF*> inside, outside, orbital, compatible;
    Initialize_Markers_ABF(&inside);
    Initialize_Markers_ABF(&outside);
    Initialize_Markers_ABF(&orbital);
    Initialize_Markers_ABF(&compatible);
    if (!planet) return;
    DynamicVectorClass<Object_ABF*> source;
    leaf::Combine_Pointer_Vectors_KS(planet, &source);
    if (source.ActiveCount > 0) {
        DynamicVectorClass<Object_ABF*> temporary;
        Initialize_Markers_ABF(&temporary);
        const std::int32_t initial_count = source.ActiveCount;
        for (std::int32_t i = 0; i < initial_count; ++i) {
            auto* object = source.Vector[i];
            if (!object || !object->Type->Required_Type) continue;
            Type_ABF* required = object->Type->Required_Type;
            bool found = false;
            for (std::int32_t j = 0; j < source.ActiveCount; ++j) {
                if (source.Vector[j]->Type == required) { found = true; break; }
            }
            if (found) continue;
            Vector3_ABF position{0.0f, 0.0f, 0.0f}, orientation{0.0f, 0.0f, 0.0f};
            auto* added = static_cast<Object_ABF*>(leaf::Create_Object_ZI(strategic, required, object->Owner, &position, &orientation, 0, 0));
            if (added) {
                Append_Marker_ABF(&source, added);
                Append_Marker_ABF(&temporary, added);
            }
        }
        positions->ActiveCount = 0;
        for (std::int32_t i = 0; i < markers->ActiveCount; ++i) {
            auto* marker = markers->Vector[i];
            if (!marker) continue;
            if (Mode_Kind_ABF(registry->Mode) == 2) {
                if (Marker_Name_ABF(marker, "ORBITAL SPECIAL STRUCTURE POSITION")) Append_Marker_ABF(&orbital, marker);
                else {
                    if (marker->Type->Compatible_Types.ActiveCount <= 0) continue;
                    Append_Marker_ABF(&compatible, marker);
                }
            } else {
                if (Mode_Kind_ABF(registry->Mode) != 1) continue;
                if (Marker_Name_ABF(marker, "OUT BASE SPECIAL STRUCTURE POSITION")) Append_Marker_ABF(&outside, marker);
                else if (Marker_Name_ABF(marker, "IN BASE SPECIAL STRUCTURE POSITION")) Append_Marker_ABF(&inside, marker);
                else {
                    if (marker->Type->Compatible_Types.ActiveCount <= 0) continue;
                    Append_Marker_ABF(&compatible, marker);
                }
            }
            Append_Marker_ABF(positions, marker);
        }
        if (positions->ActiveCount > 0) {
            std::int32_t orbital_cursor = 0, inside_cursor = 0, outside_cursor = 0;
            std::int32_t inside_used = 0, outside_used = 0;
            auto* inside_flags = static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c9c, static_cast<std::int64_t>(inside.ActiveCount)));
            auto* outside_flags = static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c9c, static_cast<std::int64_t>(outside.ActiveCount)));
            auto* orbital_flags = static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c9c, static_cast<std::int64_t>(orbital.ActiveCount)));
            auto* compatible_flags = static_cast<std::uint8_t*>(reimpl::call<void*>(0x140769c9c, static_cast<std::int64_t>(compatible.ActiveCount)));
            foundation::Fill_Bytes( inside_flags, 0, static_cast<std::int64_t>(inside.ActiveCount));
            foundation::Fill_Bytes( outside_flags, 0, static_cast<std::int64_t>(outside.ActiveCount));
            foundation::Fill_Bytes( orbital_flags, 0, static_cast<std::int64_t>(orbital.ActiveCount));
            foundation::Fill_Bytes( compatible_flags, 0, static_cast<std::int64_t>(compatible.ActiveCount));
            DynamicVectorClass<Object_ABF*> deferred;
            Initialize_Markers_ABF(&deferred);
            leaf::Sort_Object_Set_WV(registry, &inside);
            for (std::int32_t i = 0; i < source.ActiveCount; ++i) {
                auto* object = source.Vector[i];
                if (!object || !object->Type || !Structure_For_Mode_ABF(registry, object)) continue;
                auto* type = object->Type->Tactical_Type;
                if (!type) continue;
                const std::int32_t count = compatible.ActiveCount;
                for (std::int32_t j = 0; j < count; ++j) {
                    auto* marker = compatible.Vector[j];
                    if (marker && leaf::Pair_List_Contains_Key(&marker->Type->Compatible_Types, type) && compatible_flags[j] != 1) {
                        const auto id = object->Id;
                        void* created = leaf::Create_Object_ZI(registry, type, object->Owner, &marker->Position, &marker->Orientation, 1, 0);
                        if (created) {
                            Set_Persistent_Id_ABF(created, id);
                            compatible_flags[j] = 1;
                        }
                    }
                }
            }
            for (std::int32_t pass = 1; pass >= 0; --pass) {
                for (std::int32_t i = 0; i < source.ActiveCount; ++i) {
                    auto* object = source.Vector[i];
                    if (!object || !object->Type) continue;
                    auto* type = object->Type;
                    if (Structure_For_Mode_ABF(registry, object)) {
                        if (type->Tactical_Type) continue;
                        std::int32_t compatible_cursor = 0;
                        std::int32_t* cursor = nullptr;
                        DynamicVectorClass<Object_ABF*>* selected = nullptr;
                        std::uint8_t* flags = nullptr;
                        for (; compatible_cursor < compatible.ActiveCount; ++compatible_cursor) {
                            auto* marker = compatible.Vector[compatible_cursor];
                            if (marker && leaf::Pair_List_Contains_Key(&marker->Type->Compatible_Types, object->Type)) {
                                cursor = &compatible_cursor; selected = &compatible; flags = compatible_flags;
                                break;
                            }
                        }
                        if (!cursor) {
                            game_stl::String placement;
                            placement.Pointer = nullptr; placement.Size = 0; placement.Capacity = 0;
                            const auto length = type->Placement.Size;
                            const auto* text = type->Placement.c_str();
                            if (length < 16) {
                                std::memcpy(placement.Buffer, text, 16);
                                placement.Capacity = 15;
                            } else {
                                auto capacity = length | 15;
                                if (capacity > 0x7fffffffffffffffull) capacity = 0x7fffffffffffffffull;
                                placement.Pointer = static_cast<char*>(leaf::Allocate_Bytes_IY(&placement, capacity + 1));
                                foundation::Move_Bytes( placement.Pointer, text, length + 1);
                                placement.Capacity = capacity;
                            }
                            placement.Size = length;
                            auto compare = [&](const char* name) {
                                return foundation::Compare_Case_Insensitive(placement.c_str(), name) == 0;
                            };
                            if (compare("ORBITAL")) { cursor = &orbital_cursor; selected = &orbital; flags = orbital_flags; }
                            else if (compare("IN_BASE")) {
                                if (inside_used < inside.ActiveCount) { cursor = &inside_cursor; selected = &inside; flags = inside_flags; }
                                else { cursor = &outside_cursor; selected = &outside; flags = outside_flags; }
                            } else if (compare("OUT_BASE")) {
                                if (outside_used < outside.ActiveCount) { cursor = &outside_cursor; selected = &outside; flags = outside_flags; }
                                else { cursor = &inside_cursor; selected = &inside; flags = inside_flags; }
                            }
                            if (placement.Capacity >= 16) game_stl::Deallocate_Bytes(placement.Pointer, placement.Capacity + 1);
                        }
                        if (!cursor || *cursor < 0 || *cursor >= positions->ActiveCount) continue;
                        const std::int32_t assigned_id = object->Placement_Object_Id;
                        if ((pass == 0 && assigned_id != -1) || (pass != 0 && assigned_id == -1)) continue;
                        std::int32_t index = 0;
                        bool assigned = false;
                        if (pass != 0) {
                            for (std::int32_t j = 0; j < inside.ActiveCount; ++j) {
                                if (static_cast<std::int32_t>(inside.Vector[j]->Id) == assigned_id) {
                                    selected = &inside; cursor = &inside_cursor; flags = inside_flags; index = j; assigned = true; break;
                                }
                            }
                            if (!assigned) for (std::int32_t j = 0; j < outside.ActiveCount; ++j) {
                                if (static_cast<std::int32_t>(outside.Vector[j]->Id) == assigned_id) {
                                    selected = &outside; cursor = &outside_cursor; flags = outside_flags; index = j; assigned = true; break;
                                }
                            }
                        }
                        if (!assigned) {
                            const auto count = selected->ActiveCount;
                            do {
                                index = *cursor;
                                *cursor = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1);
                                if (*cursor >= count) break;
                            } while (flags[index] == 1 || index == -1);
                            inside_used = inside_cursor;
                            outside_used = outside_cursor;
                        }
                        if (index < 0 || index >= selected->ActiveCount) { Append_Marker_ABF(&deferred, object); continue; }
                        auto* marker = selected->Vector[index];
                        object->Placement_Index = static_cast<std::uint8_t>(index);
                        object->Placement_Object_Id = static_cast<std::int32_t>(marker->Id);
                        flags[index] = 1;
                        const auto id = Persistent_Id_ABF(object, &temporary);
                        Set_Persistent_Id_ABF(leaf::Create_Object_ZI(registry, type, battle->Defender, &marker->Position, &marker->Orientation, 1, 0), id);
                    } else if (pass == 0 && Mode_Kind_ABF(registry->Mode) == 2 && type->Stacked) {
                        auto* owner = static_cast<Object_ABF*>(leaf::Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
                        if (!owner || owner->Owner == -1) continue;
                        const auto player = owner->Owner;
                        Vector3_ABF origin{0.0f, 0.0f, 0.0f};
                        auto* matches = static_cast<DynamicVectorClass<Object_ABF*>*>(leaf::Filter_Objects_KX(registry, 99, -1, -1, &origin.X, 0.0f, 0x7fffffff, -1));
                        Vector3_ABF position{0.0f, 0.0f, 0.0f}, orientation{0.0f, 0.0f, 0.0f};
                        if (matches && matches->ActiveCount > 0 && matches->Vector[0]) {
                            position = matches->Vector[0]->Position;
                            orientation = matches->Vector[0]->Orientation;
                        }
                        auto* created = leaf::Create_Object_ZI(registry, type, player, &position, &orientation, 1, 0);
                        if (created && type->Stack_Index >= 0) leaf::Register_Stacked_Object_ZJ(registry->Mode, created);
                    }
                }
            }
            const auto deferred_count = deferred.ActiveCount;
            for (std::int32_t i = 0; i < deferred_count; ++i) {
                auto* object = deferred.Vector[i];
                if (!object) continue;
                Vector3_ABF position{0.0f, 0.0f, 0.0f}, orientation{0.0f, 0.0f, 0.0f};
                Object_ABF* marker;
                if (inside_used >= 0 && inside_used < inside.ActiveCount) {
                    inside_flags[inside_used] = 1;
                    position = inside.Vector[inside_used]->Position;
                    marker = inside.Vector[inside_used++];
                } else if (outside_used >= 0 && outside_used < outside.ActiveCount) {
                    outside_flags[outside_used] = 1;
                    position = outside.Vector[outside_used]->Position;
                    marker = outside.Vector[outside_used++];
                } else continue;
                orientation = marker->Orientation;
                const auto id = Persistent_Id_ABF(object, &temporary);
                object->Placement_Index = 0xff;
                Set_Persistent_Id_ABF(leaf::Create_Object_ZI(registry, object->Type, object->Owner, &position, &orientation, 1, 0), id);
            }
            game_stl::Game_Delete(inside_flags, 0);
            game_stl::Game_Delete(outside_flags, 0);
            game_stl::Game_Delete(orbital_flags, 0);
            // The original never frees compatible_flags.
            Free_Markers_ABF(&deferred);
        }
        const auto temporary_count = temporary.ActiveCount;
        for (std::int32_t i = 0; i < temporary_count; ++i) leaf::Destroy_Object_ZI(temporary.Vector[i], 1);
        Free_Markers_ABF(&temporary);
    }
    leaf::Process_Deferred_Spawns_ZT(registry, planet);
    engine::modes::Install_Vector_Table(&source,engine::modes::Vector_Kind::Object_Pointers);
    Free_Markers_ABF(&source);
    Free_Markers_ABF(&compatible);
    Free_Markers_ABF(&orbital);
    Free_Markers_ABF(&outside);
    Free_Markers_ABF(&inside);
}
struct Force_Node_ABF {
    std::uint8_t Pad0[0x18];
    DynamicVectorClass<std::uint32_t> Ids;
};
static_assert(offsetof(Force_Node_ABF, Ids) == 0x18);
struct Force_Insert_Result_ABF {
    Force_Node_ABF* Node;
    std::uint8_t Inserted;
};
static_assert(sizeof(Force_Insert_Result_ABF) == 0x10);
static_assert(offsetof(Force_Insert_Result_ABF, Node) == 0);
static_assert(offsetof(Force_Insert_Result_ABF, Inserted) == 8);
Force_Node_ABF* Forces_For_Player_ABF(void* forces, std::int32_t player) {
    Force_Insert_Result_ABF result;
    return static_cast<Force_Insert_Result_ABF*>(leaf::Insert_Persistent_Units_QP(forces, &result, &player))->Node;
}
void Add_Spawn_Types_ABF(Registry_ABF* strategic, Force_Node_ABF* forces, Battle_ABF* battle, bool defender) {
    const std::int32_t original_count = forces->Ids.ActiveCount;
    for (std::int32_t i = 0; i < original_count; ++i) {
        auto* object = static_cast<Object_ABF*>(collision::Find_Object_By_Id(strategic, forces->Ids.Vector[i]));
        if (!object || !object->Type) continue;
        auto* type = object->Type;
        // The inner bound and the type array are re-read after every creation.
        for (std::int32_t j = 0; j < type->Spawn_Types.ActiveCount; ++j) {
            auto* spawn_type = type->Spawn_Types.Vector[j].Type;
            if (!spawn_type) continue;
            Vector3_ABF position{0.0f, 0.0f, 0.0f}, orientation{0.0f, 0.0f, 0.0f};
            auto* created = static_cast<Object_ABF*>(leaf::Create_Object_ZI(strategic, spawn_type, defender ? battle->Defender : battle->Attacker, &position, &orientation, 1, 0));
            if (!created) continue;
            const auto id = created->Id;
            created->Added_Spawn = 1;
            const auto capacity = forces->Ids.VectorMax;
            if (forces->Ids.ActiveCount >= capacity) {
                const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
                foundation::set_dword_vector_capacity(&forces->Ids, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
            }
            forces->Ids.Vector[forces->Ids.ActiveCount] = id;
            ++forces->Ids.ActiveCount;
        }
    }
}
std::int32_t Player_Count_ABF() {
    return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() -
                                                            *::players::Primary_Field<std::uintptr_t>())) >> 3);
}
}

namespace leaf {
// Original name unknown. Populate the tactical registry from strategic forces.
void Populate_Tactical_Forces_ABF(void* object) {
    auto* registry = static_cast<Registry_ABF*>(object);
    Vector3_ABF zero{0.0f, 0.0f, 0.0f};
    void* forces = Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(), registry->Mode);
    gameobject::Batch_Operation_Flag() = 1;
    registry->Entry_Marker = nullptr;
    if (!forces) {
        gameobject::Batch_Operation_Flag() = 0;
        return;
    }
    auto* strategic = Strategic_Mode_ABF(registry->Mode);
    Registry_ABF* strategic_registry = strategic ? strategic->Registry : nullptr;
    Battle_ABF* battle = nullptr;
    if (strategic_registry) {
        if (Mode_Kind_ABF(registry->Mode) == 2) {
            if (strategic_registry->Space_Battle_Count > 0) battle = strategic_registry->Space_Battles;
        } else if (strategic_registry->Land_Battle_Count > 0) {
            battle = strategic_registry->Land_Battles;
        }
    }
    Object_ABF* planet = nullptr;
    if (battle) {
        auto* mode = Strategic_Mode_ABF(registry->Mode);
        if (mode) planet = static_cast<Object_ABF*>(collision::Find_Object_By_Id(mode->Registry, battle->Planet_Id));
    }
    registry->Markers.ActiveCount = 0;
    for (auto* link = registry->Objects.Next; link != &registry->Objects; link = link->Next) {
        auto* marker = link->Object_Member ? reinterpret_cast<Object_ABF*>(static_cast<std::uint8_t*>(link->Object_Member) - 0x18) : nullptr;
        if (marker->Owner != -1 && marker->Marker_Kind != -1) {
            Append_Marker_ABF(&registry->Markers, marker);
            if (registry->Markers.ActiveCount >= 0x7fffffff) break;
        }
    }
    DynamicVectorClass<Object_ABF*> markers;
    engine::modes::Install_Vector_Table(&markers,engine::modes::Vector_Kind::Object_Pointers);
    markers.Vector = nullptr;
    markers.ActiveCount = 0;
    markers.VectorMax = 0;
    markers.IsAllocated = 0;
    if (&registry->Markers) Assign_Pointer_Vector_BP(&markers, &registry->Markers);
    DynamicVectorClass<Object_ABF*> positions;
    engine::modes::Install_Vector_Table(&positions,engine::modes::Vector_Kind::Object_Pointers);
    positions.Vector = nullptr;
    positions.VectorMax = 0;
    positions.IsAllocated = -1;
    Object_ABF* defending_position = nullptr;
    if (Mode_Kind_ABF(registry->Mode) == 2) {
        positions.ActiveCount = 0;
        for (std::int32_t i = 0, count = markers.ActiveCount; i < count; ++i) {
            auto* marker = markers.Vector[i];
            if (Marker_Name_ABF(marker, "SPACE STATION POSITION")) {
                Append_Marker_ABF(&positions, marker);
                defending_position = marker;
            }
        }
        if (positions.ActiveCount != 0) {
            const auto index = positions.ActiveCount > 1 ? foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(), 0, positions.ActiveCount - 1) : 0;
            Vector3_ABF position = positions.Vector[index]->Position;
            Vector3_ABF orientation = positions.Vector[index]->Orientation;
            auto* defender = battle ? Player_At_ABF(battle->Defender) : nullptr;
            if (defender && planet) {
                auto* data = planet->Planet;
                if (data && data->Space_Level != 0) {
                    if (Current_Pointer(::players::Primary_Field<void>()) == defender) registry->Entry_Marker = positions.Vector[index];
                    auto* type = static_cast<Type_ABF*>(Find_Building_Type_CI(foundation::Type_Directory_Field<void,0x0>(), data->Space_Level, defender->Faction, 0x5c));
                    if (type) {
                        void* station = Create_Object_ZI(registry, type, defender->Id, &position, &orientation, 1, 0);
                        if (type->Stacked) Register_Stacked_Object_ZJ(registry->Mode, station);
                    }
                }
            }
        }
    }
    if (planet) Restore_Planet_Structures_ABF(registry, strategic_registry, planet->Planet, battle, &markers, &positions);
    // 0x1402a43d3: both missing-player-type passes precede planet bonuses.
    if (battle) {
        if (auto* attacker = Player_At_ABF(battle->Attacker)) Spawn_Missing_Player_Types_ZX(registry, attacker);
        if (auto* defender = Player_At_ABF(battle->Defender)) Spawn_Missing_Player_Types_ZX(registry, defender);
    }
    if (planet && registry->Mode && (Mode_Kind_ABF(registry->Mode) == 2 || Mode_Kind_ABF(registry->Mode) == 1)) {
        const auto planet_id = static_cast<std::int32_t>(planet->Id);
        for (std::int32_t player_index = 0; player_index < Player_Count_ABF(); ++player_index) {
            auto* player = Player_At_ABF(player_index);
            if (!player) continue;
            const auto count = static_cast<std::int32_t>(reimpl::original<std::uint32_t (*)(void*, std::int32_t)>(0x140281620)(player, planet_id));
            for (std::int32_t i = 0; i < count; ++i) {
                auto* type = reinterpret_cast<Type_ABF*>(reimpl::original<std::uint64_t (*)(void*, std::int32_t, std::int32_t)>(0x140281760)(player, planet_id, i));
                if (!type || !List_Contains_Pointer(type, player->Faction)) continue;
                auto* flags = reinterpret_cast<leaf_c::BitTableOwner*>(type);
                if (!leaf_c::Bit_Test_Table(flags, 0x65, -1) && !leaf_c::Bit_Test_Table(flags, 0x65, Mode_Kind_ABF(registry->Mode))) continue;
                Vector3_ABF position{0.0f, 0.0f, 0.0f}, orientation{0.0f, 0.0f, 0.0f};
                Create_Object_ZI(registry, type, player->Id, &position, &orientation, 0, 0);
            }
        }
    }
    // 0x1402a459d: restore defending forces at their map markers.
    positions.ActiveCount = 0;
    for (std::int32_t i = 0, count = markers.ActiveCount; i < count; ++i) {
        auto* marker = markers.Vector[i];
        if (Marker_Name_ABF(marker, "DEFENDING FORCES POSITION")) {
            Append_Marker_ABF(&positions, marker);
            defending_position = marker;
        }
    }
    if (positions.ActiveCount > 0) {
        auto* player = Player_At_ABF(battle->Defender);
        registry->Mode->Player_Orientations[player->Index] = positions.Vector[0]->Orientation;
        auto* defender = Forces_For_Player_ABF(forces, battle->Defender);
        if (Current_Pointer_Field_4C(::players::Primary_Field<void>()) == battle->Defender) registry->Entry_Marker = positions.Vector[0];
        if (Mode_Kind_ABF(registry->Mode) == 2) Add_Spawn_Types_ABF(strategic_registry, defender, battle, true);
        const auto exclude_special = static_cast<std::uint8_t>(Mode_Kind_ABF(registry->Mode) != 2);
        Restore_Tactical_Units_AAX(registry, &defender->Ids, &positions, &zero.X, &zero.X, exclude_special, nullptr, nullptr, nullptr, 0);
    }
    // 0x1402a48c6: choose the attacker entry position.
    positions.ActiveCount = 0;
    for (std::int32_t i = 0, count = markers.ActiveCount; i < count; ++i) {
        auto* marker = markers.Vector[i];
        if (Marker_Name_ABF(marker, "ATTACKER ENTRY POSITION")) Append_Marker_ABF(&positions, marker);
    }
    if (positions.ActiveCount > 0) {
        auto* attacker = Forces_For_Player_ABF(forces, battle->Attacker);
        if (attacker->Ids.ActiveCount != 0) {
            Vector3_ABF origin{0.0f, 0.0f, 0.0f};
            auto* matches = static_cast<DynamicVectorClass<Object_ABF*>*>(Filter_Objects_KX(registry, 0x5f, -1, battle->Attacker, &origin.X, 0.0f, 0x7fffffff, -1));
            Object_ABF* exclusion = nullptr;
            for (std::int32_t i = 0; i < matches->ActiveCount; ++i) {
                auto* candidate = matches->Vector[i];
                // UCOMISS/JP treats NaN as a nonzero radius.
                if (candidate->Type->Entry_Exclusion_Radius != 0.0f) { exclusion = candidate; break; }
            }
            std::int32_t selected = -1;
            if (exclusion) {
                double best = 0.0;
                const Vector3_ABF point = exclusion->Position;
                for (std::int32_t i = 0; i < positions.ActiveCount; ++i) {
                    Vector3_ABF copy = point;
                    const double distance = gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(positions.Vector[i]), &copy.X);
                    if (distance > best) { best = distance; selected = i; }
                }
            } else {
                for (std::int32_t i = 0, count = markers.ActiveCount; i < count; ++i) {
                    auto* marker = markers.Vector[i];
                    if (!Marker_Name_ABF(marker, "DEFENDING FORCES POSITION")) continue;
                    double best = (0x1.bc16d6p+59); // 9.999999843067494e17
                    for (std::int32_t j = 0; j < positions.ActiveCount; ++j) {
                        Vector3_ABF point = marker->Position;
                        const double distance = gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(positions.Vector[j]), &point.X);
                        if (distance < best) { best = distance; selected = j; }
                    }
                    break;
                }
            }
            if (selected != -1) {
                auto* marker = positions.Vector[selected];
                positions.ActiveCount = 0;
                Append_Marker_ABF(&positions, marker);
            }
            if (positions.ActiveCount != 0) {
                std::int32_t player_id = battle->Attacker;
                if (Current_Pointer_Field_4C(::players::Primary_Field<void>()) == player_id) {
                    registry->Entry_Marker = positions.Vector[0];
                    player_id = battle->Attacker;
                }
                auto* player = Player_At_ABF(player_id);
                registry->Mode->Player_Orientations[player->Index] = positions.Vector[0]->Orientation;
                if (Mode_Kind_ABF(registry->Mode) == 2) Add_Spawn_Types_ABF(strategic_registry, attacker, battle, false);
                Vector3_ABF destination{0.0f, 0.0f, 0.0f};
                if (defending_position) destination = defending_position->Position;
                const auto kind = Mode_Kind_ABF(registry->Mode);
                Restore_Tactical_Units_AAX(registry, &attacker->Ids, &positions, &zero.X, &zero.X, 1,
                                           kind == 2 ? &destination.X : nullptr, &registry->Primary_Id, &registry->Primary_Position.X, 0);
            }
        }
    }
    engine::modes::Install_Vector_Table(&positions,engine::modes::Vector_Kind::Object_Pointers);
    if (positions.Vector) {
        Free_Markers_ABF(&positions);
        positions.VectorMax = 0;
        positions.Vector = nullptr;
        positions.ActiveCount = 0;
    }
    Free_Markers_ABF(&markers);
    gameobject::Batch_Operation_Flag() = 0;
}
REIMPL_REPLACE(0x1402a1eb0, leaf::Populate_Tactical_Forces_ABF);
}
