#include "game/render/render_thread.hpp"
#include "game/io/verbose_log.hpp"
#include <stdexcept>
#include "game/threading/battle_load_thread.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
namespace engine::threading {
void Install_Battle_Load_Thread_Table(void* thread){
    // Original805140 has exactly these two entries: deleting destructor and Run.
    // Keep the actual recovered load-map body as the worker entry.
    static void* slots[]={reinterpret_cast<void*>(&statics::Scalar_Deleting_Destructor<0x140092850,0x70>),
        reinterpret_cast<void*>(&leaf::Handle_Load_Game_ABM)};
    static_cast<Thread*>(thread)->Vtable=slots;
}
void Run_Battle_Load_On_Render_Thread(void* thread){
    if(!engine::graphics::Is_Render_Thread())throw std::logic_error("Battle loading requires the renderer thread");
    engine::verbose::Log("battle","render thread load begin");
    leaf::Handle_Load_Game_ABM(thread);
    engine::verbose::Log("battle","render thread load complete");
}

}
