#pragma once
#include <d3d9.h>

namespace engine::graphics::frames {
// Keys borrow only from immutable tape pins for one pass execution.
struct Pass_Bindings {
    struct Counts {
        unsigned offered=0,closed=0,partial=0,unknown=0,nested=0,expected=0;
        unsigned began=0,ended=0,meshes=0,states=0,materials=0,transforms=0,lights=0;
        unsigned biased=0,near_meshes=0;
        unsigned geometry=0,retained=0,resources=0,inherited=0;
        unsigned first_use=0,conflicts=0;
        long long first=0,last=0;
    };
    struct Slot {
        const void* object=nullptr;
        bool known=false;
        bool Change(const void* value) noexcept {
            if (known && object==value) return false;
            object=value;
            known=true;
            return true;
        }
    };
    Slot textures[16],vs,ps;
    Slot indices,stream,declaration;
    UINT stride=0;
    Counts* stats=nullptr;
    bool from_program=false;
    inline static thread_local Pass_Bindings* active=nullptr;

    static void Interrupt() noexcept {
        if (active) {
            auto* counts=active->stats;
            *active={};
            active->stats=counts;
            active=nullptr;
        }
    }
    void Begin(Counts& counts) noexcept {
        *this={};
        stats=&counts;
        ++stats->began;
        active=this;
    }
    bool Resource(Slot& slot,const void* value) noexcept {
        ++stats->resources;
        if (slot.Change(value)) return true;
        ++stats->inherited;
        return false;
    }
    bool Bind(Slot& slot,const void* value,bool requested) noexcept {
        const bool known=slot.known;
        const bool issue=slot.Change(value);
        stats->geometry+=issue;
        stats->retained+=!issue;
        if (issue && !requested) {
            if (known) ++stats->conflicts;
            else ++stats->first_use;
        }
        return issue;
    }
    void Geometry(const void* ib,const void* vb,UINT pitch,const void* layout,
                  bool& change_indices,bool& change_stream,bool& change_layout) noexcept {
        ++stats->meshes;
        change_indices=Bind(indices,ib,change_indices);
        if (stream.known && stride!=pitch) {
            if (!change_stream) ++stats->conflicts;
            stream.known=false;
            change_stream=true;
        }
        stride=pitch;
        change_stream=Bind(stream,vb,change_stream);
        change_layout=Bind(declaration,layout,true);
    }
};
}
