#include "game/behaviors/planetary_update.hpp"
#include "game/behaviors/planetary_runtime.hpp"
#include "game/behaviors/simple_j/planetary_behavior.hpp"

#include "game/collision/collision_common.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"

namespace {

// The owner's planet data at owner+0xb8 (null when the owner has none).
std::uint8_t* planet_data(GameObjectClass* object) {
    return *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xb8);
}

// Calls virtual slot `index` of `object`'s vtable with the object as its only
// argument. Used for objects whose classes are not recovered.
void call_virtual_no_args(void* object, std::size_t index) {
    auto** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[index])(object);
}

}  // namespace

PlanetaryBehaviorClass::PlanetaryBehaviorClass() {
    behaviors::Install_Planetary_Dispatch(this);
}

// Body of the original (0x1403f3340), in the original's order. The base
// destructor runs last, as it does there.
PlanetaryBehaviorClass::~PlanetaryBehaviorClass() {
    behaviors::Install_Planetary_Dispatch(this);
    if (Owner == nullptr) {
        return;
    }
    if (planet_data(Owner) != nullptr) {
        leaf::Remove_All_Contained_AAJ(planet_data(Owner), Owner);
        leaf::Process_Pending_Objects_BU(planet_data(Owner), Owner);

        // Vector of 0x18-byte records at planet+0x320..0x328: clear the first
        // qword of each non-null record, then truncate the end to the begin.
        std::uint8_t* planet = planet_data(Owner);
        std::uint8_t* begin = *reinterpret_cast<std::uint8_t**>(planet + 0x320);
        std::uint8_t* end = *reinterpret_cast<std::uint8_t**>(planet + 0x328);
        if (begin != end) {
            std::ptrdiff_t count = (end - begin) / 0x18;
            for (std::ptrdiff_t i = 0; i < count; ++i) {
                auto** first = reinterpret_cast<void**>(begin + i * 0x18);
                if (*first != nullptr) {
                    *first = nullptr;
                }
            }
            *reinterpret_cast<std::uint8_t**>(planet + 0x328) = begin;
        }

        // Vector of 0x10-byte entries at planet+0x338..0x340. Each entry holds
        // an object P whose +0x8 and +0x10 pointers are objects with virtual
        // functions; P itself is freed through 0x140046f10 with flag 1.
        planet = planet_data(Owner);
        std::uint8_t* entries_begin = *reinterpret_cast<std::uint8_t**>(planet + 0x338);
        auto** entries_end = reinterpret_cast<std::uint8_t**>(planet + 0x340);
        if (entries_begin != *entries_end) {
            // The end is re-read every iteration: the virtual calls below may
            // change the vector.
            for (std::uint8_t* entry = entries_begin; entry != *entries_end; entry += 0x10) {
                auto** slot = reinterpret_cast<void**>(entry);
                void* p = *slot;
                if (p == nullptr) {
                    continue;
                }
                auto* p_bytes = static_cast<std::uint8_t*>(p);
                // The original tests P+0x10 first, then calls slot 6 on P+0x8.
                if (*reinterpret_cast<void**>(p_bytes + 0x10) != nullptr) {
                    void* x = *reinterpret_cast<void**>(p_bytes + 0x8);
                    if (x != nullptr) {
                        call_virtual_no_args(x, 6);
                    }
                }
                // P+0x10 is read again after that call, as in the original.
                void* y = *reinterpret_cast<void**>(p_bytes + 0x10);
                if (y != nullptr) {
                    call_virtual_no_args(y, 1);
                    *reinterpret_cast<void**>(p_bytes + 0x10) = nullptr;
                }
                *reinterpret_cast<void**>(p_bytes + 0x8) = nullptr;
                if (*slot != nullptr) {
                    leaf::Delete_Line_Holder_PG(*slot, std::int32_t{1});
                }
                *slot = nullptr;
            }
            *reinterpret_cast<std::uint8_t**>(planet + 0x340) =
                *reinterpret_cast<std::uint8_t**>(planet + 0x338);
        }
    }

    // Unregisters this behavior's listener (this+0x18) from the object
    // returned by 0x140058570 (0x140220eb0 is not recovered). Owner is
    // non-null on this path; the original passes Owner+0x38.
    std::uint8_t* owner_plus_38 = reinterpret_cast<std::uint8_t*>(Owner) + 0x38;
    void* manager = statics::Signal_Generator();
    leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, owner_plus_38,
                       reinterpret_cast<void*>(reinterpret_cast<std::uint8_t*>(this) + 0x18),
                       std::int32_t{0xe});
}
REIMPL_DELETING_DESTRUCTOR(0x1403f37f0, PlanetaryBehaviorClass);

void* PlanetaryBehaviorClass::Get_Behavior_Interface(std::int32_t id) {
    return id == kBehaviorType ? this : nullptr;
}
REIMPL_METHOD(0x1403f9470, PlanetaryBehaviorClass, Get_Behavior_Interface);

std::uint32_t PlanetaryBehaviorClass::Update(GameObjectClass* object, std::int32_t frame) {
    // Not recovered yet (large body with many callees); forwards to the original. Not registered.
    return static_cast<std::uint32_t>(leaf::Update_Planetary_Behavior_ABM(this, object, frame));
}

void PlanetaryBehaviorClass::Initialize_Object(GameObjectClass* object) {
    if (object == nullptr) {
        return;
    }
    leaf::Ensure_Planetary_Data_QK(object);
    // The planet data is read again after the call, as in the original.
    *reinterpret_cast<void**>(planet_data(object) + 0x1d0) = this;
}
REIMPL_METHOD(0x1403f7450, PlanetaryBehaviorClass, Initialize_Object);

const char* PlanetaryBehaviorClass::Get_Name() {
    return "PlanetaryBehaviorClass";
}
REIMPL_METHOD(0x1403f8a90, PlanetaryBehaviorClass, Get_Name);

// Byte-offset access to the planet data and the entries it holds; their
// types are not recovered yet.
template <class T>
T& planet_field(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

// 0x1403ffb90 (helper of Attach_To_Object). `self` is the behavior; the
// original never reads it itself, it only passes the register on to
// 0x1403f8820. When a planet is found it stores the planet at data+0x1a0 and
// sets the flag at data+0x1c8. The original's CFG guard call on the string at
// planet+0x118 (0x14001fa90) is a plain return and is not repeated.
void attach_planet_helper(void* self, GameObjectClass* object, std::uint8_t* data) {
    std::uint8_t* planet = static_cast<std::uint8_t*>(leaf::Find_Object_Owner_Target(self, object));
    if (planet == nullptr) return;
    planet_field<std::uint8_t*>(data, 0x1a0) = planet;
    std::uint8_t* related = static_cast<std::uint8_t*>(leaf::Select_Field_By_Current(planet, char{0}));
    leaf::Set_Planet_Label_Color_LX(object, reinterpret_cast<std::uintptr_t>(related), reinterpret_cast<const std::uint32_t*>(planet + 0xb8));
    planet_field<bool>(data, 0x1c8) = true;
}
REIMPL_REPLACE(0x1403ffb90, attach_planet_helper);

// One side of an entry of 0x1403ffc20: the owner lookup for `object`, keyed by
// the object's id at +0x58 when 0x14050bf10 returns 1, else by its planet's id
// at planet+0x9c (-1 means none). Null when the object has no planet data.
void* planet_lookup(GameObjectClass* object) {
    std::uint8_t* planet = planet_field<std::uint8_t*>(object, 0xb8);
    if (planet == nullptr) return nullptr;
    if (static_cast<char>(leaf::Is_Visible_To_Player_RN(object, std::int32_t{-1})) == 1) {
        return collision::Find_Owner_By_Index(collision::Owner_Manager(),
                                              planet_field<std::int32_t>(object, 0x58));
    }
    const std::int32_t id = planet_field<std::int32_t>(planet, 0x9c);
    if (id == -1) return nullptr;
    return collision::Find_Owner_By_Index(collision::Owner_Manager(), id);
}

// 0x1403ffc20. For each 0x10-byte entry of the planet (array at +0x40, count
// at +0x48): combines the lookups for the planet's object and the entry's
// object with 0x1405c28e0, then stores the result with 0x1405c32a0 into the
// entry's second pointer. When `recurse` is set, each child in the +0x58
// array (0x20-byte entries, count at +0x60, child pointer at +0x18) is
// processed with recurse false.
void propagate_planet_state(void* self, GameObjectClass* object, bool recurse) {
    std::uint8_t* data = planet_field<std::uint8_t*>(object, 0xb8);
    for (std::int32_t i = 0; i < planet_field<std::int32_t>(data, 0x48); ++i) {
        std::uint8_t* entry = planet_field<std::uint8_t*>(data, 0x40) +
                              static_cast<std::ptrdiff_t>(i) * 0x10;
        auto* other = planet_field<GameObjectClass*>(entry, 0x0);
        std::uint8_t* target = planet_field<std::uint8_t*>(entry, 0x8);
        void* lhs = planet_lookup(object);
        void* rhs = planet_lookup(other);
        const std::uint32_t value = static_cast<std::uint32_t>(leaf::Classify_Players_KT(lhs, rhs));
        leaf::Refresh_Effect_Index_CD(target, value);
        if (recurse) {
            for (std::int32_t j = 0; j < planet_field<std::int32_t>(data, 0x60); ++j) {
                auto* child = planet_field<GameObjectClass*>(
                    planet_field<std::uint8_t*>(data, 0x58) + static_cast<std::ptrdiff_t>(j) * 0x20,
                    0x18);
                propagate_planet_state(self, child, false);
            }
        }
    }
}
REIMPL_REPLACE(0x1403ffc20, propagate_planet_state);

void PlanetaryBehaviorClass::Attach_To_Object(GameObjectClass* object) {
    BehaviorClass::Attach_To_Object(object);
    attach_planet_helper(this, object, planet_data(object));
    propagate_planet_state(this, object, true);
    // Owner is read after the base attach; a null owner passes a null pointer.
    std::uint8_t* owner_plus_38 = nullptr;
    if (Owner != nullptr) {
        owner_plus_38 = reinterpret_cast<std::uint8_t*>(Owner) + 0x38;
    }
    void* manager = statics::Signal_Generator();
    leaf::Attach_Signal_If_Present_QP(manager, owner_plus_38,
                       reinterpret_cast<void*>(reinterpret_cast<std::uint8_t*>(this) + 0x18),
                       std::int32_t{0xe});
}
REIMPL_METHOD(0x1403fa0f0, PlanetaryBehaviorClass, Attach_To_Object);

// 0x1403fd9e0 (called by On_Signal_40 and by other planet signal handlers).
// Acts only when the sender's byte at +0x336 is -1 and the sender is in the
// owner planet's list at planet+0xf0 (0x1400474a0 is that membership test).
// Then the signal generator gets 0x10 for the sender with this behavior's
// listener at +0x18, and 0x1403a04d0 runs with the owner and the sender. The
// original's stack local holding the sender is not repeated.
void PlanetaryBehaviorClass::Detach_Listed_Sender(void* sender) {
    if (planet_field<std::int8_t>(sender, 0x336) != -1) {
        return;
    }
    std::uint8_t* planet = planet_field<std::uint8_t*>(Owner, 0xb8);
    void* item = sender;
    if (!static_cast<bool>(leaf::Remove_First_Vector_Pointer_BV(planet + 0xf0, &item))) {
        return;
    }
    void* manager = statics::Signal_Generator();
    leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, static_cast<std::uint8_t*>(sender) + 0x38,
                       reinterpret_cast<void*>(reinterpret_cast<std::uint8_t*>(this) + 0x18),
                       std::int32_t{0x10});
    leaf::Forward_To_Child_100_Plus8(Owner, sender);
}
REIMPL_METHOD(0x1403fd9e0, PlanetaryBehaviorClass, Detach_Listed_Sender);

// 0x1403f7950 (signal handler, slot 16). `owner` is the planet's object and
// `sender` the object that signalled. Both planet lists (+0xc8 with count
// +0xd0, and +0xe0 with count +0xe8) are searched for the sender; on a match at
// a valid index (never -1 here, as in the original), the sender's interface
// 4 (or 5 for the second list) is passed to 0x1404358c0 (or 0x1404f4690). Then
// 0x1403fd9e0 runs and the sender's bytes at +0x391 and +0x392 select
// 0x1404bb420 and 0x1404bb470 with index -1. The sender is cleared from the
// planet's +0x300 slot and from the 0x18-byte records of the list at +0x320.
void PlanetaryBehaviorClass::On_Signal_40(GameObjectClass* owner, void* sender) {
    std::uint8_t* planet = planet_field<std::uint8_t*>(owner, 0xb8);
    {
        void** items = planet_field<void**>(planet, 0xc8);
        if (items != nullptr && planet_field<std::int32_t>(planet, 0xd0) > 0) {
            std::int64_t k = 0;
            std::int32_t index = 0;
            do {
                if (items[k] == sender) {
                    if (index != -1) {
                        void* iface = reinterpret_cast<IRootClass*>(sender)->Get_Interface(4);
                        if (iface != nullptr) leaf::Detach_Fleet_At_Planet_ZE(iface, sender, owner);
                    }
                    break;
                }
                ++k;
                ++index;
            } while (k < static_cast<std::int64_t>(planet_field<std::int32_t>(planet, 0xd0)));
        }
    }
    {
        void** items = planet_field<void**>(planet, 0xe0);
        if (items != nullptr && planet_field<std::int32_t>(planet, 0xe8) > 0) {
            std::int64_t k = 0;
            std::int32_t index = 0;
            do {
                if (items[k] == sender) {
                    if (index != -1) {
                        void* iface = reinterpret_cast<IRootClass*>(sender)->Get_Interface(5);
                        if (iface != nullptr) leaf::Detach_Unit_Effect_WL(iface, sender, owner);
                    }
                    break;
                }
                ++k;
                ++index;
            } while (k < static_cast<std::int64_t>(planet_field<std::int32_t>(planet, 0xe8)));
        }
    }
    Detach_Listed_Sender(sender);
    if (planet_field<std::int8_t>(sender, 0x391) != -1) {
        leaf::Set_Sub_150_Object_Value(planet, sender, owner, std::int32_t{-1});
    }
    if (planet_field<std::int8_t>(sender, 0x392) != -1) {
        leaf::Set_Sub_168_Object_Value(planet, sender, owner, std::int32_t{-1});
    }
    if (planet_field<void*>(planet, 0x300) == sender) {
        planet_field<void*>(planet, 0x300) = nullptr;
    }
    // Records of 0x18 bytes at +0x320 (begin) and +0x328 (end). The count is a
    // signed division of the byte difference, and the loop bound is unsigned.
    if ((planet_field<std::int64_t>(planet, 0x328) - planet_field<std::int64_t>(planet, 0x320)) / 0x18 != 0) {
        std::uint64_t index = 0;
        do {
            std::uint8_t* begin = planet_field<std::uint8_t*>(planet, 0x320);
            if (planet_field<void*>(begin + index * 0x18, 0) == sender) {
                planet_field<void*>(begin + index * 0x18, 0) = nullptr;
            }
            ++index;
        } while (index < static_cast<std::uint64_t>(
                             (planet_field<std::int64_t>(planet, 0x328) -
                              planet_field<std::int64_t>(planet, 0x320)) / 0x18));
    }
}
REIMPL_METHOD(0x1403f7950, PlanetaryBehaviorClass, On_Signal_40);

namespace behaviors {
BehaviorClass* Create_Planetary_Behavior() {
    return new PlanetaryBehaviorClass();
}
}  // namespace behaviors
REIMPL_REPLACE(0x1403f7550, behaviors::Create_Planetary_Behavior);

namespace behaviors {
void Refresh_Planet_Owner(void* behavior,void* object,void* data){::attach_planet_helper(behavior,static_cast<GameObjectClass*>(object),static_cast<std::uint8_t*>(data));}
void Propagate_Planet_State(void* behavior,void* object,bool recurse){::propagate_planet_state(behavior,static_cast<GameObjectClass*>(object),recurse);}
}
