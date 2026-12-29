#pragma once
#include <cstdint>

namespace engine::graphics::frames {
// Owner-only, keyed by tape rather than simulation tick. A second execution
// must rename each stream before writing any range the GPU could still read.
// The dynamic allocators append monotonically, so a high-water mark suffices.
class Upload_Sequence {
public:
    static constexpr unsigned capacity=128;
    enum class Action { Reject, Discard, Append };
private:
    struct Stream { const void* buffer; unsigned end; };
    Stream streams[capacity]{};
    std::uint64_t serial=0;
    unsigned count=0;

    Stream* Find(std::uint64_t tape,const void* buffer,bool create) noexcept {
        if (tape!=serial) {
            serial=tape;
            count=0;
        }
        for (unsigned i=0;i<count;++i)
            if (streams[i].buffer==buffer) return &streams[i];
        if (!create || count==capacity) return nullptr;
        auto& stream=streams[count++];
        stream={buffer,0};
        return &stream;
    }
public:
    // Pools can grow after the frame's discard flags were set. Only a
    // buffer created in this capture has no previous contents to preserve.
    void Created(std::uint64_t tape,const void* buffer) noexcept {
        if (auto* stream=Find(tape,buffer,true)) stream->end=0;
    }
    Action Commit(std::uint64_t tape,const void* buffer,unsigned offset,unsigned bytes,bool discard) noexcept {
        if (!buffer || !bytes || bytes>~0u-offset) return Action::Reject;
        auto* stream=Find(tape,buffer,discard);
        if (!stream) return Action::Reject;
        if (discard || !stream->end) {
            if (offset) return Action::Reject;
            stream->end=bytes;
            return Action::Discard;
        }
        if (offset<stream->end) return Action::Reject;
        stream->end=offset+bytes;
        return Action::Append;
    }
};
}
