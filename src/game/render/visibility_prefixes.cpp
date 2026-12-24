#include "visibility_prefixes.hpp"
#include <stdexcept>
namespace engine::graphics {
const char* Visibility_Prefix(std::int32_t index){
 // StarWarsG07daeeae...018a4, RVAa15d20; exact case and order retained.
 static constexpr const char* prefixes[]={"pe","pte","pi","pgw","pas","pptw","pem","prs","STEALTH","buildup"};
 if(static_cast<std::uint32_t>(index)>=10)throw std::out_of_range("Model visibility prefix index");
 return prefixes[index];
}
}
