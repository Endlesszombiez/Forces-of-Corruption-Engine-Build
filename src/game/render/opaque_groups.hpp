#pragma once
#include "effect_order.hpp"
#include "skin_runs.hpp"
#include "game/threading/snapshot_work.hpp"

namespace engine::graphics::opaque {
// This packet deliberately contains no address or native task identity.
// Each section is an independent phase in insertion order. A tag collision
// can only cause a whole-phase miss during rebind on the producer.
struct Packet {
    static constexpr unsigned capacity=2048,group_limit=128,phases=12;
    static_assert(capacity==skin_runs::Bank::limit);
    struct Input { unsigned tag,key; skin_inputs::Range palette{}; };
    struct Group { unsigned tag,first,count; bool gathered=false,reused=false; };
    std::shared_ptr<skin_runs::Bank> bank;
    bool requested=false;
    unsigned exhausted=0;
    void Offer(unsigned id,const std::shared_ptr<skin_inputs::Pool>& pool,skin_inputs::Range range) noexcept {
        if (!range.paid || !pool || id>=capacity) return;
        if (!requested) {
            requested=true;
            if (!bank) {
                try { bank=std::make_shared_for_overwrite<skin_runs::Bank>(); }
                catch (const std::bad_alloc&) { ++exhausted; return; }
            }
            bank->source=pool;
        }
        if (bank && bank->source==pool) rows[id].palette=range;
    }
    struct Section {
        unsigned first,count,start,groups;
        bool valid;
        bool reused=false;
    };
    // Retain only the ordering operands and result. In particular, the
    // source skin bank, task addresses and mutable native queues never
    // leave the original packet. A late reader owns this numeric page
    // independently of the source tape and the two recyclable job slots.
    struct Plan {
        struct Key { unsigned tag,key; };
        struct Span { unsigned tag,first,count; };
        Key keys[capacity];
        Span spans[group_limit];
        Section sections[phases]{};
        std::uint16_t members[capacity];
        std::uint8_t order[capacity];
    };
    std::shared_ptr<Plan> output;
    std::shared_ptr<const Plan> prior;
    unsigned allowed=0;
    Input rows[capacity];
    Section sections[phases]{};
    Group groups[group_limit];
    std::uint16_t members[capacity];
    std::uint8_t order[capacity];
    unsigned used=0,last=0,thread=0;
    // Only a fresh endpoint can consume a wide permutation. The shared
    // order directory and translated-view plan remain byte-sized.
    struct Wide {
        effect_order::SortKey keys[capacity];
        effect_order::SortObject nodes[capacity];
        void* sorted[capacity];
        std::uint16_t order[capacity];
    };
    std::unique_ptr<Wide> wide;
    bool sort=true,endpoint=false;
    void Clear() noexcept {
        used=last=thread=exhausted=0;
        requested=false;
        output.reset();
        prior.reset();
        allowed=0;
        if (bank && bank.use_count()>1) bank.reset();
        if (bank) bank->Clear();
        sort=true;
        endpoint=false;
        for (auto& section:sections) section={};
    }
    bool Add(unsigned phase,unsigned tag,unsigned key) noexcept {
        if (phase>=phases || phase<last || used==capacity) return false;
        auto& section=sections[phase];
        if (!section.count) section.first=used;
        rows[used++]={tag,key};
        ++section.count;
        last=phase;
        return true;
    }

    void Prepare() noexcept {
        thread=GetCurrentThreadId();
        unsigned total=0;
        for (unsigned phase=0;phase<phases;++phase) {
            auto& s=sections[phase];
            if (!s.count) continue;
            s.start=total;
            s.reused=!sort && prior && (allowed&(1u<<phase)) && Restore(phase,s);
            s.valid=s.reused || Partition(s);
            if (!s.valid) continue;
            total+=s.groups;
            if (sort && output) Save(phase,s);
            Gather(s);
        }
    }

    // A prior effect may have replaced, extended or reordered the list.
    // The permutation is reusable only for this exact unsigned key sequence.
    const std::uint8_t* Permutation(const Group& g,void** live,std::size_t size) const noexcept {
        if ((!sort && !g.reused) || size!=g.count || size<2 || size>effect_order::Page::limit) return nullptr;
        for (unsigned i=0;i<g.count;++i)
            if (static_cast<effect_order::SortObject*>(live[i])->Type->Key!=rows[members[g.first+i]].key)
                return nullptr;
        return order+g.first;
    }
    bool Apply_Wide(const Group& g,void** live,std::size_t size) const noexcept {
        if (!endpoint || !sort || !wide || !live || size!=g.count || size<=effect_order::Page::limit ||
            g.first>used || size>used-g.first) return false;
        // Do not modify a native group until every key still matches and
        // the permutation contains exactly one entry for every task.
        void* ordered[capacity];
        std::uint64_t seen[capacity/64]{};
        for (unsigned i=0;i<size;++i) {
            const unsigned from=wide->order[g.first+i];
            if (from>=size || static_cast<effect_order::SortObject*>(live[i])->Type->Key!=
                rows[members[g.first+i]].key) return false;
            const auto bit=1ull<<(from%64);
            if (seen[from/64]&bit) return false;
            seen[from/64]|=bit;
            ordered[i]=live[from];
        }
        std::memcpy(live,ordered,size*sizeof(void*));
        return true;
    }
private:
    void Save(unsigned phase,const Section& s) noexcept {
        auto& plan=*output;
        plan.sections[phase]=s;
        for (unsigned i=s.first;i<s.first+s.count;++i) {
            plan.keys[i]={rows[i].tag,rows[i].key};
            plan.members[i]=static_cast<std::uint16_t>(members[i]-s.first);
            plan.order[i]=order[i];
        }
        for (unsigned i=s.start;i<s.start+s.groups;++i) {
            const auto& g=groups[i];
            plan.spans[i]={g.tag,g.first-s.first,g.count};
        }
    }
    bool Restore(unsigned phase,Section& s) noexcept {
        const auto& plan=*prior;
        const auto& old=plan.sections[phase];
        if (!old.valid || old.count!=s.count || old.groups>group_limit-s.start) return false;
        // Compare the full *unsorted* stream. A preceding phase can have
        // changed length, so only phase-relative ordinals are portable.
        for (unsigned i=0;i<s.count;++i) {
            const auto& row=rows[s.first+i];
            const auto& key=plan.keys[old.first+i];
            if (row.tag!=key.tag || row.key!=key.key) return false;
        }
        s.groups=old.groups;
        for (unsigned i=0;i<s.groups;++i) {
            const auto& g=plan.spans[old.start+i];
            groups[s.start+i]={g.tag,s.first+g.first,g.count,false,true};
        }
        for (unsigned i=0;i<s.count;++i)
            members[s.first+i]=static_cast<std::uint16_t>(s.first+plan.members[old.first+i]);
        std::memcpy(order+s.first,plan.order+old.first,s.count);
        return true;
    }
    bool Partition(Section& s) noexcept {
        // First count, then scatter stable ordinals into disjoint spans.
        unsigned slots[256]{},index[capacity],cursor[group_limit];
        s.groups=0;
        for (unsigned i=s.first;i<s.first+s.count;++i) {
            const unsigned tag=rows[i].tag;
            unsigned at=(tag*2654435769u)>>24;
            while (slots[at] && groups[slots[at]-1].tag!=tag) at=(at+1)&255;
            if (!slots[at]) {
                if (s.start+s.groups==group_limit) return false;
                const auto group=s.start+s.groups++;
                groups[group]={tag,0,0};
                slots[at]=group+1;
            }
            index[i]=slots[at]-1;
            if (++groups[index[i]].count>effect_order::Page::limit) {
                if (!endpoint || !sort || output || prior) return false;
                if (!wide) wide.reset(new(std::nothrow) Wide);
                if (!wide) return false;
            }
        }
        auto start=s.first;
        for (unsigned i=s.start;i<s.start+s.groups;++i) {
            auto& group=groups[i];
            cursor[i]=group.first=start;
            start+=group.count;
        }
        for (unsigned i=s.first;i<s.first+s.count;++i)
            members[cursor[index[i]]++]=static_cast<std::uint16_t>(i);
        // A changed translated section can still reuse individual groups
        // through the ordinary per-effect key directory at dispatch.
        if (sort) for (unsigned i=s.start;i<s.start+s.groups;++i) Sort(groups[i]);
        return true;
    }
    void Gather(const Section& s) noexcept {
        if (requested && bank) for (unsigned i=s.start;i<s.start+s.groups;++i) {
            auto& group=groups[i];
            // All members must be tick-sourced, even on translated frames.
            // Use insertion ordinals regardless of later sorting.
            bool paid=true;
            for (unsigned j=0;j<group.count;++j)
                paid &= rows[members[group.first+j]].palette.paid;
            if (!paid) continue;
            group.gathered=true;
            for (unsigned j=0;j<group.count;++j) {
                const auto id=members[group.first+j];
                bank->Stage(id,rows[id].palette);
                if (!bank->Prepare(id)) { group.gathered=false; ++exhausted; break; }
            }
        }
    }
    void Sort(const Group& group) noexcept {
        using namespace effect_order;
        if (group.count==1) { order[group.first]=0; return; }
        if (group.count>Page::limit) {
            for (unsigned i=0;i<group.count;++i) {
                wide->keys[i].Key=rows[members[group.first+i]].key;
                wide->nodes[i].Type=wide->keys+i;
                wide->sorted[i]=wide->nodes+i;
            }
            Sort_Object_Keys(wide->sorted,wide->sorted+group.count,group.count);
            for (unsigned i=0;i<group.count;++i)
                wide->order[group.first+i]=std::uint16_t(static_cast<SortObject*>(wide->sorted[i])-wide->nodes);
            return;
        }
        SortKey keys[Page::limit];
        SortObject nodes[Page::limit];
        void* sorted[Page::limit];
        for (unsigned i=0;i<group.count;++i) {
            keys[i].Key=rows[members[group.first+i]].key;
            nodes[i].Type=keys+i;
            sorted[i]=nodes+i;
        }
        Sort_Object_Keys(sorted,sorted+group.count,group.count);
        for (unsigned i=0;i<group.count;++i)
            order[group.first+i]=std::uint8_t(static_cast<SortObject*>(sorted[i])-nodes);
    }
};

// ACT seals the native lists newest first. Reserve a section logically,
// but commit its forward ordinals only after the entire reverse walk.
// A failed section occupies no space and cannot leave a partial group.
struct Writer {
    Packet* packet;
    unsigned mask=0,unsupported=0;
    unsigned phase=0,size=0,left=0;
    void Cancel() noexcept {
        unsupported+=left!=0;
        left=0;
    }
    bool Begin(unsigned pass,unsigned count) noexcept {
        Cancel();
        if (!packet || count<2 || pass>=Packet::phases || !(0xbffu&(1u<<pass)) ||
            pass==8 || pass==11 || (packet->used && pass<=packet->last)) return false;
        if (count>Packet::capacity-packet->used) { ++unsupported; return false; }
        phase=pass;
        size=left=count;
        return true;
    }
    bool Put(unsigned ordinal,unsigned tag,unsigned key) noexcept {
        if (!left || ordinal!=left-1) { Cancel(); return false; }
        packet->rows[packet->used+ordinal]={tag,key};
        if (!--left) {
            packet->sections[phase]={packet->used,size,0,0,false};
            packet->used+=size;
            packet->last=phase;
            mask|=1u<<phase;
        }
        return true;
    }
};

using Queue=jobs::Snapshot_Queue<Packet,2>;
inline Queue& Jobs() noexcept {
    static Queue jobs;
    return jobs;
}
struct Work {
    Queue::Lease lease;
    unsigned long long serial=0,generation=0;
    unsigned captured=0;
    mutable bool reported=false;
    Writer Open(void* context) noexcept;
    static void Observe(Writer& writer,unsigned ordinal,void* renderer) noexcept;
    void Publish(Writer& writer) noexcept;
};
}
