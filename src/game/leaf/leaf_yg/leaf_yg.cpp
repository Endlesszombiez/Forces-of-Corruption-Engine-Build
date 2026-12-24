#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/render/diagnostic_names.hpp"
namespace leaf {
const char* Error_Code_Name_YG(std::int32_t error_code) {return engine::graphics::Diagnostic_Name(error_code);}
}
