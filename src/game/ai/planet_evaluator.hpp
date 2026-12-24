#pragma once
namespace engine::ai {
void Install_Planet_Evaluator_Tables(void*) noexcept;
void* Delete_Planet_Evaluator(void*,unsigned flags);
}
namespace leaf {void* Construct_Planet_Perceptual_Evaluator(void*,void*);}
