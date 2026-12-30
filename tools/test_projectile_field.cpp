#include "game/simulation/projectile_field.hpp"
#include <cassert>

using Field=engine::simulation::Projectile_Field;
struct Entry { void* System; float Bounds[6]; };
struct Node {
    struct { Entry** First; Entry** Last; } Entries;
    Node* Left=nullptr;
    Node* Right=nullptr;
};

int main() {
    Field field;
    char lists[32][Field::stride]{};
    Entry e{lists[1],{500,500,0,1,1,1}};
    Entry* values[]={&e};
    Node child{{values,values+1}},parent{{},nullptr,&child},empty{};
    Field::Query q;
    const float ray[9]{};
    assert(field.Empty(q,ray,lists,1,parent));
    assert(field.Empty(q,ray,lists,31,empty));
    const auto samples=field.stats.samples;
    assert(field.Empty(q,ray,lists,1,parent) && field.stats.samples==samples);
    // Reenter when a move has temporarily detached a live object. Rollback
    // must restore the old cell even if the callback started a fresh grid.
    field.Reset();
    child.Entries.Last=values;
    assert(field.Empty(q,ray,lists,1,parent));
    child.Entries.Last=values+1;
    e.Bounds[0]=e.Bounds[1]=0;
    field.Changed(lists[1],e.Bounds);
    assert(!field.Empty(q,ray,lists,1,parent));
    assert(field.Empty(q,ray,lists,31,empty));
    field.Changed(lists[31],e.Bounds);
    assert(!field.Empty(q,ray,lists,31,empty));
    assert(field.stats.changes==2);
    // Same table and slot with a replaced root must scan its contents.
    field.Reset();
    assert(field.Empty(q,ray,lists,1,empty));
    assert(!field.Empty(q,ray,lists,1,parent));
    assert(!field.Empty(q,ray,lists,32,empty));
    assert(!field.Empty(q,ray,lists,3,parent)); // wrong system
    assert(field.Empty(q,ray,lists,3,empty));
    const auto fp=_mm_getcsr();
    _mm_setcsr(fp|_MM_ROUND_DOWN);
    assert(!field.Empty(q,ray,lists,3,empty));
    field.Changed(lists[3],e.Bounds);
    _mm_setcsr(fp);
    e.System=lists[3];
    assert(!field.Empty(q,ray,lists,3,parent));
    char alternate[32][Field::stride]{};
    assert(field.Empty(q,ray,alternate,3,empty));
    assert(!field.Empty(q,ray,lists,3,parent));
}
