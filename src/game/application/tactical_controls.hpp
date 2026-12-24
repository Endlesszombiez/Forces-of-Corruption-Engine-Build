#pragma once
class AttackEventClass;
namespace engine::application {
void Observe_Space_Plan(const void* script,const void* force,const char* action,const void* target,const float* position) noexcept;
bool Observing_Space_Queries() noexcept;
void Observe_Nearest_Query(const void* script,int player,unsigned candidates,const unsigned* rejected,unsigned blocked,const void* result) noexcept;
void Observe_Space_Player_Attack_Dispatch(const AttackEventClass& event,bool returned) noexcept;
void Observe_Space_Player_Attack_Result(const AttackEventClass& event,const void* actor,bool accepted) noexcept;
// Scoped to an existing private Barrage approach query or right-button edge.
// Match the exact call arguments to exclude unrelated nested cursor queries.
// Negative values distinguish an unreached branch from a false engine decision.
struct Barrage_Move_Trace {
 int gui=-1,controller=-1,action=-1,special=-1,dragging=-1,cursor=-1,dispatch=-1;
 int movement=-1,inactive=-1,centroid=-1,submit=-1;
 const float* terrain=nullptr;
 const float* query_point=nullptr;
 void* cell=nullptr;
 void* direct=nullptr;
 void* reticle=nullptr;
 void* object=nullptr;
 float command[2]{},world[3]{};
 int mouse_x=-1,mouse_y=-1,cache_x=-1,cache_y=-1,observed=-1;
 const char* path="unreached";
 int query=-1,index=-1,matched=-1;
 unsigned flags=0,required=0;
};
inline thread_local Barrage_Move_Trace* barrage_move_trace=nullptr;
void Observe_Barrage_Eligibility(const void* actor,unsigned update,const void* target) noexcept;
void Observe_Barrage_Selection(const void* actor,unsigned update,const void* previous,const void* queued,
                               const char* result,int index) noexcept;
void Observe_Power_Shot(void* actor,void* target,void* projectile,const void* weapon,unsigned source,
                        unsigned checksum,unsigned burst,unsigned delay);
void Observe_Space_Player_Projectile(const void* actor,const void* target,const void* projectile) noexcept;
void Observe_Space_Player_Projectile_Collision(const void* projectile,const void* hit_object,const void* component,const float* next,unsigned object_hit,unsigned terrain_hit) noexcept;
void Observe_Space_Player_Projectile_Expiry(const void* projectile,const float* position,unsigned forced,unsigned elapsed,bool trigger,bool range_finished,float elapsed_value,float duration) noexcept;
void Observe_Scout_Reveal(const void* mode,int player,const void* script,const char* stage) noexcept;
void Observe_Ping_Command(const void* actor,const float* position) noexcept;
void Observe_Ping_Spawn(const void* actor,const void* object,int source) noexcept;
void Observe_Ion_Shield_Refresh(const void* object,float rate,float factor,float delta,float before,float after) noexcept;
void Observe_Ion_Damage_Route(const void* projectile,const void* victim,const char* step,unsigned cause,float amount) noexcept;
void Observe_Ion_Damage_Timing(const void* target,const void* source,int previous,int tick,int elapsed,float seconds,float factor,float damage) noexcept;
void Observe_Space_Player_Damage(const void* target,const void* projectile,float hull_before,float hull_after,float shield_before,float shield_after,float hardpoint_before,float hardpoint_after,bool hardpoint_observed) noexcept;
void Observe_Space_Retreat_Campaign_Cohort(void* mode,const unsigned* ids,unsigned count);
void Observe_Retreat_Removal(void* registry,const void* object) noexcept;
void Observe_Tactical_Campaign_Finish(void* registry,int kind,bool returned) noexcept;
void Observe_Space_Player_Retreat(int player,const void* coordinator) noexcept;
void Observe_Land_Retreat_Completion(const void* coordinator,int player,int frame,int count) noexcept;
void Observe_Space_Player_Retreat_Completion(const void* coordinator) noexcept;
void Observe_Retreat_Detach(const void* coordinator,int player,int unit,int source,int before,int after) noexcept;
void Observe_Retreat_Recheck(const void* coordinator,int player,int reason,int remaining,int members) noexcept;
bool Navigate_Retreat_Campaign_Object(void* object,unsigned updates);
void Track_Land_Sources(void* registry,int owner,const unsigned* ids,unsigned count);
void Probe_Tactical_Return(void* mode,const char* stage,unsigned updates,unsigned renders,unsigned planet_id,bool compound=false);
unsigned Arrived_Space_Unit() noexcept;
bool Transport_Checkpoint_Enabled();
bool Transport_Resave_Enabled();
void Track_Checkpoint_Companies(const unsigned* ids,unsigned count);
void Trace_Transport_Checkpoint(void* mode,int player,bool loaded);
unsigned Tactical_Save_Unit();
void Observe_Ion_Pending(const char* phase,const void* actor,const void* record) noexcept;
void Observe_Ion_Nebula(const void* member,const void* obstacle,int tick,int previous) noexcept;
void Observe_Ion_Refresh(const void* team,const void* target,const char* step,
                         const void* subject,const char* reason) noexcept;
void Observe_Ion_Transition(const char* phase,const void* actor,int members,int removed) noexcept;
void Trace_Ion_Load_Boundary(void* mode);
void Observe_Ion_Load_Creation(const void* object) noexcept;
void Observe_Ion_Owner_Animation(const void* object,unsigned requested,const char* phase) noexcept;
void Trace_Ion_Checkpoint(void* mode,void* team,unsigned source,const char* phase);
void Trace_Mixed_Clocks(void* mode,const char* phase);
bool Turbo_Save_Enabled();
bool Turbo_Load_Enabled();
void Trace_Turbo_Checkpoint(void* mode,void* unit,const char* phase);
void Trace_Aura_Checkpoint(void* mode,void* actor,bool restored);
bool Restoring_Byss_Battle();
bool Byss_Assault();
void Trace_Assault_Galaxy(void* mode,const char* phase);
void Trace_Byss_Station(void* station,const char* phase,unsigned frame);
bool Await_Restored_Order(void* mode);
void Observe_Tactical_Save_Order(void* unit);
void Observe_Restored_Order(void* unit, unsigned id, unsigned frame);
bool Land_Contact_Enabled();
bool Kuat_Drop_Enabled();
bool Kuat_Withdrawal_Enabled();
bool Land_Reinforcement_Ready(unsigned updates);
void Probe_Land_Reinforcement(void* mode,unsigned updates,unsigned renders);
bool Land_Clock_Reader();
unsigned Observe_Land_Clock_Load(void* mode);
void Probe_Land_Recast(void* mode);
void Probe_Defiler_Objectives(void* mode,unsigned updates,unsigned renders);
void Probe_Land_Contact(void* mode,unsigned updates,unsigned renders);
void Probe_Land_Orders(void* mode,unsigned updates,unsigned renders,unsigned source=0x3fffff);
void Observe_Landing_Zone(void* mode,unsigned updates);
void Observe_Land_Units(void* mode,unsigned updates);
void Probe_Defend_Cycle(void* mode,unsigned updates,unsigned renders,unsigned first,unsigned second);
bool Probe_Arena_Barrage(void* mode,unsigned renders,unsigned source);
bool Observe_Barrage_Restart(void* mode,bool loading);
bool Probe_Arena_Telekinesis_Cast(void* mode,unsigned renders);
bool Probe_Arena_Land_Toggle(void* mode,unsigned renders,bool reader,int ability);
// Only observe decisions made by the actual Hunt update. No additional queries or draws.
void Observe_Hunt_Choice(const void* actor,const char* route,const void* target,const float* point) noexcept;
void Observe_Hunt_Move(const void* actor,const float* point,bool begin,bool returned) noexcept;
void Observe_Hunt_Order(const void* actor,int kind,unsigned flags,const float* position,unsigned count) noexcept;
bool Probe_Arena_Lure_Cycle(void* mode,unsigned elapsed,unsigned team,unsigned original,
                            const unsigned (&fighters)[5],unsigned count,const char* route);
bool Probe_Arena_Lure_Approach(void* mode,bool foc,bool at_load=false);
bool Probe_Arena_Pair(void* mode,unsigned updates,unsigned renders,unsigned gunboat,unsigned cruiser);
bool Tracking_Defend_Cruiser(const void* object) noexcept;
void Observe_Defend_Refresh(const void* object,const void* shield,float rate,float factor,int eligible,int total,
                            float maximum,float requested,float before,float after,float energy) noexcept;
void Probe_Space_Player_Orders(void* mode,const char* stage,unsigned updates,unsigned renders,unsigned base_ship,int gravity_enemy,unsigned* gravity_release=nullptr);
}
