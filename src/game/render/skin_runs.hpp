#pragma once
#include "skin_inputs.hpp"
#include "skin_program.hpp"
#include <memory>

namespace engine::graphics::skin_runs {
// No native draw operands. Views live only under the owning packet or a
// retained pass reference. A tape gets its own compact copy on acceptance.
using View=skin_inputs::Prepared;

// Store both layouts. ACT still has to provide the original register sequence
// to native effect commits. Graphics needs the independent skeleton program.
class Bank {
    struct Entry {
        skin_inputs::Range range;
        skin_program::Program program;
        unsigned start;
        unsigned epoch=0;
    };
public:
    static constexpr unsigned limit=2048,capacity=8192;
private:
    Entry entries[limit];
    float expanded[capacity*12],packed[capacity*12];
    unsigned used=0,epoch=1;
public:
    std::shared_ptr<const skin_inputs::Pool> source;
    void Clear() noexcept {
        source.reset();
        used=0;
        if (!++epoch) {
            for (auto& e:entries) e.epoch=0;
            ++epoch;
        }
    }
    // Writer resets a row even if the last attempt at this phase was cancelled.
    void Stage(unsigned id,skin_inputs::Range range) noexcept {
        if (id<limit) {
            entries[id].epoch=epoch;
            entries[id].range=range;
            entries[id].program.count=0;
        }
    }
    bool Prepare(unsigned id) noexcept {
        if (id>=limit || !source || entries[id].epoch!=epoch) return false;
        using skin_inputs::Pool;
        auto& e=entries[id];
        const auto& r=e.range;
        e.program.count=0;
        if (!r.paid || !r.count || r.count>85 || !r.rows || r.rows>256 ||
            r.first>Pool::row_limit-r.rows || r.offset>Pool::index_limit-r.count ||
            r.count>capacity-used) return false;
        const auto* rows=source->matrices+r.first;
        const auto* list=source->indices+r.offset;
        auto* output=expanded+12*used;
        for (unsigned i=0;i<r.count;++i) {
            if (unsigned(list[i])>=r.rows) return false;
            std::memcpy(output+12*i,rows[list[i]],48);
        }
        if (!e.program.Pack(rows,r.rows,list,r.count,output,r.count*3,packed+12*used)) return false;
        e.start=used;
        used+=r.count;
        return true;
    }
    View Lookup(unsigned id,const skin_inputs::Pool* pool,const skin_inputs::Range& r) const noexcept {
        if (!pool || pool!=source.get() || id>=limit || !r.paid) return {};
        const auto& e=entries[id];
        if (e.epoch!=epoch || !e.program.count || e.program.count!=r.count || e.range.first!=r.first ||
            e.range.rows!=r.rows || e.range.offset!=r.offset || e.start>used ||
            e.program.count>used-e.start) return {};
        return {&e.program,expanded+12*e.start,packed+12*e.start};
    }
};
}
