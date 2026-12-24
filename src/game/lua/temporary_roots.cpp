#include "game/lua/temporary_roots.hpp"
#include <cstdlib>
namespace {thread_local engine::lua::Temporary_Root* roots=nullptr;}
void engine::lua::Register_Temporary_Root(Temporary_Root* root,lua50::lua_State* state,void* object) noexcept{root->Previous=roots;root->Global=state->l_G;root->Object=static_cast<lua50::GCObject*>(object);roots=root;}
void engine::lua::Cancel_Temporary_Root(Temporary_Root* root) noexcept{if(!root->Object)return;for(auto** p=&roots;*p;p=&(*p)->Previous)if(*p==root){*p=root->Previous;root->Object=nullptr;return;}std::abort();}
void engine::lua::Visit_Temporary_Roots(lua50::global_State* global,void* context,void(*visit)(void*,lua50::GCObject*)) noexcept{for(auto* p=roots;p;p=p->Previous)if(p->Global==global)visit(context,p->Object);}
