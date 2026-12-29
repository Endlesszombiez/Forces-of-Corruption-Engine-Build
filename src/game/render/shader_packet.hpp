#pragma once
#include "game/anim/matrix_math.hpp"
#include "game/threading/snapshot_work.hpp"
#include "irradiance.hpp"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>

namespace engine::graphics::shader_jobs {
// Keys contain the exact bytes used by the math routines. There are no
// addresses, object IDs or references to GPU state in an operation.
enum class Op : unsigned { Inverse, Product, Irradiance, Combined, Count };
struct Light_Input {
    float coefficients[27], direction[3], color[3], weight;
};
struct Light_Result {
    float coefficients[27], matrices[48];
};
static_assert(sizeof(Light_Input)==136 && sizeof(Light_Result)==300);
using Clock = std::chrono::steady_clock;
inline unsigned Controls() noexcept { return _mm_getcsr() & ~_MM_EXCEPT_MASK; }

struct Request {
    Op op;
    const void* first;
    const void* second = nullptr;
    unsigned Size() const noexcept {
        if (op==Op::Combined) return sizeof(Light_Input);
        if (op==Op::Irradiance) return 27*sizeof(float);
        return 64;
    }
    unsigned Output_Size() const noexcept {
        if (op==Op::Combined) return sizeof(Light_Result);
        return op==Op::Irradiance ? 48*sizeof(float) : 64;
    }
    unsigned Hash() const noexcept {
        // A collision only costs coverage. Full input comparison is mandatory.
        auto sample=[](const void* data, unsigned index) {
            unsigned value;
            std::memcpy(&value, static_cast<const std::byte*>(data)+index*4,4);
            return value;
        };
        unsigned h=unsigned(op)*0x85ebca6bu;
        for (unsigned i : {0u,5u,9u,12u,13u,14u}) h=(h^sample(first,i))*16777619u;
        if (second) h^=sample(second,0)+sample(second,12)*71u;
        return h^(h>>16);
    }
};

struct Record {
    Op op;
    alignas(16) float input[34];
    alignas(16) float output[75];
    bool valid;
    unsigned exceptions;

    bool Matches(const Request& r) const noexcept {
        return op==r.op && !std::memcmp(input,r.first,r.Size()) &&
               (!r.second || !std::memcmp(input+16,r.second,64));
    }
    void Capture(const Request& r) noexcept {
        op=r.op;
        std::memcpy(input,r.first,r.Size());
        if (r.second) std::memcpy(input+16,r.second,64);
        valid=false;
    }
    void Prepare(unsigned controls) noexcept {
        _mm_setcsr(controls);
        valid=true;
        switch (op) {
        case Op::Inverse:
            // Singular inverses retain the caller's destination, even if
            // subsequently transposed. Always leave these to the owner.
            valid=math::Matrix_Inverse(output,nullptr,input)!=nullptr;
            break;
        case Op::Product: math::Matrix_Multiply(output,input,input+16); break;
        case Op::Irradiance: Store_Matrices(input,output); break;
        case Op::Combined:
            std::memcpy(output,input,27*sizeof(float));
            Accumulate_SH_Irradiance(output,input+27,input+30,input[33]);
            Store_Matrices(output,output+27);
            break;
        default: valid=false; break;
        }
        exceptions=_mm_getcsr() & _MM_EXCEPT_MASK;
    }
};

struct Packet {
    // Two packets at most. Keep the large arrays off the legacy frame stack.
    static constexpr unsigned Limit=4096, Slots=8192;
    struct Storage {
        unsigned short index[Slots];
        Record records[Limit];
    };
    std::unique_ptr<Storage> data;
    unsigned count=0, controls=0, source=0;
    Clock::time_point start{}, end{};
    bool Begin(unsigned sync) noexcept {
        if (!data) data.reset(new(std::nothrow) Storage);
        if (!data) return false;
        std::memset(data->index,0,sizeof data->index);
        count=0;
        source=sync;
        controls=Controls();
        return (controls & _MM_MASK_MASK)==_MM_MASK_MASK;
    }
    const Record* Find(const Request& r, unsigned hash) const noexcept {
        for (unsigned i=0;i<4;++i) {
            const unsigned n=data->index[(hash+i)&(Slots-1)];
            if (!n) break;
            const Record& candidate=data->records[n-1];
            if (candidate.Matches(r)) return &candidate;
        }
        return nullptr;
    }
    void Add(const Request& r,unsigned hash) noexcept {
        if (count==Limit) return;
        for (unsigned i=0;i<4;++i) {
            auto& n=data->index[(hash+i)&(Slots-1)];
            if (!n) {
                data->records[count].Capture(r);
                n=static_cast<unsigned short>(++count);
                return;
            }
            if (data->records[n-1].Matches(r)) return;
        }
    }
    void Prepare() noexcept {
        start=Clock::now();
        for (unsigned i=0;i<count;++i) data->records[i].Prepare(controls);
        end=Clock::now();
    }
};

// Only the owner changes these roles. The producer slot is frozen at
// submission and may be read only after Poll publishes the whole packet.
class Pipeline {
    jobs::Snapshot_Work<Packet> slots[2];
    unsigned producer=0;
    bool pending=false;
public:
    Packet* Begin(unsigned sync) noexcept {
        auto* p=slots[producer].Input();
        pending=false;
        return p && p->Begin(sync) ? p : nullptr;
    }
    void Seal() noexcept {
        auto* p=slots[producer].Input();
        pending=p && p->count!=0;
    }
    bool Dispatch() noexcept {
        if (!pending || !slots[1-producer].Try_Recycle()) return false;
        pending=false;
        if (!slots[producer].Submit()) return false;
        producer=1-producer;
        return true;
    }
    const Packet* Result() const noexcept { return slots[1-producer].Poll(); }
    void Reset() noexcept {
        pending=false;
        for (auto& slot:slots) {
            slot.Drain();
            *slot.Input()=Packet{};
        }
        producer=0;
    }
};

class Frame {
    friend void Reset() noexcept;
    Frame* previous;
    Packet* input=nullptr;
    const Packet* result=nullptr;
    unsigned requests[unsigned(Op::Count)]{}, hits[unsigned(Op::Count)]{};
    unsigned mismatches=0;
    int exceptions;
    bool verify=false;
public:
    explicit Frame(unsigned sync) noexcept;
    Frame(const Frame&)=delete;
    ~Frame();
    void Cancel() noexcept { input=nullptr; result=nullptr; }
    template<class Serial>
    bool Resolve(Request r,void* out,Serial serial) noexcept {
        if (!input || Controls()!=input->controls) return false;

        const unsigned hash=r.Hash();
        input->Add(r,hash);
        const Record* record=result && result->controls==input->controls ? result->Find(r,hash) : nullptr;
        return Use(r,out,serial,record && record->valid ? record->output : nullptr,
                   record ? record->exceptions : 0);
    }
    template<class Serial>
    bool Use(Request r,void* out,Serial serial,const void* value,unsigned flags) noexcept {
        const unsigned index=unsigned(r.op);
        ++requests[index];
        if (!value || !input) return false;
        if (verify) {
            serial();
            if (std::memcmp(out,value,r.Output_Size())!=0) {
                ++mismatches;
                return true; // retain serial result
            }
        } else if (flags) {
            _mm_setcsr(_mm_getcsr() | flags);
        }
        std::memcpy(out,value,r.Output_Size());
        ++hits[index];
        return true;
    }
};
inline thread_local Frame* active=nullptr;
void Reset() noexcept;
class Update {
    Clock::time_point begin{};
public:
    Update() noexcept;
    ~Update();
    Update(const Update&)=delete;
};
}
