#include "game/render/render_thread.hpp"
#include "game/render/callback_queue.hpp"
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401771d0, engine::graphics::Render_Thread_Id);
REIMPL_REPLACE(0x14013ed20, engine::graphics::Render_Thread_Id);
REIMPL_REPLACE(0x14018ded0, engine::graphics::Destroy_Render_Object);
