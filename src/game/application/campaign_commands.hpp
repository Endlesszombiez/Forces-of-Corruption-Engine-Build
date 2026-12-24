#pragma once
namespace engine::application {
// The real save writer reports its unchanged return value to the optional probe.
void Observe_Fork_Save_Write(unsigned result);
void Observe_Fork_Save_Load(unsigned result);
// Optional observer records an actual land resolver result; never changes gameplay.
void Observe_Fork_Land_Resolution(unsigned planet,int attacker,int defender,int winner,unsigned status,bool overrun);
// Optional Background diagnostic; called only after a genuine loop update.
// Observes actual tactical loop returns; true suppresses only galactic diagnostic input.
bool Observe_Fork_Tactical(const char* stage,unsigned completed_updates,unsigned completed_renders);
void Probe_Fork_Retreat_Campaign_Travel(void* mode,const char* stage,unsigned updates,unsigned renders,const unsigned* survivors,unsigned survivor_count,const unsigned* destroyed,unsigned destroyed_count);
void Probe_Fork_Story_Dialog(unsigned renders);
bool Captured_Continuation_Active();
void Probe_Campaign_End(unsigned updates,unsigned renders);
bool Probe_Assault_Defense(unsigned updates,unsigned renders);
void Probe_Fork_Campaign_Commands(unsigned completed_updates);
void Probe_Fork_Campaign_Controls(unsigned completed_updates,unsigned completed_renders);
bool Post_Invasion_Decision(void* registry,unsigned planet,int local,unsigned updates,unsigned* picked_point=nullptr);
unsigned Hero_Battle_Source();
void Probe_Droid_Return(unsigned updates,unsigned renders,bool after_battle);
void Trace_Aura_Campaign(void* mode,const char* phase);
void Begin_Postbattle_Save(const unsigned* ids,unsigned count);
}
