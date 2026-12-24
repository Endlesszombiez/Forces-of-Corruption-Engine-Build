#include "completion_callbacks.hpp"
#include "reference_fixup_runtime.hpp"
namespace foundation {
void enqueue_completion_callback(void* function,void* context){
    append_completion_callback(reference_fixup_mode(),function,context);
}
}
