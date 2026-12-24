#include "scheduled_queue.hpp"
#include "game/gameobject/radar_overlay.hpp"
#include "core/hook.hpp"
namespace events {
void* Resolve_Scheduled_Instance(void* p){return Normalize_Scheduled_Instance(p,reimpl::at<void>(0x140b15690));}
void Queue_Original_Overlay(GameObjectClass* self){
 engine::gameobject::Queue_Radar_Overlay(self);
}
}
