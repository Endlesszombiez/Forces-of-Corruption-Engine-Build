#pragma once
#include "game/foundation/bitfield_enums.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/net/packet_pool.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace engine::simulation {
// Diagnostic census of both tactical registries at the post-checksum
// boundary. Never resolve a behavior, invoke a model or hold a game pointer
// beyond the walk. Count combatants and their team wrappers separately.
struct Population {
    unsigned registered=0,retiring=0,projectiles=0,combatants=0,teams=0;
    unsigned beams=0,kites=0,fighters=0,bombers=0,hardpoints=0,alive=0,missing=0;
    std::uint64_t fighter=0,bomber=0;
    struct Type {
        std::uint8_t pad[0x23c];
        std::int32_t primitive;
        std::uint8_t pad240[0x1648-0x240];
        std::uint64_t categories;
    };
    struct Definition { std::uint8_t pad[0x4d]; std::uint8_t alive; };
    struct Point { std::uint8_t pad[0x20]; Definition* definition; };
    struct Manager { void* table; Point** items; std::int32_t count; };
    static_assert(offsetof(Manager,count)==0x10 && offsetof(Point,definition)==0x20);
    static_assert(offsetof(Definition,alive)==0x4d && offsetof(Type,categories)==0x1648);

    static_assert(offsetof(Type,primitive)==0x23c);
    template<std::size_t N>
    static std::uint64_t Category(const char (&name)[N]) {
        static_assert(N<=16);
        auto* categories=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
        if (!categories) return 0;
        game_stl::String text{};
        game_stl::Construct_Empty(&text);
        text.Size=N-1;
        std::memcpy(text.Buffer,name,text.Size+1);
        std::uint64_t value=0;
        foundation::Lookup_UInt64_Enum(categories,&text,&value);
        return value;
    }
    void Count(void* registry) noexcept {
        if (!registry) return;
        auto& list=*reinterpret_cast<::net::MembershipListLayout*>(static_cast<char*>(registry)+0x38);
        for (auto* node=list.Sentinel.RingNext;node!=&list.Sentinel;node=node->RingNext) {
            if (!node->Reserved18) { ++missing; continue; }
            auto* object=static_cast<GameObjectClass*>(static_cast<MultiLinkedListMember*>(node->Reserved18));
            ++registered;
            if (object->Flags3A0&0xa) { ++retiring; continue; }
            if (object->ProjectileData) {
                ++projectiles;
                if (const auto* type=static_cast<Type*>(object->Type)) {
                    beams+=type->primitive==1;
                    kites+=type->primitive==2;
                }
                continue;
            }
            if (object->TeamData) ++teams;
            else if (object->TacticalCombatantData) {
                ++combatants;
                if (const auto* type=static_cast<Type*>(object->Type)) {
                    fighters+=(type->categories&fighter)!=0;
                    bombers+=(type->categories&bomber)!=0;
                }
            }
            const auto* points=static_cast<Manager*>(object->HardPoints);
            if (!points) continue;
            for (int i=0;i<points->count;++i) {
                const auto* p=points->items[i];
                if (!p) continue;
                ++hardpoints;
                if (p->definition) alive+=p->definition->alive==1;
                else ++missing;
            }
        }
    }
    static void Report(unsigned sync,void* primary,void* secondary) {
        Population p;
        p.fighter=Category("Fighter");
        p.bomber=Category("Bomber");
        p.Count(primary);
        if (primary!=secondary) p.Count(secondary);
        std::fprintf(stderr,
            "Fork population sync=%u registered=%u retiring=%u combatants=%u teams=%u fighters=%u bombers=%u projectiles=%u beams=%u kites=%u hardpoints=%u alive=%u missing=%u fighter_mask=%llu bomber_mask=%llu\n",
            sync,p.registered,p.retiring,p.combatants,p.teams,p.fighters,p.bombers,p.projectiles,p.beams,p.kites,
            p.hardpoints,p.alive,p.missing,p.fighter,p.bomber);
    }
};
}
